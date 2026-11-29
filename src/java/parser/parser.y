%{
/* parser.y - bison grammar for the Java subset. Builds an AST (see ast.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

int yylex(void);
void yyerror(const char *message);
extern int yylineno;

ASTNode *ast_root = NULL;
int syntax_error_count = 0;

static ASTNode *make(ASTNodeType t, const char *v, int line) { return ast_create(t, v, line); }

static ASTNode *bin(const char *op, ASTNode *l, ASTNode *r, int line)
{
    ASTNode *n = make(AST_BINARY, op, line);
    ast_add_child(n, l);
    ast_add_child(n, r);
    return n;
}

static ASTNode *un(const char *op, ASTNode *e, int line)
{
    ASTNode *n = make(AST_UNARY, op, line);
    ast_add_child(n, e);
    return n;
}

static int is_lvalue(const ASTNode *n)
{
    return n->type == AST_IDENTIFIER || n->type == AST_ARRAY_ACCESS;
}

static ASTNode *assign(const char *op, ASTNode *l, ASTNode *r, int line)
{
    ASTNode *n = make(AST_ASSIGN, op, line);
    ast_add_child(n, l);
    ast_add_child(n, r);
    return n;
}

/* Moves the declarators of `list` into a new Declaration node that starts with the type. */
static ASTNode *make_declaration(ASTNode *type, ASTNode *list, int modifiers, int line)
{
    ASTNode *d = make(AST_DECLARATION, "", line);
    d->aux = modifiers;
    ast_add_child(d, type);
    for (int i = 0; i < list->child_count; i++)
        ast_add_child(d, list->children[i]);
    list->child_count = 0;
    ast_free(list);
    return d;
}

/* Moves all children of `from` into `to`, then frees the empty shell. */
static void move_children(ASTNode *to, ASTNode *from)
{
    for (int i = 0; i < from->child_count; i++)
        ast_add_child(to, from->children[i]);
    from->child_count = 0;
    ast_free(from);
}
%}

%error-verbose
%locations

%union {
    char *text;
    struct ASTNode *node;
    int ival;
}

%token PUBLIC PRIVATE PROTECTED STATIC FINAL CLASS NEW VOID
%token INT FLOAT_KW BOOL_KW CHAR_KW STRING_KW
%token IF ELSE WHILE FOR DO SWITCH CASE DEFAULT BREAK CONTINUE RETURN
%token TRUE FALSE PRINT_LN PRINT_KW
%token <text> IDENT INT_LIT FLOAT_LIT CHAR_LIT STRING_LIT
%token EQ NE LE GE AND OR INC DEC
%token PLUS_ASSIGN MINUS_ASSIGN STAR_ASSIGN SLASH_ASSIGN PERCENT_ASSIGN
%token PLUS MINUS STAR SLASH PERCENT ASSIGN LT GT NOT
%token SEMI COMMA COLON DOT LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET

%type <ival> modifiers modifier
%type <node> compilation_unit class_declaration member_list member
%type <node> field_declaration method_definition
%type <node> type_name type_specifier params param_list param
%type <node> block stmt_list statement local_declaration declarator_list declarator
%type <node> array_init init_items for_init for_cond for_update
%type <node> switch_body case_label
%type <node> expression expr arg_list_opt arg_list

%right ASSIGN PLUS_ASSIGN MINUS_ASSIGN STAR_ASSIGN SLASH_ASSIGN PERCENT_ASSIGN
%left OR
%left AND
%left EQ NE
%left LT GT LE GE
%left PLUS MINUS
%left STAR SLASH PERCENT
%right NOT UMINUS
%left INC DEC

%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%%

program
    : compilation_unit            { ast_root = $1; }
    ;

compilation_unit
    : class_declaration
      {
          $$ = make(AST_PROGRAM, "Program", 1);
          ast_add_child($$, $1);
      }
    ;

/* ---------- class and members ---------- */

class_declaration
    : modifiers CLASS IDENT LBRACE member_list RBRACE
      {
          $$ = make(AST_CLASS, $3, @3.first_line);
          move_children($$, $5);
      }
    ;

