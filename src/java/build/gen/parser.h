/* A Bison parser, made by GNU Bison 2.4.2.  */

/* Skeleton interface for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989-1990, 2000-2006, 2009-2010 Free Software
   Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.
   
   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     PUBLIC = 258,
     PRIVATE = 259,
     PROTECTED = 260,
     STATIC = 261,
     FINAL = 262,
     CLASS = 263,
     NEW = 264,
     VOID = 265,
     INT = 266,
     FLOAT_KW = 267,
     BOOL_KW = 268,
     CHAR_KW = 269,
     STRING_KW = 270,
     IF = 271,
     ELSE = 272,
     WHILE = 273,
     FOR = 274,
     DO = 275,
     SWITCH = 276,
     CASE = 277,
     DEFAULT = 278,
     BREAK = 279,
     CONTINUE = 280,
     RETURN = 281,
     TRUE = 282,
     FALSE = 283,
     PRINT_LN = 284,
     PRINT_KW = 285,
     IDENT = 286,
     INT_LIT = 287,
     FLOAT_LIT = 288,
     CHAR_LIT = 289,
     STRING_LIT = 290,
     EQ = 291,
     NE = 292,
     LE = 293,
     GE = 294,
     AND = 295,
     OR = 296,
     INC = 297,
     DEC = 298,
     PLUS_ASSIGN = 299,
     MINUS_ASSIGN = 300,
     STAR_ASSIGN = 301,
     SLASH_ASSIGN = 302,
     PERCENT_ASSIGN = 303,
     PLUS = 304,
     MINUS = 305,
     STAR = 306,
     SLASH = 307,
     PERCENT = 308,
     ASSIGN = 309,
     LT = 310,
     GT = 311,
     NOT = 312,
     SEMI = 313,
     COMMA = 314,
     COLON = 315,
     DOT = 316,
     LPAREN = 317,
     RPAREN = 318,
     LBRACE = 319,
     RBRACE = 320,
     LBRACKET = 321,
     RBRACKET = 322,
     UMINUS = 323,
     LOWER_THAN_ELSE = 324
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1685 of yacc.c  */
#line 71 "parser/parser.y"

    char *text;
    struct ASTNode *node;
    int ival;



/* Line 1685 of yacc.c  */
#line 128 "build/gen/parser.h"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;

#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
} YYLTYPE;
# define yyltype YYLTYPE /* obsolescent; will be withdrawn */
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif

extern YYLTYPE yylloc;

