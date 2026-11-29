#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tac.h"

static TacProgram *P;
static int next_slot, temp_counter, label_counter, max_slot;
static int brk_stack[64], cont_stack[64], brk_top, cont_top;
static DataType cur_ret_type = TY_INT;

static void oom(void) { fprintf(stderr, "Out of memory\n"); exit(EXIT_FAILURE); }

static int is_float(DataType t) { return t == TY_FLOAT; }

/* ---------- emission helpers ---------- */

static TacInstr *emit(TacOp op)
{
    if (P->count == P->capacity) {
        int cap = P->capacity ? P->capacity * 2 : 256;
        TacInstr *p = realloc(P->items, (size_t)cap * sizeof *p);
        if (p == NULL) oom();
        P->items = p;
        P->capacity = cap;
    }
    TacInstr *t = &P->items[P->count++];
    memset(t, 0, sizeof *t);
    t->op = op;
    return t;
}

static int new_label(void) { return ++label_counter; }
static void emit_label(int l) { emit(TAC_LABEL)->label = l; }
static void emit_jump(int l)  { emit(TAC_JUMP)->label = l; }

static int intern_string(const char *s)
{
    P->strings = realloc(P->strings, (size_t)(P->string_count + 1) * sizeof *P->strings);
    if (P->strings == NULL) oom();
    P->strings[P->string_count] = ast_copy_string(s);
    return P->string_count++;
}

static Operand imm_int(long long v, DataType t)
{
    Operand o;
    memset(&o, 0, sizeof o);
    o.kind = OPD_INT; o.type = t; o.i = v;
    snprintf(o.name, sizeof o.name, "%lld", v);
    return o;
}

static Operand imm_float(double v)
{
    Operand o;
    memset(&o, 0, sizeof o);
    o.kind = OPD_FLOAT; o.type = TY_FLOAT; o.f = v;
    snprintf(o.name, sizeof o.name, "%g", v);
    if (strchr(o.name, '.') == NULL && strchr(o.name, 'e') == NULL)
        strncat(o.name, ".0", sizeof o.name - strlen(o.name) - 1);
    return o;
}

static Operand str_operand(const char *s)
{
    Operand o;
    memset(&o, 0, sizeof o);
    o.kind = OPD_STR; o.type = TY_INT; o.i = intern_string(s);
    snprintf(o.name, sizeof o.name, "str%lld", o.i);
    return o;
}

static Operand new_temp(DataType t)
{
    Operand o;
    memset(&o, 0, sizeof o);
    o.kind = OPD_LOCAL; o.type = t; o.slot = next_slot++;
    if (next_slot > max_slot) max_slot = next_slot;
    snprintf(o.name, sizeof o.name, "t%d", ++temp_counter);
    return o;
}

static Operand var_operand(const ASTNode *n)
{
    Operand o;
    memset(&o, 0, sizeof o);
    o.kind = n->is_global ? OPD_GLOBAL : OPD_LOCAL;
    o.type = n->dtype;
    o.slot = n->slot;
    snprintf(o.name, sizeof o.name, "%s", n->value);
    return o;
}

/* ---------- conversions ---------- */

static Operand convert(Operand v, DataType to)
{
    DataType from = v.type;
    if (to == from || to == TY_VOID || to == TY_ERROR)
        return v;
    if (is_float(to)) {
        if (v.kind == OPD_INT)
            return imm_float((double)v.i);
        Operand t = new_temp(TY_FLOAT);
        TacInstr *i = emit(TAC_I2F);
        i->dst = t; i->a = v;
        return t;
    }
    if (is_float(from)) {                                 /* float -> int/char/bool */
        if (to == TY_BOOL) {
            Operand t = new_temp(TY_BOOL);
            TacInstr *i = emit(TAC_NE);
            i->dst = t; i->a = v; i->b = imm_float(0.0);
            return t;
        }
        if (v.kind == OPD_FLOAT)
            return imm_int((long long)v.f, to);
        Operand t = new_temp(to);
        TacInstr *i = emit(TAC_F2I);
        i->dst = t; i->a = v;
        return t;
    }
    if (to == TY_BOOL && from != TY_BOOL) {               /* int -> bool: x != 0 */
        if (v.kind == OPD_INT)
            return imm_int(v.i != 0, TY_BOOL);
        Operand t = new_temp(TY_BOOL);
        TacInstr *i = emit(TAC_NE);
        i->dst = t; i->a = v; i->b = imm_int(0, from);
        return t;
    }
    v.type = to;                                          /* int/char/bool reinterpretations */
    return v;
}

