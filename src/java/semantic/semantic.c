/* semantic.c - semantic analysis for the Java subset (manual section 4.5)
 *
 * Detects: undeclared variables, redeclaration, scope violations, type mismatches,
 * invalid assignments and invalid expressions.
 *
 * Type rules (as in Java):
 *   int, char, double are numeric; boolean and String are separate types.
 *   + - * / %  and  < > <= >=  need numeric operands.   + with a String operand is concatenation.
 *   && || !  need boolean operands.   conditions of if / while / do / for must be boolean.
 *   assignment: same type, int/char -> double, char -> int.  double -> int needs a cast.
 *   an int constant may be stored in a char.
 *   a local variable cannot be declared twice in one method, even in a nested block.
 *   only static members are supported (there are no objects).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "semantic.h"

int semantic_error_count = 0;
int semantic_warning_count = 0;

static SymbolTable *T;
static int loop_depth, switch_depth, in_function;
static Symbol *cur_func;
static const char *cur_func_name = "";

static void error_at(const ASTNode *n, const char *fmt, ...)
{
    va_list ap;
    semantic_error_count++;
    fprintf(stderr, "Semantic error at line %d: ", n ? n->line : 0);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
}

static void warn_at(const ASTNode *n, const char *fmt, ...)
{
    va_list ap;
    semantic_warning_count++;
    fprintf(stderr, "Warning at line %d: ", n ? n->line : 0);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
}

static int is_integral(DataType t)  { return t == TY_INT || t == TY_CHAR; }
static int is_numeric(DataType t)   { return is_integral(t) || t == TY_FLOAT; }
static int is_scalar(DataType t)    { return is_numeric(t) || t == TY_BOOL; }
static int is_printable(DataType t) { return is_scalar(t) || t == TY_STRING; }

static int assignable(DataType to, DataType from, const ASTNode *rhs)
{
    if (to == from) return 1;
    if (to == TY_FLOAT && is_integral(from)) return 1;          /* widening */
    if (to == TY_INT && from == TY_CHAR) return 1;
    if (to == TY_CHAR && from == TY_INT && rhs != NULL &&
        rhs->type == AST_INTEGER && rhs->aux == 0) return 1;    /* constant fits in a char */
    return 0;
}

static void require_assignable(const ASTNode *n, DataType to, DataType from, const ASTNode *rhs)
{
    if (to == TY_ERROR || from == TY_ERROR || assignable(to, from, rhs))
        return;
    if (from == TY_VOID)
        error_at(n, "incompatible types: a void expression has no value");
    else if (from == TY_FLOAT && is_integral(to))
        error_at(n, "incompatible types: possible lossy conversion from %s to %s (use a cast)",
                 type_name(from), type_name(to));
    else
        error_at(n, "incompatible types: %s cannot be converted to %s", type_name(from), type_name(to));
}

static void report_undeclared(const ASTNode *n, const char *name)
{
    Symbol *old = symbol_table_find_inactive(T, name);
    if (old != NULL)
        error_at(n, "scope violation: cannot find symbol '%s' here, it was declared at line %d inside a block that has ended",
                 name, old->line);
    else
        error_at(n, "cannot find symbol '%s'", name);
}

static DataType check_expr_ex(ASTNode *n, int allow_array);
static DataType check_expr(ASTNode *n) { return check_expr_ex(n, 0); }
static void check_stmt(ASTNode *n);

/* ---------- expressions ---------- */

static DataType check_identifier(ASTNode *n, int allow_array)
{
    Symbol *s = symbol_table_lookup(T, n->value);
    if (s == NULL) {
        report_undeclared(n, n->value);
        return TY_ERROR;
    }
    if (s->is_function) {
        error_at(n, "'%s' is a method, not a variable", n->value);
        return TY_ERROR;
    }
    if (s->is_array && !allow_array) {
        error_at(n, "array '%s' used without an index", n->value);
        return TY_ERROR;
    }
    n->is_array = s->is_array;
    n->is_global = s->is_global;
    return s->type;
}

