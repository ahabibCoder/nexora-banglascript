/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 1

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* "%code top" blocks.  */
#line 1 "compiler/parser/parser.y"

#include <iostream>
#include <string>
#include <vector>
#include <memory>

#line 75 "compiler/generated/parser.tab.cpp"



/* First part of user prologue.  */
#line 23 "compiler/parser/parser.y"

#include "parser/Driver.hpp"

#line 84 "compiler/generated/parser.tab.cpp"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.hpp"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_TOKEN_INT_LITERAL = 3,          /* TOKEN_INT_LITERAL  */
  YYSYMBOL_TOKEN_FLOAT_LITERAL = 4,        /* TOKEN_FLOAT_LITERAL  */
  YYSYMBOL_TOKEN_STRING_LITERAL = 5,       /* TOKEN_STRING_LITERAL  */
  YYSYMBOL_TOKEN_IDENTIFIER = 6,           /* TOKEN_IDENTIFIER  */
  YYSYMBOL_TOKEN_TYPE_SONKHA = 7,          /* "sonkha"  */
  YYSYMBOL_TOKEN_TYPE_DOSOMIK = 8,         /* "dosomik"  */
  YYSYMBOL_TOKEN_TYPE_BAKYA = 9,           /* "bakya"  */
  YYSYMBOL_TOKEN_TYPE_SOTTI = 10,          /* "sotti"  */
  YYSYMBOL_TOKEN_TYPE_SHUNNO = 11,         /* "shunno"  */
  YYSYMBOL_TOKEN_JODI = 12,                /* "jodi"  */
  YYSYMBOL_TOKEN_NAHOLE = 13,              /* "nahole"  */
  YYSYMBOL_TOKEN_JOTOKHON = 14,            /* "jotokhon"  */
  YYSYMBOL_TOKEN_BONDHO = 15,              /* "bondho"  */
  YYSYMBOL_TOKEN_CHALIYEJAO = 16,          /* "chaliyejao"  */
  YYSYMBOL_TOKEN_KAJ = 17,                 /* "kaj"  */
  YYSYMBOL_TOKEN_FEROT = 18,               /* "ferot"  */
  YYSYMBOL_TOKEN_DEKHAO = 19,              /* "dekhao"  */
  YYSYMBOL_TOKEN_NAO = 20,                 /* "nao"  */
  YYSYMBOL_TOKEN_TRUE = 21,                /* "true"  */
  YYSYMBOL_TOKEN_FALSE = 22,               /* "false"  */
  YYSYMBOL_TOKEN_PLUS = 23,                /* "+"  */
  YYSYMBOL_TOKEN_MINUS = 24,               /* "-"  */
  YYSYMBOL_TOKEN_STAR = 25,                /* "*"  */
  YYSYMBOL_TOKEN_SLASH = 26,               /* "/"  */
  YYSYMBOL_TOKEN_PERCENT = 27,             /* "%"  */
  YYSYMBOL_TOKEN_ASSIGN = 28,              /* "="  */
  YYSYMBOL_TOKEN_EQ = 29,                  /* "=="  */
  YYSYMBOL_TOKEN_NEQ = 30,                 /* "!="  */
  YYSYMBOL_TOKEN_LT = 31,                  /* "<"  */
  YYSYMBOL_TOKEN_LE = 32,                  /* "<="  */
  YYSYMBOL_TOKEN_GT = 33,                  /* ">"  */
  YYSYMBOL_TOKEN_GE = 34,                  /* ">="  */
  YYSYMBOL_TOKEN_AND = 35,                 /* "&&"  */
  YYSYMBOL_TOKEN_OR = 36,                  /* "||"  */
  YYSYMBOL_TOKEN_NOT = 37,                 /* "!"  */
  YYSYMBOL_TOKEN_LPAREN = 38,              /* "("  */
  YYSYMBOL_TOKEN_RPAREN = 39,              /* ")"  */
  YYSYMBOL_TOKEN_LBRACE = 40,              /* "{"  */
  YYSYMBOL_TOKEN_RBRACE = 41,              /* "}"  */
  YYSYMBOL_TOKEN_LBRACKET = 42,            /* "["  */
  YYSYMBOL_TOKEN_RBRACKET = 43,            /* "]"  */
  YYSYMBOL_TOKEN_COMMA = 44,               /* ","  */
  YYSYMBOL_TOKEN_SEMICOLON = 45,           /* ";"  */
  YYSYMBOL_LOWER_THAN_ELSE = 46,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_UMINUS = 47,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 48,                  /* $accept  */
  YYSYMBOL_root = 49,                      /* root  */
  YYSYMBOL_items = 50,                     /* items  */
  YYSYMBOL_item = 51,                      /* item  */
  YYSYMBOL_type = 52,                      /* type  */
  YYSYMBOL_function_decl = 53,             /* function_decl  */
  YYSYMBOL_param_list = 54,                /* param_list  */
  YYSYMBOL_params = 55,                    /* params  */
  YYSYMBOL_statement = 56,                 /* statement  */
  YYSYMBOL_var_decl = 57,                  /* var_decl  */
  YYSYMBOL_flat_init_list = 58,            /* flat_init_list  */
  YYSYMBOL_flat_init_rows = 59,            /* flat_init_rows  */
  YYSYMBOL_if_statement = 60,              /* if_statement  */
  YYSYMBOL_while_statement = 61,           /* while_statement  */
  YYSYMBOL_break_statement = 62,           /* break_statement  */
  YYSYMBOL_continue_statement = 63,        /* continue_statement  */
  YYSYMBOL_return_statement = 64,          /* return_statement  */
  YYSYMBOL_print_statement = 65,           /* print_statement  */
  YYSYMBOL_input_statement = 66,           /* input_statement  */
  YYSYMBOL_expr_statement = 67,            /* expr_statement  */
  YYSYMBOL_block = 68,                     /* block  */
  YYSYMBOL_statement_list = 69,            /* statement_list  */
  YYSYMBOL_expression = 70,                /* expression  */
  YYSYMBOL_arg_list = 71,                  /* arg_list  */
  YYSYMBOL_args = 72                       /* args  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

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
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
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
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   463

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  48
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  25
/* YYNRULES -- Number of rules.  */
#define YYNRULES  84
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  173

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   302


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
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
      45,    46,    47
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   127,   127,   131,   132,   136,   140,   147,   148,   149,
     150,   151,   155,   164,   176,   177,   181,   188,   197,   198,
     199,   200,   201,   202,   203,   204,   205,   206,   210,   216,
     222,   229,   237,   244,   255,   260,   268,   272,   283,   287,
     294,   301,   308,   315,   319,   326,   333,   342,   349,   358,
     361,   369,   375,   379,   383,   387,   391,   395,   399,   403,
     407,   411,   415,   419,   423,   427,   431,   435,   442,   446,
     454,   463,   471,   480,   486,   490,   494,   500,   504,   508,
     512,   519,   520,   524,   530
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "TOKEN_INT_LITERAL",
  "TOKEN_FLOAT_LITERAL", "TOKEN_STRING_LITERAL", "TOKEN_IDENTIFIER",
  "\"sonkha\"", "\"dosomik\"", "\"bakya\"", "\"sotti\"", "\"shunno\"",
  "\"jodi\"", "\"nahole\"", "\"jotokhon\"", "\"bondho\"", "\"chaliyejao\"",
  "\"kaj\"", "\"ferot\"", "\"dekhao\"", "\"nao\"", "\"true\"", "\"false\"",
  "\"+\"", "\"-\"", "\"*\"", "\"/\"", "\"%\"", "\"=\"", "\"==\"", "\"!=\"",
  "\"<\"", "\"<=\"", "\">\"", "\">=\"", "\"&&\"", "\"||\"", "\"!\"",
  "\"(\"", "\")\"", "\"{\"", "\"}\"", "\"[\"", "\"]\"", "\",\"", "\";\"",
  "LOWER_THAN_ELSE", "UMINUS", "$accept", "root", "items", "item", "type",
  "function_decl", "param_list", "params", "statement", "var_decl",
  "flat_init_list", "flat_init_rows", "if_statement", "while_statement",
  "break_statement", "continue_statement", "return_statement",
  "print_statement", "input_statement", "expr_statement", "block",
  "statement_list", "expression", "arg_list", "args", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-163)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -163,     4,   189,  -163,  -163,  -163,  -163,    90,  -163,  -163,
    -163,  -163,  -163,   -24,    -4,    -7,    13,   140,    56,    25,
      26,  -163,  -163,   249,   249,   249,  -163,  -163,    62,  -163,
    -163,  -163,  -163,  -163,  -163,  -163,  -163,  -163,  -163,  -163,
    -163,   -14,   249,   249,   249,   249,   249,  -163,  -163,    35,
      68,    46,  -163,   265,   249,    66,  -163,  -163,   329,   150,
      53,   249,   249,   249,   249,   249,   249,   249,   249,   249,
     249,   249,   249,   249,  -163,   414,   414,    50,    41,   299,
     346,   363,   112,    58,   105,  -163,   380,    96,  -163,   397,
    -163,  -163,  -163,   249,    88,  -163,   194,   194,  -163,  -163,
    -163,   191,   191,   233,   233,   233,   233,   152,   428,  -163,
     249,    37,   227,   227,    93,    73,    70,   112,    85,    91,
    -163,   282,    74,   414,   249,   249,   124,  -163,  -163,   100,
     112,   102,  -163,  -163,  -163,    55,   414,   314,   227,  -163,
     157,   100,   127,   170,  -163,   161,  -163,  -163,  -163,   249,
     137,   249,   -11,   414,    -5,   414,   167,   249,   162,  -163,
    -163,   414,   188,   249,    -9,    -2,   195,   204,  -163,  -163,
     249,    72,  -163
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     2,     1,    74,    75,    76,    73,     7,     8,
       9,    10,    11,     0,     0,     0,     0,     0,     0,     0,
       0,    77,    78,     0,     0,     0,    49,     4,     0,     5,
       6,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      27,     0,     0,    81,     0,     0,     0,    41,    42,     0,
       0,     0,    43,     0,     0,     0,    65,    66,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    47,    51,    83,     0,    82,     0,
       0,     0,    14,     0,     0,    44,     0,    73,    79,     0,
      68,    48,    50,     0,     0,    28,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    67,
       0,    71,     0,     0,     0,     0,    15,    14,     0,     0,
      80,     0,     0,    84,     0,     0,    38,    40,    16,     0,
       0,     0,    45,    46,    29,     0,    69,     0,     0,    13,
       0,     0,     0,     0,    30,    72,    39,    17,    12,     0,
       0,     0,     0,    34,     0,    70,     0,     0,     0,    32,
      31,    35,     0,     0,     0,     0,     0,     0,    36,    33,
       0,     0,    37
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -163,  -163,  -163,  -163,   -15,  -163,   133,  -163,   -56,  -163,
    -162,  -163,  -163,  -163,  -163,  -163,  -163,  -163,  -163,  -163,
    -100,  -163,   -18,  -163,  -163
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,    27,    28,    29,   115,   116,    30,    31,
     152,   164,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    59,    41,    77,    78
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      53,   165,    50,    92,     3,    56,    57,    58,   171,    61,
      62,    63,    64,    65,    45,    66,    67,    68,    69,    70,
      71,    72,    73,   158,    75,    76,    79,    80,    81,   139,
     156,    74,   166,   157,    46,   167,    86,    89,    47,   168,
     159,   148,   157,    96,    97,    98,    99,   100,   101,   102,
     103,   104,   105,   106,   107,   108,   126,   127,    48,     4,
       5,     6,     7,    54,    55,   124,    89,   114,    60,     4,
       5,     6,    87,    82,    83,   121,    51,    21,    22,   125,
      23,    93,   146,   142,    84,   110,    51,    21,    22,   109,
      23,   122,   123,    24,    25,    94,   117,   143,    95,   128,
     144,    52,   114,    24,    25,    88,   136,   137,     4,     5,
       6,     7,   129,   172,   130,   140,   157,   135,    42,     8,
       9,    10,    11,    12,    42,    51,    21,    22,    43,    23,
     132,   153,    44,   155,    43,   119,   133,   138,    44,   161,
      26,   141,    24,    25,    88,   153,    49,     8,     9,    10,
      11,    12,   153,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,   147,    14,    15,    16,   149,    18,    19,
      20,    21,    22,   150,    23,    61,    62,    63,    64,    65,
     154,    66,    67,    68,    69,    70,    71,    24,    25,   151,
      26,    91,     4,     5,     6,     7,     8,     9,    10,    11,
      12,    13,   162,    14,    15,    16,    17,    18,    19,    20,
      21,    22,   160,    23,    61,    62,    63,    64,    65,    63,
      64,    65,    68,    69,    70,    71,    24,    25,   163,    26,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
     169,    14,    15,    16,   170,    18,    19,    20,    21,    22,
     131,    23,     4,     5,     6,     7,    61,    62,    63,    64,
      65,     0,     0,     0,    24,    25,     0,    26,     0,    51,
      21,    22,     0,    23,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    61,    62,
      63,    64,    65,     0,    66,    67,    68,    69,    70,    71,
      72,    73,     0,     0,     0,    61,    62,    63,    64,    65,
      85,    66,    67,    68,    69,    70,    71,    72,    73,     0,
       0,     0,    61,    62,    63,    64,    65,   134,    66,    67,
      68,    69,    70,    71,    72,    73,     0,    61,    62,    63,
      64,    65,   111,    66,    67,    68,    69,    70,    71,    72,
      73,     0,    61,    62,    63,    64,    65,   145,    66,    67,
      68,    69,    70,    71,    72,    73,     0,     0,    90,    61,
      62,    63,    64,    65,     0,    66,    67,    68,    69,    70,
      71,    72,    73,     0,     0,   112,    61,    62,    63,    64,
      65,     0,    66,    67,    68,    69,    70,    71,    72,    73,
       0,     0,   113,    61,    62,    63,    64,    65,     0,    66,
      67,    68,    69,    70,    71,    72,    73,     0,     0,   118,
      61,    62,    63,    64,    65,     0,    66,    67,    68,    69,
      70,    71,    72,    73,     0,     0,   120,    61,    62,    63,
      64,    65,     0,    66,    67,    68,    69,    70,    71,    72,
      73,    61,    62,    63,    64,    65,     0,    66,    67,    68,
      69,    70,    71,    72
};

