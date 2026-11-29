#ifndef AST_H
#define AST_H

typedef enum { TY_INT, TY_FLOAT, TY_BOOL, TY_CHAR, TY_VOID, TY_ERROR } DataType;

typedef enum {
    AST_PROGRAM, AST_FUNCTION, AST_PARAM, AST_BLOCK, AST_DECLARATION,
    AST_VARIABLE, AST_ARRAY_DECL, AST_INIT_LIST, AST_TYPE, AST_EXPR_STMT,
    AST_PRINT, AST_IF, AST_WHILE, AST_DO_WHILE, AST_FOR, AST_SWITCH,
    AST_CASE, AST_DEFAULT, AST_BREAK, AST_CONTINUE, AST_RETURN, AST_EMPTY,
    AST_INTEGER, AST_FLOAT, AST_STRING, AST_IDENTIFIER, AST_ARRAY_ACCESS,
    AST_CALL, AST_UNARY, AST_BINARY, AST_ASSIGN, AST_CAST
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    char *value;                 /* name, operator, or literal text */
    int line;
    struct ASTNode **children;
    int child_count, child_capacity;

    /* filled in by the semantic analyzer */
    DataType dtype;              /* expression type / declared type */
    int slot;                    /* frame slot (or global slot) of a variable */
    int is_global;
    int is_array;                /* refers to an array */
    int is_param;                /* refers to an array PARAMETER (slot holds an address) */
    int aux;                     /* ARRAY_DECL: size; FUNCTION: frame vars; INTEGER: 1 if bool literal */
} ASTNode;

char *ast_copy_string(const char *s);
ASTNode *ast_create(ASTNodeType type, const char *value, int line);
void ast_add_child(ASTNode *parent, ASTNode *child);   /* NULL child ignored */
void ast_print(const ASTNode *root);
void ast_free(ASTNode *root);
const char *type_name(DataType t);

/* Scans a printf/scanf format. kinds[] gets one of 'd','f','c','s' per conversion.
   Returns the number of conversions, or -1 if one is unsupported. */
int format_specs(const char *fmt, char *kinds, int max);

#endif