static Symbol *array_symbol(ASTNode *n, const char *what)
{
    Symbol *s = symbol_table_lookup(T, n->value);
    if (s == NULL) {
        report_undeclared(n, n->value);
        return NULL;
    }
    if (!s->is_array || s->is_function) {
        error_at(n, "'%s' is not an array (%s)", n->value, what);
        return NULL;
    }
    return s;
}

static DataType check_array_access(ASTNode *n)
{
    DataType it = check_expr(n->children[0]);
    if (it != TY_ERROR && !is_integral(it))
        error_at(n, "incompatible types: array index of '%s' must be an int, got %s", n->value, type_name(it));
    Symbol *s = array_symbol(n, "cannot index it");
    if (s == NULL)
        return TY_ERROR;
    n->is_array = 0;
    n->is_global = s->is_global;
    return s->type;
}

static DataType check_call(ASTNode *n)
{
    Symbol *s = symbol_table_lookup(T, n->value);
    if (s == NULL || !s->is_function) {
        error_at(n, "cannot find symbol: method '%s'", n->value);
        for (int i = 0; i < n->child_count; i++)
            check_expr_ex(n->children[i], 1);
        return TY_ERROR;
    }
    if (n->child_count != s->param_count)
        error_at(n, "method '%s' expects %d argument(s) but %d were given",
                 n->value, s->param_count, n->child_count);

    for (int i = 0; i < n->child_count; i++) {
        ASTNode *a = n->children[i];
        DataType at = check_expr_ex(a, 1);
        if (i >= s->param_count || at == TY_ERROR)
            continue;
        if (s->param_is_array[i]) {
            if (!a->is_array)
                error_at(a, "argument %d of '%s' must be an array", i + 1, n->value);
            else if (at != s->param_types[i])
                error_at(a, "argument %d of '%s' is a %s[] but %s[] is expected",
                         i + 1, n->value, type_name(at), type_name(s->param_types[i]));
        } else if (a->is_array) {
            error_at(a, "argument %d of '%s' is an array but a single value is expected", i + 1, n->value);
        } else {
            require_assignable(a, s->param_types[i], at, a);
            if (is_scalar(at) && at != s->param_types[i] && assignable(s->param_types[i], at, a)) {
                ASTNode *c = ast_create(AST_CAST, type_name(s->param_types[i]), a->line);
                c->dtype = s->param_types[i];             /* make the widening explicit */
                ast_add_child(c, a);
                n->children[i] = c;
            }
        }
    }
    return s->type;
}

static DataType check_unary(ASTNode *n)
{
    const char *op = n->value;
    ASTNode *e = n->children[0];
    DataType t = check_expr(e);

    if (strcmp(op, "!") == 0) {
        if (t != TY_ERROR && t != TY_BOOL)
            error_at(n, "bad operand type %s for the logical operator '!' (boolean expected)", type_name(t));
        return TY_BOOL;
    }
    if (t == TY_ERROR)
        return TY_ERROR;
    if (!is_numeric(t)) {
        error_at(n, "bad operand type %s for operator '%s' (numeric expected)", type_name(t), op);
        return TY_ERROR;
    }
    if (strstr(op, "++") || strstr(op, "--"))
        return t;
    return t == TY_FLOAT ? TY_FLOAT : TY_INT;
}

