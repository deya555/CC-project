#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "../ast/ast.h"
#include "../symbol_table/symbol_table.h"

extern int semantic_error_count;
extern int semantic_warning_count;

/* Initialises *table, type-checks the program, annotates the AST (types, frame slots).
   root->aux receives the number of global slots; each FUNCTION node's aux the frame size. */
void semantic_analyze(ASTNode *root, SymbolTable *table);

#endif