member_list
    : /* empty */                 { $$ = make(AST_BLOCK, "Members", @$.first_line); }
    | member_list member          { $$ = $1; ast_add_child($$, $2); }
    ;

member
    : field_declaration
    | method_definition
    | error SEMI                  { yyerrok; $$ = NULL; }
    ;

modifiers
    : /* empty */                 { $$ = 0; }
    | modifiers modifier          { $$ = $1 | $2; }
    ;

modifier
    : PUBLIC                      { $$ = 0; }
    | PRIVATE                     { $$ = 0; }
    | PROTECTED                   { $$ = 0; }
    | STATIC                      { $$ = 1; }
    | FINAL                       { $$ = 2; }
    ;

field_declaration
    : modifiers type_specifier declarator_list SEMI
      { $$ = make_declaration($2, $3, $1, @2.first_line); }
    ;

method_definition
    : modifiers type_specifier IDENT LPAREN params RPAREN block
      {
          $$ = make(AST_FUNCTION, $3, @3.first_line);
          $$->dtype = $2->dtype;
          $$->aux = $1;
          ast_add_child($$, $2);
          ast_add_child($$, $5);
          ast_add_child($$, $7);
      }
    ;

/* ---------- types ---------- */

type_name
    : INT          { $$ = make(AST_TYPE, "int", @1.first_line);     $$->dtype = TY_INT; }
    | FLOAT_KW     { $$ = make(AST_TYPE, "double", @1.first_line);  $$->dtype = TY_FLOAT; }
    | BOOL_KW      { $$ = make(AST_TYPE, "boolean", @1.first_line); $$->dtype = TY_BOOL; }
    | CHAR_KW      { $$ = make(AST_TYPE, "char", @1.first_line);    $$->dtype = TY_CHAR; }
    | STRING_KW    { $$ = make(AST_TYPE, "String", @1.first_line);  $$->dtype = TY_STRING; }
    ;

type_specifier
    : type_name
    | type_name LBRACKET RBRACKET { $$ = $1; $$->is_array = 1; }
    | VOID                        { $$ = make(AST_TYPE, "void", @1.first_line); $$->dtype = TY_VOID; }
    ;

params
    : /* empty */                 { $$ = make(AST_BLOCK, "Parameters", @$.first_line); }
    | param_list
    ;

param_list
    : param                       { $$ = make(AST_BLOCK, "Parameters", @1.first_line); ast_add_child($$, $1); }
    | param_list COMMA param      { $$ = $1; ast_add_child($$, $3); }
    ;

param
    : type_specifier IDENT
      {
          $$ = make(AST_PARAM, $2, @2.first_line);
          $$->dtype = $1->dtype;
          $$->is_array = $1->is_array;
          ast_add_child($$, $1);
      }
    | type_specifier IDENT LBRACKET RBRACKET
      {
          $$ = make(AST_PARAM, $2, @2.first_line);
          $$->dtype = $1->dtype;
          $$->is_array = 1;
          ast_add_child($$, $1);
      }
    ;

/* ---------- declarations ---------- */

local_declaration
    : type_specifier declarator_list SEMI
      { $$ = make_declaration($1, $2, 0, @1.first_line); }
    | FINAL type_specifier declarator_list SEMI
      { $$ = make_declaration($2, $3, 2, @2.first_line); }
    ;

declarator_list
    : declarator                        { $$ = make(AST_BLOCK, "Declarators", @1.first_line); ast_add_child($$, $1); }
    | declarator_list COMMA declarator  { $$ = $1; ast_add_child($$, $3); }
    ;

declarator
    : IDENT
      { $$ = make(AST_VARIABLE, $1, @1.first_line); }
    | IDENT ASSIGN expr
      { $$ = make(AST_VARIABLE, $1, @1.first_line); ast_add_child($$, $3); }
    | IDENT ASSIGN array_init
      { $$ = make(AST_VARIABLE, $1, @1.first_line); ast_add_child($$, $3); }
    | IDENT LBRACKET RBRACKET
      { $$ = make(AST_VARIABLE, $1, @1.first_line); $$->is_array = 1; }
    | IDENT LBRACKET RBRACKET ASSIGN expr
      { $$ = make(AST_VARIABLE, $1, @1.first_line); $$->is_array = 1; ast_add_child($$, $5); }
    | IDENT LBRACKET RBRACKET ASSIGN array_init
      { $$ = make(AST_VARIABLE, $1, @1.first_line); $$->is_array = 1; ast_add_child($$, $5); }
    ;

