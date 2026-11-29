#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tac.h"

static TacProgram *P;
static int temp_counter, label_counter;
static int brk_stack[64], cont_stack[64], brk_top, cont_top;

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

static Operand blank(void)
{
    Operand o;
    memset(&o, 0, sizeof o);
    return o;
}

static Operand imm_int(long long v, DataType t)
{
    Operand o = blank();
    o.kind = OPD_INT; o.type = t; o.i = v;
    if (t == TY_BOOL)
        snprintf(o.name, sizeof o.name, "%s", v ? "true" : "false");
    else if (t == TY_CHAR && v >= 32 && v < 127)
        snprintf(o.name, sizeof o.name, "'%c'", (int)v);
    else
        snprintf(o.name, sizeof o.name, "%lld", v);
    return o;
}

static Operand imm_float(double v)
{
    Operand o = blank();
    o.kind = OPD_FLOAT; o.type = TY_FLOAT; o.f = v;
    snprintf(o.name, sizeof o.name, "%g", v);
    if (strchr(o.name, '.') == NULL && strchr(o.name, 'e') == NULL && strchr(o.name, 'n') == NULL)
        strncat(o.name, ".0", sizeof o.name - strlen(o.name) - 1);
    return o;
}

static Operand str_operand(const char *s)
{
    Operand o = blank();
    size_t k = 0;
    o.kind = OPD_STR; o.type = TY_STRING;
    o.name[k++] = '"';
    for (; *s && k + 4 < sizeof o.name; s++) {
        if (*s == '\n')      { o.name[k++] = '\\'; o.name[k++] = 'n'; }
        else if (*s == '\t') { o.name[k++] = '\\'; o.name[k++] = 't'; }
        else if (*s == '"')  { o.name[k++] = '\\'; o.name[k++] = '"'; }
        else                 o.name[k++] = *s;
    }
    o.name[k++] = '"';
    o.name[k] = '\0';
    return o;
}

static Operand new_temp(DataType t)
{
    Operand o = blank();
    o.kind = OPD_VAR; o.type = t;
    snprintf(o.name, sizeof o.name, "t%d", ++temp_counter);
    return o;
}

static Operand var_operand(const ASTNode *n)
{
    Operand o = blank();
    o.kind = OPD_VAR;
    o.type = n->dtype;
    snprintf(o.name, sizeof o.name, "%s", n->value);
    return o;
}

/* ---------- conversions ---------- */

static Operand convert(Operand v, DataType to)
{
    DataType from = v.type;
    if (to == from || to == TY_VOID || to == TY_ERROR || to == TY_STRING || to == TY_BOOL)
        return v;
    if (is_float(to)) {
        if (v.kind == OPD_INT)
            return imm_float((double)v.i);
        Operand t = new_temp(TY_FLOAT);
        TacInstr *i = emit(TAC_I2F);
        i->dst = t; i->a = v;
        return t;
    }
    if (is_float(from)) {                                 /* explicit cast double -> int/char */
        if (v.kind == OPD_FLOAT)
            return imm_int((long long)v.f, to);
        Operand t = new_temp(to);
        TacInstr *i = emit(TAC_F2I);
        i->dst = t; i->a = v;
        return t;
    }
    v.type = to;                                          /* int <-> char */
    if (v.kind == OPD_INT)
        return imm_int(v.i, to);
    return v;
}

static DataType promote(DataType a, DataType b)
{
    return (is_float(a) || is_float(b)) ? TY_FLOAT : TY_INT;
}

/* ---------- l-values ---------- */

typedef struct {
    int is_elem;
    Operand var;               /* the variable, or the array when is_elem */
    Operand idx;
    DataType type;
} LValue;

static Operand gen_expr(ASTNode *n);

