/* semantic.c - semantic analysis (manual section 4.5)
 *
 * Detects: undeclared variables, redeclaration, scope violations, type mismatches,
 * invalid assignments, and invalid expressions (e.g. logical operators on numbers).
 *
 * Type rules:
 *   int, char, float  are numeric.   bool is its own type.
 *   arithmetic (+ - * / %) and relational (< > <= >=) need numeric operands
 *   && || !  need bool operands.     == != compare numeric with numeric, or bool with bool
 *   conditions of if / while / do / for must be bool
 *   assignment: same type, int/char -> float (widening), int <-> char.
 *               Everything else (bool <-> int, float -> int, ...) is an error; use a cast.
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
static int next_slot, global_slots;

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

static int is_integral(DataType t) { return t == TY_INT || t == TY_CHAR; }
static int is_numeric(DataType t)  { return is_integral(t) || t == TY_FLOAT; }
static int is_scalar(DataType t)   { return is_numeric(t) || t == TY_BOOL; }

static int assignable(DataType to, DataType from)
{
    if (to == from) return 1;
    if (to == TY_FLOAT && is_integral(from)) return 1;      /* widening */
    if (is_integral(to) && is_integral(from)) return 1;     /* int <-> char */
    return 0;
}

/* reports a type mismatch unless `from` may be stored in `to` */
static void require_assignable(const ASTNode *n, DataType to, DataType from, const char *what)
{
    if (to == TY_ERROR || from == TY_ERROR || assignable(to, from))
        return;
    if (!is_scalar(from))
        error_at(n, "%s has no value", what);
    else if (from == TY_FLOAT && is_integral(to))
        error_at(n, "type mismatch in %s: cannot convert float to %s without an explicit cast",
                 what, type_name(to));
    else
        error_at(n, "type mismatch in %s: cannot convert %s to %s",
                 what, type_name(from), type_name(to));
}

static int alloc_slots(int n, int *is_global)
{
    int s;
    if (in_function) { s = next_slot; next_slot += n; *is_global = 0; }
    else             { s = global_slots; global_slots += n; *is_global = 1; }
    return s;
}

static void report_undeclared(const ASTNode *n, const char *name)
{
    Symbol *old = symbol_table_find_inactive(T, name);
    if (old != NULL)
        error_at(n, "scope violation: '%s' is used outside the block where it was declared (declared at line %d)",
                 name, old->line);
    else
        error_at(n, "'%s' is not declared", name);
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
        error_at(n, "'%s' is a function, not a variable", n->value);
        return TY_ERROR;
    }
    if (s->is_array && !allow_array) {
        error_at(n, "array '%s' used without an index", n->value);
        return TY_ERROR;
    }
    n->slot = s->slot;
    n->is_global = s->is_global;
    n->is_array = s->is_array;
    n->is_param = s->is_param;
    return s->type;
}

static DataType check_array_access(ASTNode *n)
{
    Symbol *s = symbol_table_lookup(T, n->value);
    DataType it = check_expr(n->children[0]);
    if (it != TY_ERROR && !is_integral(it))
        error_at(n, "array index of '%s' must be an integer, got %s", n->value, type_name(it));
    if (s == NULL) {
        report_undeclared(n, n->value);
        return TY_ERROR;
    }
    if (!s->is_array) {
        error_at(n, "'%s' is not an array", n->value);
        return TY_ERROR;
    }
    n->slot = s->slot;
    n->is_global = s->is_global;
    n->is_array = 1;
    n->is_param = s->is_param;
    return s->type;
}

static const char *fmt_of(ASTNode *n, const char *fname)
{
    if (n->child_count < 1 || n->children[0]->type != AST_STRING) {
        error_at(n, "%s needs a format string literal as its first argument", fname);
        return NULL;
    }
    return n->children[0]->value;
}

