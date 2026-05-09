
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.
   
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
#define YYBISON_VERSION "2.4.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 1 "syn.y"

#define TS1_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TS1.h"


int yylex(void);
int yyerror(char *);
void err_sem(const char *type_err, const char *entite);
extern int line, colo;

char saveFnom[25] = "GLOBAL";
float lastConstVal = 0.0;
char lastConstType[20];

char pendingIds[100][20];
int pendingCount = 0;
int tailleTab = 0;


/* AJOUT:STRUCTURES ET FONCTIONS DES QUADRUPLETS  */


typedef struct {
    char opr[20];
    char op1[50];
    char op2[50];
    char res[50];
} Quad;

Quad quads[1000];
int qc = 0;
int cptTemp = 1;
int quad_active[1000] = {0};

#define ASSEMBLY_GEN_IMPLEMENTATION
#include "assembly_gen.h"

void quadr(const char *opr, const char *op1, const char *op2, const char *res) {
    strcpy(quads[qc].opr, opr);
    strcpy(quads[qc].op1, op1);
    strcpy(quads[qc].op2, op2);
    strcpy(quads[qc].res, res);
    quad_active[qc] = 1;
    qc++;
}

void ajour_quad(int num_quad, int colon_quad, const char *val) {
    if (colon_quad == 1) strcpy(quads[num_quad].op1, val);
    else if (colon_quad == 2) strcpy(quads[num_quad].op2, val);
    else if (colon_quad == 3) strcpy(quads[num_quad].res, val);
}

int is_number(const char *s)
{
    if (!s || !*s) return 0;
    char *end;
    strtod(s, &end);
    return (*end == '\0');
}

int is_zero_num(const char *s)
{
    if (!is_number(s)) return 0;
    return fabs(strtod(s, NULL)) < 1e-9;
}

int is_one_num(const char *s)
{
    if (!is_number(s)) return 0;
    return fabs(strtod(s, NULL) - 1.0) < 1e-9;
}

/* ---- Helpers pour les operandes ---- */

int is_array_access(const char *s) {
    return s && strchr(s, '[') != NULL;
}

int is_temp_var(const char *s) {
    int i;
    if (!s || s[0] != 'T') return 0;
    for (i = 1; s[i]; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
    }
    return i > 1;
}

int is_control_flow(const char *op)
{
    return strcmp(op, "BZ") == 0 || strcmp(op, "BR") == 0;
}

int is_io_op(const char *op)
{
    return strcmp(op, "IN") == 0 || strcmp(op, "OUT") == 0;
}

/* ---- Constant Folding ---- */

void fold_constants()
{
    int i;
    char buf[64];
    for (i = 0; i < qc; i++) {
        if (!quad_active[i]) continue;
        char *op = quads[i].opr;

        if ((strcmp(op, "+") == 0 || strcmp(op, "-") == 0 ||
             strcmp(op, "*") == 0 || strcmp(op, "/") == 0 ||
             strcmp(op, ">") == 0 || strcmp(op, "<") == 0 ||
             strcmp(op, ">=") == 0 || strcmp(op, "<=") == 0 ||
             strcmp(op, "==") == 0 || strcmp(op, "!=") == 0)
            && is_number(quads[i].op1) && is_number(quads[i].op2))
        {
            double a = atof(quads[i].op1);
            double b = atof(quads[i].op2);
            double result = 0;
            int fold = 1;

            if      (strcmp(op, "+") == 0)  result = a + b;
            else if (strcmp(op, "-") == 0)  result = a - b;
            else if (strcmp(op, "*") == 0)  result = a * b;
            else if (strcmp(op, "/") == 0) {
                if (fabs(b) < 1e-9) { fold = 0; }
                else                 { result = a / b; }
            }
            else if (strcmp(op, ">") == 0)  result = a > b;
            else if (strcmp(op, "<") == 0)  result = a < b;
            else if (strcmp(op, ">=") == 0) result = a >= b;
            else if (strcmp(op, "<=") == 0) result = a <= b;
            else if (strcmp(op, "==") == 0) result = (fabs(a - b) < 1e-9) ? 1 : 0;
            else if (strcmp(op, "!=") == 0) result = (fabs(a - b) >= 1e-9) ? 1 : 0;

            if (fold) {
                snprintf(buf, sizeof(buf), "%g", result);
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, buf);
                quads[i].op2[0] = '\0';
            }
        }
        else if (strcmp(op, "AND") == 0 && is_number(quads[i].op1) && is_number(quads[i].op2)) {
            snprintf(buf, sizeof(buf), "%g",
                     (!is_zero_num(quads[i].op1) && !is_zero_num(quads[i].op2)) ? 1.0 : 0.0);
            strcpy(quads[i].opr, "="); strcpy(quads[i].op1, buf); quads[i].op2[0] = '\0';
        }
        else if (strcmp(op, "OR") == 0 && is_number(quads[i].op1) && is_number(quads[i].op2)) {
            snprintf(buf, sizeof(buf), "%g",
                     (!is_zero_num(quads[i].op1) || !is_zero_num(quads[i].op2)) ? 1.0 : 0.0);
            strcpy(quads[i].opr, "="); strcpy(quads[i].op1, buf); quads[i].op2[0] = '\0';
        }
        else if (strcmp(op, "NOT") == 0 && is_number(quads[i].op1)) {
            snprintf(buf, sizeof(buf), "%g", is_zero_num(quads[i].op1) ? 1.0 : 0.0);
            strcpy(quads[i].opr, "="); strcpy(quads[i].op1, buf); quads[i].op2[0] = '\0';
        }
    }
}

/* ---- Algebraic Simplification (includes AND/OR with 0/1) ---- */

