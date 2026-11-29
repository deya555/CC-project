#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

extern FILE *yyin;
extern int yylineno;
int yylex(void);
void yyrestart(FILE *input);
int yylex_destroy(void);

extern int lexical_error_count;

/* Pass 1: scan the whole file once, recording every token for display. */
void lexer_begin_log(void);
/* Pass 2: rewind position counters before the parser runs (errors already reported). */
void lexer_begin_parse(void);
void lexer_print_log(void);
void lexer_free(void);          /* frees the token log and all lexeme strings */

#endif