static DataType promote(DataType a, DataType b)
{
    return (is_float(a) || is_float(b)) ? TY_FLOAT : TY_INT;
}

/* ---------- l-values and array addresses ---------- */

typedef struct {
    int is_elem;
    Operand var;
    Operand base, idx;
    DataType type;
} LValue;

static Operand gen_expr(ASTNode *n);

static Operand array_base(const ASTNode *n)
{
    Operand b;
    memset(&b, 0, sizeof b);
    if (n->is_param) {                                    /* parameter holds the address */
        b.kind = OPD_LOCAL; b.type = TY_INT; b.slot = n->slot;
        snprintf(b.name, sizeof b.name, "%s", n->value);
        return b;
    }
    if (n->is_global)                                     /* globals live at addresses 0.. */
        return imm_int(n->slot, TY_INT);
    Operand t = new_temp(TY_INT);
    Operand loc;
    memset(&loc, 0, sizeof loc);
    loc.kind = OPD_LOCAL; loc.slot = n->slot; loc.type = TY_INT;
    snprintf(loc.name, sizeof loc.name, "%s", n->value);
    TacInstr *i = emit(TAC_LEA);
    i->dst = t; i->a = loc;
    return t;
}

static LValue get_lvalue(ASTNode *n)
{
    LValue lv;
    memset(&lv, 0, sizeof lv);
    lv.type = n->dtype;
    if (n->type == AST_ARRAY_ACCESS) {
        lv.is_elem = 1;
        lv.idx = convert(gen_expr(n->children[0]), TY_INT);
        lv.base = array_base(n);
    } else {
        lv.var = var_operand(n);
    }
    return lv;
}

static Operand lv_load(const LValue *lv)
{
    if (!lv->is_elem)
        return lv->var;
    Operand t = new_temp(lv->type);
    TacInstr *i = emit(TAC_LOADX);
    i->dst = t; i->a = lv->base; i->b = lv->idx;
    return t;
}

static void lv_store(const LValue *lv, Operand v)         /* v is already converted */
{
    if (lv->is_elem) {
        TacInstr *i = emit(TAC_STOREX);
        i->a = lv->base; i->b = lv->idx; i->c = v;
    } else {
        TacInstr *i = emit(TAC_COPY);
        i->dst = lv->var; i->a = v;
    }
}

/* ---------- expressions ---------- */

static TacOp binop_for(const char *op)
{
    if (!strcmp(op, "+"))  return TAC_ADD;
    if (!strcmp(op, "-"))  return TAC_SUB;
    if (!strcmp(op, "*"))  return TAC_MUL;
    if (!strcmp(op, "/"))  return TAC_DIV;
    if (!strcmp(op, "%"))  return TAC_MOD;
    if (!strcmp(op, "<"))  return TAC_LT;
    if (!strcmp(op, "<=")) return TAC_LE;
    if (!strcmp(op, ">"))  return TAC_GT;
    if (!strcmp(op, ">=")) return TAC_GE;
    if (!strcmp(op, "==")) return TAC_EQ;
    return TAC_NE;
}

static Operand arith(TacOp op, Operand l, Operand r, DataType result_type)
{
    DataType ct = promote(l.type, r.type);
    l = convert(l, ct);
    r = convert(r, ct);
    Operand t = new_temp(result_type == TY_VOID ? ct : result_type);
    TacInstr *i = emit(op);
    i->dst = t; i->a = l; i->b = r;
    return t;
}

static Operand gen_logical(ASTNode *n, int is_and)
{
    Operand t = new_temp(TY_BOOL);
    int l_short = new_label(), l_end = new_label();

    Operand a = gen_expr(n->children[0]);
    TacInstr *j = emit(is_and ? TAC_JZ : TAC_JNZ);
    j->a = a; j->label = l_short;
    Operand b = gen_expr(n->children[1]);
    j = emit(is_and ? TAC_JZ : TAC_JNZ);
    j->a = b; j->label = l_short;

    TacInstr *c = emit(TAC_COPY);
    c->dst = t; c->a = imm_int(is_and ? 1 : 0, TY_BOOL);
    emit_jump(l_end);
    emit_label(l_short);
    c = emit(TAC_COPY);
    c->dst = t; c->a = imm_int(is_and ? 0 : 1, TY_BOOL);
    emit_label(l_end);
    return t;
}