void simplify_algebraic()
{
    int i;
    for (i = 0; i < qc; i++) {
        if (!quad_active[i]) continue;
        char *op = quads[i].opr;

        if (strcmp(op, "+") == 0) {
            if (is_zero_num(quads[i].op1)) {
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, quads[i].op2);
                quads[i].op2[0] = '\0';
            } else if (is_zero_num(quads[i].op2)) {
                strcpy(quads[i].opr, "=");
                quads[i].op2[0] = '\0';
            }
        }
        else if (strcmp(op, "-") == 0) {
            if (is_zero_num(quads[i].op2)) {
                strcpy(quads[i].opr, "=");
                quads[i].op2[0] = '\0';
            }
            else if (strcmp(quads[i].op1, quads[i].op2) == 0) {
                /* x - x = 0 */
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, "0");
                quads[i].op2[0] = '\0';
            }
        }
        else if (strcmp(op, "*") == 0) {
            if (is_zero_num(quads[i].op1) || is_zero_num(quads[i].op2)) {
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, "0");
                quads[i].op2[0] = '\0';
            } else if (is_one_num(quads[i].op1)) {
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, quads[i].op2);
                quads[i].op2[0] = '\0';
            } else if (is_one_num(quads[i].op2)) {
                strcpy(quads[i].opr, "=");
                quads[i].op2[0] = '\0';
            }
        }
        else if (strcmp(op, "/") == 0) {
            if (is_one_num(quads[i].op2)) {
                strcpy(quads[i].opr, "=");
                quads[i].op2[0] = '\0';
            }
            else if (is_zero_num(quads[i].op1)) {
                /* 0 / x = 0 */
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, "0");
                quads[i].op2[0] = '\0';
            }
        }
        /* AND simplifications partielles */
        else if (strcmp(op, "AND") == 0) {
            if (is_zero_num(quads[i].op1) || is_zero_num(quads[i].op2)) {
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, "0");
                quads[i].op2[0] = '\0';
            } else if (is_one_num(quads[i].op1)) {
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, quads[i].op2);
                quads[i].op2[0] = '\0';
            } else if (is_one_num(quads[i].op2)) {
                strcpy(quads[i].opr, "=");
                quads[i].op2[0] = '\0';
            }
        }
        /* OR simplifications partielles */
        else if (strcmp(op, "OR") == 0) {
            if (is_one_num(quads[i].op1) || is_one_num(quads[i].op2)) {
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, "1");
                quads[i].op2[0] = '\0';
            } else if (is_zero_num(quads[i].op1)) {
                strcpy(quads[i].opr, "=");
                strcpy(quads[i].op1, quads[i].op2);
                quads[i].op2[0] = '\0';
            } else if (is_zero_num(quads[i].op2)) {
                strcpy(quads[i].opr, "=");
                quads[i].op2[0] = '\0';
            }
        }
    }
}

/* ---- Global Constant Propagation ----
   Propage les variables definies exactement une seule fois (jamais redefinies) */

void propagate_global_constants()
{
    int i, j;
    for (i = 0; i < qc; i++) {
        if (!quad_active[i]) continue;
        if (strcmp(quads[i].opr, "=") != 0) continue;
        if (!is_number(quads[i].op1) || quads[i].op2[0] != '\0') continue;
        if (is_array_access(quads[i].res)) continue;

        char *var = quads[i].res;

        /* Verifier si cette variable est redefinie ailleurs */
        int redefined = 0;
        for (j = 0; j < qc; j++) {
            if (j == i || !quad_active[j]) continue;
            if (strcmp(quads[j].res, var) == 0) { redefined = 1; break; }
        }

        if (!redefined) {
            /* Variable constante globale : propager partout */
            for (j = 0; j < qc; j++) {
                if (j == i || !quad_active[j]) continue;
                if (is_io_op(quads[j].opr)) continue;
                if (strcmp(quads[j].op1, var) == 0)
                    strcpy(quads[j].op1, quads[i].op1);
                if (strcmp(quads[j].op2, var) == 0)
                    strcpy(quads[j].op2, quads[i].op1);
            }
        }
    }
}

/* ---- Local Constant Propagation (per basic block) ---- */

void propagate_constants_local()
{
    int i, j;
    int is_target[1000] = {0};

    /* Identifier toutes les cibles de branchement */
    for (i = 0; i < qc; i++) {
        if (!quad_active[i]) continue;
        if (is_control_flow(quads[i].opr)) {
            int target = atoi(quads[i].res);
            if (target >= 0 && target < 1000)
                is_target[target] = 1;
        }
    }

    for (i = 0; i < qc; i++) {
        if (!quad_active[i]) continue;
        if (strcmp(quads[i].opr, "=") != 0) continue;
        if (!is_number(quads[i].op1) || quads[i].op2[0] != '\0') continue;
        if (is_array_access(quads[i].res)) continue;

        /* Propager dans le meme bloc de base */
        for (j = i + 1; j < qc; j++) {
            if (!quad_active[j]) continue;

            /* Arreter a une frontiere de bloc (cible de branchement) */
            if (is_target[j]) break;

            /* Si la variable est redefinie, arreter */
            if (strcmp(quads[j].res, quads[i].res) == 0) break;

            /* Remplacer les utilisations */
            if (strcmp(quads[j].op1, quads[i].res) == 0)
                strcpy(quads[j].op1, quads[i].op1);
            if (strcmp(quads[j].op2, quads[i].res) == 0)
                strcpy(quads[j].op2, quads[i].op1);

            /* Propager aussi dans le BZ (condition) puis arreter */
            if (is_control_flow(quads[j].opr)) break;
        }
    }
}

/* ---- Copy Propagation (per basic block) ----
   Si on a  = X , , Y  (X non-constante), remplacer Y par X dans le bloc */

void propagate_copies()
{
    int i, j;
    int is_target[1000] = {0};

    for (i = 0; i < qc; i++) {
        if (!quad_active[i]) continue;
        if (is_control_flow(quads[i].opr)) {
            int target = atoi(quads[i].res);
            if (target >= 0 && target < 1000)
                is_target[target] = 1;
        }
    }

    for (i = 0; i < qc; i++) {
        if (!quad_active[i]) continue;
        if (strcmp(quads[i].opr, "=") != 0) continue;
        if (quads[i].op2[0] != '\0') continue;
        if (is_array_access(quads[i].res)) continue;
        if (is_array_access(quads[i].op1)) continue;
        if (quads[i].op1[0] == '\0') continue;

        char *src = quads[i].op1;
        char *dst = quads[i].res;

        for (j = i + 1; j < qc; j++) {
            if (!quad_active[j]) continue;
            if (is_target[j]) break;

            /* Si src est redefini, la copie n'est plus valide */
            if (strcmp(quads[j].res, src) == 0 && !is_number(src)) break;
            /* Si dst est redefini, arreter */
            if (strcmp(quads[j].res, dst) == 0) break;

            if (strcmp(quads[j].op1, dst) == 0)
                strcpy(quads[j].op1, src);
            if (strcmp(quads[j].op2, dst) == 0)
                strcpy(quads[j].op2, src);

            if (is_control_flow(quads[j].opr)) break;
        }
    }
}

/* ---- Dead Temporary Elimination ----
   Supprimer les temporaires dont le resultat n'est jamais utilise */

