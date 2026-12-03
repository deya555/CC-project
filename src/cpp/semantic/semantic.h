#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "../ast/ast.h"
#include "../symbol_table/symbol_table.h"

extern int semantic_error_count;
extern int semantic_warning_count;

/* Initialises *table and type-checks the program, annotating the AST with types. */
void semantic_analyze(ASTNode *root, SymbolTable *table);

#endif