static DataType check_binary(ASTNode *n)
{
    const char *op = n->value;
    ASTNode *ln = n->children[0], *rn = n->children[1];
    DataType l = check_expr(ln);
    DataType r = check_expr(rn);

    if (strcmp(op, ",") == 0)
        return r;

    int is_logical = (strcmp(op, "&&") == 0 || strcmp(op, "||") == 0);
    int is_equality = (strcmp(op, "==") == 0 || strcmp(op, "!=") == 0);
    int is_relational = (op[0] == '<' || op[0] == '>');
    int yields_bool = is_logical || is_equality || is_relational;

    if (l == TY_ERROR || r == TY_ERROR)
        return yields_bool ? TY_BOOL : (op[0] == '+' && (l == TY_STRING || r == TY_STRING) ? TY_STRING : TY_ERROR);

    if (op[0] == '+' && (l == TY_STRING || r == TY_STRING)) {          /* string concatenation */
        if (!is_printable(l) || !is_printable(r))
            error_at(n, "bad operand types for '+': %s and %s", type_name(l), type_name(r));
        return TY_STRING;
    }
    if (is_logical) {
        if (l != TY_BOOL || r != TY_BOOL)
            error_at(n, "bad operand types for the logical operator '%s': %s and %s (boolean expected)",
                     op, type_name(l), type_name(r));
        return TY_BOOL;
    }
    if (is_equality) {
        if (!((is_numeric(l) && is_numeric(r)) || (l == r && (l == TY_BOOL || l == TY_STRING))))
            error_at(n, "incomparable types: %s and %s", type_name(l), type_name(r));
        return TY_BOOL;
    }
    if (is_relational) {
        if (!is_numeric(l) || !is_numeric(r))
            error_at(n, "bad operand types for '%s': %s and %s (numeric expected)", op, type_name(l), type_name(r));
        return TY_BOOL;
    }
    if (!is_numeric(l) || !is_numeric(r)) {
        error_at(n, "bad operand types for '%s': %s and %s (numeric expected)", op, type_name(l), type_name(r));
        return TY_ERROR;
    }
    if ((op[0] == '/' || op[0] == '%') && rn->type == AST_INTEGER && rn->aux == 0 && atoll(rn->value) == 0)
        warn_at(n, "division by zero");
    return (l == TY_FLOAT || r == TY_FLOAT) ? TY_FLOAT : TY_INT;
}

static DataType check_assign(ASTNode *n)
{
    ASTNode *lhs = n->children[0], *rhs = n->children[1];
    int lhs_is_array_var = 0;
    DataType lt;

    if (lhs->type == AST_ARRAY_ACCESS) {
        lt = check_array_access(lhs);
    } else {
        lt = check_expr_ex(lhs, 1);
        lhs_is_array_var = lhs->is_array;
    }
    DataType rt = check_expr_ex(rhs, lhs_is_array_var);
    lhs->dtype = lt;
    if (lt == TY_ERROR || rt == TY_ERROR)
        return lt;

    if (lhs_is_array_var) {                                   /* a = new int[5];  a = b; */
        if (strcmp(n->value, "=") != 0)
            error_at(n, "invalid assignment: '%s' cannot be used on an array", n->value);
        else if (!rhs->is_array)
            error_at(n, "incompatible types: %s cannot be converted to %s[]", type_name(rt), type_name(lt));
        else if (rt != lt)
            error_at(n, "incompatible types: %s[] cannot be converted to %s[]", type_name(rt), type_name(lt));
        return lt;
    }
    if (strcmp(n->value, "=") == 0) {
        require_assignable(n, lt, rt, rhs);
        return lt;
    }
    /* compound assignment (Java casts the result back implicitly) */
    if (strcmp(n->value, "+=") == 0 && lt == TY_STRING) {
        if (!is_printable(rt))
            error_at(n, "bad operand type %s for '+='", type_name(rt));
        return lt;
    }
    if (!is_numeric(lt) || !is_numeric(rt))
        error_at(n, "invalid assignment: '%s' needs numeric operands, got %s and %s",
                 n->value, type_name(lt), type_name(rt));
    return lt;
}

