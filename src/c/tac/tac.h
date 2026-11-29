#ifndef TAC_H
#define TAC_H

#include "../ast/ast.h"

typedef enum { OPD_NONE, OPD_LOCAL, OPD_GLOBAL, OPD_INT, OPD_FLOAT, OPD_STR } OperandKind;

typedef struct {
    OperandKind kind;
    DataType type;              /* TY_INT or TY_FLOAT after promotion (TY_BOOL/TY_CHAR kept for display) */
    int slot;                   /* LOCAL / GLOBAL slot */
    long long i;                /* INT value, or STR index */
    double f;
    char name[32];              /* name used when printing */
} Operand;

typedef enum {
    TAC_FUNC, TAC_ENDFUNC, TAC_LABEL, TAC_JUMP, TAC_JZ, TAC_JNZ,
    TAC_COPY, TAC_ADD, TAC_SUB, TAC_MUL, TAC_DIV, TAC_MOD,
    TAC_LT, TAC_LE, TAC_GT, TAC_GE, TAC_EQ, TAC_NE,
    TAC_NEG, TAC_NOT, TAC_I2F, TAC_F2I,
    TAC_LEA, TAC_LOADX, TAC_STOREX,
    TAC_PARAM, TAC_CALL, TAC_RET, TAC_PRINTF, TAC_SCANF, TAC_PRINT, TAC_HALT
} TacOp;

typedef struct {
    TacOp op;
    Operand dst, a, b, c;
    int label;                  /* LABEL / JUMP / JZ / JNZ target */
    char *sym;                  /* FUNC / CALL name */
    int n;                      /* FUNC: frame size; CALL/PRINTF/SCANF: argument count */
    int n2;                     /* FUNC: parameter count */
} TacInstr;

typedef struct {
    TacInstr *items;
    int count, capacity;
    char **strings;             /* string literal table (printf/scanf formats and %s arguments) */
    int string_count;
    int global_slots;
} TacProgram;

void tac_generate(ASTNode *root, TacProgram *out);
void tac_print(const TacProgram *p);
void tac_free(TacProgram *p);

#endif
