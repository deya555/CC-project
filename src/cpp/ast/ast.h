#ifndef AST_H
#define AST_H

typedef enum { TY_INT, TY_FLOAT, TY_BOOL, TY_CHAR, TY_STRING, TY_VOID, TY_ERROR } DataType;

typedef enum {
    AST_PROGRAM, AST_FUNCTION, AST_PARAM, AST_BLOCK, AST_DECLARATION,
    AST_VARIABLE, AST_ARRAY_DECL, AST_INIT_LIST, AST_TYPE, AST_EXPR_STMT,
    AST_OUTPUT, AST_INPUT, AST_IF, AST_WHILE, AST_DO_WHILE, AST_FOR, AST_SWITCH,
    AST_CASE, AST_DEFAULT, AST_BREAK, AST_CONTINUE, AST_RETURN, AST_EMPTY,
    AST_INTEGER, AST_FLOAT, AST_STRING, AST_IDENTIFIER, AST_ARRAY_ACCESS,
    AST_LENGTH, AST_CALL, AST_UNARY, AST_BINARY, AST_ASSIGN, AST_CAST
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    char *value;                 /* name, operator, or literal text */
    int line;
    struct ASTNode **children;
    int child_count, child_capacity;

    DataType dtype;              /* expression type / declared (element) type */
    int is_array;                /* the variable / expression is an array */
    int is_global;               /* declared outside every function */
    int aux;                     /* INTEGER: 1 = boolean literal, 2 = char literal;
                                    STRING: 1 = endl;  ARRAY_DECL: declared size */
} ASTNode;

char *ast_copy_string(const char *s);
ASTNode *ast_create(ASTNodeType type, const char *value, int line);
void ast_add_child(ASTNode *parent, ASTNode *child);   /* NULL child ignored */
void ast_print(const ASTNode *root);
void ast_free(ASTNode *root);
const char *type_name(DataType t);

#endif