static Operand gen_incdec(ASTNode *n)
{
    const char *op = n->value;
    int pre = strncmp(op, "pre", 3) == 0;
    int inc = strstr(op, "++") != NULL;
    LValue lv = get_lvalue(n->children[0]);
    Operand cur = lv_load(&lv);
    Operand old;

    if (!pre) {                                           /* keep the old value */
        old = new_temp(lv.type);
        TacInstr *c = emit(TAC_COPY);
        c->dst = old; c->a = cur;
    }
    Operand one = is_float(lv.type) ? imm_float(1.0) : imm_int(1, TY_INT);
    Operand nv = arith(inc ? TAC_ADD : TAC_SUB, pre ? cur : old, one, TY_VOID);
    nv = convert(nv, lv.type);
    lv_store(&lv, nv);
    return pre ? nv : old;
}

static Operand gen_assign(ASTNode *n)
{
    LValue lv = get_lvalue(n->children[0]);
    Operand rhs = gen_expr(n->children[1]);
    Operand val;

    if (strcmp(n->value, "=") == 0) {
        val = convert(rhs, lv.type);
    } else {
        char opch[2] = { n->value[0], '\0' };
        Operand cur = lv_load(&lv);
        Operand res = arith(binop_for(opch), cur, rhs, TY_VOID);
        val = convert(res, lv.type);
    }
    lv_store(&lv, val);
    return val;
}

static Operand gen_call(ASTNode *n)
{
    int is_printf = strcmp(n->value, "printf") == 0;
    int is_scanf  = strcmp(n->value, "scanf") == 0;

    if (is_printf || is_scanf) {
        char kinds[64];
        int ns = format_specs(n->children[0]->value, kinds, 64);
        Operand fmt = str_operand(n->children[0]->value);
        for (int i = 1; i < n->child_count; i++) {
            ASTNode *a = n->children[i];
            Operand v;
            if (a->type == AST_STRING) {
                v = str_operand(a->value);
            } else if (is_scanf) {                        /* &variable -> its address */
                ASTNode *target = a->children[0];
                LValue lv = get_lvalue(target);
                if (lv.is_elem) {
                    v = arith(TAC_ADD, lv.base, lv.idx, TY_INT);
                } else if (lv.var.kind == OPD_GLOBAL) {
                    v = imm_int(lv.var.slot, TY_INT);
                } else {
                    v = new_temp(TY_INT);
                    TacInstr *l = emit(TAC_LEA);
                    l->dst = v; l->a = lv.var;
                }
            } else {
                v = gen_expr(a);
                if (i - 1 < ns && kinds[i - 1] == 'f') v = convert(v, TY_FLOAT);
                else if (i - 1 < ns && (kinds[i - 1] == 'd' || kinds[i - 1] == 'c')) v = convert(v, TY_INT);
            }
            emit(TAC_PARAM)->a = v;
        }
        Operand t = new_temp(TY_INT);
        TacInstr *c = emit(is_printf ? TAC_PRINTF : TAC_SCANF);
        c->dst = t; c->a = fmt; c->n = n->child_count - 1;
        return t;
    }

    /* user function: evaluate and push each argument */
    for (int i = 0; i < n->child_count; i++) {
        ASTNode *a = n->children[i];
        Operand v;
        if (a->type == AST_IDENTIFIER && a->is_array)     /* pass the array's address */
            v = array_base(a);
        else
            v = gen_expr(a);
        emit(TAC_PARAM)->a = v;
    }
    Operand t = new_temp(n->dtype == TY_VOID || n->dtype == TY_ERROR ? TY_INT : n->dtype);
    TacInstr *c = emit(TAC_CALL);
    c->dst = t; c->sym = ast_copy_string(n->value); c->n = n->child_count;
    return t;
}