array_init
    : LBRACE init_items RBRACE        { $$ = $2; }
    | LBRACE init_items COMMA RBRACE  { $$ = $2; }
    ;

init_items
    : expr                            { $$ = make(AST_INIT_LIST, "", @1.first_line); ast_add_child($$, $1); }
    | init_items COMMA expr           { $$ = $1; ast_add_child($$, $3); }
    ;

/* ---------- statements ---------- */

block
    : LBRACE stmt_list RBRACE         { $$ = $2; }
    ;

stmt_list
    : /* empty */                     { $$ = make(AST_BLOCK, "Block", @$.first_line); }
    | stmt_list statement             { $$ = $1; ast_add_child($$, $2); }
    ;

statement
    : block
    | local_declaration
    | expression SEMI                 { $$ = make(AST_EXPR_STMT, "", @1.first_line); ast_add_child($$, $1); }
    | SEMI                            { $$ = make(AST_EMPTY, "", @1.first_line); }
    | PRINT_LN LPAREN RPAREN SEMI     { $$ = make(AST_PRINT, "println", @1.first_line); }
    | PRINT_LN LPAREN expression RPAREN SEMI
      { $$ = make(AST_PRINT, "println", @1.first_line); ast_add_child($$, $3); }
    | PRINT_KW LPAREN expression RPAREN SEMI
      { $$ = make(AST_PRINT, "print", @1.first_line); ast_add_child($$, $3); }
    | IF LPAREN expression RPAREN statement %prec LOWER_THAN_ELSE
      {
          $$ = make(AST_IF, "if", @1.first_line);
          ast_add_child($$, $3);
          ast_add_child($$, $5);
      }
    | IF LPAREN expression RPAREN statement ELSE statement
      {
          $$ = make(AST_IF, "if-else", @1.first_line);
          ast_add_child($$, $3);
          ast_add_child($$, $5);
          ast_add_child($$, $7);
      }
    | WHILE LPAREN expression RPAREN statement
      {
          $$ = make(AST_WHILE, "while", @1.first_line);
          ast_add_child($$, $3);
          ast_add_child($$, $5);
      }
    | DO statement WHILE LPAREN expression RPAREN SEMI
      {
          $$ = make(AST_DO_WHILE, "do-while", @1.first_line);
          ast_add_child($$, $2);
          ast_add_child($$, $5);
      }
    | FOR LPAREN for_init for_cond SEMI for_update RPAREN statement
      {
          $$ = make(AST_FOR, "for", @1.first_line);
          ast_add_child($$, $3);
          ast_add_child($$, $4);
          ast_add_child($$, $6);
          ast_add_child($$, $8);
      }
    | FOR LPAREN type_specifier IDENT COLON expression RPAREN statement
      {
          ASTNode *var = make(AST_VARIABLE, $4, @4.first_line);
          $$ = make(AST_FOREACH, "for-each", @1.first_line);
          ast_add_child($$, $3);
          ast_add_child($$, var);
          ast_add_child($$, $6);
          ast_add_child($$, $8);
      }
    | SWITCH LPAREN expression RPAREN LBRACE switch_body RBRACE
      {
          $$ = make(AST_SWITCH, "switch", @1.first_line);
          ast_add_child($$, $3);
          move_children($$, $6);
      }
    | BREAK SEMI                      { $$ = make(AST_BREAK, "break", @1.first_line); }
    | CONTINUE SEMI                   { $$ = make(AST_CONTINUE, "continue", @1.first_line); }
    | RETURN SEMI                     { $$ = make(AST_RETURN, "return", @1.first_line); }
    | RETURN expression SEMI          { $$ = make(AST_RETURN, "return", @1.first_line); ast_add_child($$, $2); }
    | error SEMI                      { yyerrok; $$ = make(AST_EMPTY, "", @1.first_line); }   /* recover at the next ';' */
    ;