void eliminate_dead_temps()
{
    int i, j, used;
    for (i = 0; i < qc; i++) {
        if (!quad_active[i]) continue;
        /* Ignorer les instructions de controle et d'E/S */
        if (is_control_flow(quads[i].opr)) continue;
        if (is_io_op(quads[i].opr)) continue;
        /* Ne traiter que les temporaires */
        if (!is_temp_var(quads[i].res)) continue;

        /* Verifier si ce temporaire est utilise quelque part */
        used = 0;
        for (j = 0; j < qc; j++) {
            if (j == i || !quad_active[j]) continue;
            if (strcmp(quads[j].op1, quads[i].res) == 0 ||
                strcmp(quads[j].op2, quads[i].res) == 0) {
                used = 1;
                break;
            }
            /* Verifier aussi dans les indices de tableau (ex: Tabint[T5]) */
            if (strstr(quads[j].op1, quads[i].res) || strstr(quads[j].op2, quads[i].res) ||
                strstr(quads[j].res, quads[i].res)) {
                used = 1;
                break;
            }
        }
        if (!used) {
            quad_active[i] = 0;
        }
    }
}

/* ---- Noop Assignment Elimination ---- */

void eliminate_noop_assignments()
{
    int i;
    for (i = 0; i < qc; i++) {
        if (!quad_active[i]) continue;
        if (strcmp(quads[i].opr, "=") == 0 && quads[i].op2[0] == '\0'
            && strcmp(quads[i].op1, quads[i].res) == 0) {
            quad_active[i] = 0;
        }
    }
}

/* ---- Main Optimization Driver ---- */

void optimize_quads()
{
    int pass;
    for (pass = 0; pass < 15; pass++) {
        propagate_global_constants();
        propagate_constants_local();
        fold_constants();
        simplify_algebraic();
        propagate_copies();
    }
    eliminate_dead_temps();
    eliminate_noop_assignments();
}

char* newTemp() {
    char* t = malloc(20);
    sprintf(t, "T%d", cptTemp++);
    return t;
}

void afficher_q() {
    printf("\n\t  CODE INTERMEDIAIRE (QUADRUPLETS) \n");
    int i;
    for(i = 0; i < qc; i++) {
        if (!quad_active[i])
            continue;
        printf("\t%03d - ( %-5s , %-12s , %-12s , %-12s )\n", i, quads[i].opr, quads[i].op1, quads[i].op2, quads[i].res);
    }
    printf("\t \n");
}

void afficher_q_state(const char *title) {
    printf("\n\t%s\n", title);
    int i;
    for(i = 0; i < qc; i++) {
        if (!quad_active[i])
            continue;
        printf("\t%03d - ( %-5s , %-12s , %-12s , %-12s )\n", i, quads[i].opr, quads[i].op1, quads[i].op2, quads[i].res);
    }
    printf("\t \n");
}


int nbErrors = 0;

void err_sem(const char *type_err, const char *entite)
{
    fprintf(stderr, "%s, ligne %d, colonne %d, %s\n", type_err, line, colo, entite);
    nbErrors++;
}

int est_num(const char *t)
{
    return strcmp(t,"INTEGER")==0 || strcmp(t,"FLOAT")==0;
}

int type_compatible(const char *t1, const char *t2)
{
    if(strcmp(t1,t2)==0) return 1;
    if(strcmp(t1,"FLOAT")==0 && strcmp(t2,"INTEGER")==0) return 1;
    return 0;
}

void add_pending(char *id)
{
    strcpy(pendingIds[pendingCount++], id);
}

void clear_pending()
{
    pendingCount = 0;
}

void declare_pending_vars(char *type)
{
    int i;
    for( i=0;i<pendingCount;i++)
    {
        if(doubleDeclaration(pendingIds[i],saveFnom))
            err_sem("Double declaration",pendingIds[i]);

        declarerEntite(pendingIds[i],"IDF",type,0,saveFnom,0,0);
    }
    clear_pending();
}


/* Line 189 of yacc.c  */
#line 591 "syn.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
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
     IDF = 258,
     OUTMSG = 259,
     ENTIER = 260,
     ENTIER_SGN = 261,
     REEL = 262,
     REEL_SGN = 263,
     mc_BEGPROJECT = 264,
     mc_SETUP = 265,
     mc_RUN = 266,
     mc_ENDPROJECT = 267,
     mc_DEFINE = 268,
     mc_CONST = 269,
     mc_INTEGER = 270,
     mc_FLOAT = 271,
     mc_IF = 272,
     mc_THEN = 273,
     mc_ELSE = 274,
     mc_ENDIF = 275,
     mc_LOOP = 276,
     mc_WHILE = 277,
     mc_ENDLOOP = 278,
     mc_FOR = 279,
     mc_IN = 280,
     mc_TO = 281,
     mc_ENDFOR = 282,
     mc_OUT = 283,
     AFF = 284,
     ADD = 285,
     SUB = 286,
     MUL = 287,
     DIV = 288,
     parou = 289,
     parfer = 290,
     acou = 291,
     acfer = 292,
     pvg = 293,
     dpt = 294,
     croou = 295,
     crofer = 296,
     vergule = 297,
     pt = 298,
     bar = 299,
     OR = 300,
     AND = 301,
     NON = 302,
     sup = 303,
     supegal = 304,
     inf = 305,
     infegal = 306,
     egal = 307,
     noegal = 308,
     ERROR = 309
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 214 of yacc.c  */
#line 518 "syn.y"

    int entier;
    float reel;
    char* str;
    /*  gérer le type ETle nom temporaire pour les quadruplets */
    struct {
        char type[20];
        char name[50];
        int is_const;
    } expr_val;



