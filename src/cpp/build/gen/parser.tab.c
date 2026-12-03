/* A Bison parser, made by GNU Bison 2.4.2.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.4.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 1



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 1 "parser/parser.y"

/* parser.y - bison grammar for the C++ subset. Builds an AST (see ast.h). */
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
static ASTNode *make_declaration(ASTNode *type, ASTNode *list, int line)
{
    ASTNode *d = make(AST_DECLARATION, "", line);
    ast_add_child(d, type);
    for (int i = 0; i < list->child_count; i++)
        ast_add_child(d, list->children[i]);
    list->child_count = 0;
    ast_free(list);
    return d;
}


/* Line 189 of yacc.c  */
#line 130 "build/gen/parser.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 1
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif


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

/* Line 214 of yacc.c  */
#line 61 "parser/parser.y"

    char *text;
    struct ASTNode *node;



/* Line 214 of yacc.c  */
#line 238 "build/gen/parser.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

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


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 263 "build/gen/parser.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int yyi)
#else
static int
YYID (yyi)
    int yyi;
#endif
{
  return yyi;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
	     && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE) + sizeof (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)				\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack_alloc, Stack, yysize);			\
	Stack = &yyptr->Stack_alloc;					\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   583

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  66
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  124
/* YYNRULES -- Number of states.  */
#define YYNSTATES  230

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   320

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     6,     9,    11,    13,    16,    19,
      21,    24,    26,    28,    30,    32,    34,    36,    38,    45,
      52,    53,    55,    57,    59,    63,    66,    71,    75,    77,
      81,    83,    87,    92,    99,   105,   109,   114,   116,   120,
     124,   125,   128,   130,   132,   135,   137,   141,   145,   151,
     159,   165,   173,   182,   190,   193,   196,   199,   203,   206,
     208,   210,   213,   214,   216,   217,   219,   220,   223,   226,
     230,   234,   239,   242,   244,   248,   250,   252,   254,   256,
     258,   260,   262,   267,   272,   278,   282,   287,   291,   295,
     299,   303,   307,   311,   315,   319,   323,   327,   331,   335,
     339,   342,   345,   348,   351,   354,   357,   360,   364,   368,
     372,   376,   380,   384,   387,   391,   393,   395,   398,   402,
     404,   409,   410,   412,   414
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      67,     0,    -1,    68,    -1,    -1,    68,    69,    -1,    73,
      -1,    77,    -1,     1,    54,    -1,     1,    61,    -1,     3,
      -1,    70,     3,    -1,    70,    -1,     4,    -1,     5,    -1,
       6,    -1,     7,    -1,    71,    -1,     8,    -1,    72,    25,
      58,    74,    59,    82,    -1,    72,    25,    58,    74,    59,
      54,    -1,    -1,     8,    -1,    75,    -1,    76,    -1,    75,
      55,    76,    -1,    72,    25,    -1,    72,    25,    62,    63,
      -1,    72,    78,    54,    -1,    79,    -1,    78,    55,    79,
      -1,    25,    -1,    25,    50,    91,    -1,    25,    62,    26,
      63,    -1,    25,    62,    26,    63,    50,    80,    -1,    25,
      62,    63,    50,    80,    -1,    60,    81,    61,    -1,    60,
      81,    55,    61,    -1,    91,    -1,    81,    55,    91,    -1,
      60,    83,    61,    -1,    -1,    83,    84,    -1,    82,    -1,
      77,    -1,    90,    54,    -1,    54,    -1,    20,    92,    54,
      -1,    21,    94,    54,    -1,     9,    58,    90,    59,    84,
      -1,     9,    58,    90,    59,    84,    10,    84,    -1,    11,
      58,    90,    59,    84,    -1,    13,    84,    11,    58,    90,
      59,    54,    -1,    12,    58,    85,    86,    54,    87,    59,
      84,    -1,    14,    58,    90,    59,    60,    88,    61,    -1,
      17,    54,    -1,    18,    54,    -1,    19,    54,    -1,    19,
      90,    54,    -1,     1,    54,    -1,    54,    -1,    77,    -1,
      90,    54,    -1,    -1,    90,    -1,    -1,    90,    -1,    -1,
      88,    89,    -1,    88,    84,    -1,    15,    26,    56,    -1,
      15,    28,    56,    -1,    15,    46,    26,    56,    -1,    16,
      56,    -1,    91,    -1,    90,    55,    91,    -1,    26,    -1,
      27,    -1,    28,    -1,    29,    -1,    23,    -1,    24,    -1,
      25,    -1,    25,    62,    90,    63,    -1,    25,    58,    96,
      59,    -1,    25,    57,    25,    58,    59,    -1,    58,    90,
      59,    -1,    58,    71,    59,    91,    -1,    91,    45,    91,
      -1,    91,    46,    91,    -1,    91,    47,    91,    -1,    91,
      48,    91,    -1,    91,    49,    91,    -1,    91,    51,    91,
      -1,    91,    52,    91,    -1,    91,    32,    91,    -1,    91,
      33,    91,    -1,    91,    30,    91,    -1,    91,    31,    91,
      -1,    91,    34,    91,    -1,    91,    35,    91,    -1,    53,
      91,    -1,    46,    91,    -1,    45,    91,    -1,    36,    91,
      -1,    37,    91,    -1,    91,    36,    -1,    91,    37,    -1,
      91,    50,    91,    -1,    91,    40,    91,    -1,    91,    41,
      91,    -1,    91,    42,    91,    -1,    91,    43,    91,    -1,
      91,    44,    91,    -1,    38,    93,    -1,    92,    38,    93,
      -1,    91,    -1,    22,    -1,    39,    95,    -1,    94,    39,
      95,    -1,    25,    -1,    25,    62,    90,    63,    -1,    -1,
      97,    -1,    91,    -1,    97,    55,    91,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   101,   101,   105,   106,   110,   111,   112,   113,   119,
     120,   124,   125,   126,   127,   128,   132,   133,   139,   147,
     157,   158,   159,   163,   164,   168,   174,   186,   191,   192,
     196,   198,   200,   202,   204,   209,   210,   214,   215,   221,
     225,   226,   230,   231,   232,   233,   234,   235,   236,   242,
     249,   255,   261,   269,   278,   279,   280,   281,   282,   286,
     287,   288,   292,   293,   297,   298,   302,   303,   304,   316,
     317,   318,   324,   330,   331,   335,   336,   337,   338,   339,
     340,   341,   342,   344,   352,   360,   361,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   389,   394,   399,   404,   409,   414,
     419,   424,   429,   438,   440,   445,   446,   450,   452,   457,
     458,   463,   464,   468,   469
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "INT", "FLOAT_KW", "CHAR_KW", "BOOL_KW",
  "STRING_KW", "VOID", "IF", "ELSE", "WHILE", "FOR", "DO", "SWITCH",
  "CASE", "DEFAULT", "BREAK", "CONTINUE", "RETURN", "COUT", "CIN", "ENDL",
  "TRUE", "FALSE", "IDENT", "INT_LIT", "FLOAT_LIT", "CHAR_LIT",
  "STRING_LIT", "EQ", "NE", "LE", "GE", "AND", "OR", "INC", "DEC", "SHL",
  "SHR", "PLUS_ASSIGN", "MINUS_ASSIGN", "STAR_ASSIGN", "SLASH_ASSIGN",
  "PERCENT_ASSIGN", "PLUS", "MINUS", "STAR", "SLASH", "PERCENT", "ASSIGN",
  "LT", "GT", "NOT", "SEMI", "COMMA", "COLON", "DOT", "LPAREN", "RPAREN",
  "LBRACE", "RBRACE", "LBRACKET", "RBRACKET", "UMINUS", "LOWER_THAN_ELSE",
  "$accept", "program", "translation_unit", "external", "int_specifiers",
  "type_name", "type_specifier", "function_definition", "params",
  "param_list", "param", "declaration", "declarator_list", "declarator",
  "init_list", "init_items", "block", "stmt_list", "statement", "for_init",
  "for_cond", "for_update", "switch_body", "case_label", "expression",
  "expr", "output_list", "output_item", "input_list", "input_item",
  "arg_list_opt", "arg_list", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    66,    67,    68,    68,    69,    69,    69,    69,    70,
      70,    71,    71,    71,    71,    71,    72,    72,    73,    73,
      74,    74,    74,    75,    75,    76,    76,    77,    78,    78,
      79,    79,    79,    79,    79,    80,    80,    81,    81,    82,
      83,    83,    84,    84,    84,    84,    84,    84,    84,    84,
      84,    84,    84,    84,    84,    84,    84,    84,    84,    85,
      85,    85,    86,    86,    87,    87,    88,    88,    88,    89,
      89,    89,    89,    90,    90,    91,    91,    91,    91,    91,
      91,    91,    91,    91,    91,    91,    91,    91,    91,    91,
      91,    91,    91,    91,    91,    91,    91,    91,    91,    91,
      91,    91,    91,    91,    91,    91,    91,    91,    91,    91,
      91,    91,    91,    92,    92,    93,    93,    94,    94,    95,
      95,    96,    96,    97,    97
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     0,     2,     1,     1,     2,     2,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     6,     6,
       0,     1,     1,     1,     3,     2,     4,     3,     1,     3,
       1,     3,     4,     6,     5,     3,     4,     1,     3,     3,
       0,     2,     1,     1,     2,     1,     3,     3,     5,     7,
       5,     7,     8,     7,     2,     2,     2,     3,     2,     1,
       1,     2,     0,     1,     0,     1,     0,     2,     2,     3,
       3,     4,     2,     1,     3,     1,     1,     1,     1,     1,
       1,     1,     4,     4,     5,     3,     4,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       2,     2,     2,     2,     2,     2,     2,     3,     3,     3,
       3,     3,     3,     2,     3,     1,     1,     2,     3,     1,
       4,     0,     1,     1,     3
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       3,     0,     0,     1,     0,     9,    12,    13,    14,    15,
      17,     4,    11,    16,     0,     5,     6,     7,     8,    10,
      30,     0,    28,     0,    20,     0,    27,     0,    79,    80,
      81,    75,    76,    77,    78,     0,     0,     0,     0,     0,
       0,    31,    17,     0,     0,    22,    23,     0,     0,    30,
      29,     0,   121,     0,   103,   104,   102,   101,   100,     0,
       0,    73,     0,     0,     0,     0,     0,     0,   105,   106,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    25,     0,     0,    32,     0,     0,   123,
       0,   122,     0,     0,     0,    85,    96,    97,    94,    95,
      98,    99,   108,   109,   110,   111,   112,    87,    88,    89,
      90,    91,   107,    92,    93,     0,    19,    40,    18,    24,
       0,     0,    34,     0,    83,     0,    82,    86,    74,    26,
       0,    33,     0,    37,    84,   124,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    45,    39,     0,
      43,    42,    41,     0,     0,    35,    58,     0,     0,     0,
       0,     0,    54,    55,    56,     0,     0,     0,     0,     0,
      44,    36,    38,     0,     0,    59,    60,    62,     0,     0,
       0,    57,   116,   115,   113,     0,    46,   119,   117,     0,
      47,     0,     0,     0,    63,    61,     0,     0,   114,     0,
     118,    48,    50,    64,     0,    66,     0,     0,     0,    65,
       0,     0,   120,    49,     0,    51,     0,     0,    53,    68,
      67,    52,     0,     0,     0,    72,    69,    70,     0,    71
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     1,     2,    11,    12,    13,   149,    15,    44,    45,
      46,   150,    21,    22,   122,   132,   151,   130,   152,   177,
     193,   208,   211,   220,   153,    61,   167,   184,   169,   188,
      90,    91
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -129
static const yytype_int16 yypact[] =
{
    -129,    11,   147,  -129,    21,  -129,  -129,  -129,  -129,  -129,
    -129,  -129,    28,  -129,    24,  -129,  -129,  -129,  -129,  -129,
     -29,    15,  -129,   435,   121,   -22,  -129,    47,  -129,  -129,
     -48,  -129,  -129,  -129,  -129,   435,   435,   435,   435,   435,
     329,   464,    25,    63,    49,    45,  -129,    67,    56,    18,
    -129,   108,   435,   435,    99,    99,    99,    99,    99,    79,
     -25,   464,   435,   435,   435,   435,   435,   435,  -129,  -129,
     435,   435,   435,   435,   435,   435,   435,   435,   435,   435,
     435,   435,   435,    81,    27,   190,    95,    89,   104,   464,
      98,   118,   -35,   435,   435,  -129,   531,   531,   -10,   -10,
     510,   487,   464,   464,   464,   464,   464,    29,    29,    99,
      99,    99,   464,   -10,   -10,   122,  -129,  -129,  -129,  -129,
      89,   435,  -129,   142,  -129,   435,  -129,    99,   464,  -129,
     224,  -129,    41,   464,  -129,   464,   148,   145,   146,   149,
     285,   152,   151,   157,   399,   168,   173,  -129,  -129,    47,
    -129,  -129,  -129,    43,   344,  -129,  -129,   435,   435,    86,
     202,   435,  -129,  -129,  -129,    87,   384,   -32,   189,   -31,
    -129,  -129,   464,    12,    40,  -129,  -129,   435,   106,   160,
      48,  -129,  -129,   464,  -129,   384,  -129,   153,  -129,   189,
    -129,   285,   285,   165,   167,  -129,   435,   166,  -129,   435,
    -129,   210,  -129,   435,    61,  -129,   -15,   285,   175,   167,
     185,   163,  -129,  -129,   285,  -129,   -21,   184,  -129,  -129,
    -129,  -129,   198,   199,   220,  -129,  -129,  -129,   200,  -129
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -129,  -129,  -129,  -129,  -129,   217,     0,  -129,  -129,  -129,
     174,    -1,  -129,   231,   143,  -129,   178,  -129,  -128,  -129,
    -129,  -129,  -129,  -129,   -40,   -20,  -129,    80,  -129,    75,
    -129,  -129
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -22
static const yytype_int16 yytable[] =
{
      60,    16,    14,    41,    47,   222,   185,   223,   189,    51,
      52,     3,   160,    92,    53,    54,    55,    56,    57,    58,
      94,    23,   186,   190,    43,   224,    68,    69,   126,    24,
      94,    19,    89,    25,    95,    75,    76,    77,    78,    79,
      94,    48,    96,    97,    98,    99,   100,   101,   212,    20,
     102,   103,   104,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   201,   202,    68,    69,    94,    23,    26,
      27,   191,    49,   127,   128,    17,    77,    78,    79,   213,
      25,   116,    18,   219,   -21,    43,   221,   117,    83,     5,
       6,     7,     8,     9,    10,    94,   154,   170,    94,   192,
      85,   133,   155,    94,   165,   135,    87,   197,    84,    28,
      29,    30,    31,    32,    33,    34,    94,   173,   174,   178,
     210,   180,    35,    36,     5,     6,     7,     8,     9,    42,
      86,    37,    38,    88,   172,    68,    69,   194,    93,    39,
     175,   181,    94,   115,    40,   120,   183,    -2,     4,   121,
       5,     6,     7,     8,     9,    10,   204,   124,   176,   206,
     195,    94,   123,   209,   136,   183,     5,     6,     7,     8,
       9,    10,   137,   125,   138,   139,   140,   141,   216,   217,
     142,   143,   144,   145,   146,   129,    28,    29,    30,    31,
      32,    33,    34,     5,     6,     7,     8,     9,    10,    35,
      36,   134,   156,   157,   158,   162,   166,   159,    37,    38,
     161,   163,   168,   179,   187,   199,    39,   147,   196,   203,
     207,    40,    94,   117,   218,   136,   205,     5,     6,     7,
       8,     9,    10,   137,   214,   138,   139,   140,   141,   215,
     225,   142,   143,   144,   145,   146,   228,    28,    29,    30,
      31,    32,    33,    34,   226,   227,   229,    59,    50,   119,
      35,    36,   118,   131,   200,   198,     0,     0,     0,    37,
      38,     0,     0,     0,     0,     0,     0,    39,   147,     0,
       0,     0,    40,     0,   117,   148,   136,     0,     5,     6,
       7,     8,     9,    10,   137,     0,   138,   139,   140,   141,
       0,     0,   142,   143,   144,   145,   146,     0,    28,    29,
      30,    31,    32,    33,    34,     0,     0,     0,     0,     0,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     0,
      37,    38,     5,     6,     7,     8,     9,     0,    39,   147,
       0,     0,     0,    40,     0,   117,     0,     0,     0,     0,
       0,     0,    28,    29,    30,    31,    32,    33,    34,     0,
       0,     0,     0,     0,     0,    35,    36,    28,    29,    30,
      31,    32,    33,    34,    37,    38,     0,     0,     0,     0,
      35,    36,    39,     0,     0,     0,     0,    40,     0,    37,
      38,     0,     0,     0,     0,     0,     0,    39,     0,     0,
       0,     0,    40,     0,     0,   171,   182,    28,    29,    30,
      31,    32,    33,    34,     0,     0,     0,     0,     0,     0,
      35,    36,    28,    29,    30,    31,    32,    33,    34,    37,
      38,     0,     0,     0,     0,    35,    36,    39,     0,     0,
       0,     0,    40,     0,    37,    38,     0,     0,     0,     0,
       0,     0,    39,   164,     0,     0,     0,    40,    28,    29,
      30,    31,    32,    33,    34,     0,     0,     0,     0,     0,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     0,
      37,    38,     0,     0,     0,     0,     0,     0,    39,     0,
       0,     0,     0,    40,    62,    63,    64,    65,    66,    67,
      68,    69,     0,     0,    70,    71,    72,    73,    74,    75,
      76,    77,    78,    79,    80,    81,    82,    62,    63,    64,
      65,    66,     0,    68,    69,     0,     0,     0,     0,     0,
       0,     0,    75,    76,    77,    78,    79,     0,    81,    82,
      62,    63,    64,    65,     0,     0,    68,    69,     0,     0,
       0,     0,     0,     0,     0,    75,    76,    77,    78,    79,
       0,    81,    82,    64,    65,     0,     0,    68,    69,     0,
       0,     0,     0,     0,     0,     0,    75,    76,    77,    78,
      79,     0,    81,    82
};

static const yytype_int16 yycheck[] =
{
      40,     2,     2,    23,    26,    26,    38,    28,    39,    57,
      58,     0,   140,    53,    62,    35,    36,    37,    38,    39,
      55,    50,    54,    54,    24,    46,    36,    37,    63,    58,
      55,     3,    52,    62,    59,    45,    46,    47,    48,    49,
      55,    63,    62,    63,    64,    65,    66,    67,    63,    25,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,    82,   191,   192,    36,    37,    55,    50,    54,
      55,    59,    25,    93,    94,    54,    47,    48,    49,   207,
      62,    54,    61,   211,    59,    85,   214,    60,    25,     3,
       4,     5,     6,     7,     8,    55,    55,    54,    55,    59,
      55,   121,    61,    55,   144,   125,    50,    59,    59,    23,
      24,    25,    26,    27,    28,    29,    55,   157,   158,   159,
      59,   161,    36,    37,     3,     4,     5,     6,     7,     8,
      63,    45,    46,    25,   154,    36,    37,   177,    59,    53,
      54,    54,    55,    62,    58,    50,   166,     0,     1,    60,
       3,     4,     5,     6,     7,     8,   196,    59,   159,   199,
      54,    55,    58,   203,     1,   185,     3,     4,     5,     6,
       7,     8,     9,    55,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    63,    23,    24,    25,    26,
      27,    28,    29,     3,     4,     5,     6,     7,     8,    36,
      37,    59,    54,    58,    58,    54,    38,    58,    45,    46,
      58,    54,    39,    11,    25,    62,    53,    54,    58,    54,
      10,    58,    55,    60,    61,     1,    60,     3,     4,     5,
       6,     7,     8,     9,    59,    11,    12,    13,    14,    54,
      56,    17,    18,    19,    20,    21,    26,    23,    24,    25,
      26,    27,    28,    29,    56,    56,    56,    40,    27,    85,
      36,    37,    84,   120,   189,   185,    -1,    -1,    -1,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    53,    54,    -1,
      -1,    -1,    58,    -1,    60,    61,     1,    -1,     3,     4,
       5,     6,     7,     8,     9,    -1,    11,    12,    13,    14,
      -1,    -1,    17,    18,    19,    20,    21,    -1,    23,    24,
      25,    26,    27,    28,    29,    -1,    -1,    -1,    -1,    -1,
      -1,    36,    37,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      45,    46,     3,     4,     5,     6,     7,    -1,    53,    54,
      -1,    -1,    -1,    58,    -1,    60,    -1,    -1,    -1,    -1,
      -1,    -1,    23,    24,    25,    26,    27,    28,    29,    -1,
      -1,    -1,    -1,    -1,    -1,    36,    37,    23,    24,    25,
      26,    27,    28,    29,    45,    46,    -1,    -1,    -1,    -1,
      36,    37,    53,    -1,    -1,    -1,    -1,    58,    -1,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    53,    -1,    -1,
      -1,    -1,    58,    -1,    -1,    61,    22,    23,    24,    25,
      26,    27,    28,    29,    -1,    -1,    -1,    -1,    -1,    -1,
      36,    37,    23,    24,    25,    26,    27,    28,    29,    45,
      46,    -1,    -1,    -1,    -1,    36,    37,    53,    -1,    -1,
      -1,    -1,    58,    -1,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    53,    54,    -1,    -1,    -1,    58,    23,    24,
      25,    26,    27,    28,    29,    -1,    -1,    -1,    -1,    -1,
      -1,    36,    37,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    53,    -1,
      -1,    -1,    -1,    58,    30,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    30,    31,    32,
      33,    34,    -1,    36,    37,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    45,    46,    47,    48,    49,    -1,    51,    52,
      30,    31,    32,    33,    -1,    -1,    36,    37,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    45,    46,    47,    48,    49,
      -1,    51,    52,    32,    33,    -1,    -1,    36,    37,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    45,    46,    47,    48,
      49,    -1,    51,    52
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    67,    68,     0,     1,     3,     4,     5,     6,     7,
       8,    69,    70,    71,    72,    73,    77,    54,    61,     3,
      25,    78,    79,    50,    58,    62,    54,    55,    23,    24,
      25,    26,    27,    28,    29,    36,    37,    45,    46,    53,
      58,    91,     8,    72,    74,    75,    76,    26,    63,    25,
      79,    57,    58,    62,    91,    91,    91,    91,    91,    71,
      90,    91,    30,    31,    32,    33,    34,    35,    36,    37,
      40,    41,    42,    43,    44,    45,    46,    47,    48,    49,
      50,    51,    52,    25,    59,    55,    63,    50,    25,    91,
      96,    97,    90,    59,    55,    59,    91,    91,    91,    91,
      91,    91,    91,    91,    91,    91,    91,    91,    91,    91,
      91,    91,    91,    91,    91,    62,    54,    60,    82,    76,
      50,    60,    80,    58,    59,    55,    63,    91,    91,    63,
      83,    80,    81,    91,    59,    91,     1,     9,    11,    12,
      13,    14,    17,    18,    19,    20,    21,    54,    61,    72,
      77,    82,    84,    90,    55,    61,    54,    58,    58,    58,
      84,    58,    54,    54,    54,    90,    38,    92,    39,    94,
      54,    61,    91,    90,    90,    54,    77,    85,    90,    11,
      90,    54,    22,    91,    93,    38,    54,    25,    95,    39,
      54,    59,    59,    86,    90,    54,    58,    59,    93,    62,
      95,    84,    84,    54,    90,    60,    90,    10,    87,    90,
      59,    88,    63,    84,    59,    54,    15,    16,    61,    84,
      89,    84,    26,    28,    46,    56,    56,    56,    26,    56
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  However,
   YYFAIL appears to be in use.  Nevertheless, it is formally deprecated
   in Bison 2.4.2's NEWS entry, where a plan to phase it out is
   discussed.  */

#define YYFAIL		goto yyerrlab
#if defined YYFAIL
  /* This is here to suppress warnings from the GCC cpp's
     -Wunused-macros.  Normally we don't worry about that warning, but
     some users do, and we want to make it easy for users to remove
     YYFAIL uses, which will produce warnings from Bison 2.5.  */
#endif

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value, Location); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep, yylocationp)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
    YYLTYPE const * const yylocationp;