static LValue get_lvalue(ASTNode *n)
{
    LValue lv;
    memset(&lv, 0, sizeof lv);
    lv.type = n->dtype;
    if (n->type == AST_ARRAY_ACCESS) {
        lv.is_elem = 1;
        lv.idx = convert(gen_expr(n->children[0]), TY_INT);
        lv.var = blank();
        lv.var.kind = OPD_VAR; lv.var.type = TY_INT;
        snprintf(lv.var.name, sizeof lv.var.name, "%s", n->value);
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
    i->dst = t; i->a = lv->var; i->b = lv->idx;
    return t;
}

static void lv_store(const LValue *lv, Operand v)         /* v is already converted */
{
    if (lv->is_elem) {
        TacInstr *i = emit(TAC_STOREX);
        i->a = lv->var; i->b = lv->idx; i->c = v;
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

static Operand concat(Operand l, Operand r)
{
    Operand t = new_temp(TY_STRING);
    TacInstr *i = emit(TAC_ADD);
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
    Operand old = cur;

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
    ASTNode *lhs = n->children[0];
    LValue lv = get_lvalue(lhs);
    Operand rhs = gen_expr(n->children[1]);
    Operand val;

    if (strcmp(n->value, "=") == 0) {
        val = (lhs->is_array && lhs->type == AST_IDENTIFIER) ? rhs : convert(rhs, lv.type);
    } else if (lv.type == TY_STRING) {                    /* s += x */
        val = concat(lv_load(&lv), rhs);
    } else {
        char opch[2] = { n->value[0], '\0' };
        Operand cur = lv_load(&lv);
        Operand res = arith(binop_for(opch), cur, rhs, TY_VOID);
        val = convert(res, lv.type);                      /* Java narrows the result implicitly */
    }
    lv_store(&lv, val);
    return val;
}

static Operand gen_call(ASTNode *n)
{
    for (int i = 0; i < n->child_count; i++) {
        Operand arg = gen_expr(n->children[i]);          /* evaluate first: it may emit instructions */
        emit(TAC_PARAM)->a = arg;
    }
    TacInstr *c = emit(TAC_CALL);
    c->sym = ast_copy_string(n->value);
    c->n = n->child_count;
    if (n->dtype == TY_VOID || n->dtype == TY_ERROR)
        return blank();
    c->dst = new_temp(n->dtype);
    return c->dst;
}

static Operand gen_expr(ASTNode *n)
{
    switch (n->type) {
        case AST_INTEGER:
            return imm_int(atoll(n->value), n->aux == 1 ? TY_BOOL : n->aux == 2 ? TY_CHAR : TY_INT);
        case AST_FLOAT:
            return imm_float(atof(n->value));
        case AST_STRING:
            return str_operand(n->value);
        case AST_IDENTIFIER:
            return var_operand(n);
        case AST_ARRAY_ACCESS: {
            LValue lv = get_lvalue(n);
            return lv_load(&lv);
        }
        case AST_LENGTH: {
            Operand t = new_temp(TY_INT);
            TacInstr *i = emit(TAC_LENGTH);
            i->dst = t;
            i->a = blank();
            i->a.kind = OPD_VAR; i->a.type = TY_INT;
            snprintf(i->a.name, sizeof i->a.name, "%s", n->value);
            return t;
        }
        case AST_NEW_ARRAY: {
            Operand size = convert(gen_expr(n->children[0]), TY_INT);
            Operand t = new_temp(TY_INT);
            TacInstr *i = emit(TAC_NEWARRAY);
            i->dst = t; i->a = size; i->ty = n->dtype;
            return t;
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
            Operand t = new_temp(TY_BOOL);                /* "!" */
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
            if (n->dtype == TY_STRING)
                return concat(l, r);
            TacOp top = binop_for(op);
            int cmp = top >= TAC_LT && top <= TAC_NE;
            if (cmp && l.type != r.type && (l.type == TY_STRING || l.type == TY_BOOL)) {
                Operand t = new_temp(TY_BOOL);            /* String / boolean comparison */
                TacInstr *i = emit(top);
                i->dst = t; i->a = l; i->b = r;
                return t;
            }
            return arith(top, l, r, cmp ? TY_BOOL : TY_VOID);
        }
        default:
            return imm_int(0, TY_INT);
    }
}

/* ---------- statements ---------- */

static void gen_stmt(ASTNode *n);

/* "a" + b + "c": a string concatenation is printed piece by piece */
static void flatten_print(ASTNode *n, ASTNode **parts, int *count)
{
    if (n->type == AST_BINARY && n->dtype == TY_STRING && strcmp(n->value, "+") == 0) {
        flatten_print(n->children[0], parts, count);
        flatten_print(n->children[1], parts, count);
    } else if (*count < 64) {
        parts[(*count)++] = n;
    }
}

static void gen_print(ASTNode *n)
{
    int newline = strcmp(n->value, "println") == 0;
    if (n->child_count == 0) {
        emit(TAC_PRINTLN);
        return;
    }
    ASTNode *parts[64];
    int count = 0;
    flatten_print(n->children[0], parts, &count);
    for (int i = 0; i < count; i++) {
        Operand v = gen_expr(parts[i]);
        TacInstr *p = emit((newline && i == count - 1) ? TAC_PRINTLN : TAC_PRINT);
        p->a = v;
    }
}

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
        if (v->child_count == 0)
            continue;
        ASTNode *init = v->children[0];
        Operand target = var_operand(v);
        if (init->type == AST_INIT_LIST) {                /* int[] a = {1, 2, 3}; */
            TacInstr *na = emit(TAC_NEWARRAY);
            na->dst = target; na->a = imm_int(init->child_count, TY_INT); na->ty = v->dtype;
            for (int k = 0; k < init->child_count; k++) {
                Operand val = convert(gen_expr(init->children[k]), v->dtype);
                TacInstr *s = emit(TAC_STOREX);
                s->a = target; s->b = imm_int(k, TY_INT); s->c = val;
            }
        } else {
            Operand val = gen_expr(init);
            if (!v->is_array)
                val = convert(val, v->dtype);
            TacInstr *c = emit(TAC_COPY);
            c->dst = target; c->a = val;
        }
    }
}

static void gen_foreach(ASTNode *n)
{
    ASTNode *var = n->children[1], *arr = n->children[2];
    int l_top = new_label(), l_cont = new_label(), l_end = new_label();

    Operand array = gen_expr(arr);
    Operand len = new_temp(TY_INT), idx = new_temp(TY_INT);
    TacInstr *i = emit(TAC_LENGTH);
    i->dst = len; i->a = array;
    i = emit(TAC_COPY);
    i->dst = idx; i->a = imm_int(0, TY_INT);

    emit_label(l_top);
    Operand c = new_temp(TY_BOOL);
    i = emit(TAC_LT);
    i->dst = c; i->a = idx; i->b = len;
    i = emit(TAC_JZ);
    i->a = c; i->label = l_end;

    Operand item = new_temp(var->dtype);
    i = emit(TAC_LOADX);
    i->dst = item; i->a = array; i->b = idx;
    Operand converted = convert(item, var->dtype);      /* may emit a conversion instruction */
    i = emit(TAC_COPY);
    i->dst = var_operand(var); i->a = converted;

    brk_stack[brk_top++] = l_end; cont_stack[cont_top++] = l_cont;
    gen_stmt(n->children[3]);
    brk_top--; cont_top--;

    emit_label(l_cont);
    Operand next = new_temp(TY_INT);
    i = emit(TAC_ADD);
    i->dst = next; i->a = idx; i->b = imm_int(1, TY_INT);
    i = emit(TAC_COPY);
    i->dst = idx; i->a = next;
    emit_jump(l_top);
    emit_label(l_end);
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

static DataType cur_ret_type = TY_VOID;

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
        case AST_PRINT:       gen_print(n); break;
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
        case AST_FOREACH:  gen_foreach(n); break;
        case AST_SWITCH:   gen_switch(n); break;
        case AST_BREAK:    if (brk_top > 0)  emit_jump(brk_stack[brk_top - 1]); break;
        case AST_CONTINUE: if (cont_top > 0) emit_jump(cont_stack[cont_top - 1]); break;
        case AST_RETURN: {
            Operand v = blank();
            if (n->child_count > 0)
                v = convert(gen_expr(n->children[0]), cur_ret_type);
            emit(TAC_RET)->a = v;
            break;
        }
        default:
            break;
    }
}

