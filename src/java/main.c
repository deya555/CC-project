/* main.c - driver: lex -> parse -> semantic analysis -> three-address code
 *
 * usage: compiler <file.java> [--tokens] [--ast] [--symbols] [--tac]
 *   no option : show every stage
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast/ast.h"
#include "lexer/lexer.h"
#include "semantic/semantic.h"
#include "symbol_table/symbol_table.h"
#include "tac/tac.h"

extern ASTNode *ast_root;
extern int syntax_error_count;
int yyparse(void);

static void banner(int number, const char *title)
{
    printf("\n===== %d. %s =====\n", number, title);
}

int main(int argc, char **argv)
{
    int show_tokens = 0, show_ast = 0, show_symbols = 0, show_tac = 0;
    const char *path = NULL;

    for (int i = 1; i < argc; i++) {
        if      (strcmp(argv[i], "--tokens") == 0)  show_tokens = 1;
        else if (strcmp(argv[i], "--ast") == 0)     show_ast = 1;
        else if (strcmp(argv[i], "--symbols") == 0) show_symbols = 1;
        else if (strcmp(argv[i], "--tac") == 0)     show_tac = 1;
        else if (argv[i][0] == '-' && argv[i][1] == '-') {
            fprintf(stderr, "Unknown option %s\n", argv[i]);
            return 1;
        } else path = argv[i];
    }
    if (path == NULL) {
        fprintf(stderr, "usage: %s <file.java> [--tokens] [--ast] [--symbols] [--tac]\n", argv[0]);
        return 1;
    }
    if (!show_tokens && !show_ast && !show_symbols && !show_tac)
        show_tokens = show_ast = show_symbols = show_tac = 1;

    yyin = fopen(path, "r");
    if (yyin == NULL) {
        perror(path);
        return 1;
    }

    int status = 1;
    SymbolTable table;
    TacProgram tac;
    int have_table = 0, have_tac = 0;

    /* 1. lexical analysis: one full pass that records every token */
    lexer_begin_log();
    while (yylex() != 0)
        ;
    if (show_tokens) {
        banner(1, "LEXICAL ANALYSIS (tokens)");
        lexer_print_log();
    }
    if (lexical_error_count > 0) {
        fprintf(stderr, "Compilation failed: %d lexical error(s).\n", lexical_error_count);
        goto cleanup;
    }

    /* 2. syntax analysis (with error recovery, so several errors can be reported) */
    rewind(yyin);
    yyrestart(yyin);
    lexer_begin_parse();
    int parse_status = yyparse();
    if (parse_status != 0 || syntax_error_count > 0) {
        fprintf(stderr, "Compilation failed: %d syntax error(s).\n", syntax_error_count ? syntax_error_count : 1);
        goto cleanup;
    }
    if (show_ast) {
        banner(2, "SYNTAX ANALYSIS (abstract syntax tree)");
        ast_print(ast_root);
    }

    /* 3. semantic analysis and symbol table */
    semantic_analyze(ast_root, &table);
    have_table = 1;
    if (show_symbols) {
        banner(3, "SEMANTIC ANALYSIS (symbol table)");
        symbol_table_print(&table);
        printf("Semantic errors: %d, warnings: %d\n", semantic_error_count, semantic_warning_count);
    }
    if (semantic_error_count > 0) {
        fprintf(stderr, "Compilation failed: %d semantic error(s).\n", semantic_error_count);
        goto cleanup;
    }

    /* 4. intermediate code */
    tac_generate(ast_root, &tac);
    have_tac = 1;
    if (show_tac) {
        banner(4, "INTERMEDIATE CODE (three-address code)");
        tac_print(&tac);
    }
    status = 0;

cleanup:
    if (have_tac)   tac_free(&tac);
    if (have_table) symbol_table_free(&table);
    ast_free(ast_root);
    lexer_free();
    fclose(yyin);
    return status;
}