#endif
{
  if (!yyvaluep)
    return;
  YYUSE (yylocationp);
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep, yylocationp)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
    YYLTYPE const * const yylocationp;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  YY_LOCATION_PRINT (yyoutput, *yylocationp);
  YYFPRINTF (yyoutput, ": ");
  yy_symbol_value_print (yyoutput, yytype, yyvaluep, yylocationp);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
#else
static void
yy_stack_print (yybottom, yytop)
    yytype_int16 *yybottom;
    yytype_int16 *yytop;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, YYLTYPE *yylsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yylsp, yyrule)
    YYSTYPE *yyvsp;
    YYLTYPE *yylsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       , &(yylsp[(yyi + 1) - (yynrhs)])		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, yylsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
#else
static void
yydestruct (yymsg, yytype, yyvaluep, yylocationp)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
    YYLTYPE *yylocationp;
#endif
{
  YYUSE (yyvaluep);
  YYUSE (yylocationp);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}

/* Prevent warnings from -Wmissing-prototypes.  */
#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Location data for the lookahead symbol.  */
YYLTYPE yylloc;

/* Number of syntax errors so far.  */
int yynerrs;



/*-------------------------.
| yyparse or yypush_parse.  |
`-------------------------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{


    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       `yyss': related to states.
       `yyvs': related to semantic values.
       `yyls': related to locations.

       Refer to the stacks thru separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    /* The location stack.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls;
    YYLTYPE *yylsp;

    /* The locations where the error started and ended.  */
    YYLTYPE yyerror_range[2];

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
  yyls = yylsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */
  yyssp = yyss;
  yyvsp = yyvs;
  yylsp = yyls;