static Operand gen_expr(ASTNode *n)
{
    switch (n->type) {
        case AST_INTEGER:
            return imm_int(atoll(n->value), n->aux ? TY_BOOL : TY_INT);
        case AST_FLOAT:
            return imm_float(atof(n->value));
        case AST_IDENTIFIER:
            return var_operand(n);
        case AST_ARRAY_ACCESS: {
            LValue lv = get_lvalue(n);
            return lv_load(&lv);
        }
        case AST_CALL:
            return gen_call(n);
        case AST_CAST:
            return convert(gen_expr(n->children[0]), n->dtype);
        case AST_ASSIGN:
            return gen_assign(n);
        case AST_UNARY: {
            const char *op = n->value;
            if (strstr(op, "++") || strstr(op, "--"))
                return gen_incdec(n);
            Operand v = gen_expr(n->children[0]);
            if (strcmp(op, "+") == 0)
                return v;
            if (strcmp(op, "-") == 0) {
                if (v.kind == OPD_INT)   return imm_int(-v.i, TY_INT);
                if (v.kind == OPD_FLOAT) return imm_float(-v.f);
                Operand t = new_temp(promote(v.type, v.type));
                TacInstr *i = emit(TAC_NEG);
                i->dst = t; i->a = v;
                return t;
            }
            Operand t = new_temp(TY_BOOL);               /* "!" */
            TacInstr *i = emit(TAC_NOT);
            i->dst = t; i->a = v;
            return t;
        }
        case AST_BINARY: {
            const char *op = n->value;
            if (strcmp(op, ",") == 0) {
                gen_expr(n->children[0]);
                return gen_expr(n->children[1]);
            }
            if (strcmp(op, "&&") == 0) return gen_logical(n, 1);
            if (strcmp(op, "||") == 0) return gen_logical(n, 0);
            Operand l = gen_expr(n->children[0]);
            Operand r = gen_expr(n->children[1]);
            TacOp top = binop_for(op);
            int cmp = top >= TAC_LT && top <= TAC_NE;
            return arith(top, l, r, cmp ? TY_BOOL : TY_VOID);
        }
        default:
            return imm_int(0, TY_INT);
    }
}

/* ---------- statements ---------- */

static void gen_stmt(ASTNode *n);

static void gen_cond_false(ASTNode *cond, int label)
{
    Operand c = gen_expr(cond);
    TacInstr *j = emit(TAC_JZ);
    j->a = c; j->label = label;
}

static void gen_declaration(ASTNode *d)
{
    for (int i = 1; i < d->child_count; i++) {
        ASTNode *v = d->children[i];
        if (v->type == AST_VARIABLE) {
            if (v->child_count > 0) {
                Operand val = convert(gen_expr(v->children[0]), v->dtype);
                TacInstr *c = emit(TAC_COPY);
                c->dst = var_operand(v); c->a = val;
            }
        } else if (v->child_count > 0) {                  /* array with initialiser list */
            ASTNode *init = v->children[0];
            Operand base = array_base(v);
            for (int k = 0; k < v->aux; k++) {
                Operand val = k < init->child_count
                    ? convert(gen_expr(init->children[k]), v->dtype)
                    : (is_float(v->dtype) ? imm_float(0.0) : imm_int(0, TY_INT));
                TacInstr *s = emit(TAC_STOREX);
                s->a = base; s->b = imm_int(k, TY_INT); s->c = val;
            }
        }
    }
}

static void gen_switch(ASTNode *n)
{
    Operand v = gen_expr(n->children[0]);
    int l_end = new_label(), l_default = -1;
    int labels[256];
    int nlabels = n->child_count - 1;
    if (nlabels > 256) nlabels = 256;

    for (int i = 0; i < nlabels; i++) {
        ASTNode *c = n->children[i + 1];
        labels[i] = new_label();
        if (c->type == AST_CASE) {
            Operand t = new_temp(TY_BOOL);
            TacInstr *e = emit(TAC_EQ);
            e->dst = t; e->a = v; e->b = imm_int(atoll(c->value), TY_INT);
            TacInstr *j = emit(TAC_JNZ);
            j->a = t; j->label = labels[i];
        } else {
            l_default = labels[i];
        }
    }
    emit_jump(l_default >= 0 ? l_default : l_end);

    brk_stack[brk_top++] = l_end;
    for (int i = 0; i < nlabels; i++) {
        ASTNode *c = n->children[i + 1];
        emit_label(labels[i]);
        for (int k = 0; k < c->child_count; k++)
            gen_stmt(c->children[k]);
    }
    brk_top--;
    emit_label(l_end);
}