for_init
    : SEMI                            { $$ = make(AST_EMPTY, "", @1.first_line); }
    | local_declaration
    | expression SEMI                 { $$ = make(AST_EXPR_STMT, "", @1.first_line); ast_add_child($$, $1); }
    ;

for_cond
    : /* empty */                     { $$ = make(AST_INTEGER, "1", @$.first_line); $$->aux = 1; }   /* for(;;) means true */
    | expression
    ;

for_update
    : /* empty */                     { $$ = make(AST_EMPTY, "", @$.first_line); }
    | expression
    ;

switch_body
    : /* empty */                     { $$ = make(AST_BLOCK, "Cases", @$.first_line); }
    | switch_body case_label          { $$ = $1; ast_add_child($$, $2); }
    | switch_body statement
      {
          if ($1->child_count == 0) {
              yyerror("statement before the first case label");
              YYERROR;
          }
          $$ = $1;
          ast_add_child($$->children[$$->child_count - 1], $2);
      }
    ;

case_label
    : CASE INT_LIT COLON              { $$ = make(AST_CASE, $2, @1.first_line); }
    | CASE CHAR_LIT COLON             { $$ = make(AST_CASE, $2, @1.first_line); }
    | CASE MINUS INT_LIT COLON
      {
          char buf[40];
          snprintf(buf, sizeof buf, "-%s", $3);
          $$ = make(AST_CASE, buf, @1.first_line);
      }
    | DEFAULT COLON                   { $$ = make(AST_DEFAULT, "default", @1.first_line); }
    ;

/* ---------- expressions ---------- */

expression
    : expr
    | expression COMMA expr           { $$ = bin(",", $1, $3, @2.first_line); }
    ;