static const yytype_int16 yycheck[] =
{
      18,   163,    17,    59,     0,    23,    24,    25,   170,    23,
      24,    25,    26,    27,    38,    29,    30,    31,    32,    33,
      34,    35,    36,    28,    42,    43,    44,    45,    46,   129,
      41,    45,    41,    44,    38,    44,    54,    55,    45,    41,
      45,   141,    44,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    70,    71,    72,    73,   112,   113,    45,     3,
       4,     5,     6,    38,    38,    28,    84,    82,     6,     3,
       4,     5,     6,    38,     6,    93,    20,    21,    22,    42,
      24,    28,   138,    28,    38,    44,    20,    21,    22,    39,
      24,     3,   110,    37,    38,    42,    38,    42,    45,     6,
      45,    45,   117,    37,    38,    39,   124,   125,     3,     4,
       5,     6,    39,    41,    44,   130,    44,    43,    28,     7,
       8,     9,    10,    11,    28,    20,    21,    22,    38,    24,
      45,   149,    42,   151,    38,    39,    45,    13,    42,   157,
      40,    39,    37,    38,    39,   163,     6,     7,     8,     9,
      10,    11,   170,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,     6,    14,    15,    16,    40,    18,    19,
      20,    21,    22,     3,    24,    23,    24,    25,    26,    27,
      43,    29,    30,    31,    32,    33,    34,    37,    38,    28,
      40,    41,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    40,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    45,    24,    23,    24,    25,    26,    27,    25,
      26,    27,    31,    32,    33,    34,    37,    38,    40,    40,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      45,    14,    15,    16,    40,    18,    19,    20,    21,    22,
     117,    24,     3,     4,     5,     6,    23,    24,    25,    26,
      27,    -1,    -1,    -1,    37,    38,    -1,    40,    -1,    20,
      21,    22,    -1,    24,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    37,    38,    23,    24,
      25,    26,    27,    -1,    29,    30,    31,    32,    33,    34,
      35,    36,    -1,    -1,    -1,    23,    24,    25,    26,    27,
      45,    29,    30,    31,    32,    33,    34,    35,    36,    -1,
      -1,    -1,    23,    24,    25,    26,    27,    45,    29,    30,
      31,    32,    33,    34,    35,    36,    -1,    23,    24,    25,
      26,    27,    43,    29,    30,    31,    32,    33,    34,    35,
      36,    -1,    23,    24,    25,    26,    27,    43,    29,    30,
      31,    32,    33,    34,    35,    36,    -1,    -1,    39,    23,
      24,    25,    26,    27,    -1,    29,    30,    31,    32,    33,
      34,    35,    36,    -1,    -1,    39,    23,    24,    25,    26,
      27,    -1,    29,    30,    31,    32,    33,    34,    35,    36,
      -1,    -1,    39,    23,    24,    25,    26,    27,    -1,    29,
      30,    31,    32,    33,    34,    35,    36,    -1,    -1,    39,
      23,    24,    25,    26,    27,    -1,    29,    30,    31,    32,
      33,    34,    35,    36,    -1,    -1,    39,    23,    24,    25,
      26,    27,    -1,    29,    30,    31,    32,    33,    34,    35,
      36,    23,    24,    25,    26,    27,    -1,    29,    30,    31,
      32,    33,    34,    35
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    49,    50,     0,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    24,    37,    38,    40,    51,    52,    53,
      56,    57,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    70,    28,    38,    42,    38,    38,    45,    45,     6,
      52,    20,    45,    70,    38,    38,    70,    70,    70,    69,
       6,    23,    24,    25,    26,    27,    29,    30,    31,    32,
      33,    34,    35,    36,    45,    70,    70,    71,    72,    70,
      70,    70,    38,     6,    38,    45,    70,     6,    39,    70,
      39,    41,    56,    28,    42,    45,    70,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    70,    70,    70,    39,
      44,    43,    39,    39,    52,    54,    55,    38,    39,    39,
      39,    70,     3,    70,    28,    42,    56,    56,     6,    39,
      44,    54,    45,    45,    45,    43,    70,    70,    13,    68,
      52,    39,    28,    42,    45,    43,    56,     6,    68,    40,
       3,    28,    58,    70,    43,    70,    41,    44,    28,    45,
      45,    70,    40,    40,    59,    58,    41,    44,    41,    45,
      40,    58,    41
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    48,    49,    50,    50,    51,    51,    52,    52,    52,
      52,    52,    53,    53,    54,    54,    55,    55,    56,    56,
      56,    56,    56,    56,    56,    56,    56,    56,    57,    57,
      57,    57,    57,    57,    58,    58,    59,    59,    60,    60,
      61,    62,    63,    64,    64,    65,    66,    67,    68,    69,
      69,    70,    70,    70,    70,    70,    70,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    70,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    70,    70,    70,    70,
      70,    71,    71,    72,    72
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     1,     1,     1,     1,     1,
       1,     1,     7,     6,     0,     1,     2,     4,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     3,     5,
       6,    10,     9,    13,     1,     3,     3,     5,     5,     7,
       5,     2,     2,     2,     3,     5,     5,     2,     3,     0,
       2,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     2,     2,     4,     3,     6,
       9,     4,     7,     1,     1,     1,     1,     1,     1,     3,
       4,     0,     1,     1,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (&yylloc, driver, yyscanner, YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location, driver, yyscanner); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp, banglascript::Driver& driver, void* yyscanner)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  YY_USE (driver);
  YY_USE (yyscanner);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp, banglascript::Driver& driver, void* yyscanner)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp, driver, yyscanner);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule, banglascript::Driver& driver, void* yyscanner)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]), driver, yyscanner);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule, driver, yyscanner); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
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


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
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
            else
              goto append;

          append:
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

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp, banglascript::Driver& driver, void* yyscanner)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  YY_USE (driver);
  YY_USE (yyscanner);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}