static void gen_method(ASTNode *f)
{
    ASTNode *params = f->children[1];
    char header[256];
    size_t k = 0;

    temp_counter = 0;                                     /* t1, t2, ... restart in every method */
    brk_top = cont_top = 0;
    cur_ret_type = f->dtype;

    k += (size_t)snprintf(header, sizeof header, "%s %s(", type_name(f->dtype), f->value);
    for (int i = 0; i < params->child_count && k < sizeof header - 40; i++) {
        ASTNode *p = params->children[i];
        k += (size_t)snprintf(header + k, sizeof header - k, "%s%s%s %s", i ? ", " : "",
                              type_name(p->dtype), p->is_array ? "[]" : "", p->value);
    }
    snprintf(header + k, sizeof header - k, ")");

    TacInstr *h = emit(TAC_FUNC);
    h->sym = ast_copy_string(header);

    ASTNode *body = f->children[2];
    for (int i = 0; i < body->child_count; i++)
        gen_stmt(body->children[i]);

    if (f->dtype == TY_VOID)
        emit(TAC_RET);
    emit(TAC_ENDFUNC);
}

void tac_generate(ASTNode *root, TacProgram *out)
{
    memset(out, 0, sizeof *out);
    P = out;
    temp_counter = label_counter = 0;
    if (root->child_count == 0)
        return;
    ASTNode *cls = root->children[0];

    /* static field initialisers run first */
    int has_init = 0;
    for (int i = 0; i < cls->child_count && !has_init; i++)
        if (cls->children[i]->type == AST_DECLARATION)
            for (int k = 1; k < cls->children[i]->child_count; k++)
                if (cls->children[i]->children[k]->child_count > 0)
                    has_init = 1;
    if (has_init) {
        TacInstr *h = emit(TAC_FUNC);
        h->sym = ast_copy_string("static initialiser");
        for (int i = 0; i < cls->child_count; i++)
            if (cls->children[i]->type == AST_DECLARATION)
                gen_declaration(cls->children[i]);
        emit(TAC_ENDFUNC);
    }

    for (int i = 0; i < cls->child_count; i++)
        if (cls->children[i]->type == AST_FUNCTION && cls->children[i]->child_count > 2)
            gen_method(cls->children[i]);
}