static DataType check_expr_ex(ASTNode *n, int allow_array)
{
    DataType t;
    switch (n->type) {
        case AST_INTEGER:      t = n->aux == 1 ? TY_BOOL : n->aux == 2 ? TY_CHAR : TY_INT; break;
        case AST_FLOAT:        t = TY_FLOAT; break;
        case AST_STRING:       t = TY_STRING; break;
        case AST_IDENTIFIER:   t = check_identifier(n, allow_array); break;
        case AST_ARRAY_ACCESS: t = check_array_access(n); break;
        case AST_LENGTH: {
            Symbol *s = array_symbol(n, "it has no length");
            t = s ? TY_INT : TY_ERROR;
            break;
        }
        case AST_NEW_ARRAY: {
            DataType st = check_expr(n->children[0]);
            if (st != TY_ERROR && !is_integral(st))
                error_at(n, "incompatible types: array size must be an int, got %s", type_name(st));
            n->is_array = 1;
            t = n->dtype;
            break;
        }
        case AST_CALL:         t = check_call(n); break;
        case AST_UNARY:        t = check_unary(n); break;
        case AST_BINARY:       t = check_binary(n); break;
        case AST_ASSIGN:       t = check_assign(n); break;
        case AST_CAST: {
            DataType from = check_expr(n->children[0]);
            if (from != TY_ERROR && !is_scalar(from))
                error_at(n, "incompatible types: %s cannot be cast to %s", type_name(from), type_name(n->dtype));
            t = n->dtype;
            break;
        }
        default:
            error_at(n, "invalid expression");
            t = TY_ERROR;
            break;
    }
    if (n->type != AST_IDENTIFIER && n->type != AST_NEW_ARRAY)
        n->is_array = 0;
    if (n->is_array && !allow_array) {
        error_at(n, "an array cannot be used here");
        t = TY_ERROR;
    }
    n->dtype = t;
    return t;
}

static void expect_condition(ASTNode *cond, const char *what)
{
    DataType t = check_expr(cond);
    if (t != TY_ERROR && t != TY_BOOL)
        error_at(cond, "incompatible types: %s cannot be converted to boolean (%s condition)", type_name(t), what);
}

/* ---------- declarations and methods ---------- */

/* Declares a variable. Java rule: a local may not reuse the name of another local or parameter
   of the same method, even in a nested block. Fields may be shadowed. */
static Symbol *declare_variable(ASTNode *v, DataType t, int is_array)
{
    if (in_function) {
        Symbol *prev = symbol_table_lookup(T, v->value);
        if (prev != NULL && !prev->is_function && !prev->is_global) {
            error_at(v, "variable '%s' is already defined in method '%s'", v->value, cur_func_name);
            return NULL;
        }
    }
    Symbol *s = symbol_table_insert(T, v->value, t, v->line);
    if (s == NULL) {
        error_at(v, "variable '%s' is already defined in this scope", v->value);
        return NULL;
    }
    s->is_array = is_array;
    s->is_global = !in_function;
    v->is_global = s->is_global;
    return s;
}

static void check_initialiser(ASTNode *v, DataType t, int is_array)
{
    ASTNode *init = v->children[0];

    if (init->type == AST_INIT_LIST) {
        if (!is_array) {
            error_at(v, "'%s' is not an array, it cannot have an initialiser list", v->value);
            return;
        }
        for (int k = 0; k < init->child_count; k++) {
            ASTNode *e = init->children[k];
            DataType et = check_expr(e);
            require_assignable(e, t, et, e);
        }
        return;
    }
    DataType it = check_expr_ex(init, is_array);
    if (it == TY_ERROR)
        return;
    if (is_array) {
        if (!init->is_array)
            error_at(v, "incompatible types: %s cannot be converted to %s[]", type_name(it), type_name(t));
        else if (it != t)
            error_at(v, "incompatible types: %s[] cannot be converted to %s[]", type_name(it), type_name(t));
    } else {
        require_assignable(v, t, it, init);
    }
}

static void check_declaration(ASTNode *d)
{
    ASTNode *tn = d->children[0];
    DataType t = tn->dtype;

    for (int i = 1; i < d->child_count; i++) {
        ASTNode *v = d->children[i];
        int is_array = tn->is_array || v->is_array;
        v->dtype = t;
        v->is_array = is_array;
        if (t == TY_VOID) {
            error_at(v, "variable '%s' cannot have type void", v->value);
            continue;
        }
        if (v->child_count > 0)                /* check before inserting: int x = x; is an error */
            check_initialiser(v, t, is_array);
        declare_variable(v, t, is_array);
    }
}