static DataType check_printf(ASTNode *n)
{
    char kinds[64];
    const char *fmt = fmt_of(n, "printf");
    int ns = 0;
    if (fmt != NULL) {
        ns = format_specs(fmt, kinds, 64);
        if (ns < 0 || ns > 64) {
            error_at(n, "unsupported conversion in printf format \"%s\"", fmt);
            ns = 0;
        } else if (n->child_count - 1 != ns) {
            error_at(n, "printf format has %d conversion(s) but %d argument(s) were given",
                     ns, n->child_count - 1);
        }
    }
    for (int i = 1; i < n->child_count; i++) {
        ASTNode *a = n->children[i];
        char k = (fmt != NULL && i - 1 < ns) ? kinds[i - 1] : 0;
        if (a->type == AST_STRING) {
            if (k && k != 's')
                error_at(a, "a string was passed to a non-%%s conversion");
            continue;
        }
        DataType t = check_expr(a);
        if (t != TY_ERROR && !is_scalar(t))
            error_at(a, "printf argument %d has no value", i);
        else if (k == 's')
            error_at(a, "%%s needs a string literal argument");
    }
    return TY_INT;
}

static DataType check_scanf(ASTNode *n)
{
    char kinds[64];
    const char *fmt = fmt_of(n, "scanf");
    int ns = 0;
    if (fmt != NULL) {
        ns = format_specs(fmt, kinds, 64);
        if (ns < 0 || ns > 64) {
            error_at(n, "unsupported conversion in scanf format \"%s\"", fmt);
            ns = 0;
        } else if (n->child_count - 1 != ns) {
            error_at(n, "scanf format has %d conversion(s) but %d argument(s) were given",
                     ns, n->child_count - 1);
        }
    }
    for (int i = 1; i < n->child_count; i++) {
        ASTNode *a = n->children[i];
        char k = (fmt != NULL && i - 1 < ns) ? kinds[i - 1] : 0;
        if (a->type != AST_UNARY || strcmp(a->value, "&") != 0 ||
            (a->children[0]->type != AST_IDENTIFIER && a->children[0]->type != AST_ARRAY_ACCESS)) {
            error_at(a, "scanf argument %d must be &variable", i);
            continue;
        }
        DataType t = check_expr(a->children[0]);
        a->dtype = TY_INT;
        if (t == TY_ERROR)
            continue;
        if (k == 's')
            error_at(a, "scanf %%s is not supported");
        else if (k == 'f' && t != TY_FLOAT)
            error_at(a, "scanf %%f needs a float variable, got %s", type_name(t));
        else if ((k == 'd' || k == 'c') && t != TY_INT && t != TY_CHAR)
            error_at(a, "scanf %%%c needs an int or char variable, got %s", k, type_name(t));
    }
    return TY_INT;
}