/*----------.
| yyparse.  |
`----------*/

int
yyparse (banglascript::Driver& driver, void* yyscanner)
{
/* Lookahead token kind.  */
int yychar;


/* The semantic value of the lookahead symbol.  */
/* Default value used for initialization, for pacifying older GCCs
   or non-GCC compilers.  */
YY_INITIAL_VALUE (static YYSTYPE yyval_default;)
YYSTYPE yylval YY_INITIAL_VALUE (= yyval_default);

/* Location data for the lookahead symbol.  */
static YYLTYPE yyloc_default
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
YYLTYPE yylloc = yyloc_default;

    /* Number of syntax errors so far.  */
    int yynerrs = 0;

    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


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
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex (&yylval, &yylloc, yyscanner);
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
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
      if (yytable_value_is_error (yyn))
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
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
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
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 5: /* item: function_decl  */
#line 137 "compiler/parser/parser.y"
      {
          driver.getAST()->addFunction(banglascript::FunctionDeclPtr((yyvsp[0].func_node)));
      }
#line 1718 "compiler/generated/parser.tab.cpp"
    break;

  case 6: /* item: statement  */
#line 141 "compiler/parser/parser.y"
      {
          driver.getAST()->addStatement(banglascript::StmtPtr((yyvsp[0].stmt_node)));
      }
#line 1726 "compiler/generated/parser.tab.cpp"
    break;

  case 7: /* type: "sonkha"  */
#line 147 "compiler/parser/parser.y"
                          { (yyval.data_type) = banglascript::DataType::Sonkha; }
#line 1732 "compiler/generated/parser.tab.cpp"
    break;

  case 8: /* type: "dosomik"  */
#line 148 "compiler/parser/parser.y"
                          { (yyval.data_type) = banglascript::DataType::Dosomik; }
#line 1738 "compiler/generated/parser.tab.cpp"
    break;

  case 9: /* type: "bakya"  */
#line 149 "compiler/parser/parser.y"
                          { (yyval.data_type) = banglascript::DataType::Bakya; }
#line 1744 "compiler/generated/parser.tab.cpp"
    break;

  case 10: /* type: "sotti"  */
#line 150 "compiler/parser/parser.y"
                          { (yyval.data_type) = banglascript::DataType::Sotti; }
#line 1750 "compiler/generated/parser.tab.cpp"
    break;

  case 11: /* type: "shunno"  */
#line 151 "compiler/parser/parser.y"
                          { (yyval.data_type) = banglascript::DataType::Shunno; }
#line 1756 "compiler/generated/parser.tab.cpp"
    break;

  case 12: /* function_decl: "kaj" type TOKEN_IDENTIFIER "(" param_list ")" block  */
#line 156 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-4].str_val));
          free((yyvsp[-4].str_val));
          auto body = std::unique_ptr<banglascript::BlockStmt>(static_cast<banglascript::BlockStmt*>((yyvsp[0].stmt_node)));
          auto fn = new banglascript::FunctionDecl((yyvsp[-5].data_type), name, *(yyvsp[-2].param_list), std::move(body));
          delete (yyvsp[-2].param_list);
          (yyval.func_node) = fn;
      }
