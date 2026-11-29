#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

static const char *NODE_NAMES[] = {
    "ProgramNode", "FunctionNode", "ParamNode", "BlockNode", "DeclarationNode",
    "VariableNode", "ArrayNode", "InitListNode", "TypeNode", "ExprStatementNode",
    "PrintNode", "IfNode", "WhileNode", "DoWhileNode", "ForNode", "SwitchNode",
    "CaseNode", "DefaultNode", "BreakNode", "ContinueNode", "ReturnNode", "EmptyNode",
    "IntNode", "FloatNode", "StringNode", "IdentifierNode", "ArrayAccessNode",
    "CallNode", "UnaryOpNode", "BinaryOpNode", "AssignNode", "CastNode"
};

const char *type_name(DataType t)
{
    switch (t) {
        case TY_INT:   return "int";
        case TY_FLOAT: return "float";
        case TY_BOOL:  return "bool";
        case TY_CHAR:  return "char";
        case TY_VOID:  return "void";
        default:       return "error";
    }
}

static void *xalloc(size_t n)
{
    void *p = calloc(1, n);
    if (p == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }
    return p;
}

char *ast_copy_string(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = xalloc(n);
    memcpy(p, s, n);
    return p;
}

ASTNode *ast_create(ASTNodeType type, const char *value, int line)
{
    ASTNode *n = xalloc(sizeof *n);
    n->type = type;
    n->value = ast_copy_string(value ? value : "");
    n->line = line;
    n->dtype = TY_VOID;
    return n;
}

void ast_add_child(ASTNode *parent, ASTNode *child)
{
    if (parent == NULL || child == NULL)
        return;
    if (parent->child_count == parent->child_capacity) {
        int cap = parent->child_capacity ? parent->child_capacity * 2 : 4;
        ASTNode **p = realloc(parent->children, (size_t)cap * sizeof *p);
        if (p == NULL) {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }
        parent->children = p;
        parent->child_capacity = cap;
    }
    parent->children[parent->child_count++] = child;
}

static void print_escaped(const char *s)
{
    for (; *s; s++) {
        if (*s == '\n')      printf("\\n");
        else if (*s == '\t') printf("\\t");
        else                 putchar(*s);
    }
}

static void print_node(const ASTNode *n, int depth)
{
    for (int i = 0; i < depth; i++)
        printf("  ");
    if (n->type == AST_INTEGER && n->aux) {              /* true / false */
        printf("BoolNode (%s)\n", n->value[0] == '1' ? "true" : "false");
        return;
    }
    printf("%s", NODE_NAMES[n->type]);
    if (n->value[0] != '\0') {
        printf(" (");
        print_escaped(n->value);
        printf(")");
    }
    if (n->dtype != TY_VOID && n->dtype != TY_ERROR && n->type != AST_TYPE)
        printf(" : %s", type_name(n->dtype));
    printf("\n");
    for (int i = 0; i < n->child_count; i++)
        print_node(n->children[i], depth + 1);
}

void ast_print(const ASTNode *root)
{
    if (root != NULL)
        print_node(root, 0);
}

void ast_free(ASTNode *root)
{
    if (root == NULL)
        return;
    for (int i = 0; i < root->child_count; i++)
        ast_free(root->children[i]);
    free(root->children);
    free(root->value);
    free(root);
}

int format_specs(const char *fmt, char *kinds, int max)
{
    int n = 0;
    for (const char *p = fmt; *p; p++) {
        if (*p != '%')
            continue;
        p++;
        if (*p == '%')
            continue;
        while (*p && strchr("-+ #0123456789.", *p)) p++;
        while (*p && strchr("hlLzjt", *p)) p++;
        char k;
        switch (*p) {
            case 'd': case 'i': case 'u': case 'x': case 'X': case 'o': k = 'd'; break;
            case 'c': k = 'c'; break;
            case 'f': case 'F': case 'e': case 'E': case 'g': case 'G': k = 'f'; break;
            case 's': k = 's'; break;
            default: return -1;
        }
        if (n < max)
            kinds[n] = k;
        n++;
    }
    return n;
}