static DataType check_call(ASTNode *n)
{
    if (strcmp(n->value, "printf") == 0) return n->dtype = check_printf(n);
    if (strcmp(n->value, "scanf") == 0)  return n->dtype = check_scanf(n);

    Symbol *s = symbol_table_lookup(T, n->value);
    if (s == NULL || !s->is_function) {
        error_at(n, "call to undeclared function '%s'", n->value);
        for (int i = 0; i < n->child_count; i++)
            check_expr_ex(n->children[i], 1);
        return TY_ERROR;
    }
    if (n->child_count != s->param_count)
        error_at(n, "function '%s' expects %d argument(s) but %d were given",
                 n->value, s->param_count, n->child_count);

    for (int i = 0; i < n->child_count; i++) {
        ASTNode *a = n->children[i];
        DataType at = check_expr_ex(a, 1);
        if (i >= s->param_count || at == TY_ERROR)
            continue;
        char what[96];
        snprintf(what, sizeof what, "argument %d of '%s'", i + 1, n->value);
        if (s->param_is_array[i]) {
            if (a->type != AST_IDENTIFIER || !a->is_array)
                error_at(a, "%s must be an array", what);
            else if (at != s->param_types[i])
                error_at(a, "%s is a %s array, expected %s", what, type_name(at), type_name(s->param_types[i]));
        } else if (a->type == AST_IDENTIFIER && a->is_array) {
            error_at(a, "%s is an array but a single value is expected", what);
        } else {
            require_assignable(a, s->param_types[i], at, what);
            if (is_scalar(at) && at != s->param_types[i] && assignable(s->param_types[i], at)) {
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

    if (strcmp(op, "&") == 0) {
        error_at(n, "the & operator is only supported inside scanf");
        check_expr(e);
        return TY_ERROR;
    }
    DataType t = check_expr(e);
    if (strcmp(op, "!") == 0) {
        if (t != TY_ERROR && t != TY_BOOL)
            error_at(n, "invalid expression: logical operator '!' needs a bool operand, got %s", type_name(t));
        return TY_BOOL;
    }
    if (t == TY_ERROR)
        return TY_ERROR;
    if (!is_numeric(t)) {
        error_at(n, "invalid expression: operator '%s' needs a numeric operand, got %s", op, type_name(t));
        return TY_ERROR;
    }
    if (strstr(op, "++") || strstr(op, "--"))
        return t;
    return t == TY_FLOAT ? TY_FLOAT : TY_INT;      /* unary + and - promote char to int */
}

static DataType check_binary(ASTNode *n)
{
    const char *op = n->value;
    DataType l = check_expr(n->children[0]);
    DataType r = check_expr(n->children[1]);

    if (strcmp(op, ",") == 0)
        return r;

    int is_logical = (strcmp(op, "&&") == 0 || strcmp(op, "||") == 0);
    int is_equality = (strcmp(op, "==") == 0 || strcmp(op, "!=") == 0);
    int is_relational = (op[0] == '<' || op[0] == '>');
    int yields_bool = is_logical || is_equality || is_relational;

    if (l == TY_ERROR || r == TY_ERROR)
        return yields_bool ? TY_BOOL : TY_ERROR;

    if (is_logical) {
        if (l != TY_BOOL || r != TY_BOOL)
            error_at(n, "invalid expression: logical operator '%s' needs bool operands, got %s and %s",
                     op, type_name(l), type_name(r));
        return TY_BOOL;
    }
    if (is_equality) {
        if (!((is_numeric(l) && is_numeric(r)) || (l == TY_BOOL && r == TY_BOOL)))
            error_at(n, "type mismatch: cannot compare %s with %s using '%s'", type_name(l), type_name(r), op);
        return TY_BOOL;
    }
    if (is_relational) {
        if (!is_numeric(l) || !is_numeric(r))
            error_at(n, "invalid expression: '%s' needs numeric operands, got %s and %s",
                     op, type_name(l), type_name(r));
        return TY_BOOL;
    }

    /* arithmetic: + - * / % */
    if (!is_numeric(l) || !is_numeric(r)) {
        error_at(n, "invalid expression: '%s' needs numeric operands, got %s and %s",
                 op, type_name(l), type_name(r));
        return TY_ERROR;
    }
    if (op[0] == '%' && (l == TY_FLOAT || r == TY_FLOAT)) {
        error_at(n, "invalid expression: '%%' needs integer operands, got %s and %s",
                 type_name(l), type_name(r));
        return TY_ERROR;
    }
    if ((op[0] == '/' || op[0] == '%') && n->children[1]->type == AST_INTEGER &&
        n->children[1]->aux == 0 && atoll(n->children[1]->value) == 0)
        warn_at(n, "division by zero");
    return (l == TY_FLOAT || r == TY_FLOAT) ? TY_FLOAT : TY_INT;
}

static DataType check_assign(ASTNode *n)
{
    ASTNode *lhs = n->children[0], *rhs = n->children[1];
    DataType lt = (lhs->type == AST_ARRAY_ACCESS) ? check_array_access(lhs) : check_expr(lhs);
    DataType rt = check_expr(rhs);
    char what[96];
    snprintf(what, sizeof what, "assignment to '%s'", lhs->value);
    lhs->dtype = lt;
    if (lt == TY_ERROR || rt == TY_ERROR)
        return lt;
    if (strcmp(n->value, "=") == 0) {
        require_assignable(n, lt, rt, what);
        return lt;
    }
    /* compound assignment: += -= *= /= %= */
    if (!is_numeric(lt) || !is_numeric(rt)) {
        error_at(n, "invalid assignment: '%s' needs numeric operands, got %s and %s",
                 n->value, type_name(lt), type_name(rt));
        return lt;
    }
    if (n->value[0] == '%' && (lt == TY_FLOAT || rt == TY_FLOAT)) {
        error_at(n, "invalid assignment: '%%=' needs integer operands");
        return lt;
    }
    require_assignable(n, lt, (lt == TY_FLOAT || rt == TY_FLOAT) ? TY_FLOAT : TY_INT, what);
    return lt;
}

static DataType check_expr_ex(ASTNode *n, int allow_array)
{
    DataType t;
    switch (n->type) {
        case AST_INTEGER:      t = n->aux ? TY_BOOL : TY_INT; break;
        case AST_FLOAT:        t = TY_FLOAT; break;
        case AST_STRING:
            error_at(n, "a string literal can only be used in printf/scanf");
            t = TY_ERROR;
            break;
        case AST_IDENTIFIER:   t = check_identifier(n, allow_array); break;
        case AST_ARRAY_ACCESS: t = check_array_access(n); break;
        case AST_CALL:         t = check_call(n); break;
        case AST_UNARY:        t = check_unary(n); break;
        case AST_BINARY:       t = check_binary(n); break;
        case AST_ASSIGN:       t = check_assign(n); break;
        case AST_CAST: {
            DataType from = check_expr(n->children[0]);
            if (from != TY_ERROR && !is_scalar(from))
                error_at(n, "cannot cast a %s value", type_name(from));
            t = n->dtype;
            break;
        }
        default:
            error_at(n, "invalid expression");
            t = TY_ERROR;
            break;
    }
    n->dtype = t;
    return t;
}

static void expect_condition(ASTNode *cond, const char *what)
{
    DataType t = check_expr(cond);
    if (t != TY_ERROR && t != TY_BOOL)
        error_at(cond, "type mismatch: %s condition must be bool, got %s", what, type_name(t));
}

/* ---------- declarations and functions ---------- */

static void check_declaration(ASTNode *d)
{
    DataType t = d->children[0]->dtype;

    for (int i = 1; i < d->child_count; i++) {
        ASTNode *v = d->children[i];
        char what[96];
        v->dtype = t;
        if (t == TY_VOID) {
            error_at(v, "variable '%s' cannot have type void", v->value);
            continue;
        }
        snprintf(what, sizeof what, "initialisation of '%s'", v->value);
        if (v->type == AST_VARIABLE) {
            if (v->child_count > 0) {                 /* check before inserting: int x = x; is an error */
                DataType it = check_expr(v->children[0]);
                require_assignable(v, t, it, what);
            }
            Symbol *s = symbol_table_insert(T, v->value, t, v->line);
            if (s == NULL) {
                error_at(v, "redeclaration: '%s' is already declared in this scope", v->value);
                continue;
            }
            s->slot = v->slot = alloc_slots(1, &s->is_global);
            v->is_global = s->is_global;
        } else {                                       /* AST_ARRAY_DECL */
            int size = v->aux;
            ASTNode *init = v->child_count > 0 ? v->children[0] : NULL;
            if (init != NULL) {
                if (size == 0)
                    size = init->child_count;
                else if (init->child_count > size)
                    error_at(v, "too many initialisers for array '%s' (size %d)", v->value, size);
                for (int k = 0; k < init->child_count; k++) {
                    DataType it = check_expr(init->children[k]);
                    require_assignable(init->children[k], t, it, what);
                }
            }
            if (size <= 0) {
                error_at(v, "array '%s' must have a positive size", v->value);
                size = 1;
            }
            v->aux = size;
            Symbol *s = symbol_table_insert(T, v->value, t, v->line);
            if (s == NULL) {
                error_at(v, "redeclaration: '%s' is already declared in this scope", v->value);
                continue;
            }
            s->is_array = 1;
            s->array_size = size;
            s->slot = v->slot = alloc_slots(size, &s->is_global);
            v->is_global = s->is_global;
            v->is_array = 1;
        }
    }
}

static void declare_function(ASTNode *f)
{
    ASTNode *params = f->children[1];
    int has_body = f->child_count > 2;
    Symbol *s = symbol_table_lookup(T, f->value);

    if (params->child_count > MAX_PARAMS) {
        error_at(f, "function '%s' has too many parameters (max %d)", f->value, MAX_PARAMS);
        return;
    }
    if (s != NULL) {
        int ok = s->is_function && s->type == f->dtype && s->param_count == params->child_count;
        for (int i = 0; ok && i < params->child_count; i++)
            ok = s->param_types[i] == params->children[i]->dtype &&
                 s->param_is_array[i] == params->children[i]->is_array;
        if (!s->is_function)
            error_at(f, "redeclaration: '%s' was already declared as a variable", f->value);
        else if (!ok)
            error_at(f, "conflicting declaration of function '%s'", f->value);
        else if (has_body && s->defined)
            error_at(f, "redeclaration: function '%s' is defined more than once", f->value);
        else if (has_body)
            s->defined = 1;
        return;
    }
    s = symbol_table_insert(T, f->value, f->dtype, f->line);
    s->is_function = 1;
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

static void check_function(ASTNode *f)
{
    ASTNode *params = f->children[1];
    ASTNode *body = f->children[2];

    in_function = 1;
    cur_func = symbol_table_lookup(T, f->value);
    next_slot = 0;
    loop_depth = switch_depth = 0;
    symbol_table_enter_scope(T);

    for (int i = 0; i < params->child_count; i++) {
        ASTNode *p = params->children[i];
        Symbol *s = symbol_table_insert(T, p->value, p->dtype, p->line);
        if (s == NULL) {
            error_at(p, "redeclaration: duplicate parameter '%s'", p->value);
            next_slot++;
            continue;
        }
        s->is_array = p->is_array;
        s->is_param = p->is_array;
        s->slot = p->slot = next_slot++;
    }
    for (int i = 0; i < body->child_count; i++)       /* body shares the parameter scope */
        check_stmt(body->children[i]);

    f->aux = next_slot;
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
        error_at(n, "type mismatch: switch expression must be an integer, got %s", type_name(t));

    switch_depth++;
    symbol_table_enter_scope(T);
    for (int i = 1; i < n->child_count; i++) {
        ASTNode *c = n->children[i];
        if (c->type == AST_CASE) {
            long long v = atoll(c->value);
            for (int k = 0; k < seen_count; k++)
                if (seen[k] == v)
                    error_at(c, "duplicate case value %lld", v);
            if (seen_count < 256)
                seen[seen_count++] = v;
        } else {
            if (has_default)
                error_at(c, "more than one default label in switch");
            has_default = 1;
        }
        for (int k = 0; k < c->child_count; k++)
            check_stmt(c->children[k]);
    }
    symbol_table_exit_scope(T);
    switch_depth--;
}

static void check_return(ASTNode *n)
{
    DataType want = cur_func ? cur_func->type : TY_VOID;
    if (n->child_count == 0) {
        if (want != TY_VOID)
            warn_at(n, "'return' without a value in function returning %s", type_name(want));
        return;
    }
    DataType t = check_expr(n->children[0]);
    if (want == TY_VOID)
        error_at(n, "a void function cannot return a value");
    else
        require_assignable(n, want, t, "return statement");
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
        case AST_EXPR_STMT:    check_expr(n->children[0]); break;
        case AST_EMPTY:        break;
        case AST_PRINT: {
            DataType t = check_expr(n->children[0]);
            if (t != TY_ERROR && !is_scalar(t))
                error_at(n, "print needs a value");
            break;
        }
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
        case AST_SWITCH:   check_switch(n); break;
        case AST_BREAK:
            if (loop_depth == 0 && switch_depth == 0)
                error_at(n, "'break' is only allowed inside a loop or switch");
            break;
        case AST_CONTINUE:
            if (loop_depth == 0)
                error_at(n, "'continue' is only allowed inside a loop");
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
    next_slot = global_slots = 0;
    symbol_table_init(T);
    if (root == NULL)
        return;

    for (int i = 0; i < root->child_count; i++)            /* pass 1: declare all functions */
        if (root->children[i]->type == AST_FUNCTION)
            declare_function(root->children[i]);

    for (int i = 0; i < root->child_count; i++) {          /* pass 2: check everything */
        ASTNode *it = root->children[i];
        if (it->type == AST_FUNCTION) {
            if (it->child_count > 2)
                check_function(it);
        } else if (it->type == AST_DECLARATION) {
            check_declaration(it);
        }
    }
    root->aux = global_slots;

    Symbol *m = symbol_table_lookup(T, "main");
    if (m == NULL || !m->is_function || !m->defined)
        error_at(root, "no 'main' function is defined");
}
