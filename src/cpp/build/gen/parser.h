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
     STRING_KW = 262,
     VOID = 263,
     IF = 264,
     ELSE = 265,
     WHILE = 266,
     FOR = 267,
     DO = 268,
     SWITCH = 269,
     CASE = 270,
     DEFAULT = 271,
     BREAK = 272,
     CONTINUE = 273,
     RETURN = 274,
     COUT = 275,
     CIN = 276,
     ENDL = 277,
     TRUE = 278,
     FALSE = 279,
     IDENT = 280,
     INT_LIT = 281,
     FLOAT_LIT = 282,
     CHAR_LIT = 283,
     STRING_LIT = 284,
     EQ = 285,
     NE = 286,
     LE = 287,
     GE = 288,
     AND = 289,
     OR = 290,
     INC = 291,
     DEC = 292,
     SHL = 293,
     SHR = 294,
     PLUS_ASSIGN = 295,
     MINUS_ASSIGN = 296,
     STAR_ASSIGN = 297,
     SLASH_ASSIGN = 298,
     PERCENT_ASSIGN = 299,
     PLUS = 300,
     MINUS = 301,
     STAR = 302,
     SLASH = 303,
     PERCENT = 304,
     ASSIGN = 305,
     LT = 306,
     GT = 307,
     NOT = 308,
     SEMI = 309,
     COMMA = 310,
     COLON = 311,
     DOT = 312,
     LPAREN = 313,
     RPAREN = 314,
     LBRACE = 315,
     RBRACE = 316,
     LBRACKET = 317,
     RBRACKET = 318,
     UMINUS = 319,
     LOWER_THAN_ELSE = 320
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
#line 123 "build/gen/parser.h"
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