#line 1769 "compiler/generated/parser.tab.cpp"
    break;

  case 13: /* function_decl: "kaj" TOKEN_IDENTIFIER "(" param_list ")" block  */
#line 165 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-4].str_val));
          free((yyvsp[-4].str_val));
          auto body = std::unique_ptr<banglascript::BlockStmt>(static_cast<banglascript::BlockStmt*>((yyvsp[0].stmt_node)));
          auto fn = new banglascript::FunctionDecl(banglascript::DataType::Unknown, name, *(yyvsp[-2].param_list), std::move(body));
          delete (yyvsp[-2].param_list);
          (yyval.func_node) = fn;
      }
#line 1782 "compiler/generated/parser.tab.cpp"
    break;

  case 14: /* param_list: %empty  */
#line 176 "compiler/parser/parser.y"
                   { (yyval.param_list) = new std::vector<banglascript::Parameter>(); }
#line 1788 "compiler/generated/parser.tab.cpp"
    break;

  case 15: /* param_list: params  */
#line 177 "compiler/parser/parser.y"
                   { (yyval.param_list) = (yyvsp[0].param_list); }
#line 1794 "compiler/generated/parser.tab.cpp"
    break;

  case 16: /* params: type TOKEN_IDENTIFIER  */
#line 182 "compiler/parser/parser.y"
      {
          auto list = new std::vector<banglascript::Parameter>();
          list->emplace_back((yyvsp[-1].data_type), std::string((yyvsp[0].str_val)));
          free((yyvsp[0].str_val));
          (yyval.param_list) = list;
      }