/* Line 214 of yacc.c  */
#line 695 "syn.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 707 "syn.tab.c"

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
# if YYENABLE_NLS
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
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   343

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  55
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  25
/* YYNRULES -- Number of rules.  */
#define YYNRULES  67
/* YYNRULES -- Number of states.  */
#define YYNSTATES  173

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   309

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
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,    17,    20,    24,    28,    30,    36,    44,
      52,    62,    70,    72,    76,    78,    80,    82,    84,    86,
      88,    91,    95,    99,   100,   102,   104,   106,   108,   110,
     112,   117,   119,   124,   129,   138,   139,   153,   154,   155,
     168,   169,   170,   184,   190,   196,   198,   202,   204,   206,
     211,   213,   217,   221,   225,   229,   233,   237,   241,   245,
     249,   253,   257,   261,   264,   266,   271,   273
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      56,     0,    -1,     9,     3,    38,    10,    39,    57,    11,
      39,    36,    62,    37,    12,    38,    -1,    57,    58,    -1,
      57,     1,    38,    -1,    57,    54,    38,    -1,    58,    -1,
      13,     3,    39,    60,    38,    -1,    13,     3,    44,    59,
      39,    60,    38,    -1,    13,     3,    39,    60,    29,    61,
      38,    -1,    13,     3,    39,    40,    60,    38,     5,    41,
      38,    -1,    14,     3,    39,    60,    29,    61,    38,    -1,
       3,    -1,    59,    44,     3,    -1,    15,    -1,    16,    -1,
       5,    -1,     7,    -1,     6,    -1,     8,    -1,    62,    63,
      -1,    62,     1,    38,    -1,    62,    54,    38,    -1,    -1,
      64,    -1,    67,    -1,    69,    -1,    72,    -1,    75,    -1,
      76,    -1,    65,    29,    79,    38,    -1,     3,    -1,     3,
      40,    79,    41,    -1,    17,    34,    79,    35,    -1,    66,
      18,    39,    36,    62,    37,    20,    38,    -1,    -1,    66,
      18,    39,    36,    62,    37,    68,    19,    36,    62,    37,
      20,    38,    -1,    -1,    -1,    21,    70,    22,    34,    79,
      35,    71,    36,    62,    37,    23,    38,    -1,    -1,    -1,
      24,     3,    25,    79,    73,    26,    79,    74,    36,    62,
      37,    27,    38,    -1,    25,    34,    65,    35,    38,    -1,
      28,    34,    77,    35,    38,    -1,    78,    -1,    78,    42,
      77,    -1,     4,    -1,     3,    -1,     3,    40,    79,    41,
      -1,    61,    -1,    79,    30,    79,    -1,    79,    31,    79,
      -1,    79,    32,    79,    -1,    79,    33,    79,    -1,    79,
      48,    79,    -1,    79,    49,    79,    -1,    79,    50,    79,
      -1,    79,    51,    79,    -1,    79,    52,    79,    -1,    79,
      53,    79,    -1,    79,    46,    79,    -1,    79,    45,    79,
      -1,    47,    79,    -1,     3,    -1,     3,    40,    79,    41,
      -1,    61,    -1,    34,    79,    35,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   568,   568,   580,   581,   582,   583,   586,   592,   598,
     612,   620,   637,   638,   642,   643,   647,   648,   649,   650,
     656,   657,   658,   659,   662,   663,   664,   665,   666,   667,
     673,   686,   699,   720,   731,   738,   737,   757,   761,   756,
     783,   799,   782,   831,   838,   842,   843,   847,   851,   858,
     868,   877,   888,   899,   910,   922,   933,   944,   955,   966,
     977,   988,   999,  1010,  1021,  1031,  1042,  1045
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "IDF", "OUTMSG", "ENTIER", "ENTIER_SGN",
  "REEL", "REEL_SGN", "mc_BEGPROJECT", "mc_SETUP", "mc_RUN",
  "mc_ENDPROJECT", "mc_DEFINE", "mc_CONST", "mc_INTEGER", "mc_FLOAT",
  "mc_IF", "mc_THEN", "mc_ELSE", "mc_ENDIF", "mc_LOOP", "mc_WHILE",
  "mc_ENDLOOP", "mc_FOR", "mc_IN", "mc_TO", "mc_ENDFOR", "mc_OUT", "AFF",
  "ADD", "SUB", "MUL", "DIV", "parou", "parfer", "acou", "acfer", "pvg",
  "dpt", "croou", "crofer", "vergule", "pt", "bar", "OR", "AND", "NON",
  "sup", "supegal", "inf", "infegal", "egal", "noegal", "ERROR", "$accept",
  "S", "DECLS", "DECL", "VARLIST", "TYPE", "CONSTVAL", "INSTLIST", "INST",
  "AFCT", "LVALUE", "IF_START", "IF_STATEMENT", "@1", "WHILE_STATEMENT",
  "@2", "@3", "FOR_STATEMENT", "@4", "@5", "INPUT_STATEMENT",
  "OUTPUT_STATEMENT", "OUTLIST", "OUTITEM", "EXPRESSION", 0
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
     305,   306,   307,   308,   309
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    55,    56,    57,    57,    57,    57,    58,    58,    58,
      58,    58,    59,    59,    60,    60,    61,    61,    61,    61,
      62,    62,    62,    62,    63,    63,    63,    63,    63,    63,
      64,    65,    65,    66,    67,    68,    67,    70,    71,    69,
      73,    74,    72,    75,    76,    77,    77,    78,    78,    78,
      78,    79,    79,    79,    79,    79,    79,    79,    79,    79,
      79,    79,    79,    79,    79,    79,    79,    79
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,    13,     2,     3,     3,     1,     5,     7,     7,
       9,     7,     1,     3,     1,     1,     1,     1,     1,     1,
       2,     3,     3,     0,     1,     1,     1,     1,     1,     1,
       4,     1,     4,     4,     8,     0,    13,     0,     0,    12,
       0,     0,    13,     5,     5,     1,     3,     1,     1,     4,
       1,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     2,     1,     4,     1,     3
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     1,     0,     0,     0,     0,     0,
       0,     6,     0,     0,     0,     0,     0,     3,     0,     0,
       0,     4,     0,     5,    14,    15,     0,     0,    12,     0,
       0,    23,     0,     0,     7,     0,     0,     0,     0,     0,
      16,    18,    17,    19,     0,     0,    13,     0,     0,    31,
       0,    37,     0,     0,     0,     0,     0,    20,    24,     0,
       0,    25,    26,    27,    28,    29,     0,     9,     8,    11,
      21,     0,     0,     0,     0,     0,     0,     0,    22,     0,
       0,     0,    64,     0,     0,    66,     0,     0,     0,     0,
       0,    48,    47,    50,     0,    45,     2,     0,     0,    10,
       0,     0,    63,     0,     0,     0,     0,    32,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,    40,     0,
       0,     0,     0,    30,    23,     0,    67,    51,    52,    53,
      54,    62,    61,    55,    56,    57,    58,    59,    60,     0,
       0,    43,     0,    44,    46,     0,    65,    38,     0,    49,
      35,     0,    41,     0,     0,    23,     0,    34,     0,     0,
      23,    23,     0,     0,     0,     0,     0,     0,    39,     0,
       0,    42,    36
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     2,    10,    11,    29,    27,    85,    38,    57,    58,
      59,    60,    61,   154,    62,    73,   151,    63,   140,   156,
      64,    65,    94,    95,    86
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -124
static const yytype_int16 yypact[] =
{
      -3,    19,    33,    17,  -124,    49,    22,    -4,    59,    60,
      10,  -124,   -32,    27,    29,    30,    35,  -124,   -13,    74,
       1,  -124,    47,  -124,  -124,  -124,     1,   -24,  -124,   -26,
      58,  -124,    48,   128,  -124,     1,    88,   128,    51,    90,
    -124,  -124,  -124,  -124,    55,    69,  -124,    70,    71,    75,
      63,  -124,   115,    87,    91,   110,    86,  -124,  -124,    98,
     111,  -124,  -124,  -124,  -124,  -124,   100,  -124,  -124,  -124,
    -124,    23,    23,   109,   117,   142,    96,   108,  -124,    23,
     114,   112,   120,    23,    23,  -124,   126,   152,   113,    23,
     119,   121,  -124,  -124,   130,   124,  -124,   161,   132,  -124,
      23,   185,  -124,    23,    23,    23,    23,  -124,    23,    23,
      23,    23,    23,    23,    23,    23,  -124,    23,   281,   125,
      23,   131,    96,  -124,  -124,   209,  -124,     2,     2,  -124,
    -124,   195,   290,   107,   107,   107,   107,   243,   243,   233,
     136,  -124,   257,  -124,  -124,    57,  -124,  -124,    23,  -124,
     150,   137,   281,   148,   169,  -124,   144,  -124,   153,    89,
    -124,  -124,   167,    95,   127,   157,   181,   176,  -124,   183,
     184,  -124,  -124
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -124,  -124,  -124,   213,  -124,    45,   -33,  -123,  -124,  -124,
     149,  -124,  -124,  -124,  -124,  -124,  -124,  -124,  -124,  -124,
    -124,  -124,    97,  -124,   -64
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
      44,   145,    24,    25,    47,    33,     1,    18,    87,     8,
       9,    14,    19,    35,    34,    97,    24,    25,    36,   101,
     102,    15,     3,     8,     9,   118,    82,    26,    40,    41,
      42,    43,   159,     4,   105,   106,   125,   163,   164,   127,
     128,   129,   130,    93,   131,   132,   133,   134,   135,   136,
     137,   138,    48,   139,    49,     5,   142,    83,    48,     6,
      49,     7,    12,    13,    16,    30,    20,    21,    50,    22,
      84,    32,    51,    23,    50,    52,    53,    28,    51,    54,
      45,    52,    53,    31,   152,    54,    39,    37,    55,    93,
      48,    46,    49,    67,   150,    66,    48,    72,    49,    91,
      92,    40,    41,    42,    43,    56,    50,    68,    69,    70,
      51,    56,    50,    52,    53,    71,    51,    54,    74,    52,
      53,    75,    77,    54,    78,    76,   162,    79,    48,    80,
      49,    88,   166,    40,    41,    42,    43,   103,   104,   105,
     106,    81,    89,    56,    50,    49,    96,   117,    51,    56,
      99,    52,    53,    98,   119,    54,   103,   104,   105,   106,
     100,   120,   148,   141,   167,   121,   122,   107,   124,   143,
     153,   108,   109,   155,   110,   111,   112,   113,   114,   115,
     160,    56,   103,   104,   105,   106,   157,   116,   158,   161,
     165,   103,   104,   105,   106,   168,   170,   108,   109,   123,
     110,   111,   112,   113,   114,   115,   108,   109,   169,   110,
     111,   112,   113,   114,   115,   103,   104,   105,   106,   144,
     126,   171,   172,    17,    90,   103,   104,   105,   106,     0,
     108,   109,     0,   110,   111,   112,   113,   114,   115,   103,
     104,   105,   106,   110,   111,   112,   113,   114,   115,     0,
     146,     0,     0,     0,   108,   109,     0,   110,   111,   112,
     113,   114,   115,   103,   104,   105,   106,     0,   147,     0,
       0,     0,     0,   103,   104,   105,   106,     0,   108,   109,
       0,   110,   111,   112,   113,   114,   115,   103,   104,   105,
     106,   110,   111,   112,   113,     0,     0,     0,   149,     0,
       0,     0,   108,   109,     0,   110,   111,   112,   113,   114,
     115,   103,   104,   105,   106,     0,     0,     0,     0,     0,
     103,   104,   105,   106,     0,     0,   108,   109,     0,   110,
     111,   112,   113,   114,   115,   108,     0,     0,   110,   111,
     112,   113,   114,   115
};