static void gen_stmt(ASTNode *n)
{
    switch (n->type) {
        case AST_BLOCK:
            for (int i = 0; i < n->child_count; i++)
                gen_stmt(n->children[i]);
            break;
        case AST_DECLARATION: gen_declaration(n); break;
        case AST_EXPR_STMT:   gen_expr(n->children[0]); break;
        case AST_EMPTY:       break;
        case AST_PRINT: {
            Operand v = gen_expr(n->children[0]);
            emit(TAC_PRINT)->a = v;
            break;
        }
        case AST_IF: {
            int l_else = new_label();
            gen_cond_false(n->children[0], l_else);
            gen_stmt(n->children[1]);
            if (n->child_count > 2) {
                int l_end = new_label();
                emit_jump(l_end);
                emit_label(l_else);
                gen_stmt(n->children[2]);
                emit_label(l_end);
            } else {
                emit_label(l_else);
            }
            break;
        }
        case AST_WHILE: {
            int l_top = new_label(), l_end = new_label();
            emit_label(l_top);
            gen_cond_false(n->children[0], l_end);
            brk_stack[brk_top++] = l_end; cont_stack[cont_top++] = l_top;
            gen_stmt(n->children[1]);
            brk_top--; cont_top--;
            emit_jump(l_top);
            emit_label(l_end);
            break;
        }
        case AST_DO_WHILE: {
            int l_top = new_label(), l_cont = new_label(), l_end = new_label();
            emit_label(l_top);
            brk_stack[brk_top++] = l_end; cont_stack[cont_top++] = l_cont;
            gen_stmt(n->children[0]);
            brk_top--; cont_top--;
            emit_label(l_cont);
            Operand c = gen_expr(n->children[1]);
            TacInstr *j = emit(TAC_JNZ);
            j->a = c; j->label = l_top;
            emit_label(l_end);
            break;
        }
        case AST_FOR: {
            int l_top = new_label(), l_cont = new_label(), l_end = new_label();
            gen_stmt(n->children[0]);
            emit_label(l_top);
            gen_cond_false(n->children[1], l_end);
            brk_stack[brk_top++] = l_end; cont_stack[cont_top++] = l_cont;
            gen_stmt(n->children[3]);
            brk_top--; cont_top--;
            emit_label(l_cont);
            if (n->children[2]->type != AST_EMPTY)
                gen_expr(n->children[2]);
            emit_jump(l_top);
            emit_label(l_end);
            break;
        }
        case AST_SWITCH:   gen_switch(n); break;
        case AST_BREAK:    if (brk_top > 0)  emit_jump(brk_stack[brk_top - 1]); break;
        case AST_CONTINUE: if (cont_top > 0) emit_jump(cont_stack[cont_top - 1]); break;
        case AST_RETURN: {
            Operand v;
            memset(&v, 0, sizeof v);
            if (n->child_count > 0)
                v = convert(gen_expr(n->children[0]), cur_ret_type);
            emit(TAC_RET)->a = v;
            break;
        }
        default:
            break;
    }
}

static int cur_func_index;

static void gen_function(ASTNode *f)
{
    next_slot = max_slot = f->aux;
    temp_counter = 0;                                     /* t1, t2, ... restart in every function */
    brk_top = cont_top = 0;
    cur_ret_type = f->dtype;

    TacInstr *h = emit(TAC_FUNC);
    h->sym = ast_copy_string(f->value);
    h->n2 = f->children[1]->child_count;
    cur_func_index = P->count - 1;

    ASTNode *body = f->children[2];
    for (int i = 0; i < body->child_count; i++)
        gen_stmt(body->children[i]);

    TacInstr *r = emit(TAC_RET);                          /* fall-off-the-end return */
    if (f->dtype != TY_VOID)
        r->a = imm_int(0, TY_INT);
    emit(TAC_ENDFUNC);
    P->items[cur_func_index].n = max_slot;
}

void tac_generate(ASTNode *root, TacProgram *out)
{
    memset(out, 0, sizeof *out);
    P = out;
    P->global_slots = root->aux;
    temp_counter = label_counter = 0;

    /* __start: run global initialisers, call main, halt */
    next_slot = max_slot = 0;
    TacInstr *h = emit(TAC_FUNC);
    h->sym = ast_copy_string("__start");
    int start_index = P->count - 1;
    for (int i = 0; i < root->child_count; i++)
        if (root->children[i]->type == AST_DECLARATION)
            gen_declaration(root->children[i]);
    TacInstr *c = emit(TAC_CALL);
    c->dst = new_temp(TY_INT); c->sym = ast_copy_string("main"); c->n = 0;
    emit(TAC_HALT);
    emit(TAC_ENDFUNC);
    P->items[start_index].n = max_slot;

    for (int i = 0; i < root->child_count; i++)
        if (root->children[i]->type == AST_FUNCTION && root->children[i]->child_count > 2)
            gen_function(root->children[i]);
}