#line 1805 "compiler/generated/parser.tab.cpp"
    break;

  case 17: /* params: params "," type TOKEN_IDENTIFIER  */
#line 189 "compiler/parser/parser.y"
      {
          (yyvsp[-3].param_list)->emplace_back((yyvsp[-1].data_type), std::string((yyvsp[0].str_val)));
          free((yyvsp[0].str_val));
          (yyval.param_list) = (yyvsp[-3].param_list);
      }
#line 1815 "compiler/generated/parser.tab.cpp"
    break;

  case 28: /* var_decl: type TOKEN_IDENTIFIER ";"  */
#line 211 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-1].str_val));
          free((yyvsp[-1].str_val));
          (yyval.stmt_node) = new banglascript::VarDeclStmt((yyvsp[-2].data_type), name, nullptr);
      }
#line 1825 "compiler/generated/parser.tab.cpp"
    break;

  case 29: /* var_decl: type TOKEN_IDENTIFIER "=" expression ";"  */
#line 217 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-3].str_val));
          free((yyvsp[-3].str_val));
          (yyval.stmt_node) = new banglascript::VarDeclStmt((yyvsp[-4].data_type), name, banglascript::ExprPtr((yyvsp[-1].expr_node)));
      }
#line 1835 "compiler/generated/parser.tab.cpp"
    break;

  case 30: /* var_decl: type TOKEN_IDENTIFIER "[" TOKEN_INT_LITERAL "]" ";"  */
#line 223 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-4].str_val));
          free((yyvsp[-4].str_val));
          std::vector<int> dims = { static_cast<int>((yyvsp[-2].int_val)) };
          (yyval.stmt_node) = new banglascript::ArrayDeclStmt((yyvsp[-5].data_type), name, std::move(dims));
      }
#line 1846 "compiler/generated/parser.tab.cpp"
    break;

  case 31: /* var_decl: type TOKEN_IDENTIFIER "[" TOKEN_INT_LITERAL "]" "=" "{" flat_init_list "}" ";"  */
#line 230 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-8].str_val));
          free((yyvsp[-8].str_val));
          std::vector<int> dims = { static_cast<int>((yyvsp[-6].int_val)) };
          (yyval.stmt_node) = new banglascript::ArrayDeclStmt((yyvsp[-9].data_type), name, std::move(dims), std::move(*(yyvsp[-2].expr_list)));
          delete (yyvsp[-2].expr_list);
      }
