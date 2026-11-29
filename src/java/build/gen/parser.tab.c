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


/* Line 189 of yacc.c  */
#line 140 "build/gen/parser.tab.c"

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

/* Line 214 of yacc.c  */
#line 71 "parser/parser.y"

    char *text;
    struct ASTNode *node;
    int ival;



/* Line 214 of yacc.c  */
#line 253 "build/gen/parser.tab.c"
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
#line 278 "build/gen/parser.tab.c"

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
#define YYFINAL  5
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   687

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  70
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  128
/* YYNRULES -- Number of states.  */
#define YYNSTATES  249

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   324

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
      65,    66,    67,    68,    69
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     7,    14,    15,    18,    20,    22,
      25,    26,    29,    31,    33,    35,    37,    39,    44,    52,
      54,    56,    58,    60,    62,    64,    68,    70,    71,    73,
      75,    79,    82,    87,    91,    96,    98,   102,   104,   108,
     112,   116,   122,   128,   132,   137,   139,   143,   147,   148,
     151,   153,   155,   158,   160,   165,   171,   177,   183,   191,
     197,   205,   214,   223,   231,   234,   237,   240,   244,   247,
     249,   251,   254,   255,   257,   258,   260,   261,   264,   267,
     271,   275,   280,   283,   285,   289,   291,   293,   295,   297,
     299,   301,   303,   308,   313,   320,   324,   330,   334,   339,
     343,   347,   351,   355,   359,   363,   367,   371,   375,   379,
     383,   387,   391,   394,   397,   400,   403,   406,   409,   412,
     416,   420,   424,   428,   432,   436,   437,   439,   441
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      71,     0,    -1,    72,    -1,    73,    -1,    76,     8,    31,
      64,    74,    65,    -1,    -1,    74,    75,    -1,    78,    -1,
      79,    -1,     1,    58,    -1,    -1,    76,    77,    -1,     3,
      -1,     4,    -1,     5,    -1,     6,    -1,     7,    -1,    76,
      81,    86,    58,    -1,    76,    81,    31,    62,    82,    63,
      90,    -1,    11,    -1,    12,    -1,    13,    -1,    14,    -1,
      15,    -1,    80,    -1,    80,    66,    67,    -1,    10,    -1,
      -1,    83,    -1,    84,    -1,    83,    59,    84,    -1,    81,
      31,    -1,    81,    31,    66,    67,    -1,    81,    86,    58,
      -1,     7,    81,    86,    58,    -1,    87,    -1,    86,    59,
      87,    -1,    31,    -1,    31,    54,    99,    -1,    31,    54,
      88,    -1,    31,    66,    67,    -1,    31,    66,    67,    54,
      99,    -1,    31,    66,    67,    54,    88,    -1,    64,    89,
      65,    -1,    64,    89,    59,    65,    -1,    99,    -1,    89,
      59,    99,    -1,    64,    91,    65,    -1,    -1,    91,    92,
      -1,    90,    -1,    85,    -1,    98,    58,    -1,    58,    -1,
      29,    62,    63,    58,    -1,    29,    62,    98,    63,    58,
      -1,    30,    62,    98,    63,    58,    -1,    16,    62,    98,
      63,    92,    -1,    16,    62,    98,    63,    92,    17,    92,
      -1,    18,    62,    98,    63,    92,    -1,    20,    92,    18,
      62,    98,    63,    58,    -1,    19,    62,    93,    94,    58,
      95,    63,    92,    -1,    19,    62,    81,    31,    60,    98,
      63,    92,    -1,    21,    62,    98,    63,    64,    96,    65,
      -1,    24,    58,    -1,    25,    58,    -1,    26,    58,    -1,
      26,    98,    58,    -1,     1,    58,    -1,    58,    -1,    85,
      -1,    98,    58,    -1,    -1,    98,    -1,    -1,    98,    -1,
      -1,    96,    97,    -1,    96,    92,    -1,    22,    32,    60,
      -1,    22,    34,    60,    -1,    22,    50,    32,    60,    -1,
      23,    60,    -1,    99,    -1,    98,    59,    99,    -1,    32,
      -1,    33,    -1,    34,    -1,    35,    -1,    27,    -1,    28,
      -1,    31,    -1,    31,    66,    98,    67,    -1,    31,    62,
     100,    63,    -1,    31,    61,    31,    62,   100,    63,    -1,
      31,    61,    31,    -1,     9,    80,    66,    98,    67,    -1,
      62,    98,    63,    -1,    62,    80,    63,    99,    -1,    99,
      49,    99,    -1,    99,    50,    99,    -1,    99,    51,    99,
      -1,    99,    52,    99,    -1,    99,    53,    99,    -1,    99,
      55,    99,    -1,    99,    56,    99,    -1,    99,    38,    99,
      -1,    99,    39,    99,    -1,    99,    36,    99,    -1,    99,
      37,    99,    -1,    99,    40,    99,    -1,    99,    41,    99,
      -1,    57,    99,    -1,    50,    99,    -1,    49,    99,    -1,
      42,    99,    -1,    43,    99,    -1,    99,    42,    -1,    99,
      43,    -1,    99,    54,    99,    -1,    99,    44,    99,    -1,
      99,    45,    99,    -1,    99,    46,    99,    -1,    99,    47,
      99,    -1,    99,    48,    99,    -1,    -1,   101,    -1,    99,
      -1,   101,    59,    99,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   112,   112,   116,   126,   134,   135,   139,   140,   141,
     145,   146,   150,   151,   152,   153,   154,   158,   163,   177,
     178,   179,   180,   181,   185,   186,   187,   191,   192,   196,
     197,   201,   208,   220,   222,   227,   228,   232,   234,   236,
     238,   240,   242,   247,   248,   252,   253,   259,   263,   264,
     268,   269,   270,   271,   272,   273,   275,   277,   283,   290,
     296,   302,   310,   319,   325,   326,   327,   328,   329,   333,
     334,   335,   339,   340,   344,   345,   349,   350,   351,   363,
     364,   365,   371,   377,   378,   382,   383,   384,   385,   386,
     387,   388,   389,   391,   396,   401,   409,   417,   418,   425,
     426,   427,   428,   429,   430,   431,   432,   433,   434,   435,
     436,   437,   438,   439,   440,   441,   446,   451,   456,   461,
     466,   471,   476,   481,   486,   494,   495,   499,   500
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "PUBLIC", "PRIVATE", "PROTECTED",
  "STATIC", "FINAL", "CLASS", "NEW", "VOID", "INT", "FLOAT_KW", "BOOL_KW",
  "CHAR_KW", "STRING_KW", "IF", "ELSE", "WHILE", "FOR", "DO", "SWITCH",
  "CASE", "DEFAULT", "BREAK", "CONTINUE", "RETURN", "TRUE", "FALSE",
  "PRINT_LN", "PRINT_KW", "IDENT", "INT_LIT", "FLOAT_LIT", "CHAR_LIT",
  "STRING_LIT", "EQ", "NE", "LE", "GE", "AND", "OR", "INC", "DEC",
  "PLUS_ASSIGN", "MINUS_ASSIGN", "STAR_ASSIGN", "SLASH_ASSIGN",
  "PERCENT_ASSIGN", "PLUS", "MINUS", "STAR", "SLASH", "PERCENT", "ASSIGN",
  "LT", "GT", "NOT", "SEMI", "COMMA", "COLON", "DOT", "LPAREN", "RPAREN",
  "LBRACE", "RBRACE", "LBRACKET", "RBRACKET", "UMINUS", "LOWER_THAN_ELSE",
  "$accept", "program", "compilation_unit", "class_declaration",
  "member_list", "member", "modifiers", "modifier", "field_declaration",
  "method_definition", "type_name", "type_specifier", "params",
  "param_list", "param", "local_declaration", "declarator_list",
  "declarator", "array_init", "init_items", "block", "stmt_list",
  "statement", "for_init", "for_cond", "for_update", "switch_body",
  "case_label", "expression", "expr", "arg_list_opt", "arg_list", 0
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
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    70,    71,    72,    73,    74,    74,    75,    75,    75,
      76,    76,    77,    77,    77,    77,    77,    78,    79,    80,
      80,    80,    80,    80,    81,    81,    81,    82,    82,    83,
      83,    84,    84,    85,    85,    86,    86,    87,    87,    87,
      87,    87,    87,    88,    88,    89,    89,    90,    91,    91,
      92,    92,    92,    92,    92,    92,    92,    92,    92,    92,
      92,    92,    92,    92,    92,    92,    92,    92,    92,    93,
      93,    93,    94,    94,    95,    95,    96,    96,    96,    97,
      97,    97,    97,    98,    98,    99,    99,    99,    99,    99,
      99,    99,    99,    99,    99,    99,    99,    99,    99,    99,
      99,    99,    99,    99,    99,    99,    99,    99,    99,    99,
      99,    99,    99,    99,    99,    99,    99,    99,    99,    99,
      99,    99,    99,    99,    99,   100,   100,   101,   101
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     1,     6,     0,     2,     1,     1,     2,
       0,     2,     1,     1,     1,     1,     1,     4,     7,     1,
       1,     1,     1,     1,     1,     3,     1,     0,     1,     1,
       3,     2,     4,     3,     4,     1,     3,     1,     3,     3,
       3,     5,     5,     3,     4,     1,     3,     3,     0,     2,
       1,     1,     2,     1,     4,     5,     5,     5,     7,     5,
       7,     8,     8,     7,     2,     2,     2,     3,     2,     1,
       1,     2,     0,     1,     0,     1,     0,     2,     2,     3,
       3,     4,     2,     1,     3,     1,     1,     1,     1,     1,
       1,     1,     4,     4,     6,     3,     5,     3,     4,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     2,     2,     2,     2,     2,     2,     2,     3,
       3,     3,     3,     3,     3,     0,     1,     1,     3
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
      10,     0,     2,     3,     0,     1,    12,    13,    14,    15,
      16,     0,    11,     0,     5,     0,     0,     4,     6,     0,
       7,     8,     9,    26,    19,    20,    21,    22,    23,    24,
       0,     0,    37,     0,    35,    25,     0,    27,     0,    17,
       0,     0,    89,    90,    91,    85,    86,    87,    88,     0,
       0,     0,     0,     0,     0,     0,    39,    38,     0,     0,
      28,    29,    40,    37,    36,     0,     0,   125,     0,   115,
     116,   114,   113,   112,     0,     0,    83,     0,    45,     0,
       0,     0,     0,     0,     0,   117,   118,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      31,     0,     0,     0,     0,    95,   127,     0,   126,     0,
       0,     0,    97,     0,    43,   108,   109,   106,   107,   110,
     111,   120,   121,   122,   123,   124,    99,   100,   101,   102,
     103,   119,   104,   105,     0,    48,    18,    30,    42,    41,
       0,   125,    93,     0,    92,    98,    84,    44,    46,    32,
       0,    96,     0,   128,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    53,    47,     0,    51,
      50,    49,     0,    94,    68,     0,     0,     0,     0,     0,
       0,    64,    65,    66,     0,     0,     0,     0,    52,     0,
       0,     0,    69,     0,    70,    72,     0,     0,     0,    67,
       0,     0,     0,    33,    34,     0,     0,    37,     0,    73,
      71,     0,     0,    54,     0,     0,    57,    59,     0,    74,
       0,    76,    55,    56,     0,     0,     0,    75,     0,     0,
      58,     0,     0,    60,     0,     0,    63,    78,    77,    62,
      61,     0,     0,     0,    82,    79,    80,     0,    81
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     1,     2,     3,    15,    18,     4,    12,    20,    21,
      29,   168,    59,    60,    61,   169,   187,    34,    56,    77,
     170,   150,   171,   195,   208,   226,   229,   238,   172,    76,
     107,   108
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -131
static const yytype_int16 yypact[] =
{
    -131,    97,  -131,  -131,   107,  -131,  -131,  -131,  -131,  -131,
    -131,    56,  -131,    36,  -131,    33,    50,  -131,  -131,   201,
    -131,  -131,  -131,  -131,  -131,  -131,  -131,  -131,  -131,    51,
      88,    68,   -46,   -26,  -131,  -131,   405,   186,    91,  -131,
     123,   244,  -131,  -131,    59,  -131,  -131,  -131,  -131,   562,
     562,   562,   562,   562,   498,   562,  -131,   589,   128,   103,
     109,  -131,   165,   -44,  -131,   111,   190,   562,   562,     9,
       9,     9,     9,     9,   164,   -50,   589,   -24,   589,   562,
     562,   562,   562,   562,   562,  -131,  -131,   562,   562,   562,
     562,   562,   562,   562,   562,   562,   562,   562,   562,   562,
     157,   172,   186,   405,   562,   179,   589,   197,   183,   -52,
     562,   562,  -131,   316,  -131,   100,   100,    40,    40,   631,
     610,   589,   589,   589,   589,   589,    53,    53,     9,     9,
       9,   589,    40,    40,   196,  -131,  -131,  -131,  -131,   589,
     -36,   562,  -131,   562,  -131,     9,   589,  -131,   589,  -131,
     219,  -131,   202,   589,   206,   186,   204,   205,   208,   278,
     209,   214,   215,   530,   212,   213,  -131,  -131,   123,  -131,
    -131,  -131,     2,  -131,  -131,   123,   562,   562,   373,   260,
     562,  -131,  -131,  -131,    21,   443,   562,    69,  -131,    87,
     -10,    18,  -131,   249,  -131,   562,   104,   220,    44,  -131,
     228,    70,    71,  -131,  -131,   278,   278,   -48,   237,   241,
    -131,   562,   250,  -131,   243,   257,   299,  -131,   562,   562,
      77,  -131,  -131,  -131,   278,    85,   254,   241,   261,   160,
    -131,   278,   278,  -131,   -29,   258,  -131,  -131,  -131,  -131,
    -131,   262,   263,   292,  -131,  -131,  -131,   266,  -131
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -131,  -131,  -131,  -131,  -131,  -131,   314,  -131,  -131,  -131,
     -37,   -18,  -131,  -131,   229,   152,   -28,   293,   231,  -131,
     236,  -131,  -130,  -131,  -131,  -131,  -131,  -131,   -54,   -25,
     191,  -131
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -11
static const yytype_int16 yytable[] =
{
      75,    30,    33,   241,    65,   242,    36,   111,    36,   111,
      36,    57,   218,   112,   109,   144,    37,    74,    38,    58,
      38,   243,    38,   111,    69,    70,    71,    72,    73,   179,
      78,   151,    39,    40,    16,   113,   -10,   -10,   -10,   -10,
     -10,   114,   106,   -10,   -10,   -10,   -10,   -10,   -10,   111,
     140,    85,    86,   205,   115,   116,   117,   118,   119,   120,
     188,   111,   121,   122,   123,   124,   125,   126,   127,   128,
     129,   130,   131,   132,   133,   216,   217,   111,   139,   199,
     111,   206,    85,    86,    58,   145,   146,    13,   148,    92,
      93,    94,    95,    96,   230,    85,    86,     5,    17,   237,
      14,   239,   240,   111,    94,    95,    96,   212,    22,   184,
       6,     7,     8,     9,    10,    11,   106,    31,   153,    32,
      66,    67,   190,   191,   196,    68,   198,   203,    40,   111,
     111,   201,   202,   214,   215,    35,   111,   175,    81,    82,
     228,   209,    85,    86,   111,   204,    40,   189,   231,    92,
      93,    94,    95,    96,    63,    98,    99,   220,    62,   100,
     193,   154,   210,   111,   225,   227,   101,   155,   102,    41,
      23,    24,    25,    26,    27,    28,   156,   104,   157,   158,
     159,   160,   234,   235,   161,   162,   163,    42,    43,   164,
     165,    44,    45,    46,    47,    48,    23,    24,    25,    26,
      27,    28,    49,    50,     6,     7,     8,     9,    10,    51,
      52,    23,    24,    25,    26,    27,    28,    53,   166,   103,
     154,   105,    54,   134,   135,   236,   155,   110,    41,    23,
      24,    25,    26,    27,    28,   156,   135,   157,   158,   159,
     160,   141,   143,   161,   162,   163,    42,    43,   164,   165,
      44,    45,    46,    47,    48,    24,    25,    26,    27,    28,
     142,    49,    50,   149,   174,   173,   176,   177,    51,    52,
     178,   180,   181,   182,   185,   186,    53,   166,   197,   154,
     207,    54,   211,   135,   167,   155,   213,    41,    23,    24,
      25,    26,    27,    28,   156,   219,   157,   158,   159,   160,
     111,   222,   161,   162,   163,    42,    43,   164,   165,    44,
      45,    46,    47,    48,   221,   223,   224,   232,   244,   233,
      49,    50,   245,   246,   247,    41,   248,    51,    52,    19,
     194,   137,   152,    64,   138,    53,   166,   136,     0,     0,
      54,     0,   135,    42,    43,     0,     0,    44,    45,    46,
      47,    48,     0,     0,     0,     0,     0,     0,    49,    50,
       0,     0,     0,     0,     0,    51,    52,     0,     0,     0,
       0,     0,     0,    53,     0,     0,     0,     0,    54,     0,
     155,   147,    41,    23,    24,    25,    26,    27,    28,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      42,    43,     0,     0,    44,    45,    46,    47,    48,     0,
       0,     0,     0,     0,    41,    49,    50,     0,     0,     0,
       0,     0,    51,    52,     0,     0,     0,     0,     0,     0,
      53,   192,    42,    43,     0,    54,    44,    45,    46,    47,
      48,     0,     0,     0,     0,     0,     0,    49,    50,     0,
       0,     0,    41,     0,    51,    52,     0,     0,     0,     0,
       0,     0,    53,     0,     0,     0,     0,    54,     0,    55,
      42,    43,     0,     0,    44,    45,    46,    47,    48,     0,
       0,     0,     0,     0,     0,    49,    50,     0,     0,     0,
       0,     0,    51,    52,     0,     0,     0,     0,     0,     0,
      53,     0,     0,     0,     0,    54,   200,    41,     0,    24,
      25,    26,    27,    28,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    42,    43,     0,     0,    44,
      45,    46,    47,    48,     0,     0,     0,     0,     0,    41,
      49,    50,     0,     0,     0,     0,     0,    51,    52,     0,
       0,     0,     0,     0,     0,    53,     0,    42,    43,     0,
      54,    44,    45,    46,    47,    48,     0,     0,     0,     0,
       0,    41,    49,    50,     0,     0,     0,     0,     0,    51,
      52,     0,     0,     0,     0,     0,     0,    53,   183,    42,
      43,     0,    54,    44,    45,    46,    47,    48,     0,     0,
       0,     0,     0,     0,    49,    50,     0,     0,     0,     0,
       0,    51,    52,     0,     0,     0,     0,     0,     0,    53,
       0,     0,     0,     0,    54,    79,    80,    81,    82,    83,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      94,    95,    96,    97,    98,    99,    79,    80,    81,    82,
      83,     0,    85,    86,     0,     0,     0,     0,     0,    92,
      93,    94,    95,    96,     0,    98,    99,    79,    80,    81,
      82,     0,     0,    85,    86,     0,     0,     0,     0,     0,
      92,    93,    94,    95,    96,     0,    98,    99
};

static const yytype_int16 yycheck[] =
{
      54,    19,    30,    32,    41,    34,    54,    59,    54,    59,
      54,    36,    60,    63,    68,    67,    62,    54,    66,    37,
      66,    50,    66,    59,    49,    50,    51,    52,    53,   159,
      55,    67,    58,    59,     1,    59,     3,     4,     5,     6,
       7,    65,    67,    10,    11,    12,    13,    14,    15,    59,
     104,    42,    43,    63,    79,    80,    81,    82,    83,    84,
      58,    59,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   205,   206,    59,   103,    58,
      59,    63,    42,    43,   102,   110,   111,    31,   113,    49,
      50,    51,    52,    53,   224,    42,    43,     0,    65,   229,
      64,   231,   232,    59,    51,    52,    53,    63,    58,   163,
       3,     4,     5,     6,     7,     8,   141,    66,   143,    31,
      61,    62,   176,   177,   178,    66,   180,    58,    59,    59,
      59,   185,   186,    63,    63,    67,    59,   155,    38,    39,
      63,   195,    42,    43,    59,    58,    59,   175,    63,    49,
      50,    51,    52,    53,    31,    55,    56,   211,    67,    31,
     178,     1,    58,    59,   218,   219,    63,     7,    59,     9,
      10,    11,    12,    13,    14,    15,    16,    66,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    10,    11,    12,    13,
      14,    15,    42,    43,     3,     4,     5,     6,     7,    49,
      50,    10,    11,    12,    13,    14,    15,    57,    58,    54,
       1,    31,    62,    66,    64,    65,     7,    63,     9,    10,
      11,    12,    13,    14,    15,    16,    64,    18,    19,    20,
      21,    62,    59,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    11,    12,    13,    14,    15,
      63,    42,    43,    67,    58,    63,    62,    62,    49,    50,
      62,    62,    58,    58,    62,    62,    57,    58,    18,     1,
      31,    62,    62,    64,    65,     7,    58,     9,    10,    11,
      12,    13,    14,    15,    16,    58,    18,    19,    20,    21,
      59,    58,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    64,    58,    17,    63,    60,    58,
      42,    43,    60,    60,    32,     9,    60,    49,    50,    15,
     178,   102,   141,    40,   103,    57,    58,   101,    -1,    -1,
      62,    -1,    64,    27,    28,    -1,    -1,    31,    32,    33,
      34,    35,    -1,    -1,    -1,    -1,    -1,    -1,    42,    43,
      -1,    -1,    -1,    -1,    -1,    49,    50,    -1,    -1,    -1,
      -1,    -1,    -1,    57,    -1,    -1,    -1,    -1,    62,    -1,
       7,    65,     9,    10,    11,    12,    13,    14,    15,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      27,    28,    -1,    -1,    31,    32,    33,    34,    35,    -1,
      -1,    -1,    -1,    -1,     9,    42,    43,    -1,    -1,    -1,
      -1,    -1,    49,    50,    -1,    -1,    -1,    -1,    -1,    -1,
      57,    58,    27,    28,    -1,    62,    31,    32,    33,    34,
      35,    -1,    -1,    -1,    -1,    -1,    -1,    42,    43,    -1,
      -1,    -1,     9,    -1,    49,    50,    -1,    -1,    -1,    -1,
      -1,    -1,    57,    -1,    -1,    -1,    -1,    62,    -1,    64,
      27,    28,    -1,    -1,    31,    32,    33,    34,    35,    -1,
      -1,    -1,    -1,    -1,    -1,    42,    43,    -1,    -1,    -1,
      -1,    -1,    49,    50,    -1,    -1,    -1,    -1,    -1,    -1,
      57,    -1,    -1,    -1,    -1,    62,    63,     9,    -1,    11,
      12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    27,    28,    -1,    -1,    31,
      32,    33,    34,    35,    -1,    -1,    -1,    -1,    -1,     9,
      42,    43,    -1,    -1,    -1,    -1,    -1,    49,    50,    -1,
      -1,    -1,    -1,    -1,    -1,    57,    -1,    27,    28,    -1,
      62,    31,    32,    33,    34,    35,    -1,    -1,    -1,    -1,
      -1,     9,    42,    43,    -1,    -1,    -1,    -1,    -1,    49,
      50,    -1,    -1,    -1,    -1,    -1,    -1,    57,    58,    27,
      28,    -1,    62,    31,    32,    33,    34,    35,    -1,    -1,
      -1,    -1,    -1,    -1,    42,    43,    -1,    -1,    -1,    -1,
      -1,    49,    50,    -1,    -1,    -1,    -1,    -1,    -1,    57,
      -1,    -1,    -1,    -1,    62,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    55,    56,    36,    37,    38,    39,
      40,    -1,    42,    43,    -1,    -1,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    36,    37,    38,
      39,    -1,    -1,    42,    43,    -1,    -1,    -1,    -1,    -1,
      49,    50,    51,    52,    53,    -1,    55,    56
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    71,    72,    73,    76,     0,     3,     4,     5,     6,
       7,     8,    77,    31,    64,    74,     1,    65,    75,    76,
      78,    79,    58,    10,    11,    12,    13,    14,    15,    80,
      81,    66,    31,    86,    87,    67,    54,    62,    66,    58,
      59,     9,    27,    28,    31,    32,    33,    34,    35,    42,
      43,    49,    50,    57,    62,    64,    88,    99,    81,    82,
      83,    84,    67,    31,    87,    80,    61,    62,    66,    99,
      99,    99,    99,    99,    80,    98,    99,    89,    99,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      31,    63,    59,    54,    66,    31,    99,   100,   101,    98,
      63,    59,    63,    59,    65,    99,    99,    99,    99,    99,
      99,    99,    99,    99,    99,    99,    99,    99,    99,    99,
      99,    99,    99,    99,    66,    64,    90,    84,    88,    99,
      98,    62,    63,    59,    67,    99,    99,    65,    99,    67,
      91,    67,   100,    99,     1,     7,    16,    18,    19,    20,
      21,    24,    25,    26,    29,    30,    58,    65,    81,    85,
      90,    92,    98,    63,    58,    81,    62,    62,    62,    92,
      62,    58,    58,    58,    98,    62,    62,    86,    58,    86,
      98,    98,    58,    81,    85,    93,    98,    18,    98,    58,
      63,    98,    98,    58,    58,    63,    63,    31,    94,    98,
      58,    62,    63,    58,    63,    63,    92,    92,    60,    58,
      98,    64,    58,    58,    17,    98,    95,    98,    63,    96,
      92,    63,    63,    58,    22,    23,    65,    92,    97,    92,
      92,    32,    34,    50,    60,    60,    60,    32,    60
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
#line 112 "parser/parser.y"
    { ast_root = (yyvsp[(1) - (1)].node); ;}
    break;

  case 3:

/* Line 1464 of yacc.c  */
#line 117 "parser/parser.y"
    {
          (yyval.node) = make(AST_PROGRAM, "Program", 1);
          ast_add_child((yyval.node), (yyvsp[(1) - (1)].node));
      ;}
    break;

  case 4:

/* Line 1464 of yacc.c  */
#line 127 "parser/parser.y"
    {
          (yyval.node) = make(AST_CLASS, (yyvsp[(3) - (6)].text), (yylsp[(3) - (6)]).first_line);
          move_children((yyval.node), (yyvsp[(5) - (6)].node));
      ;}
    break;

  case 5:

/* Line 1464 of yacc.c  */
#line 134 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Members", (yyloc).first_line); ;}
    break;

  case 6:

/* Line 1464 of yacc.c  */
#line 135 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ast_add_child((yyval.node), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 9:

/* Line 1464 of yacc.c  */
#line 141 "parser/parser.y"
    { yyerrok; (yyval.node) = NULL; ;}
    break;

  case 10:

/* Line 1464 of yacc.c  */
#line 145 "parser/parser.y"
    { (yyval.ival) = 0; ;}
    break;

  case 11:

/* Line 1464 of yacc.c  */
#line 146 "parser/parser.y"
    { (yyval.ival) = (yyvsp[(1) - (2)].ival) | (yyvsp[(2) - (2)].ival); ;}
    break;

  case 12:

/* Line 1464 of yacc.c  */
#line 150 "parser/parser.y"
    { (yyval.ival) = 0; ;}
    break;

  case 13:

/* Line 1464 of yacc.c  */
#line 151 "parser/parser.y"
    { (yyval.ival) = 0; ;}
    break;

  case 14:

/* Line 1464 of yacc.c  */
#line 152 "parser/parser.y"
    { (yyval.ival) = 0; ;}
    break;

  case 15:

/* Line 1464 of yacc.c  */
#line 153 "parser/parser.y"
    { (yyval.ival) = 1; ;}
    break;

  case 16:

/* Line 1464 of yacc.c  */
#line 154 "parser/parser.y"
    { (yyval.ival) = 2; ;}
    break;

  case 17:

/* Line 1464 of yacc.c  */
#line 159 "parser/parser.y"
    { (yyval.node) = make_declaration((yyvsp[(2) - (4)].node), (yyvsp[(3) - (4)].node), (yyvsp[(1) - (4)].ival), (yylsp[(2) - (4)]).first_line); ;}
    break;

  case 18:

/* Line 1464 of yacc.c  */
#line 164 "parser/parser.y"
    {
          (yyval.node) = make(AST_FUNCTION, (yyvsp[(3) - (7)].text), (yylsp[(3) - (7)]).first_line);
          (yyval.node)->dtype = (yyvsp[(2) - (7)].node)->dtype;
          (yyval.node)->aux = (yyvsp[(1) - (7)].ival);
          ast_add_child((yyval.node), (yyvsp[(2) - (7)].node));
          ast_add_child((yyval.node), (yyvsp[(5) - (7)].node));
          ast_add_child((yyval.node), (yyvsp[(7) - (7)].node));
      ;}
    break;

  case 19:

/* Line 1464 of yacc.c  */
#line 177 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "int", (yylsp[(1) - (1)]).first_line);     (yyval.node)->dtype = TY_INT; ;}
    break;

  case 20:

/* Line 1464 of yacc.c  */
#line 178 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "double", (yylsp[(1) - (1)]).first_line);  (yyval.node)->dtype = TY_FLOAT; ;}
    break;

  case 21:

/* Line 1464 of yacc.c  */
#line 179 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "boolean", (yylsp[(1) - (1)]).first_line); (yyval.node)->dtype = TY_BOOL; ;}
    break;

  case 22:

/* Line 1464 of yacc.c  */
#line 180 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "char", (yylsp[(1) - (1)]).first_line);    (yyval.node)->dtype = TY_CHAR; ;}
    break;

  case 23:

/* Line 1464 of yacc.c  */
#line 181 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "String", (yylsp[(1) - (1)]).first_line);  (yyval.node)->dtype = TY_STRING; ;}
    break;

  case 25:

/* Line 1464 of yacc.c  */
#line 186 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); (yyval.node)->is_array = 1; ;}
    break;

  case 26:

/* Line 1464 of yacc.c  */
#line 187 "parser/parser.y"
    { (yyval.node) = make(AST_TYPE, "void", (yylsp[(1) - (1)]).first_line); (yyval.node)->dtype = TY_VOID; ;}
    break;

  case 27:

/* Line 1464 of yacc.c  */
#line 191 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Parameters", (yyloc).first_line); ;}
    break;

  case 29:

/* Line 1464 of yacc.c  */
#line 196 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Parameters", (yylsp[(1) - (1)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (1)].node)); ;}
    break;

  case 30:

/* Line 1464 of yacc.c  */
#line 197 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 31:

/* Line 1464 of yacc.c  */
#line 202 "parser/parser.y"
    {
          (yyval.node) = make(AST_PARAM, (yyvsp[(2) - (2)].text), (yylsp[(2) - (2)]).first_line);
          (yyval.node)->dtype = (yyvsp[(1) - (2)].node)->dtype;
          (yyval.node)->is_array = (yyvsp[(1) - (2)].node)->is_array;
          ast_add_child((yyval.node), (yyvsp[(1) - (2)].node));
      ;}
    break;

  case 32:

/* Line 1464 of yacc.c  */
#line 209 "parser/parser.y"
    {
          (yyval.node) = make(AST_PARAM, (yyvsp[(2) - (4)].text), (yylsp[(2) - (4)]).first_line);
          (yyval.node)->dtype = (yyvsp[(1) - (4)].node)->dtype;
          (yyval.node)->is_array = 1;
          ast_add_child((yyval.node), (yyvsp[(1) - (4)].node));
      ;}
    break;

  case 33:

/* Line 1464 of yacc.c  */
#line 221 "parser/parser.y"
    { (yyval.node) = make_declaration((yyvsp[(1) - (3)].node), (yyvsp[(2) - (3)].node), 0, (yylsp[(1) - (3)]).first_line); ;}
    break;

  case 34:

/* Line 1464 of yacc.c  */
#line 223 "parser/parser.y"
    { (yyval.node) = make_declaration((yyvsp[(2) - (4)].node), (yyvsp[(3) - (4)].node), 2, (yylsp[(2) - (4)]).first_line); ;}
    break;

  case 35:

/* Line 1464 of yacc.c  */
#line 227 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Declarators", (yylsp[(1) - (1)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (1)].node)); ;}
    break;

  case 36:

/* Line 1464 of yacc.c  */
#line 228 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 37:

/* Line 1464 of yacc.c  */
#line 233 "parser/parser.y"
    { (yyval.node) = make(AST_VARIABLE, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 38:

/* Line 1464 of yacc.c  */
#line 235 "parser/parser.y"
    { (yyval.node) = make(AST_VARIABLE, (yyvsp[(1) - (3)].text), (yylsp[(1) - (3)]).first_line); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 39:

/* Line 1464 of yacc.c  */
#line 237 "parser/parser.y"
    { (yyval.node) = make(AST_VARIABLE, (yyvsp[(1) - (3)].text), (yylsp[(1) - (3)]).first_line); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 40:

/* Line 1464 of yacc.c  */
#line 239 "parser/parser.y"
    { (yyval.node) = make(AST_VARIABLE, (yyvsp[(1) - (3)].text), (yylsp[(1) - (3)]).first_line); (yyval.node)->is_array = 1; ;}
    break;

  case 41:

/* Line 1464 of yacc.c  */
#line 241 "parser/parser.y"
    { (yyval.node) = make(AST_VARIABLE, (yyvsp[(1) - (5)].text), (yylsp[(1) - (5)]).first_line); (yyval.node)->is_array = 1; ast_add_child((yyval.node), (yyvsp[(5) - (5)].node)); ;}
    break;

  case 42:

/* Line 1464 of yacc.c  */
#line 243 "parser/parser.y"
    { (yyval.node) = make(AST_VARIABLE, (yyvsp[(1) - (5)].text), (yylsp[(1) - (5)]).first_line); (yyval.node)->is_array = 1; ast_add_child((yyval.node), (yyvsp[(5) - (5)].node)); ;}
    break;

  case 43:

/* Line 1464 of yacc.c  */
#line 247 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 44:

/* Line 1464 of yacc.c  */
#line 248 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (4)].node); ;}
    break;

  case 45:

/* Line 1464 of yacc.c  */
#line 252 "parser/parser.y"
    { (yyval.node) = make(AST_INIT_LIST, "", (yylsp[(1) - (1)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (1)].node)); ;}
    break;

  case 46:

/* Line 1464 of yacc.c  */
#line 253 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 47:

/* Line 1464 of yacc.c  */
#line 259 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 48:

/* Line 1464 of yacc.c  */
#line 263 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Block", (yyloc).first_line); ;}
    break;

  case 49:

/* Line 1464 of yacc.c  */
#line 264 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ast_add_child((yyval.node), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 52:

/* Line 1464 of yacc.c  */
#line 270 "parser/parser.y"
    { (yyval.node) = make(AST_EXPR_STMT, "", (yylsp[(1) - (2)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (2)].node)); ;}
    break;

  case 53:

/* Line 1464 of yacc.c  */
#line 271 "parser/parser.y"
    { (yyval.node) = make(AST_EMPTY, "", (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 54:

/* Line 1464 of yacc.c  */
#line 272 "parser/parser.y"
    { (yyval.node) = make(AST_PRINT, "println", (yylsp[(1) - (4)]).first_line); ;}
    break;

  case 55:

/* Line 1464 of yacc.c  */
#line 274 "parser/parser.y"
    { (yyval.node) = make(AST_PRINT, "println", (yylsp[(1) - (5)]).first_line); ast_add_child((yyval.node), (yyvsp[(3) - (5)].node)); ;}
    break;

  case 56:

/* Line 1464 of yacc.c  */
#line 276 "parser/parser.y"
    { (yyval.node) = make(AST_PRINT, "print", (yylsp[(1) - (5)]).first_line); ast_add_child((yyval.node), (yyvsp[(3) - (5)].node)); ;}
    break;

  case 57:

/* Line 1464 of yacc.c  */
#line 278 "parser/parser.y"
    {
          (yyval.node) = make(AST_IF, "if", (yylsp[(1) - (5)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (5)].node));
          ast_add_child((yyval.node), (yyvsp[(5) - (5)].node));
      ;}
    break;

  case 58:

/* Line 1464 of yacc.c  */
#line 284 "parser/parser.y"
    {
          (yyval.node) = make(AST_IF, "if-else", (yylsp[(1) - (7)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (7)].node));
          ast_add_child((yyval.node), (yyvsp[(5) - (7)].node));
          ast_add_child((yyval.node), (yyvsp[(7) - (7)].node));
      ;}
    break;

  case 59:

/* Line 1464 of yacc.c  */
#line 291 "parser/parser.y"
    {
          (yyval.node) = make(AST_WHILE, "while", (yylsp[(1) - (5)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (5)].node));
          ast_add_child((yyval.node), (yyvsp[(5) - (5)].node));
      ;}
    break;

  case 60:

/* Line 1464 of yacc.c  */
#line 297 "parser/parser.y"
    {
          (yyval.node) = make(AST_DO_WHILE, "do-while", (yylsp[(1) - (7)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(2) - (7)].node));
          ast_add_child((yyval.node), (yyvsp[(5) - (7)].node));
      ;}
    break;

  case 61:

/* Line 1464 of yacc.c  */
#line 303 "parser/parser.y"
    {
          (yyval.node) = make(AST_FOR, "for", (yylsp[(1) - (8)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (8)].node));
          ast_add_child((yyval.node), (yyvsp[(4) - (8)].node));
          ast_add_child((yyval.node), (yyvsp[(6) - (8)].node));
          ast_add_child((yyval.node), (yyvsp[(8) - (8)].node));
      ;}
    break;

  case 62:

/* Line 1464 of yacc.c  */
#line 311 "parser/parser.y"
    {
          ASTNode *var = make(AST_VARIABLE, (yyvsp[(4) - (8)].text), (yylsp[(4) - (8)]).first_line);
          (yyval.node) = make(AST_FOREACH, "for-each", (yylsp[(1) - (8)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (8)].node));
          ast_add_child((yyval.node), var);
          ast_add_child((yyval.node), (yyvsp[(6) - (8)].node));
          ast_add_child((yyval.node), (yyvsp[(8) - (8)].node));
      ;}
    break;

  case 63:

/* Line 1464 of yacc.c  */
#line 320 "parser/parser.y"
    {
          (yyval.node) = make(AST_SWITCH, "switch", (yylsp[(1) - (7)]).first_line);
          ast_add_child((yyval.node), (yyvsp[(3) - (7)].node));
          move_children((yyval.node), (yyvsp[(6) - (7)].node));
      ;}
    break;

  case 64:

/* Line 1464 of yacc.c  */
#line 325 "parser/parser.y"
    { (yyval.node) = make(AST_BREAK, "break", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 65:

/* Line 1464 of yacc.c  */
#line 326 "parser/parser.y"
    { (yyval.node) = make(AST_CONTINUE, "continue", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 66:

/* Line 1464 of yacc.c  */
#line 327 "parser/parser.y"
    { (yyval.node) = make(AST_RETURN, "return", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 67:

/* Line 1464 of yacc.c  */
#line 328 "parser/parser.y"
    { (yyval.node) = make(AST_RETURN, "return", (yylsp[(1) - (3)]).first_line); ast_add_child((yyval.node), (yyvsp[(2) - (3)].node)); ;}
    break;

  case 68:

/* Line 1464 of yacc.c  */
#line 329 "parser/parser.y"
    { yyerrok; (yyval.node) = make(AST_EMPTY, "", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 69:

/* Line 1464 of yacc.c  */
#line 333 "parser/parser.y"
    { (yyval.node) = make(AST_EMPTY, "", (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 71:

/* Line 1464 of yacc.c  */
#line 335 "parser/parser.y"
    { (yyval.node) = make(AST_EXPR_STMT, "", (yylsp[(1) - (2)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (2)].node)); ;}
    break;

  case 72:

/* Line 1464 of yacc.c  */
#line 339 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, "1", (yyloc).first_line); (yyval.node)->aux = 1; ;}
    break;

  case 74:

/* Line 1464 of yacc.c  */
#line 344 "parser/parser.y"
    { (yyval.node) = make(AST_EMPTY, "", (yyloc).first_line); ;}
    break;

  case 76:

/* Line 1464 of yacc.c  */
#line 349 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Cases", (yyloc).first_line); ;}
    break;

  case 77:

/* Line 1464 of yacc.c  */
#line 350 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ast_add_child((yyval.node), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 78:

/* Line 1464 of yacc.c  */
#line 352 "parser/parser.y"
    {
          if ((yyvsp[(1) - (2)].node)->child_count == 0) {
              yyerror("statement before the first case label");
              YYERROR;
          }
          (yyval.node) = (yyvsp[(1) - (2)].node);
          ast_add_child((yyval.node)->children[(yyval.node)->child_count - 1], (yyvsp[(2) - (2)].node));
      ;}
    break;

  case 79:

/* Line 1464 of yacc.c  */
#line 363 "parser/parser.y"
    { (yyval.node) = make(AST_CASE, (yyvsp[(2) - (3)].text), (yylsp[(1) - (3)]).first_line); ;}
    break;

  case 80:

/* Line 1464 of yacc.c  */
#line 364 "parser/parser.y"
    { (yyval.node) = make(AST_CASE, (yyvsp[(2) - (3)].text), (yylsp[(1) - (3)]).first_line); ;}
    break;

  case 81:

/* Line 1464 of yacc.c  */
#line 366 "parser/parser.y"
    {
          char buf[40];
          snprintf(buf, sizeof buf, "-%s", (yyvsp[(3) - (4)].text));
          (yyval.node) = make(AST_CASE, buf, (yylsp[(1) - (4)]).first_line);
      ;}
    break;

  case 82:

/* Line 1464 of yacc.c  */
#line 371 "parser/parser.y"
    { (yyval.node) = make(AST_DEFAULT, "default", (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 84:

/* Line 1464 of yacc.c  */
#line 378 "parser/parser.y"
    { (yyval.node) = bin(",", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 85:

/* Line 1464 of yacc.c  */
#line 382 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 86:

/* Line 1464 of yacc.c  */
#line 383 "parser/parser.y"
    { (yyval.node) = make(AST_FLOAT, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 87:

/* Line 1464 of yacc.c  */
#line 384 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); (yyval.node)->aux = 2; ;}
    break;

  case 88:

/* Line 1464 of yacc.c  */
#line 385 "parser/parser.y"
    { (yyval.node) = make(AST_STRING, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 89:

/* Line 1464 of yacc.c  */
#line 386 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, "1", (yylsp[(1) - (1)]).first_line); (yyval.node)->aux = 1; ;}
    break;

  case 90:

/* Line 1464 of yacc.c  */
#line 387 "parser/parser.y"
    { (yyval.node) = make(AST_INTEGER, "0", (yylsp[(1) - (1)]).first_line); (yyval.node)->aux = 1; ;}
    break;

  case 91:

/* Line 1464 of yacc.c  */
#line 388 "parser/parser.y"
    { (yyval.node) = make(AST_IDENTIFIER, (yyvsp[(1) - (1)].text), (yylsp[(1) - (1)]).first_line); ;}
    break;

  case 92:

/* Line 1464 of yacc.c  */
#line 390 "parser/parser.y"
    { (yyval.node) = make(AST_ARRAY_ACCESS, (yyvsp[(1) - (4)].text), (yylsp[(1) - (4)]).first_line); ast_add_child((yyval.node), (yyvsp[(3) - (4)].node)); ;}
    break;

  case 93:

/* Line 1464 of yacc.c  */
#line 392 "parser/parser.y"
    {
          (yyval.node) = make(AST_CALL, (yyvsp[(1) - (4)].text), (yylsp[(1) - (4)]).first_line);
          move_children((yyval.node), (yyvsp[(3) - (4)].node));
      ;}
    break;

  case 94:

/* Line 1464 of yacc.c  */
#line 397 "parser/parser.y"
    {
          (yyval.node) = make(AST_CALL, (yyvsp[(3) - (6)].text), (yylsp[(3) - (6)]).first_line);
          move_children((yyval.node), (yyvsp[(5) - (6)].node));
      ;}
    break;

  case 95:

/* Line 1464 of yacc.c  */
#line 402 "parser/parser.y"
    {
          if (strcmp((yyvsp[(3) - (3)].text), "length") != 0) {
              yyerror("only '.length' is supported after '.'");
              YYERROR;
          }
          (yyval.node) = make(AST_LENGTH, (yyvsp[(1) - (3)].text), (yylsp[(1) - (3)]).first_line);
      ;}
    break;

  case 96:

/* Line 1464 of yacc.c  */
#line 410 "parser/parser.y"
    {
          (yyval.node) = make(AST_NEW_ARRAY, (yyvsp[(2) - (5)].node)->value, (yylsp[(1) - (5)]).first_line);
          (yyval.node)->dtype = (yyvsp[(2) - (5)].node)->dtype;
          (yyval.node)->is_array = 1;
          ast_add_child((yyval.node), (yyvsp[(4) - (5)].node));
          ast_free((yyvsp[(2) - (5)].node));
      ;}
    break;

  case 97:

/* Line 1464 of yacc.c  */
#line 417 "parser/parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 98:

/* Line 1464 of yacc.c  */
#line 419 "parser/parser.y"
    {
          (yyval.node) = make(AST_CAST, (yyvsp[(2) - (4)].node)->value, (yylsp[(1) - (4)]).first_line);
          (yyval.node)->dtype = (yyvsp[(2) - (4)].node)->dtype;
          ast_add_child((yyval.node), (yyvsp[(4) - (4)].node));
          ast_free((yyvsp[(2) - (4)].node));
      ;}
    break;

  case 99:

/* Line 1464 of yacc.c  */
#line 425 "parser/parser.y"
    { (yyval.node) = bin("+",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 100:

/* Line 1464 of yacc.c  */
#line 426 "parser/parser.y"
    { (yyval.node) = bin("-",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 101:

/* Line 1464 of yacc.c  */
#line 427 "parser/parser.y"
    { (yyval.node) = bin("*",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 102:

/* Line 1464 of yacc.c  */
#line 428 "parser/parser.y"
    { (yyval.node) = bin("/",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 103:

/* Line 1464 of yacc.c  */
#line 429 "parser/parser.y"
    { (yyval.node) = bin("%",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 104:

/* Line 1464 of yacc.c  */
#line 430 "parser/parser.y"
    { (yyval.node) = bin("<",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 105:

/* Line 1464 of yacc.c  */
#line 431 "parser/parser.y"
    { (yyval.node) = bin(">",  (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 106:

/* Line 1464 of yacc.c  */
#line 432 "parser/parser.y"
    { (yyval.node) = bin("<=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 107:

/* Line 1464 of yacc.c  */
#line 433 "parser/parser.y"
    { (yyval.node) = bin(">=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 108:

/* Line 1464 of yacc.c  */
#line 434 "parser/parser.y"
    { (yyval.node) = bin("==", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 109:

/* Line 1464 of yacc.c  */
#line 435 "parser/parser.y"
    { (yyval.node) = bin("!=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 110:

/* Line 1464 of yacc.c  */
#line 436 "parser/parser.y"
    { (yyval.node) = bin("&&", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 111:

/* Line 1464 of yacc.c  */
#line 437 "parser/parser.y"
    { (yyval.node) = bin("||", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line); ;}
    break;

  case 112:

/* Line 1464 of yacc.c  */
#line 438 "parser/parser.y"
    { (yyval.node) = un("!", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 113:

/* Line 1464 of yacc.c  */
#line 439 "parser/parser.y"
    { (yyval.node) = un("-", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 114:

/* Line 1464 of yacc.c  */
#line 440 "parser/parser.y"
    { (yyval.node) = un("+", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line); ;}
    break;

  case 115:

/* Line 1464 of yacc.c  */
#line 442 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(2) - (2)].node))) { yyerror("operand of ++ must be a variable or array element"); YYERROR; }
          (yyval.node) = un("pre++", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line);
      ;}
    break;

  case 116:

/* Line 1464 of yacc.c  */
#line 447 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(2) - (2)].node))) { yyerror("operand of -- must be a variable or array element"); YYERROR; }
          (yyval.node) = un("pre--", (yyvsp[(2) - (2)].node), (yylsp[(1) - (2)]).first_line);
      ;}
    break;

  case 117:

/* Line 1464 of yacc.c  */
#line 452 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (2)].node))) { yyerror("operand of ++ must be a variable or array element"); YYERROR; }
          (yyval.node) = un("post++", (yyvsp[(1) - (2)].node), (yylsp[(2) - (2)]).first_line);
      ;}
    break;

  case 118:

/* Line 1464 of yacc.c  */
#line 457 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (2)].node))) { yyerror("operand of -- must be a variable or array element"); YYERROR; }
          (yyval.node) = un("post--", (yyvsp[(1) - (2)].node), (yylsp[(2) - (2)]).first_line);
      ;}
    break;

  case 119:

/* Line 1464 of yacc.c  */
#line 462 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 120:

/* Line 1464 of yacc.c  */
#line 467 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '+=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("+=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 121:

/* Line 1464 of yacc.c  */
#line 472 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '-=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("-=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 122:

/* Line 1464 of yacc.c  */
#line 477 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '*=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("*=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 123:

/* Line 1464 of yacc.c  */
#line 482 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '/=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("/=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 124:

/* Line 1464 of yacc.c  */
#line 487 "parser/parser.y"
    {
          if (!is_lvalue((yyvsp[(1) - (3)].node))) { yyerror("left side of '%=' must be a variable or array element"); YYERROR; }
          (yyval.node) = assign("%=", (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node), (yylsp[(2) - (3)]).first_line);
      ;}
    break;

  case 125:

/* Line 1464 of yacc.c  */
#line 494 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Arguments", (yyloc).first_line); ;}
    break;

  case 127:

/* Line 1464 of yacc.c  */
#line 499 "parser/parser.y"
    { (yyval.node) = make(AST_BLOCK, "Arguments", (yylsp[(1) - (1)]).first_line); ast_add_child((yyval.node), (yyvsp[(1) - (1)].node)); ;}
    break;

  case 128:

/* Line 1464 of yacc.c  */
#line 500 "parser/parser.y"
    { (yyval.node) = (yyvsp[(1) - (3)].node); ast_add_child((yyval.node), (yyvsp[(3) - (3)].node)); ;}
    break;



/* Line 1464 of yacc.c  */
#line 2768 "build/gen/parser.tab.c"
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
#line 503 "parser/parser.y"


void yyerror(const char *message)
{
    syntax_error_count++;
    fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, message);
}