static void declare_method(ASTNode *f)
{
    ASTNode *params = f->children[1];
    int has_body = f->child_count > 2;
    Symbol *s = symbol_table_lookup(T, f->value);

    if (!(f->aux & 1))
        error_at(f, "method '%s' must be static (only static members are supported)", f->value);
    if (params->child_count > MAX_PARAMS) {
        error_at(f, "method '%s' has too many parameters (max %d)", f->value, MAX_PARAMS);
        return;
    }
    if (s != NULL) {
        error_at(f, "method '%s' is already defined (overloading is not supported)", f->value);
        return;
    }
    s = symbol_table_insert(T, f->value, f->dtype, f->line);
    s->is_function = 1;
    s->is_global = 1;
    s->defined = has_body;
    s->param_count = params->child_count;
    for (int i = 0; i < params->child_count; i++) {
        ASTNode *p = params->children[i];
        s->param_types[i] = p->dtype;
        s->param_is_array[i] = p->is_array;
        if (p->dtype == TY_VOID)
            error_at(p, "parameter '%s' cannot have type void", p->value);
    }
}

static void check_method(ASTNode *f)
{
    ASTNode *params = f->children[1];
    ASTNode *body = f->children[2];

    in_function = 1;
    cur_func = symbol_table_lookup(T, f->value);
    cur_func_name = f->value;
    loop_depth = switch_depth = 0;
    symbol_table_enter_scope(T);

    for (int i = 0; i < params->child_count; i++) {
        ASTNode *p = params->children[i];
        Symbol *prev = symbol_table_lookup(T, p->value);
        if (prev != NULL && !prev->is_function && !prev->is_global) {
            error_at(p, "parameter '%s' is already defined in method '%s'", p->value, f->value);
            continue;
        }
        Symbol *s = symbol_table_insert(T, p->value, p->dtype, p->line);
        if (s != NULL)
            s->is_array = p->is_array;
    }
    for (int i = 0; i < body->child_count; i++)       /* body shares the parameter scope */
        check_stmt(body->children[i]);

    symbol_table_exit_scope(T);
    in_function = 0;
    cur_func = NULL;
}

/* ---------- statements ---------- */

static void check_switch(ASTNode *n)
{
    long long seen[256];
    int seen_count = 0, has_default = 0;
    DataType t = check_expr(n->children[0]);
    if (t != TY_ERROR && !is_integral(t))
        error_at(n, "incompatible types: switch expression must be int or char, got %s", type_name(t));

    switch_depth++;
    symbol_table_enter_scope(T);
    for (int i = 1; i < n->child_count; i++) {
        ASTNode *c = n->children[i];
        if (c->type == AST_CASE) {
            long long v = atoll(c->value);
            for (int k = 0; k < seen_count; k++)
                if (seen[k] == v)
                    error_at(c, "duplicate case label %lld", v);
            if (seen_count < 256)
                seen[seen_count++] = v;
        } else {
            if (has_default)
                error_at(c, "duplicate default label");
            has_default = 1;
        }
        for (int k = 0; k < c->child_count; k++)
            check_stmt(c->children[k]);
    }
    symbol_table_exit_scope(T);
    switch_depth--;
}

static void check_foreach(ASTNode *n)
{
    ASTNode *tn = n->children[0], *var = n->children[1], *arr = n->children[2];

    DataType at = check_expr_ex(arr, 1);
    symbol_table_enter_scope(T);
    if (at != TY_ERROR && !arr->is_array)
        error_at(arr, "for-each needs an array, got %s", type_name(at));
    var->dtype = tn->dtype;
    var->is_array = tn->is_array;
    if (at != TY_ERROR && arr->is_array && !tn->is_array)
        require_assignable(var, tn->dtype, at, NULL);
    declare_variable(var, tn->dtype, tn->is_array);
    loop_depth++;
    check_stmt(n->children[3]);
    loop_depth--;
    symbol_table_exit_scope(T);
}

