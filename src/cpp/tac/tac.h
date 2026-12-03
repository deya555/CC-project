#ifndef TAC_H
#define TAC_H

#include "../ast/ast.h"

typedef enum { OPD_NONE, OPD_VAR, OPD_INT, OPD_FLOAT, OPD_STR } OperandKind;

typedef struct {
    OperandKind kind;
    DataType type;
    long long i;
    double f;
    char name[160];             /* text shown in the listing (variable, temp, literal) */
} Operand;

typedef enum {
    TAC_FUNC, TAC_ENDFUNC, TAC_LABEL, TAC_JUMP, TAC_JZ, TAC_JNZ,
    TAC_COPY, TAC_ADD, TAC_SUB, TAC_MUL, TAC_DIV, TAC_MOD,
    TAC_LT, TAC_LE, TAC_GT, TAC_GE, TAC_EQ, TAC_NE,
    TAC_NEG, TAC_NOT, TAC_I2F, TAC_F2I,
    TAC_ALLOC, TAC_LENGTH, TAC_LOADX, TAC_STOREX,
    TAC_PARAM, TAC_CALL, TAC_RET, TAC_PRINT, TAC_PRINTLN, TAC_READ
} TacOp;

typedef struct {
    TacOp op;
    Operand dst, a, b, c;
    int label;                  /* LABEL / JUMP / JZ / JNZ target */
    char *sym;                  /* FUNC: function header text; CALL: function name */
    int n;                      /* CALL: argument count */
    DataType ty;                /* ALLOC: element type */
} TacInstr;

typedef struct {
    TacInstr *items;
    int count, capacity;
} TacProgram;

void tac_generate(ASTNode *root, TacProgram *out);
void tac_print(const TacProgram *p);
void tac_free(TacProgram *p);

#endif