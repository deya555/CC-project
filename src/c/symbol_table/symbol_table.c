#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"

void symbol_table_init(SymbolTable *t)
{
    t->items = NULL;
    t->count = t->capacity = 0;
    t->scope = 1;
}

void symbol_table_free(SymbolTable *t)
{
    for (int i = 0; i < t->count; i++)
        free(t->items[i].name);
    free(t->items);
    t->items = NULL;
    t->count = t->capacity = 0;
}

void symbol_table_enter_scope(SymbolTable *t) { t->scope++; }

void symbol_table_exit_scope(SymbolTable *t)
{
    for (int i = t->count - 1; i >= 0; i--)
        if (t->items[i].active && t->items[i].scope == t->scope)
            t->items[i].active = 0;
    if (t->scope > 1)
        t->scope--;
}

Symbol *symbol_table_lookup(SymbolTable *t, const char *name)
{
    for (int i = t->count - 1; i >= 0; i--)
        if (t->items[i].active && strcmp(t->items[i].name, name) == 0)
            return &t->items[i];
    return NULL;
}

Symbol *symbol_table_find_inactive(SymbolTable *t, const char *name)
{
    for (int i = t->count - 1; i >= 0; i--)
        if (!t->items[i].active && strcmp(t->items[i].name, name) == 0)
            return &t->items[i];
    return NULL;
}

Symbol *symbol_table_insert(SymbolTable *t, const char *name, DataType type, int line)
{
    for (int i = t->count - 1; i >= 0; i--)
        if (t->items[i].active && t->items[i].scope == t->scope &&
            strcmp(t->items[i].name, name) == 0)
            return NULL;

    if (t->count == t->capacity) {
        int cap = t->capacity ? t->capacity * 2 : 16;
        Symbol *p = realloc(t->items, (size_t)cap * sizeof *p);
        if (p == NULL) {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }
        t->items = p;
        t->capacity = cap;
    }
    Symbol *s = &t->items[t->count++];
    memset(s, 0, sizeof *s);
    s->name = ast_copy_string(name);
    s->type = type;
    s->scope = t->scope;
    s->line = line;
    s->active = 1;
    return s;
}

void symbol_table_print(const SymbolTable *t)
{
    printf("%-16s %-12s %-8s %-6s %-8s %-5s\n", "NAME", "KIND", "TYPE", "SCOPE", "SLOT", "LINE");
    for (int i = 0; i < t->count; i++) {
        const Symbol *s = &t->items[i];
        char kind[32], slot[16];
        if (s->is_function)
            snprintf(kind, sizeof kind, s->defined ? "function" : "prototype");
        else if (s->is_param && s->is_array)
            snprintf(kind, sizeof kind, "array-param");
        else if (s->is_array)
            snprintf(kind, sizeof kind, "array[%d]", s->array_size);
        else
            snprintf(kind, sizeof kind, "variable");
        if (s->is_function)
            snprintf(slot, sizeof slot, "-");
        else
            snprintf(slot, sizeof slot, "%s%d", s->is_global ? "g" : "fp+", s->slot);
        printf("%-16s %-12s %-8s %-6d %-8s %-5d\n",
               s->name, kind, type_name(s->type), s->scope, slot, s->line);
    }
}