static const yytype_int16 yycheck[] =
{
      33,   124,    15,    16,    37,    29,     9,    39,    72,    13,
      14,     1,    44,    39,    38,    79,    15,    16,    44,    83,
      84,    11,     3,    13,    14,    89,     3,    40,     5,     6,
       7,     8,   155,     0,    32,    33,   100,   160,   161,   103,
     104,   105,   106,    76,   108,   109,   110,   111,   112,   113,
     114,   115,     1,   117,     3,    38,   120,    34,     1,    10,
       3,    39,     3,     3,    54,    20,    39,    38,    17,    39,
      47,    26,    21,    38,    17,    24,    25,     3,    21,    28,
      35,    24,    25,    36,   148,    28,    38,    29,    37,   122,
       1,     3,     3,    38,    37,     5,     1,    34,     3,     3,
       4,     5,     6,     7,     8,    54,    17,    38,    38,    38,
      21,    54,    17,    24,    25,    40,    21,    28,     3,    24,
      25,    34,    12,    28,    38,    34,    37,    29,     1,    18,
       3,    22,    37,     5,     6,     7,     8,    30,    31,    32,
      33,    41,    25,    54,    17,     3,    38,    34,    21,    54,
      38,    24,    25,    39,    35,    28,    30,    31,    32,    33,
      40,    40,    26,    38,    37,    35,    42,    41,    36,    38,
      20,    45,    46,    36,    48,    49,    50,    51,    52,    53,
      36,    54,    30,    31,    32,    33,    38,    35,    19,    36,
      23,    30,    31,    32,    33,    38,    20,    45,    46,    38,
      48,    49,    50,    51,    52,    53,    45,    46,    27,    48,
      49,    50,    51,    52,    53,    30,    31,    32,    33,   122,
      35,    38,    38,    10,    75,    30,    31,    32,    33,    -1,
      45,    46,    -1,    48,    49,    50,    51,    52,    53,    30,
      31,    32,    33,    48,    49,    50,    51,    52,    53,    -1,
      41,    -1,    -1,    -1,    45,    46,    -1,    48,    49,    50,
      51,    52,    53,    30,    31,    32,    33,    -1,    35,    -1,
      -1,    -1,    -1,    30,    31,    32,    33,    -1,    45,    46,
      -1,    48,    49,    50,    51,    52,    53,    30,    31,    32,
      33,    48,    49,    50,    51,    -1,    -1,    -1,    41,    -1,
      -1,    -1,    45,    46,    -1,    48,    49,    50,    51,    52,
      53,    30,    31,    32,    33,    -1,    -1,    -1,    -1,    -1,
      30,    31,    32,    33,    -1,    -1,    45,    46,    -1,    48,
      49,    50,    51,    52,    53,    45,    -1,    -1,    48,    49,
      50,    51,    52,    53
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     9,    56,     3,     0,    38,    10,    39,    13,    14,
      57,    58,     3,     3,     1,    11,    54,    58,    39,    44,
      39,    38,    39,    38,    15,    16,    40,    60,     3,    59,
      60,    36,    60,    29,    38,    39,    44,    29,    62,    38,
       5,     6,     7,     8,    61,    60,     3,    61,     1,     3,
      17,    21,    24,    25,    28,    37,    54,    63,    64,    65,
      66,    67,    69,    72,    75,    76,     5,    38,    38,    38,
      38,    40,    34,    70,     3,    34,    34,    12,    38,    29,
      18,    41,     3,    34,    47,    61,    79,    79,    22,    25,
      65,     3,     4,    61,    77,    78,    38,    79,    39,    38,
      40,    79,    79,    30,    31,    32,    33,    41,    45,    46,
      48,    49,    50,    51,    52,    53,    35,    34,    79,    35,
      40,    35,    42,    38,    36,    79,    35,    79,    79,    79,
      79,    79,    79,    79,    79,    79,    79,    79,    79,    79,
      73,    38,    79,    38,    77,    62,    41,    35,    26,    41,
      37,    71,    79,    20,    68,    36,    74,    38,    19,    62,
      36,    36,    37,    62,    62,    23,    37,    37,    38,    27,
      20,    38,    38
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
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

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
# if YYLTYPE_IS_TRIVIAL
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
		  Type, Value); \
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
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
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
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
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
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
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
		       		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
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
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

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

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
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

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yystacksize);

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
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:

/* Line 1455 of yacc.c  */
#line 572 "syn.y"
    {
        printf("Programme syntaxiquement correct\n");
        YYACCEPT;
    ;}
    break;

  case 4:

/* Line 1455 of yacc.c  */
#line 581 "syn.y"
    { nbErrors++; yyerrok; ;}
    break;

  case 5:

/* Line 1455 of yacc.c  */
#line 582 "syn.y"
    { yyerrok; ;}
    break;

  case 7:

/* Line 1455 of yacc.c  */
#line 587 "syn.y"
    {
          add_pending((yyvsp[(2) - (5)].str));
          declare_pending_vars((yyvsp[(4) - (5)].str));
      ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 593 "syn.y"
    {
          add_pending((yyvsp[(2) - (7)].str));
          declare_pending_vars((yyvsp[(6) - (7)].str));
      ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 599 "syn.y"
    {
          if(doubleDeclaration((yyvsp[(2) - (7)].str),saveFnom))
              err_sem("Double declaration",(yyvsp[(2) - (7)].str));

          if(!type_compatible((yyvsp[(4) - (7)].str),(yyvsp[(6) - (7)].expr_val).type))
              err_sem("Type incompatible",(yyvsp[(2) - (7)].str));

          declarerEntite((yyvsp[(2) - (7)].str),"IDF",(yyvsp[(4) - (7)].str),lastConstVal,saveFnom,0,0);
          
          /* Quadruplet initialisation */
          quadr("=", (yyvsp[(6) - (7)].expr_val).name, "", (yyvsp[(2) - (7)].str));
      ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 613 "syn.y"
    {
          if((yyvsp[(7) - (9)].entier)<=0)
              err_sem("Taille tableau invalide",(yyvsp[(2) - (9)].str));

          declarerEntite((yyvsp[(2) - (9)].str),"TAB",(yyvsp[(5) - (9)].str),0,saveFnom,1,(yyvsp[(7) - (9)].entier));
      ;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 621 "syn.y"
    {
          if(doubleDeclaration((yyvsp[(2) - (7)].str),saveFnom))
              err_sem("Double declaration",(yyvsp[(2) - (7)].str));

          if(!type_compatible((yyvsp[(4) - (7)].str),(yyvsp[(6) - (7)].expr_val).type))
              err_sem("Type incompatible constante",(yyvsp[(2) - (7)].str));

          declarerEntite((yyvsp[(2) - (7)].str),"CONST",(yyvsp[(4) - (7)].str),lastConstVal,saveFnom,0,0);
          
          /* Quadruplet initialisation de constante */
          quadr("=", (yyvsp[(6) - (7)].expr_val).name, "", (yyvsp[(2) - (7)].str));
      ;}
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 637 "syn.y"
    { add_pending((yyvsp[(1) - (1)].str)); ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 638 "syn.y"
    { add_pending((yyvsp[(3) - (3)].str)); ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 642 "syn.y"
    { (yyval.str)="INTEGER"; ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 643 "syn.y"
    { (yyval.str)="FLOAT"; ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 647 "syn.y"
    { lastConstVal=(yyvsp[(1) - (1)].entier); strcpy((yyval.expr_val).type, "INTEGER"); sprintf((yyval.expr_val).name, "%d", (yyvsp[(1) - (1)].entier)); (yyval.expr_val).is_const = 1; ;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 648 "syn.y"
    { lastConstVal=(yyvsp[(1) - (1)].reel); strcpy((yyval.expr_val).type, "FLOAT"); sprintf((yyval.expr_val).name, "%f", (yyvsp[(1) - (1)].reel)); (yyval.expr_val).is_const = 1; ;}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 649 "syn.y"
    { lastConstVal=(yyvsp[(1) - (1)].entier); strcpy((yyval.expr_val).type, "INTEGER"); sprintf((yyval.expr_val).name, "%d", (yyvsp[(1) - (1)].entier)); (yyval.expr_val).is_const = 1; ;}
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 650 "syn.y"
    { lastConstVal=(yyvsp[(1) - (1)].reel); strcpy((yyval.expr_val).type, "FLOAT"); sprintf((yyval.expr_val).name, "%f", (yyvsp[(1) - (1)].reel)); (yyval.expr_val).is_const = 1; ;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 657 "syn.y"
    { nbErrors++; yyerrok; ;}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 658 "syn.y"
    { yyerrok; ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 674 "syn.y"
    {
        if(!type_compatible((yyvsp[(1) - (4)].expr_val).type,(yyvsp[(3) - (4)].expr_val).type))
            err_sem("Incompatibilite de type","Affectation");
            
        /* Quadruplet d'affectation */
        quadr("=", (yyvsp[(3) - (4)].expr_val).name, "", (yyvsp[(1) - (4)].expr_val).name);
    ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 687 "syn.y"
    {
        if(!estDeclare((yyvsp[(1) - (1)].str)))
            err_sem("Variable non declaree",(yyvsp[(1) - (1)].str));

        if(estConst((yyvsp[(1) - (1)].str)))
            err_sem("Modification constante interdite",(yyvsp[(1) - (1)].str));

        strcpy((yyval.expr_val).type, getTypeEntite((yyvsp[(1) - (1)].str)));
        strcpy((yyval.expr_val).name, (yyvsp[(1) - (1)].str));
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 700 "syn.y"
    {
        if(!estDeclare((yyvsp[(1) - (4)].str)))
            err_sem("Tableau non declare",(yyvsp[(1) - (4)].str));

        if(!estTableau((yyvsp[(1) - (4)].str)))
            err_sem("Pas un tableau",(yyvsp[(1) - (4)].str));

        if(strcmp((yyvsp[(3) - (4)].expr_val).type,"INTEGER")!=0)
            err_sem("Indice doit etre entier",(yyvsp[(1) - (4)].str));

        strcpy((yyval.expr_val).type, getTypeEntite((yyvsp[(1) - (4)].str)));
        sprintf((yyval.expr_val).name, "%s[%s]", (yyvsp[(1) - (4)].str), (yyvsp[(3) - (4)].expr_val).name);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 721 "syn.y"
    {
        if (strcmp((yyvsp[(3) - (4)].expr_val).type, "BOOL") != 0)
            err_sem("Condition invalide", "IF");

        (yyval.entier) = qc;
        quadr("BZ", (yyvsp[(3) - (4)].expr_val).name, "", ""); 
    ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 732 "syn.y"
    {
        char tmp[20];
        sprintf(tmp, "%d", qc);
        ajour_quad((yyvsp[(1) - (8)].entier), 3, tmp); 
    ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 738 "syn.y"
    {
        (yyval.entier) = qc;
        quadr("BR", "", "", ""); 
        char tmp[20];
        sprintf(tmp, "%d", qc);
        ajour_quad((yyvsp[(1) - (6)].entier), 3, tmp); 
    ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 746 "syn.y"
    {
        char tmp[20];
        sprintf(tmp, "%d", qc);
        ajour_quad((yyvsp[(7) - (13)].entier), 3, tmp); 
    ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 757 "syn.y"
    {
        (yyval.entier) = qc; /* Sauvegarde  de debut de boucle */
    ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 761 "syn.y"
    {
        if (strcmp((yyvsp[(5) - (6)].expr_val).type, "BOOL") != 0)
        err_sem("Condition invalide", "WHILE");

        (yyval.entier) = qc;
        quadr("BZ", (yyvsp[(5) - (6)].expr_val).name, "", ""); /* Condition de sortie */
    ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 769 "syn.y"
    {
        char tmp[20];
        sprintf(tmp, "%d", (yyvsp[(2) - (12)].entier));
        quadr("BR", "", "", tmp); /* Saut inconditionnel vers le debut */
        
        sprintf(tmp, "%d", qc);
        ajour_quad((yyvsp[(7) - (12)].entier), 3, tmp); /* Mise a jour du BZ pour sortir */
    ;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 783 "syn.y"
    {
        if (!estDeclare((yyvsp[(2) - (4)].str)))
            err_sem("Variable non declaree", (yyvsp[(2) - (4)].str));

        if (strcmp(getTypeEntite((yyvsp[(2) - (4)].str)), "INTEGER") != 0)
            err_sem("For doit etre entier", (yyvsp[(2) - (4)].str));

        if (strcmp((yyvsp[(4) - (4)].expr_val).type, "INTEGER") != 0)
            err_sem("Initialisation for non entiere", (yyvsp[(2) - (4)].str));


        /* Initialisation du compteur */
        quadr("=", (yyvsp[(4) - (4)].expr_val).name, "", (yyvsp[(2) - (4)].str));
        (yyval.entier) = qc; /* Sauvegarde debut pour la boucle */
    ;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 799 "syn.y"
    {
        /* Condition de continuation (IDF <= EXPRESSION2) */
        char* t = newTemp();
        quadr("<=", (yyvsp[(2) - (7)].str), (yyvsp[(7) - (7)].expr_val).name, t);
        (yyval.entier) = qc;
        quadr("BZ", t, "", ""); /* Sortir si faux */
    ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 807 "syn.y"
    {
        if(!estDeclare((yyvsp[(2) - (13)].str)))
            err_sem("Variable non declaree",(yyvsp[(2) - (13)].str));

        if(strcmp(getTypeEntite((yyvsp[(2) - (13)].str)),"INTEGER")!=0)
            err_sem("For doit etre entier",(yyvsp[(2) - (13)].str));

        /* Incrémentation automatique du For */
        char* t_inc = newTemp();
        quadr("+", (yyvsp[(2) - (13)].str), "1", t_inc);
        quadr("=", t_inc, "", (yyvsp[(2) - (13)].str));

        char tmp[20];
        sprintf(tmp, "%d", (yyvsp[(5) - (13)].entier));
        quadr("BR", "", "", tmp); /* Retour au test de condition */
        
        sprintf(tmp, "%d", qc);
        ajour_quad((yyvsp[(8) - (13)].entier), 3, tmp); /* Mise a jour du BZ de sortie */
    ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 832 "syn.y"
    {
        quadr("IN", "", "", (yyvsp[(3) - (5)].expr_val).name);
    ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 848 "syn.y"
    {
          quadr("OUT", "MSG", "", (yyvsp[(1) - (1)].str));
      ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 852 "syn.y"
    {
          if(!estDeclare((yyvsp[(1) - (1)].str))) err_sem("Variable non declaree",(yyvsp[(1) - (1)].str));
          if(estTableau((yyvsp[(1) - (1)].str))) err_sem("Tableau sans indice",(yyvsp[(1) - (1)].str));
          
          quadr("OUT", "IDF", "", (yyvsp[(1) - (1)].str));
      ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 859 "syn.y"
    {
          if(!estDeclare((yyvsp[(1) - (4)].str))) err_sem("Tableau non declare",(yyvsp[(1) - (4)].str));
          if(!estTableau((yyvsp[(1) - (4)].str))) err_sem("Pas un tableau",(yyvsp[(1) - (4)].str));
          if(strcmp((yyvsp[(3) - (4)].expr_val).type,"INTEGER")!=0) err_sem("Indice non entier",(yyvsp[(1) - (4)].str));
          
          char tmp[50];
          sprintf(tmp, "%s[%s]", (yyvsp[(1) - (4)].str), (yyvsp[(3) - (4)].expr_val).name);
          quadr("OUT", "TAB", "", tmp);
      ;}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 869 "syn.y"
    {
          quadr("OUT", "CONST", "", (yyvsp[(1) - (1)].expr_val).name);
      ;}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 878 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Addition invalide","");
        strcpy((yyval.expr_val).type, (strcmp((yyvsp[(1) - (3)].expr_val).type,"FLOAT")==0 || strcmp((yyvsp[(3) - (3)].expr_val).type,"FLOAT")==0) ? "FLOAT":"INTEGER");
        
        char* t = newTemp();
        quadr("+", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 889 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Soustraction invalide","");
        strcpy((yyval.expr_val).type, (strcmp((yyvsp[(1) - (3)].expr_val).type,"FLOAT")==0 || strcmp((yyvsp[(3) - (3)].expr_val).type,"FLOAT")==0) ? "FLOAT":"INTEGER");
        
        char* t = newTemp();
        quadr("-", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 900 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Multiplication invalide","");
        strcpy((yyval.expr_val).type, (strcmp((yyvsp[(1) - (3)].expr_val).type,"FLOAT")==0 || strcmp((yyvsp[(3) - (3)].expr_val).type,"FLOAT")==0) ? "FLOAT":"INTEGER");
        
        char* t = newTemp();
        quadr("*", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 911 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Division invalide","");
        if((yyvsp[(3) - (3)].expr_val).is_const && atof((yyvsp[(3) - (3)].expr_val).name) == 0.0) err_sem("Division par zero","");
        strcpy((yyval.expr_val).type, "FLOAT");
        
        char* t = newTemp();
        quadr("/", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 55:

/* Line 1455 of yacc.c  */
#line 923 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Comparaison invalide","");
        strcpy((yyval.expr_val).type, "BOOL");
        
        char* t = newTemp();
        quadr(">", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 56:

/* Line 1455 of yacc.c  */
#line 934 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Comparaison invalide","");
        strcpy((yyval.expr_val).type, "BOOL");
        
        char* t = newTemp();
        quadr(">=", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 945 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Comparaison invalide","");
        strcpy((yyval.expr_val).type, "BOOL");
        
        char* t = newTemp();
        quadr("<", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 58:

/* Line 1455 of yacc.c  */
#line 956 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Comparaison invalide","");
        strcpy((yyval.expr_val).type, "BOOL");
        
        char* t = newTemp();
        quadr("<=", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 967 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Comparaison invalide","");
        strcpy((yyval.expr_val).type, "BOOL");
        
        char* t = newTemp();
        quadr("==", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 978 "syn.y"
    {
        if(!est_num((yyvsp[(1) - (3)].expr_val).type) || !est_num((yyvsp[(3) - (3)].expr_val).type)) err_sem("Comparaison invalide","");
        strcpy((yyval.expr_val).type, "BOOL");
        
        char* t = newTemp();
        quadr("!=", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
        strcpy((yyval.expr_val).name, t);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 989 "syn.y"
    {
      if(strcmp((yyvsp[(1) - (3)].expr_val).type,"BOOL")!=0 || strcmp((yyvsp[(3) - (3)].expr_val).type,"BOOL")!=0) err_sem("AND invalide","");
      strcpy((yyval.expr_val).type, "BOOL");
      
      char* t = newTemp();
      quadr("AND", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
      strcpy((yyval.expr_val).name, t);
      (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 62:

/* Line 1455 of yacc.c  */
#line 1000 "syn.y"
    {
      if(strcmp((yyvsp[(1) - (3)].expr_val).type,"BOOL")!=0 || strcmp((yyvsp[(3) - (3)].expr_val).type,"BOOL")!=0) err_sem("OR invalide","");
      strcpy((yyval.expr_val).type, "BOOL");
      
      char* t = newTemp();
      quadr("OR", (yyvsp[(1) - (3)].expr_val).name, (yyvsp[(3) - (3)].expr_val).name, t);
      strcpy((yyval.expr_val).name, t);
      (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 63:

/* Line 1455 of yacc.c  */
#line 1011 "syn.y"
    {
      if(strcmp((yyvsp[(2) - (2)].expr_val).type,"BOOL")!=0) err_sem("NON invalide","");
      strcpy((yyval.expr_val).type, "BOOL");
      
      char* t = newTemp();
      quadr("NOT", (yyvsp[(2) - (2)].expr_val).name, "", t);
      strcpy((yyval.expr_val).name, t);
      (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 64:

/* Line 1455 of yacc.c  */
#line 1022 "syn.y"
    {
        if(!estDeclare((yyvsp[(1) - (1)].str))) err_sem("Variable non declaree",(yyvsp[(1) - (1)].str));
        if(estTableau((yyvsp[(1) - (1)].str))) err_sem("Tableau sans indice",(yyvsp[(1) - (1)].str));

        strcpy((yyval.expr_val).type, getTypeEntite((yyvsp[(1) - (1)].str)));
        strcpy((yyval.expr_val).name, (yyvsp[(1) - (1)].str));
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 65:

/* Line 1455 of yacc.c  */
#line 1032 "syn.y"
    {
        if(!estDeclare((yyvsp[(1) - (4)].str))) err_sem("Tableau non declare",(yyvsp[(1) - (4)].str));
        if(!estTableau((yyvsp[(1) - (4)].str))) err_sem("Pas un tableau",(yyvsp[(1) - (4)].str));
        if(strcmp((yyvsp[(3) - (4)].expr_val).type,"INTEGER")!=0) err_sem("Indice non entier",(yyvsp[(1) - (4)].str));

        strcpy((yyval.expr_val).type, getTypeEntite((yyvsp[(1) - (4)].str)));
        sprintf((yyval.expr_val).name, "%s[%s]", (yyvsp[(1) - (4)].str), (yyvsp[(3) - (4)].expr_val).name);
        (yyval.expr_val).is_const = 0;
    ;}
    break;

  case 66:

/* Line 1455 of yacc.c  */
#line 1043 "syn.y"
    { (yyval.expr_val) = (yyvsp[(1) - (1)].expr_val); ;}
    break;

  case 67:

/* Line 1455 of yacc.c  */
#line 1046 "syn.y"
    { (yyval.expr_val) = (yyvsp[(2) - (3)].expr_val); ;}
    break;



/* Line 1455 of yacc.c  */
#line 2726 "syn.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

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
		      yytoken, &yylval);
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


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;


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
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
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



/* Line 1675 of yacc.c  */
#line 1049 "syn.y"


int main()
{
    yyparse();

    if (nbErrors == 0) {
        afficher();
        afficher_q_state("AVANT OPTIMISATION :");
        optimize_quads();
        afficher_q_state("APRES OPTIMISATION :");
        
        printf("\n\t  GENERATION DU CODE ASSEMBLEUR 8086 \n");
        generate_assembly("output.asm");
        
        printf("Programme  correct\n");
    } else {
        printf("Compilation terminee avec %d erreur(s)\n", nbErrors);
    }

    return 0;
}

int yyerror(char *msg)
{
    fprintf(stderr, "Erreur syntaxique, ligne %d, colonne %d, %s\n", line, colo, msg);
    nbErrors++;
    return 0;
}

int yywrap()
{
    return 1;
}