static void check_return(ASTNode *n)
{
    DataType want = cur_func ? cur_func->type : TY_VOID;
    if (n->child_count == 0) {
        if (want != TY_VOID)
            error_at(n, "incompatible types: missing return value (method returns %s)", type_name(want));
        return;
    }
    DataType t = check_expr(n->children[0]);
    if (want == TY_VOID)
        error_at(n, "incompatible types: unexpected return value in a void method");
    else
        require_assignable(n, want, t, n->children[0]);
}

static void check_stmt(ASTNode *n)
{
    switch (n->type) {
        case AST_BLOCK:
            symbol_table_enter_scope(T);
            for (int i = 0; i < n->child_count; i++)
                check_stmt(n->children[i]);
            symbol_table_exit_scope(T);
            break;
        case AST_DECLARATION:  check_declaration(n); break;
        case AST_EXPR_STMT: {
            ASTNode *e = n->children[0];
            int ok = e->type == AST_ASSIGN || e->type == AST_CALL ||
                     (e->type == AST_UNARY && (strstr(e->value, "++") || strstr(e->value, "--")));
            if (!ok)
                error_at(n, "not a statement");
            check_expr(e);
            break;
        }
        case AST_EMPTY:        break;
        case AST_PRINT:
            if (n->child_count > 0) {
                DataType t = check_expr(n->children[0]);
                if (t != TY_ERROR && !is_printable(t))
                    error_at(n, "'void' type not allowed here (nothing to print)");
            }
            break;
        case AST_IF:
            expect_condition(n->children[0], "if");
            check_stmt(n->children[1]);
            if (n->child_count > 2)
                check_stmt(n->children[2]);
            break;
        case AST_WHILE:
            expect_condition(n->children[0], "while");
            loop_depth++;
            check_stmt(n->children[1]);
            loop_depth--;
            break;
        case AST_DO_WHILE:
            loop_depth++;
            check_stmt(n->children[0]);
            loop_depth--;
            expect_condition(n->children[1], "do-while");
            break;
        case AST_FOR:
            symbol_table_enter_scope(T);
            check_stmt(n->children[0]);
            expect_condition(n->children[1], "for");
            if (n->children[2]->type != AST_EMPTY)
                check_expr(n->children[2]);
            loop_depth++;
            check_stmt(n->children[3]);
            loop_depth--;
            symbol_table_exit_scope(T);
            break;
        case AST_FOREACH:  check_foreach(n); break;
        case AST_SWITCH:   check_switch(n); break;
        case AST_BREAK:
            if (loop_depth == 0 && switch_depth == 0)
                error_at(n, "break outside switch or loop");
            break;
        case AST_CONTINUE:
            if (loop_depth == 0)
                error_at(n, "continue outside of loop");
            break;
        case AST_RETURN:   check_return(n); break;
        default:
            error_at(n, "unexpected construct in statement position");
            break;
    }
}

void semantic_analyze(ASTNode *root, SymbolTable *table)
{
    T = table;
    semantic_error_count = semantic_warning_count = 0;
    loop_depth = switch_depth = in_function = 0;
    cur_func = NULL;
    symbol_table_init(T);
    if (root == NULL || root->child_count == 0)
        return;

    ASTNode *cls = root->children[0];

    for (int i = 0; i < cls->child_count; i++)             /* pass 1: declare every method */
        if (cls->children[i]->type == AST_FUNCTION)
            declare_method(cls->children[i]);

    for (int i = 0; i < cls->child_count; i++) {           /* pass 2: fields and method bodies, in order */
        ASTNode *m = cls->children[i];
        if (m->type == AST_FUNCTION) {
            check_method(m);
        } else if (m->type == AST_DECLARATION) {
            if (!(m->aux & 1))
                error_at(m, "field must be static (only static members are supported)");
            check_declaration(m);
        }
    }

    Symbol *m = symbol_table_lookup(T, "main");
    if (m == NULL || !m->is_function || m->type != TY_VOID || m->param_count != 1 ||
        !m->param_is_array[0] || m->param_types[0] != TY_STRING)
        error_at(root, "no 'public static void main(String[] args)' method is defined");
}