#line 1858 "compiler/generated/parser.tab.cpp"
    break;

  case 32: /* var_decl: type TOKEN_IDENTIFIER "[" TOKEN_INT_LITERAL "]" "[" TOKEN_INT_LITERAL "]" ";"  */
#line 238 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-7].str_val));
          free((yyvsp[-7].str_val));
          std::vector<int> dims = { static_cast<int>((yyvsp[-5].int_val)), static_cast<int>((yyvsp[-2].int_val)) };
          (yyval.stmt_node) = new banglascript::ArrayDeclStmt((yyvsp[-8].data_type), name, std::move(dims));
      }
#line 1869 "compiler/generated/parser.tab.cpp"
    break;

  case 33: /* var_decl: type TOKEN_IDENTIFIER "[" TOKEN_INT_LITERAL "]" "[" TOKEN_INT_LITERAL "]" "=" "{" flat_init_rows "}" ";"  */
#line 245 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-11].str_val));
          free((yyvsp[-11].str_val));
          std::vector<int> dims = { static_cast<int>((yyvsp[-9].int_val)), static_cast<int>((yyvsp[-6].int_val)) };
          (yyval.stmt_node) = new banglascript::ArrayDeclStmt((yyvsp[-12].data_type), name, std::move(dims), std::move(*(yyvsp[-2].expr_list)));
          delete (yyvsp[-2].expr_list);
      }
#line 1881 "compiler/generated/parser.tab.cpp"
    break;

  case 34: /* flat_init_list: expression  */
#line 256 "compiler/parser/parser.y"
      {
          (yyval.expr_list) = new std::vector<banglascript::ExprPtr>();
          (yyval.expr_list)->push_back(banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 1890 "compiler/generated/parser.tab.cpp"
    break;

  case 35: /* flat_init_list: flat_init_list "," expression  */
#line 261 "compiler/parser/parser.y"
      {
          (yyvsp[-2].expr_list)->push_back(banglascript::ExprPtr((yyvsp[0].expr_node)));
          (yyval.expr_list) = (yyvsp[-2].expr_list);
      }
#line 1899 "compiler/generated/parser.tab.cpp"
    break;

  case 36: /* flat_init_rows: "{" flat_init_list "}"  */
#line 269 "compiler/parser/parser.y"
      {
          (yyval.expr_list) = (yyvsp[-1].expr_list);
      }
#line 1907 "compiler/generated/parser.tab.cpp"
    break;

  case 37: /* flat_init_rows: flat_init_rows "," "{" flat_init_list "}"  */
#line 273 "compiler/parser/parser.y"
      {
          for (auto& e : *(yyvsp[-1].expr_list)) {
              (yyvsp[-4].expr_list)->push_back(std::move(e));
          }
          delete (yyvsp[-1].expr_list);
          (yyval.expr_list) = (yyvsp[-4].expr_list);
      }
#line 1919 "compiler/generated/parser.tab.cpp"
    break;

  case 38: /* if_statement: "jodi" "(" expression ")" statement  */
#line 284 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::IfStmt(banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::StmtPtr((yyvsp[0].stmt_node)), nullptr);
      }
#line 1927 "compiler/generated/parser.tab.cpp"
    break;

  case 39: /* if_statement: "jodi" "(" expression ")" statement "nahole" statement  */
#line 288 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::IfStmt(banglascript::ExprPtr((yyvsp[-4].expr_node)), banglascript::StmtPtr((yyvsp[-2].stmt_node)), banglascript::StmtPtr((yyvsp[0].stmt_node)));
      }
#line 1935 "compiler/generated/parser.tab.cpp"
    break;

  case 40: /* while_statement: "jotokhon" "(" expression ")" statement  */
#line 295 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::WhileStmt(banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::StmtPtr((yyvsp[0].stmt_node)));
      }
#line 1943 "compiler/generated/parser.tab.cpp"
    break;

  case 41: /* break_statement: "bondho" ";"  */
#line 302 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::BreakStmt();
      }
#line 1951 "compiler/generated/parser.tab.cpp"
    break;

  case 42: /* continue_statement: "chaliyejao" ";"  */
#line 309 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::ContinueStmt();
      }
#line 1959 "compiler/generated/parser.tab.cpp"
    break;

  case 43: /* return_statement: "ferot" ";"  */
#line 316 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::ReturnStmt(nullptr);
      }
#line 1967 "compiler/generated/parser.tab.cpp"
    break;

  case 44: /* return_statement: "ferot" expression ";"  */
#line 320 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::ReturnStmt(banglascript::ExprPtr((yyvsp[-1].expr_node)));
      }
#line 1975 "compiler/generated/parser.tab.cpp"
    break;

  case 45: /* print_statement: "dekhao" "(" expression ")" ";"  */
#line 327 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::PrintStmt(banglascript::ExprPtr((yyvsp[-2].expr_node)));
      }
#line 1983 "compiler/generated/parser.tab.cpp"
    break;

  case 46: /* input_statement: "nao" "(" TOKEN_IDENTIFIER ")" ";"  */
#line 334 "compiler/parser/parser.y"
      {
          std::string target((yyvsp[-2].str_val));
          free((yyvsp[-2].str_val));
          (yyval.stmt_node) = new banglascript::InputStmt(target);
      }
#line 1993 "compiler/generated/parser.tab.cpp"
    break;

  case 47: /* expr_statement: expression ";"  */
#line 343 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::ExprStmt(banglascript::ExprPtr((yyvsp[-1].expr_node)));
      }