expr
    : INT_LIT                         { $$ = make(AST_INTEGER, $1, @1.first_line); }
    | FLOAT_LIT                       { $$ = make(AST_FLOAT, $1, @1.first_line); }
    | CHAR_LIT                        { $$ = make(AST_INTEGER, $1, @1.first_line); $$->aux = 2; }
    | STRING_LIT                      { $$ = make(AST_STRING, $1, @1.first_line); }
    | TRUE                            { $$ = make(AST_INTEGER, "1", @1.first_line); $$->aux = 1; }
    | FALSE                           { $$ = make(AST_INTEGER, "0", @1.first_line); $$->aux = 1; }
    | IDENT                           { $$ = make(AST_IDENTIFIER, $1, @1.first_line); }
    | IDENT LBRACKET expression RBRACKET
      { $$ = make(AST_ARRAY_ACCESS, $1, @1.first_line); ast_add_child($$, $3); }
    | IDENT LPAREN arg_list_opt RPAREN
      {
          $$ = make(AST_CALL, $1, @1.first_line);
          move_children($$, $3);
      }
    | IDENT DOT IDENT LPAREN arg_list_opt RPAREN       /* Main.method(...): the class qualifier is ignored */
      {
          $$ = make(AST_CALL, $3, @3.first_line);
          move_children($$, $5);
      }
    | IDENT DOT IDENT
      {
          if (strcmp($3, "length") != 0) {
              yyerror("only '.length' is supported after '.'");
              YYERROR;
          }
          $$ = make(AST_LENGTH, $1, @1.first_line);
      }
    | NEW type_name LBRACKET expression RBRACKET
      {
          $$ = make(AST_NEW_ARRAY, $2->value, @1.first_line);
          $$->dtype = $2->dtype;
          $$->is_array = 1;
          ast_add_child($$, $4);
          ast_free($2);
      }
    | LPAREN expression RPAREN        { $$ = $2; }
    | LPAREN type_name RPAREN expr %prec UMINUS
      {
          $$ = make(AST_CAST, $2->value, @1.first_line);
          $$->dtype = $2->dtype;
          ast_add_child($$, $4);
          ast_free($2);
      }
    | expr PLUS expr                  { $$ = bin("+",  $1, $3, @2.first_line); }
    | expr MINUS expr                 { $$ = bin("-",  $1, $3, @2.first_line); }
    | expr STAR expr                  { $$ = bin("*",  $1, $3, @2.first_line); }
    | expr SLASH expr                 { $$ = bin("/",  $1, $3, @2.first_line); }
    | expr PERCENT expr               { $$ = bin("%",  $1, $3, @2.first_line); }
    | expr LT expr                    { $$ = bin("<",  $1, $3, @2.first_line); }
    | expr GT expr                    { $$ = bin(">",  $1, $3, @2.first_line); }
    | expr LE expr                    { $$ = bin("<=", $1, $3, @2.first_line); }
    | expr GE expr                    { $$ = bin(">=", $1, $3, @2.first_line); }
    | expr EQ expr                    { $$ = bin("==", $1, $3, @2.first_line); }
    | expr NE expr                    { $$ = bin("!=", $1, $3, @2.first_line); }
    | expr AND expr                   { $$ = bin("&&", $1, $3, @2.first_line); }
    | expr OR expr                    { $$ = bin("||", $1, $3, @2.first_line); }
    | NOT expr                        { $$ = un("!", $2, @1.first_line); }
    | MINUS expr %prec UMINUS         { $$ = un("-", $2, @1.first_line); }
    | PLUS expr %prec UMINUS          { $$ = un("+", $2, @1.first_line); }
    | INC expr %prec UMINUS
      {
          if (!is_lvalue($2)) { yyerror("operand of ++ must be a variable or array element"); YYERROR; }
          $$ = un("pre++", $2, @1.first_line);
      }
    | DEC expr %prec UMINUS
      {
          if (!is_lvalue($2)) { yyerror("operand of -- must be a variable or array element"); YYERROR; }
          $$ = un("pre--", $2, @1.first_line);
      }
    | expr INC
      {
          if (!is_lvalue($1)) { yyerror("operand of ++ must be a variable or array element"); YYERROR; }
          $$ = un("post++", $1, @2.first_line);
      }
    | expr DEC
      {
          if (!is_lvalue($1)) { yyerror("operand of -- must be a variable or array element"); YYERROR; }
          $$ = un("post--", $1, @2.first_line);
      }
    | expr ASSIGN expr
      {
          if (!is_lvalue($1)) { yyerror("left side of '=' must be a variable or array element"); YYERROR; }
          $$ = assign("=", $1, $3, @2.first_line);
      }
    | expr PLUS_ASSIGN expr
      {
          if (!is_lvalue($1)) { yyerror("left side of '+=' must be a variable or array element"); YYERROR; }
          $$ = assign("+=", $1, $3, @2.first_line);
      }
    | expr MINUS_ASSIGN expr
      {
          if (!is_lvalue($1)) { yyerror("left side of '-=' must be a variable or array element"); YYERROR; }
          $$ = assign("-=", $1, $3, @2.first_line);
      }
    | expr STAR_ASSIGN expr
      {
          if (!is_lvalue($1)) { yyerror("left side of '*=' must be a variable or array element"); YYERROR; }
          $$ = assign("*=", $1, $3, @2.first_line);
      }
    | expr SLASH_ASSIGN expr
      {
          if (!is_lvalue($1)) { yyerror("left side of '/=' must be a variable or array element"); YYERROR; }
          $$ = assign("/=", $1, $3, @2.first_line);
      }
    | expr PERCENT_ASSIGN expr
      {
          if (!is_lvalue($1)) { yyerror("left side of '%=' must be a variable or array element"); YYERROR; }
          $$ = assign("%=", $1, $3, @2.first_line);
      }
    ;

arg_list_opt
    : /* empty */                     { $$ = make(AST_BLOCK, "Arguments", @$.first_line); }
    | arg_list
    ;

arg_list
    : expr                            { $$ = make(AST_BLOCK, "Arguments", @1.first_line); ast_add_child($$, $1); }
    | arg_list COMMA expr             { $$ = $1; ast_add_child($$, $3); }
    ;

%%

void yyerror(const char *message)
{
    syntax_error_count++;
    fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, message);
}