/* ---------- printing ---------- */

static void print_instr(const TacProgram *p, const TacInstr *t)
{
    static const char *OPS[] = { "+", "-", "*", "/", "%", "<", "<=", ">", ">=", "==", "!=" };
    switch (t->op) {
        case TAC_FUNC:    printf("\nfunc %s:   (frame=%d slots, params=%d)\n", t->sym, t->n, t->n2); break;
        case TAC_ENDFUNC: printf("endfunc\n"); break;
        case TAC_LABEL:   printf("L%d:\n", t->label); break;
        case TAC_JUMP:    printf("    goto L%d\n", t->label); break;
        case TAC_JZ:      printf("    ifFalse %s goto L%d\n", t->a.name, t->label); break;
        case TAC_JNZ:     printf("    if %s goto L%d\n", t->a.name, t->label); break;
        case TAC_COPY:    printf("    %s = %s\n", t->dst.name, t->a.name); break;
        case TAC_ADD: case TAC_SUB: case TAC_MUL: case TAC_DIV: case TAC_MOD:
        case TAC_LT: case TAC_LE: case TAC_GT: case TAC_GE: case TAC_EQ: case TAC_NE:
            printf("    %s = %s %s %s\n", t->dst.name, t->a.name, OPS[t->op - TAC_ADD], t->b.name);
            break;
        case TAC_NEG:     printf("    %s = -%s\n", t->dst.name, t->a.name); break;
        case TAC_NOT:     printf("    %s = !%s\n", t->dst.name, t->a.name); break;
        case TAC_I2F:     printf("    %s = (float) %s\n", t->dst.name, t->a.name); break;
        case TAC_F2I:     printf("    %s = (int) %s\n", t->dst.name, t->a.name); break;
        case TAC_LEA:     printf("    %s = &%s\n", t->dst.name, t->a.name); break;
        case TAC_LOADX:   printf("    %s = *(%s + %s)\n", t->dst.name, t->a.name, t->b.name); break;
        case TAC_STOREX:  printf("    *(%s + %s) = %s\n", t->a.name, t->b.name, t->c.name); break;
        case TAC_PARAM:   printf("    param %s\n", t->a.name); break;
        case TAC_CALL:    printf("    %s = call %s, %d\n", t->dst.name, t->sym, t->n); break;
        case TAC_RET:
            if (t->a.kind == OPD_NONE) printf("    return\n");
            else                       printf("    return %s\n", t->a.name);
            break;
        case TAC_PRINTF:
            printf("    %s = printf \"", t->dst.name);
            for (const char *s = p->strings[t->a.i]; *s; s++) {
                if (*s == '\n') printf("\\n");
                else if (*s == '\t') printf("\\t");
                else putchar(*s);
            }
            printf("\", %d\n", t->n);
            break;
        case TAC_SCANF:   printf("    %s = scanf %s, %d\n", t->dst.name, t->a.name, t->n); break;
        case TAC_PRINT:   printf("    print %s\n", t->a.name); break;
        case TAC_HALT:    printf("    halt\n"); break;
    }
}

void tac_print(const TacProgram *p)
{
    for (int i = 0; i < p->count; i++) {
        const TacInstr *t = &p->items[i];
        /* __start only holds global initialisers + "call main"; hide it when there are none */
        if (t->op == TAC_FUNC && strcmp(t->sym, "__start") == 0 &&
            i + 1 < p->count && p->items[i + 1].op == TAC_CALL) {
            while (i < p->count && p->items[i].op != TAC_ENDFUNC)
                i++;
            continue;
        }
        print_instr(p, t);
    }
}

void tac_free(TacProgram *p)
{
    for (int i = 0; i < p->count; i++)
        free(p->items[i].sym);
    free(p->items);
    for (int i = 0; i < p->string_count; i++)
        free(p->strings[i]);
    free(p->strings);
    memset(p, 0, sizeof *p);
}