#line 2001 "compiler/generated/parser.tab.cpp"
    break;

  case 48: /* block: "{" statement_list "}"  */
#line 350 "compiler/parser/parser.y"
      {
          (yyval.stmt_node) = new banglascript::BlockStmt(std::move(*(yyvsp[-1].stmt_list)));
          delete (yyvsp[-1].stmt_list);
      }
#line 2010 "compiler/generated/parser.tab.cpp"
    break;

  case 49: /* statement_list: %empty  */
#line 358 "compiler/parser/parser.y"
      {
          (yyval.stmt_list) = new std::vector<banglascript::StmtPtr>();
      }
#line 2018 "compiler/generated/parser.tab.cpp"
    break;

  case 50: /* statement_list: statement_list statement  */
#line 362 "compiler/parser/parser.y"
      {
          (yyvsp[-1].stmt_list)->push_back(banglascript::StmtPtr((yyvsp[0].stmt_node)));
          (yyval.stmt_list) = (yyvsp[-1].stmt_list);
      }
#line 2027 "compiler/generated/parser.tab.cpp"
    break;

  case 51: /* expression: TOKEN_IDENTIFIER "=" expression  */
#line 370 "compiler/parser/parser.y"
      {
          std::string target((yyvsp[-2].str_val));
          free((yyvsp[-2].str_val));
          (yyval.expr_node) = new banglascript::AssignExpr(target, banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2037 "compiler/generated/parser.tab.cpp"
    break;

  case 52: /* expression: expression "+" expression  */
#line 376 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::Add, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2045 "compiler/generated/parser.tab.cpp"
    break;

  case 53: /* expression: expression "-" expression  */
#line 380 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::Subtract, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2053 "compiler/generated/parser.tab.cpp"
    break;

  case 54: /* expression: expression "*" expression  */
#line 384 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::Multiply, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2061 "compiler/generated/parser.tab.cpp"
    break;

  case 55: /* expression: expression "/" expression  */
#line 388 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::Divide, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2069 "compiler/generated/parser.tab.cpp"
    break;

  case 56: /* expression: expression "%" expression  */
#line 392 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::Modulo, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2077 "compiler/generated/parser.tab.cpp"
    break;

  case 57: /* expression: expression "==" expression  */
#line 396 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::Equal, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2085 "compiler/generated/parser.tab.cpp"
    break;

  case 58: /* expression: expression "!=" expression  */
#line 400 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::NotEqual, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2093 "compiler/generated/parser.tab.cpp"
    break;

  case 59: /* expression: expression "<" expression  */
#line 404 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::Less, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2101 "compiler/generated/parser.tab.cpp"
    break;

  case 60: /* expression: expression "<=" expression  */
#line 408 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::LessEq, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2109 "compiler/generated/parser.tab.cpp"
    break;

  case 61: /* expression: expression ">" expression  */
#line 412 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::Greater, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2117 "compiler/generated/parser.tab.cpp"
    break;

  case 62: /* expression: expression ">=" expression  */
#line 416 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::GreaterEq, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2125 "compiler/generated/parser.tab.cpp"
    break;

  case 63: /* expression: expression "&&" expression  */
#line 420 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::LogicalAnd, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2133 "compiler/generated/parser.tab.cpp"
    break;

  case 64: /* expression: expression "||" expression  */
#line 424 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::BinaryExpr(banglascript::BinaryOp::LogicalOr, banglascript::ExprPtr((yyvsp[-2].expr_node)), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2141 "compiler/generated/parser.tab.cpp"
    break;

  case 65: /* expression: "-" expression  */
#line 428 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::UnaryExpr(banglascript::UnaryOp::Negate, banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2149 "compiler/generated/parser.tab.cpp"
    break;

  case 66: /* expression: "!" expression  */
#line 432 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::UnaryExpr(banglascript::UnaryOp::LogicalNot, banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2157 "compiler/generated/parser.tab.cpp"
    break;

  case 67: /* expression: TOKEN_IDENTIFIER "(" arg_list ")"  */
#line 436 "compiler/parser/parser.y"
      {
          std::string callee((yyvsp[-3].str_val));
          free((yyvsp[-3].str_val));
          (yyval.expr_node) = new banglascript::CallExpr(callee, std::move(*(yyvsp[-1].expr_list)));
          delete (yyvsp[-1].expr_list);
      }
#line 2168 "compiler/generated/parser.tab.cpp"
    break;

  case 68: /* expression: "(" expression ")"  */
#line 443 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = (yyvsp[-1].expr_node);
      }
#line 2176 "compiler/generated/parser.tab.cpp"
    break;

  case 69: /* expression: TOKEN_IDENTIFIER "[" expression "]" "=" expression  */
#line 447 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-5].str_val));
          free((yyvsp[-5].str_val));
          std::vector<banglascript::ExprPtr> idx;
          idx.push_back(banglascript::ExprPtr((yyvsp[-3].expr_node)));
          (yyval.expr_node) = new banglascript::ArrayAssignExpr(name, std::move(idx), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2188 "compiler/generated/parser.tab.cpp"
    break;

  case 70: /* expression: TOKEN_IDENTIFIER "[" expression "]" "[" expression "]" "=" expression  */
#line 455 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-8].str_val));
          free((yyvsp[-8].str_val));
          std::vector<banglascript::ExprPtr> idx;
          idx.push_back(banglascript::ExprPtr((yyvsp[-6].expr_node)));
          idx.push_back(banglascript::ExprPtr((yyvsp[-3].expr_node)));
          (yyval.expr_node) = new banglascript::ArrayAssignExpr(name, std::move(idx), banglascript::ExprPtr((yyvsp[0].expr_node)));
      }
#line 2201 "compiler/generated/parser.tab.cpp"
    break;

  case 71: /* expression: TOKEN_IDENTIFIER "[" expression "]"  */
#line 464 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-3].str_val));
          free((yyvsp[-3].str_val));
          std::vector<banglascript::ExprPtr> idx;
          idx.push_back(banglascript::ExprPtr((yyvsp[-1].expr_node)));
          (yyval.expr_node) = new banglascript::ArrayAccessExpr(name, std::move(idx));
      }