/* ---------- printing ---------- */

static void print_instr(const TacInstr *t)
{
    static const char *OPS[] = { "+", "-", "*", "/", "%", "<", "<=", ">", ">=", "==", "!=" };
    switch (t->op) {
        case TAC_FUNC:    printf("\nmethod %s:\n", t->sym); break;
        case TAC_ENDFUNC: printf("end\n"); break;
        case TAC_LABEL:   printf("L%d:\n", t->label); break;
        case TAC_JUMP:    printf("    goto L%d\n", t->label); break;
        case TAC_JZ:      printf("    ifFalse %s goto L%d\n", t->a.name, t->label); break;
        case TAC_JNZ:     printf("    if %s goto L%d\n", t->a.name, t->label); break;
        case TAC_COPY:    printf("    %s = %s\n", t->dst.name, t->a.name); break;
        case TAC_ADD: case TAC_SUB: case TAC_MUL: case TAC_DIV: case TAC_MOD:
        case TAC_LT: case TAC_LE: case TAC_GT: case TAC_GE: case TAC_EQ: case TAC_NE:
            printf("    %s = %s %s %s\n", t->dst.name, t->a.name, OPS[t->op - TAC_ADD], t->b.name);
            break;
        case TAC_NEG:      printf("    %s = -%s\n", t->dst.name, t->a.name); break;
        case TAC_NOT:      printf("    %s = !%s\n", t->dst.name, t->a.name); break;
        case TAC_I2F:      printf("    %s = (double) %s\n", t->dst.name, t->a.name); break;
        case TAC_F2I:      printf("    %s = (int) %s\n", t->dst.name, t->a.name); break;
        case TAC_NEWARRAY: printf("    %s = new %s[%s]\n", t->dst.name, type_name(t->ty), t->a.name); break;
        case TAC_LENGTH:   printf("    %s = length %s\n", t->dst.name, t->a.name); break;
        case TAC_LOADX:    printf("    %s = %s[%s]\n", t->dst.name, t->a.name, t->b.name); break;
        case TAC_STOREX:   printf("    %s[%s] = %s\n", t->a.name, t->b.name, t->c.name); break;
        case TAC_PARAM:    printf("    param %s\n", t->a.name); break;
        case TAC_CALL:
            if (t->dst.kind == OPD_NONE) printf("    call %s, %d\n", t->sym, t->n);
            else                         printf("    %s = call %s, %d\n", t->dst.name, t->sym, t->n);
            break;
        case TAC_RET:
            if (t->a.kind == OPD_NONE) printf("    return\n");
            else                       printf("    return %s\n", t->a.name);
            break;
        case TAC_PRINT:    printf("    print %s\n", t->a.name); break;
        case TAC_PRINTLN:
            if (t->a.kind == OPD_NONE) printf("    println\n");
            else                       printf("    println %s\n", t->a.name);
            break;
    }
}

void tac_print(const TacProgram *p)
{
    for (int i = 0; i < p->count; i++)
        print_instr(&p->items[i]);
}

void tac_free(TacProgram *p)
{
    for (int i = 0; i < p->count; i++)
        free(p->items[i].sym);
    free(p->items);
    memset(p, 0, sizeof *p);
}