#if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  /* Initialize the default location before parsing starts.  */
  yylloc.first_line   = yylloc.last_line   = 1;
  yylloc.first_column = yylloc.last_column = 1;
#endif

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;
	YYLTYPE *yyls1 = yyls;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yyls1, yysize * sizeof (*yylsp),
		    &yystacksize);

	yyls = yyls1;
	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss_alloc, yyss);
	YYSTACK_RELOCATE (yyvs_alloc, yyvs);
	YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;
  *++yylsp = yylloc;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location.  */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:

/* Line 1464 of yacc.c  */
#line 101 "parser/parser.y"
    { ast_root = (yyvsp[(1) - (1)].node); ;}
    break;

  case 3:

/* Line 1464 of yacc.c  */
#line 105 "parser/parser.y"
    { (yyval.node) = make(AST_PROGRAM, "Program", 1); ;}
    break;

  case 4:

/* Line 1464 of yacc.c  */
#line 106 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ast_add_child((yyval.node), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 7:

/* Line 1464 of yacc.c  */
#line 112 "parser/parser.y"
    { yyerrok; (yyval.node) = make(AST_EMPTY, "", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 8:

/* Line 1464 of yacc.c  */
#line 113 "parser/parser.y"
    { yyerrok; (yyval.node) = make(AST_EMPTY, "", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 9:

/* Line 1464 of yacc.c  */
#line 119 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "int", (yylsp[(1) - (1)]).first_line); (yyval.node)->dtype = TY_INT; ;}
    break;

  case 10:

/* Line 1464 of yacc.c  */
#line 120 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ;}
    break;

  case 12:

/* Line 1464 of yacc.c  */
#line 125 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "float", (yylsp[(1) - (1)]).first_line); (yyval.node)->dtype = TY_FLOAT; ;}
    break;

  case 13:

/* Line 1464 of yacc.c  */
#line 126 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "char", (yylsp[(1) - (1)]).first_line);  (yyval.node)->dtype = TY_CHAR; ;}
    break;

  case 14:

/* Line 1464 of yacc.c  */
#line 127 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "bool", (yylsp[(1) - (1)]).first_line);  (yyval.node)->dtype = TY_BOOL; ;}
    break;

  case 15:

/* Line 1464 of yacc.c  */
#line 128 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "string", (yylsp[(1) - (1)]).first_line); (yyval.node)->dtype = TY_STRING; ;}
    break;

  case 17:

/* Line 1464 of yacc.c  */
#line 133 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "void", (yylsp[(1) - (1)]).first_line); (yyval.node)->dtype = TY_VOID; ;}
    break;

  case 18:

/* Line 1464 of yacc.c  */
#line 140 "parser/parser.y"
    {
          (yyval.node) = make(AST_FUNCTION, (yyvsp[(2) - (6)].text), (yylsp[(2) - (6)]).first_line);
          (yyval.node)->dtype = (yyvsp[(1) - (6)].node)->dtype;
          ast_add_child((yyval.node), (yyvsp[(1) - (6)].node));
          ast_add_child((yyval.node), (yyvsp[(4) - (6)].node));
          ast_add_child((yyval.node), (yyvsp[(6) - (6)].node));
      ;}
    break;

  case 19:

/* Line 1464 of yacc.c  */
#line 148 "parser/parser.y"
    {
          (yyval.node) = make(AST_FUNCTION, (yyvsp[(2) - (6)].text), (yylsp[(2) - (6)]).first_line);     /* prototype: no body */
          (yyval.node)->dtype = (yyvsp[(1) - (6)].node)->dtype;
          ast_add_child((yyval.node), (yyvsp[(1) - (6)].node));
          ast_add_child((yyval.node), (yyvsp[(4) - (6)].node));
      ;}
    break;

  case 20:

/* Line 1464 of yacc.c  */
#line 157 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Parameters", (yyloc).first_line); ;}
    break;

  case 21:

/* Line 1464 of yacc.c  */
#line 158 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Parameters", (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 23:

/* Line 1464 of yacc.c  */
#line 163 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Parameters", (yylsp[(1) - (1)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (1)].node)); ;}
    break;

  case 24:

/* Line 1464 of yacc.c  */
#line 164 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 25:

/* Line 1464 of yacc.c  */
#line 169 "parser/parser.y"
    {
          (yyval.node) = make(AST_PARAM, (yyvsp[(2) - (2)].text), (yylsp[(2) - (2)]).first_line);
          (yyval.node)->dtype = (yyvsp[(1) - (2)].node)->dtype;
          ast_add_child((yyval.node), (yyvsp[(1) - (2)].node));
      ;}
    break;

  case 26:

/* Line 1464 of yacc.c  */
#line 175 "parser/parser.y"
    {
          (yyval.node) = make(AST_PARAM, (yyvsp[(2) - (4)].text), (yylsp[(2) - (4)]).first_line);
          (yyval.node)->dtype = (yyvsp[(1) - (4)].node)->dtype;
          (yyval.node)->is_array = 1;
          ast_add_child((yyval.node), (yyvsp[(1) - (4)].node));
      ;}
    break;

  case 27:

/* Line 1464 of yacc.c  */
#line 187 "parser/parser.y"
    { (yyval.node) = make_declaration((yyvsp[(1) - (3)].node), (yyvsp[(2) - (3)].node), (yylsp[(1) - (3)]).first_line); ;}
    break;

  case 28:

/* Line 1464 of yacc.c  */
#line 191 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Declarators", (yylsp[(1) - (1)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (1)].node)); ;}
    break;

  case 29:

/* Line 1464 of yacc.c  */
#line 192 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 30:

/* Line 1464 of yacc.c  */
#line 197 "parser/parser.y"
    { (yyval.node) = make(AST_VARIABLE, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 31:

/* Line 1464 of yacc.c  */
#line 199 "parser/parser.y"
    { (yyval.node) = make(AST_VARIABLE, (yyvsp[(1) - (3)].text), (yylsp[(1) - (3)]).first_line); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 32:

/* Line 1464 of yacc.c  */
#line 201 "parser/parser.y"
    { (yyval.node) = make(AST_ARRAY_DECL, (yyvsp[(1) - (4)].text), (yylsp[(1) - (4)]).first_line); (yyval.node)->aux = atoi((yyvsp[(3) - (4)].text)); ;}
    break;

  case 33:

/* Line 1464 of yacc.c  */
#line 203 "parser/parser.y"
    { (yyval.node) = make(AST_ARRAY_DECL, (yyvsp[(1) - (6)].text), (yylsp[(1) - (6)]).first_line); (yyval.node)->aux = atoi((yyvsp[(3) - (6)].text)); ast_add_child((yyval.node), (yyvsp[(6) - (6)].node)); ;}
    break;

  case 34:

/* Line 1464 of yacc.c  */
#line 205 "parser/parser.y"
    { (yyval.node) = make(AST_ARRAY_DECL, (yyvsp[(1) - (5)].text), (yylsp[(1) - (5)]).first_line); (yyval.node)->aux = 0; ast_add_child((yyval.node), (yyvsp[(5) - (5)].node)); ;}
    break;

  case 35:

/* Line 1464 of yacc.c  */
#line 209 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 36:

/* Line 1464 of yacc.c  */
#line 210 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (4)].node); ;}
    break;

  case 37:

/* Line 1464 of yacc.c  */
#line 214 "parser/parser.y"
    { (yyval.node) = make(AST_INIT_LIST, "", (yylsp[(1) - (1)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (1)].node)); ;}
    break;

  case 38:

/* Line 1464 of yacc.c  */
#line 215 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 39:

/* Line 1464 of yacc.c  */
#line 221 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 40:

/* Line 1464 of yacc.c  */
#line 225 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Block", (yyloc).first_line); ;}
    break;

  case 41:

/* Line 1464 of yacc.c  */
#line 226 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ast_add_child((yyval.node), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 44:

/* Line 1464 of yacc.c  */
#line 232 "parser/parser.y"
    { (yyval.node) = make(AST_EXPR_STMT, "", (yylsp[(1) - (2)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (2)].node)); ;}
    break;

  case 45:

/* Line 1464 of yacc.c  */
#line 233 "parser/parser.y"
    { (yyval.node) = make(AST_EMPTY, "", (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 46:

/* Line 1464 of yacc.c  */
#line 234 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 47:

/* Line 1464 of yacc.c  */
#line 235 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 48:

/* Line 1464 of yacc.c  */
#line 237 "parser/parser.y"
    {
          (yyval.node) = make(AST_IF, "if", (yylsp[(1) - (5)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (5)].node));
          ast_add_child((yyval.node), (yyvsp[(5) - (5)].node));
      ;}
    break;

  case 49:

/* Line 1464 of yacc.c  */
#line 243 "parser/parser.y"
    {
          (yyval.node) = make(AST_IF, "if-else", (yylsp[(1) - (7)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (7)].node));
          ast_add_child((yyval.node), (yyvsp[(5) - (7)].node));
          ast_add_child((yyval.node), (yyvsp[(7) - (7)].node));
      ;}
    break;

  case 50:

/* Line 1464 of yacc.c  */
#line 250 "parser/parser.y"
    {
          (yyval.node) = make(AST_WHILE, "while", (yylsp[(1) - (5)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (5)].node));
          ast_add_child((yyval.node), (yyvsp[(5) - (5)].node));
      ;}
    break;

  case 51:

/* Line 1464 of yacc.c  */
#line 256 "parser/parser.y"
    {
          (yyval.node) = make(AST_DO_WHILE, "do-while", (yylsp[(1) - (7)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(2) - (7)].node));
          ast_add_child((yyval.node), (yyvsp[(5) - (7)].node));
      ;}
    break;

  case 52:

/* Line 1464 of yacc.c  */
#line 262 "parser/parser.y"
    {
          (yyval.node) = make(AST_FOR, "for", (yylsp[(1) - (8)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (8)].node));
          ast_add_child((yyval.node), (yyvsp[(4) - (8)].node));
          ast_add_child((yyval.node), (yyvsp[(6) - (8)].node));
          ast_add_child((yyval.node), (yyvsp[(8) - (8)].node));
      ;}
    break;

  case 53:

/* Line 1464 of yacc.c  */
#line 270 "parser/parser.y"
    {
          (yyval.node) = make(AST_SWITCH, "switch", (yylsp[(1) - (7)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (7)].node));
          for (int i = 0; i < (yyvsp[(6) - (7)].node)->child_count; i++)
              ast_add_child((yyval.node), (yyvsp[(6) - (7)].node)->children[i]);
          (yyvsp[(6) - (7)].node)->child_count = 0;
          ast_free((yyvsp[(6) - (7)].node));
      ;}
    break;

  case 54:

/* Line 1464 of yacc.c  */
#line 278 "parser/parser.y"
    { (yyval.node) = make(AST_BREAK, "break", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 55:

/* Line 1464 of yacc.c  */
#line 279 "parser/parser.y"
    { (yyval.node) = make(AST_CONTINUE, "continue", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 56:

/* Line 1464 of yacc.c  */
#line 280 "parser/parser.y"
    { (yyval.node) = make(AST_RETURN, "return", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 57:

/* Line 1464 of yacc.c  */
#line 281 "parser/parser.y"
    { (yyval.node) = make(AST_RETURN, "return", (yylsp[(1) - (3)]).first_line); ast_add_child((yyval.node), (yyvsp[(2) - (3)].node)); ;}
    break;

  case 58:

/* Line 1464 of yacc.c  */
#line 282 "parser/parser.y"
    { yyerrok; (yyval.node) = make(AST_EMPTY, "", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 59:

/* Line 1464 of yacc.c  */
#line 286 "parser/parser.y"
    { (yyval.node) = make(AST_EMPTY, "", (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 61:

/* Line 1464 of yacc.c  */
#line 288 "parser/parser.y"
    { (yyval.node) = make(AST_EXPR_STMT, "", (yylsp[(1) - (2)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (2)].node)); ;}
    break;

  case 62:

/* Line 1464 of yacc.c  */
#line 292 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, "1", (yyloc).first_line); (yyval.node)->aux = 1; ;}
    break;

  case 64:

/* Line 1464 of yacc.c  */
#line 297 "parser/parser.y"
    { (yyval.node) = make(AST_EMPTY, "", (yyloc).first_line); ;}
    break;

  case 66:

/* Line 1464 of yacc.c  */
#line 302 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Cases", (yyloc).first_line); ;}
    break;

  case 67:

/* Line 1464 of yacc.c  */
#line 303 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ast_add_child((yyval.node), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 68:

/* Line 1464 of yacc.c  */
#line 305 "parser/parser.y"
    {
          if ((yyvsp[(1) - (2)].node)->child_count == 0) {
              yyerror("statement before the first case label");
              YYERROR;
          }
          (yyval.node) = (yyvsp[(1) - (2)].node);
          ast_add_child((yyval.node)->children[(yyval.node)->child_count - 1], (yyvsp[(2) - (2)].node));
      ;}
    break;

  case 69:

/* Line 1464 of yacc.c  */
#line 316 "parser/parser.y"
    { (yyval.node) = make(AST_CASE, (yyvsp[(2) - (3)].text), (yylsp[(1) - (3)]).first_line); ;}
    break;

  case 70:

/* Line 1464 of yacc.c  */
#line 317 "parser/parser.y"
    { (yyval.node) = make(AST_CASE, (yyvsp[(2) - (3)].text), (yylsp[(1) - (3)]).first_line); ;}
    break;

  case 71:

/* Line 1464 of yacc.c  */
#line 319 "parser/parser.y"
    {
          char buf[40];
          snprintf(buf, sizeof buf, "-%s", (yyvsp[(3) - (4)].text));
          (yyval.node) = make(AST_CASE, buf, (yylsp[(1) - (4)]).first_line);
      ;}
    break;

  case 72:

/* Line 1464 of yacc.c  */
#line 324 "parser/parser.y"
    { (yyval.node) = make(AST_DEFAULT, "default", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 74:

/* Line 1464 of yacc.c  */
#line 331 "parser/parser.y"
    { (yyval.node) = bin(",", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 75:

/* Line 1464 of yacc.c  */
#line 335 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 76:

/* Line 1464 of yacc.c  */
#line 336 "parser/parser.y"
    { (yyval.node) = make(AST_FLOAT, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 77:

/* Line 1464 of yacc.c  */
#line 337 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); (yyval.node)->aux = 2; ;}
    break;

  case 78:

/* Line 1464 of yacc.c  */
#line 338 "parser/parser.y"
    { (yyval.node) = make(AST_STRING, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 79:

/* Line 1464 of yacc.c  */
#line 339 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, "1", (yylsp[(1) - (1)]).first_line); (yyval.node)->aux = 1; ;}
    break;

  case 80:

/* Line 1464 of yacc.c  */
#line 340 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, "0", (yylsp[(1) - (1)]).first_line); (yyval.node)->aux = 1; ;}
    break;

  case 81:

/* Line 1464 of yacc.c  */
#line 341 "parser/parser.y"
    { (yyval.node) = make(AST_IDENTIFIER, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 82:

/* Line 1464 of yacc.c  */
#line 343 "parser/parser.y"
    { (yyval.node) = make(AST_ARRAY_ACCESS, (yyvsp[(1) - (4)].text), (yylsp[(1) - (4)]).first_line); ast_add_child((yyval.node), (yyvsp[(3) - (4)].node)); ;}
    break;

  case 83:

/* Line 1464 of yacc.c  */
#line 345 "parser/parser.y"
    {
          (yyval.node) = make(AST_CALL, (yyvsp[(1) - (4)].text), (yylsp[(1) - (4)]).first_line);
          for (int i = 0; i < (yyvsp[(3) - (4)].node)->child_count; i++)
              ast_add_child((yyval.node), (yyvsp[(3) - (4)].node)->children[i]);
          (yyvsp[(3) - (4)].node)->child_count = 0;
          ast_free((yyvsp[(3) - (4)].node));
      ;}
    break;

  case 84:

/* Line 1464 of yacc.c  */
#line 353 "parser/parser.y"
    {
          if (strcmp((yyvsp[(3) - (5)].text), "length") != 0 && strcmp((yyvsp[(3) - (5)].text), "size") != 0) {
              yyerror("only .length() and .size() are supported on a string");
              YYERROR;
          }
          (yyval.node) = make(AST_LENGTH, (yyvsp[(1) - (5)].text), (yylsp[(1) - (5)]).first_line);
      ;}
    break;

  case 85:

/* Line 1464 of yacc.c  */
#line 360 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 86:

/* Line 1464 of yacc.c  */
#line 362 "parser/parser.y"
    {
          (yyval.node) = make(AST_CAST, (yyvsp[(2) - (4)].node)->value, (yylsp[(1) - (4)]).first_line);
          (yyval.node)->dtype = (yyvsp[(2) - (4)].node)->dtype;
          ast_add_child((yyval.node), (yyvsp[(4) - (4)].node));
          ast_free((yyvsp[(2) - (4)].node));
      ;}
    break;

  case 87:

/* Line 1464 of yacc.c  */
#line 368 "parser/parser.y"
    { (yyval.node) = bin("+",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 88:

/* Line 1464 of yacc.c  */
#line 369 "parser/parser.y"
    { (yyval.node) = bin("-",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 89:

/* Line 1464 of yacc.c  */
#line 370 "parser/parser.y"
    { (yyval.node) = bin("*",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 90:

/* Line 1464 of yacc.c  */
#line 371 "parser/parser.y"
    { (yyval.node) = bin("/",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 91:

/* Line 1464 of yacc.c  */
#line 372 "parser/parser.y"
    { (yyval.node) = bin("%",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 92:

/* Line 1464 of yacc.c  */
#line 373 "parser/parser.y"
    { (yyval.node) = bin("<",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 93:

/* Line 1464 of yacc.c  */
#line 374 "parser/parser.y"
    { (yyval.node) = bin(">",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 94:

/* Line 1464 of yacc.c  */
#line 375 "parser/parser.y"
    { (yyval.node) = bin("<=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 95:

/* Line 1464 of yacc.c  */
#line 376 "parser/parser.y"
    { (yyval.node) = bin(">=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 96:

/* Line 1464 of yacc.c  */
#line 377 "parser/parser.y"
    { (yyval.node) = bin("==", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 97:

/* Line 1464 of yacc.c  */
#line 378 "parser/parser.y"
    { (yyval.node) = bin("!=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 98:

/* Line 1464 of yacc.c  */
#line 379 "parser/parser.y"
    { (yyval.node) = bin("&&", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 99:

/* Line 1464 of yacc.c  */
#line 380 "parser/parser.y"
    { (yyval.node) = bin("||", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 100:

/* Line 1464 of yacc.c  */
#line 381 "parser/parser.y"
    { (yyval.node) = un("!", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 101:

/* Line 1464 of yacc.c  */
#line 382 "parser/parser.y"
    { (yyval.node) = un("-", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 102:

/* Line 1464 of yacc.c  */
#line 383 "parser/parser.y"
    { (yyval.node) = un("+", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 103:

/* Line 1464 of yacc.c  */
#line 385 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(2) - (2)].node))) { yyerror("operand of ++ must be a variable or array element"); YYERROR; }
          (yyval.node) = un("pre++", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line);
      ;}
    break;

  case 104:

/* Line 1464 of yacc.c  */
#line 390 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(2) - (2)].node))) { yyerror("operand of -- must be a variable or array element"); YYERROR; }
          (yyval.node) = un("pre--", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line);
      ;}
    break;

  case 105:

/* Line 1464 of yacc.c  */
#line 395 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (2)].node))) { yyerror("operand of ++ must be a variable or array element"); YYERROR; }
          (yyval.node) = un("post++", (yyvsp[(1) - (2)].node), (yylsp[(2) - (2)]).first_line);
      ;}
    break;

  case 106:

/* Line 1464 of yacc.c  */
#line 400 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (2)].node))) { yyerror("operand of -- must be a variable or array element"); YYERROR; }
          (yyval.node) = un("post--", (yyvsp[(1) - (2)].node), (yylsp[(2) - (2)]).first_line);
      ;}
    break;

  case 107:

/* Line 1464 of yacc.c  */
#line 405 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 108:

/* Line 1464 of yacc.c  */
#line 410 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '+=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("+=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 109:

/* Line 1464 of yacc.c  */
#line 415 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '-=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("-=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 110:

/* Line 1464 of yacc.c  */
#line 420 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '*=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("*=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 111:

/* Line 1464 of yacc.c  */
#line 425 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '/=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("/=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 112:

/* Line 1464 of yacc.c  */
#line 430 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '%=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("%=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 113:

/* Line 1464 of yacc.c  */
#line 439 "parser/parser.y"
    { (yyval.node) = make(AST_OUTPUT, "cout", (yylsp[(1) - (2)]).first_line); ast_add_child((yyval.node), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 114:

/* Line 1464 of yacc.c  */
#line 441 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 116:

/* Line 1464 of yacc.c  */
#line 446 "parser/parser.y"
    { (yyval.node) = make(AST_STRING, "\n", (yylsp[(1) - (1)]).first_line); (yyval.node)->aux = 1; ;}
    break;

  case 117:

/* Line 1464 of yacc.c  */
#line 451 "parser/parser.y"
    { (yyval.node) = make(AST_INPUT, "cin", (yylsp[(1) - (2)]).first_line); ast_add_child((yyval.node), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 118:

/* Line 1464 of yacc.c  */
#line 453 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 119:

/* Line 1464 of yacc.c  */
#line 457 "parser/parser.y"
    { (yyval.node) = make(AST_IDENTIFIER, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 120:

/* Line 1464 of yacc.c  */
#line 459 "parser/parser.y"
    { (yyval.node) = make(AST_ARRAY_ACCESS, (yyvsp[(1) - (4)].text), (yylsp[(1) - (4)]).first_line); ast_add_child((yyval.node), (yyvsp[(3) - (4)].node)); ;}
    break;

  case 121:

/* Line 1464 of yacc.c  */
#line 463 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Arguments", (yyloc).first_line); ;}
    break;

  case 123:

/* Line 1464 of yacc.c  */
#line 468 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Arguments", (yylsp[(1) - (1)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (1)].node)); ;}
    break;

  case 124:

/* Line 1464 of yacc.c  */
#line 469 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;



/* Line 1464 of yacc.c  */
#line 2668 "build/gen/parser.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }

  yyerror_range[0] = yylloc;

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval, &yylloc);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  yyerror_range[0] = yylsp[1-yylen];
  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;

      yyerror_range[0] = *yylsp;
      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;

  yyerror_range[1] = yylloc;
  /* Using YYLLOC is tempting, but would change the location of
     the lookahead.  YYLOC is available though.  */
  YYLLOC_DEFAULT (yyloc, (yyerror_range - 1), 2);
  *++yylsp = yyloc;

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#if !defined(yyoverflow) || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval, &yylloc);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}



/* Line 1684 of yacc.c  */
#line 472 "parser/parser.y"


void yyerror(const char *message)
{
    syntax_error_count++;
    fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, message);
}