#line 2213 "compiler/generated/parser.tab.cpp"
    break;

  case 72: /* expression: TOKEN_IDENTIFIER "[" expression "]" "[" expression "]"  */
#line 472 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[-6].str_val));
          free((yyvsp[-6].str_val));
          std::vector<banglascript::ExprPtr> idx;
          idx.push_back(banglascript::ExprPtr((yyvsp[-4].expr_node)));
          idx.push_back(banglascript::ExprPtr((yyvsp[-1].expr_node)));
          (yyval.expr_node) = new banglascript::ArrayAccessExpr(name, std::move(idx));
      }
#line 2226 "compiler/generated/parser.tab.cpp"
    break;

  case 73: /* expression: TOKEN_IDENTIFIER  */
#line 481 "compiler/parser/parser.y"
      {
          std::string name((yyvsp[0].str_val));
          free((yyvsp[0].str_val));
          (yyval.expr_node) = new banglascript::VariableExpr(name);
      }
#line 2236 "compiler/generated/parser.tab.cpp"
    break;

  case 74: /* expression: TOKEN_INT_LITERAL  */
#line 487 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::LiteralExpr((yyvsp[0].int_val), banglascript::DataType::Sonkha);
      }
#line 2244 "compiler/generated/parser.tab.cpp"
    break;

  case 75: /* expression: TOKEN_FLOAT_LITERAL  */
#line 491 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::LiteralExpr((yyvsp[0].float_val), banglascript::DataType::Dosomik);
      }
#line 2252 "compiler/generated/parser.tab.cpp"
    break;

  case 76: /* expression: TOKEN_STRING_LITERAL  */
#line 495 "compiler/parser/parser.y"
      {
          std::string str((yyvsp[0].str_val));
          free((yyvsp[0].str_val));
          (yyval.expr_node) = new banglascript::LiteralExpr(str, banglascript::DataType::Bakya);
      }
#line 2262 "compiler/generated/parser.tab.cpp"
    break;

  case 77: /* expression: "true"  */
#line 501 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::LiteralExpr(true, banglascript::DataType::Sotti);
      }
#line 2270 "compiler/generated/parser.tab.cpp"
    break;

  case 78: /* expression: "false"  */
#line 505 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::LiteralExpr(false, banglascript::DataType::Sotti);
      }
#line 2278 "compiler/generated/parser.tab.cpp"
    break;

  case 79: /* expression: "nao" "(" ")"  */
#line 509 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::InputExpr();
      }
#line 2286 "compiler/generated/parser.tab.cpp"
    break;

  case 80: /* expression: "nao" "(" expression ")"  */
#line 513 "compiler/parser/parser.y"
      {
          (yyval.expr_node) = new banglascript::InputExpr(banglascript::ExprPtr((yyvsp[-1].expr_node)));
      }
#line 2294 "compiler/generated/parser.tab.cpp"
    break;

  case 81: /* arg_list: %empty  */
#line 519 "compiler/parser/parser.y"
                  { (yyval.expr_list) = new std::vector<banglascript::ExprPtr>(); }
#line 2300 "compiler/generated/parser.tab.cpp"
    break;

  case 82: /* arg_list: args  */
#line 520 "compiler/parser/parser.y"
                  { (yyval.expr_list) = (yyvsp[0].expr_list); }
#line 2306 "compiler/generated/parser.tab.cpp"
    break;

  case 83: /* args: expression  */
#line 525 "compiler/parser/parser.y"
      {
          auto list = new std::vector<banglascript::ExprPtr>();
          list->push_back(banglascript::ExprPtr((yyvsp[0].expr_node)));
          (yyval.expr_list) = list;
      }
#line 2316 "compiler/generated/parser.tab.cpp"
    break;

  case 84: /* args: args "," expression  */
#line 531 "compiler/parser/parser.y"
      {
          (yyvsp[-2].expr_list)->push_back(banglascript::ExprPtr((yyvsp[0].expr_node)));
          (yyval.expr_list) = (yyvsp[-2].expr_list);
      }
#line 2325 "compiler/generated/parser.tab.cpp"
    break;


#line 2329 "compiler/generated/parser.tab.cpp"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (&yylloc, driver, yyscanner, yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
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
                      yytoken, &yylval, &yylloc, driver, yyscanner);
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
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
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
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp, driver, yyscanner);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (&yylloc, driver, yyscanner, YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc, driver, yyscanner);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp, driver, yyscanner);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 537 "compiler/parser/parser.y"


void yyerror(YYLTYPE* loc, banglascript::Driver& driver, void* yyscanner, const char* msg) {
    (void)yyscanner;
    banglascript::SourcePosition pos(driver.getFilename(), loc ? loc->first_line : 1, loc ? loc->first_column : 1);
    driver.getDiagnostics().error(banglascript::SourceSpan(pos), msg);
}
