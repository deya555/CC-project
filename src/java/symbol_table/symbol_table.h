#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include "../ast/ast.h"

#define MAX_PARAMS 16

typedef struct {
    char *name;
    DataType type;                 /* variable / element type, or method return type */
    int is_array;
    int is_function;
    int defined;                   /* method has a body */
    int param_count;
    DataType param_types[MAX_PARAMS];
    int param_is_array[MAX_PARAMS];
    int is_global;                 /* class-level (static field or method) */
    int scope;                     /* 1 = class level, 2 = method body, 3.. = nested blocks */
    int line;
    int active;                    /* 0 once its scope has been closed */
} Symbol;

typedef struct {
    Symbol *items;                 /* every symbol ever declared (kept for printing) */
    int count, capacity;
    int scope;
} SymbolTable;

void symbol_table_init(SymbolTable *t);
void symbol_table_free(SymbolTable *t);
void symbol_table_enter_scope(SymbolTable *t);
void symbol_table_exit_scope(SymbolTable *t);
Symbol *symbol_table_insert(SymbolTable *t, const char *name, DataType type, int line); /* NULL if duplicate in this scope */
Symbol *symbol_table_lookup(SymbolTable *t, const char *name);
Symbol *symbol_table_find_inactive(SymbolTable *t, const char *name);   /* declared earlier, scope already closed */
void symbol_table_print(const SymbolTable *t);

#endif