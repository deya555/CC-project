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
     INT = 258,
     FLOAT_KW = 259,
     CHAR_KW = 260,
     BOOL_KW = 261,
     VOID = 262,
     IF = 263,
     ELSE = 264,
     WHILE = 265,
     FOR = 266,
     DO = 267,
     SWITCH = 268,
     CASE = 269,
     DEFAULT = 270,
     BREAK = 271,
     CONTINUE = 272,
     RETURN = 273,
     PRINT = 274,
     TRUE = 275,
     FALSE = 276,
     IDENT = 277,
     INT_LIT = 278,
     FLOAT_LIT = 279,
     STRING_LIT = 280,
     EQ = 281,
     NE = 282,
     LE = 283,
     GE = 284,
     AND = 285,
     OR = 286,
     INC = 287,
     DEC = 288,
     PLUS_ASSIGN = 289,
     MINUS_ASSIGN = 290,
     STAR_ASSIGN = 291,
     SLASH_ASSIGN = 292,
     PERCENT_ASSIGN = 293,
     PLUS = 294,
     MINUS = 295,
     STAR = 296,
     SLASH = 297,
     PERCENT = 298,
     ASSIGN = 299,
     LT = 300,
     GT = 301,
     NOT = 302,
     AMP = 303,
     SEMI = 304,
     COMMA = 305,
     COLON = 306,
     LPAREN = 307,
     RPAREN = 308,
     LBRACE = 309,
     RBRACE = 310,
     LBRACKET = 311,
     RBRACKET = 312,
     UMINUS = 313,
     LOWER_THAN_ELSE = 314
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1685 of yacc.c  */
#line 61 "parser/parser.y"

    char *text;
    struct ASTNode *node;



/* Line 1685 of yacc.c  */
#line 117 "build/gen/parser.h"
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

