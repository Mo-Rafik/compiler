%{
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
%}

%union {
    int entier;
    float reel;
    char* str;
    /*  gérer le type ETle nom temporaire pour les quadruplets */
    struct {
        char type[20];
        char name[50];
        int is_const;
    } expr_val;
}

/* TOKENS */
%token <str> IDF OUTMSG
%token <entier> ENTIER ENTIER_SGN
%token <reel> REEL REEL_SGN

%token mc_BEGPROJECT mc_SETUP mc_RUN mc_ENDPROJECT
%token mc_DEFINE mc_CONST mc_INTEGER mc_FLOAT
%token mc_IF mc_THEN mc_ELSE mc_ENDIF
%token mc_LOOP mc_WHILE mc_ENDLOOP
%token mc_FOR mc_IN mc_TO mc_ENDFOR
%token  mc_OUT

%token AFF ADD SUB MUL DIV
%token parou parfer acou acfer pvg dpt croou crofer vergule pt bar
%token OR AND NON
%token sup supegal inf infegal egal noegal
%token ERROR

%type <str> TYPE 
/* MODIFICATION : Changement en expr_val */
%type <expr_val> EXPRESSION LVALUE CONSTVAL

%left AND
%left OR
%left egal noegal
%left sup supegal inf infegal
%left ADD SUB
%left MUL DIV
%right NON

%nonassoc mc_THEN
%nonassoc mc_ELSE

%start S

%%

S:
    mc_BEGPROJECT IDF pvg
    mc_SETUP dpt DECLS
    mc_RUN dpt acou INSTLIST acfer
    mc_ENDPROJECT pvg
    {
        printf("Programme syntaxiquement correct\n");
        YYACCEPT;
    }
;

/* DECLARATIONS */
DECLS:
      DECLS DECL
    | DECLS error pvg      { nbErrors++; yyerrok; }
    | DECLS ERROR pvg { yyerrok; }
    | DECL
;
DECL:
      mc_DEFINE IDF dpt TYPE pvg
      {
          add_pending($2);
          declare_pending_vars($4);
      }

    | mc_DEFINE IDF bar VARLIST dpt TYPE pvg
      {
          add_pending($2);
          declare_pending_vars($6);
      }

    | mc_DEFINE IDF dpt TYPE AFF CONSTVAL pvg
      {
          if(doubleDeclaration($2,saveFnom))
              err_sem("Double declaration",$2);

          if(!type_compatible($4,$6.type))
              err_sem("Type incompatible",$2);

          declarerEntite($2,"IDF",$4,lastConstVal,saveFnom,0,0);
          
          /* Quadruplet initialisation */
          quadr("=", $6.name, "", $2);
      }

    | mc_DEFINE IDF dpt croou TYPE pvg ENTIER crofer pvg
      {
          if($7<=0)
              err_sem("Taille tableau invalide",$2);

          declarerEntite($2,"TAB",$5,0,saveFnom,1,$7);
      }

    | mc_CONST IDF dpt TYPE AFF CONSTVAL pvg
      {
          if(doubleDeclaration($2,saveFnom))
              err_sem("Double declaration",$2);

          if(!type_compatible($4,$6.type))
              err_sem("Type incompatible constante",$2);

          declarerEntite($2,"CONST",$4,lastConstVal,saveFnom,0,0);
          
          /* Quadruplet initialisation de constante */
          quadr("=", $6.name, "", $2);
      }
      
;

VARLIST:
      IDF              { add_pending($1); }
    | VARLIST bar IDF  { add_pending($3); }
;

TYPE:
      mc_INTEGER { $$="INTEGER"; }
    | mc_FLOAT   { $$="FLOAT"; }
;

CONSTVAL:
      ENTIER      { lastConstVal=$1; strcpy($$.type, "INTEGER"); sprintf($$.name, "%d", $1); $$.is_const = 1; }
    | REEL        { lastConstVal=$1; strcpy($$.type, "FLOAT"); sprintf($$.name, "%f", $1); $$.is_const = 1; }
    | ENTIER_SGN  { lastConstVal=$1; strcpy($$.type, "INTEGER"); sprintf($$.name, "%d", $1); $$.is_const = 1; }
    | REEL_SGN    { lastConstVal=$1; strcpy($$.type, "FLOAT"); sprintf($$.name, "%f", $1); $$.is_const = 1; }
;

/* INSTRUCTIONS */

INSTLIST:
      INSTLIST INST
    | INSTLIST error pvg   { nbErrors++; yyerrok; }
    | INSTLIST ERROR pvg { yyerrok; }
    | /* vide */
;
INST:
      AFCT
    | IF_STATEMENT
    | WHILE_STATEMENT
    | FOR_STATEMENT
    | INPUT_STATEMENT
    | OUTPUT_STATEMENT
;

/* AFFECTATION */

AFCT:
    LVALUE AFF EXPRESSION pvg
    {
        if(!type_compatible($1.type,$3.type))
            err_sem("Incompatibilite de type","Affectation");
            
        /* Quadruplet d'affectation */
        quadr("=", $3.name, "", $1.name);
    }
;

/* VARIABLE */

LVALUE:
    IDF
    {
        if(!estDeclare($1))
            err_sem("Variable non declaree",$1);

        if(estConst($1))
            err_sem("Modification constante interdite",$1);

        strcpy($$.type, getTypeEntite($1));
        strcpy($$.name, $1);
        $$.is_const = 0;
    }

  | IDF croou EXPRESSION crofer
    {
        if(!estDeclare($1))
            err_sem("Tableau non declare",$1);

        if(!estTableau($1))
            err_sem("Pas un tableau",$1);

        if(strcmp($3.type,"INTEGER")!=0)
            err_sem("Indice doit etre entier",$1);

        strcpy($$.type, getTypeEntite($1));
        sprintf($$.name, "%s[%s]", $1, $3.name);
        $$.is_const = 0;
    }
;

/* IF */

/* Règle intermédiaire pour factoriser l'action du IF */
IF_START: 
    mc_IF parou EXPRESSION parfer 
    {
        if (strcmp($3.type, "BOOL") != 0)
            err_sem("Condition invalide", "IF");

        $<entier>$ = qc;
        quadr("BZ", $3.name, "", ""); 
    }
;

IF_STATEMENT:
    IF_START mc_THEN dpt acou INSTLIST acfer mc_ENDIF pvg
    {
        char tmp[20];
        sprintf(tmp, "%d", qc);
        ajour_quad($<entier>1, 3, tmp); 
    }
  | IF_START mc_THEN dpt acou INSTLIST acfer 
    {
        $<entier>$ = qc;
        quadr("BR", "", "", ""); 
        char tmp[20];
        sprintf(tmp, "%d", qc);
        ajour_quad($<entier>1, 3, tmp); 
    } 
    mc_ELSE acou INSTLIST acfer mc_ENDIF pvg
    {
        char tmp[20];
        sprintf(tmp, "%d", qc);
        ajour_quad($<entier>7, 3, tmp); 
    }
;

/* WHILE */

WHILE_STATEMENT:
    mc_LOOP 
    {
        $<entier>$ = qc; /* Sauvegarde  de debut de boucle */
    } 
    mc_WHILE parou EXPRESSION parfer 
    {
        if (strcmp($5.type, "BOOL") != 0)
        err_sem("Condition invalide", "WHILE");

        $<entier>$ = qc;
        quadr("BZ", $5.name, "", ""); /* Condition de sortie */
    } 
    acou INSTLIST acfer mc_ENDLOOP pvg
    {
        char tmp[20];
        sprintf(tmp, "%d", $<entier>2);
        quadr("BR", "", "", tmp); /* Saut inconditionnel vers le debut */
        
        sprintf(tmp, "%d", qc);
        ajour_quad($<entier>7, 3, tmp); /* Mise a jour du BZ pour sortir */
    }
;

/* FOR */

FOR_STATEMENT:
    mc_FOR IDF mc_IN EXPRESSION 
    {
        if (!estDeclare($2))
            err_sem("Variable non declaree", $2);

        if (strcmp(getTypeEntite($2), "INTEGER") != 0)
            err_sem("For doit etre entier", $2);

        if (strcmp($4.type, "INTEGER") != 0)
            err_sem("Initialisation for non entiere", $2);


        /* Initialisation du compteur */
        quadr("=", $4.name, "", $2);
        $<entier>$ = qc; /* Sauvegarde debut pour la boucle */
    } 
    mc_TO EXPRESSION 
    {
        /* Condition de continuation (IDF <= EXPRESSION2) */
        char* t = newTemp();
        quadr("<=", $2, $7.name, t);
        $<entier>$ = qc;
        quadr("BZ", t, "", ""); /* Sortir si faux */
    } 
    acou INSTLIST acfer mc_ENDFOR pvg
    {
        if(!estDeclare($2))
            err_sem("Variable non declaree",$2);

        if(strcmp(getTypeEntite($2),"INTEGER")!=0)
            err_sem("For doit etre entier",$2);

        /* Incrémentation automatique du For */
        char* t_inc = newTemp();
        quadr("+", $2, "1", t_inc);
        quadr("=", t_inc, "", $2);

        char tmp[20];
        sprintf(tmp, "%d", $<entier>5);
        quadr("BR", "", "", tmp); /* Retour au test de condition */
        
        sprintf(tmp, "%d", qc);
        ajour_quad($<entier>8, 3, tmp); /* Mise a jour du BZ de sortie */
    }
;

/* INPUT / OUTPUT */

INPUT_STATEMENT:
    mc_IN parou LVALUE parfer pvg
    {
        quadr("IN", "", "", $3.name);
    }
;

OUTPUT_STATEMENT:
    mc_OUT parou OUTLIST parfer pvg
;

OUTLIST:
      OUTITEM
    | OUTITEM vergule OUTLIST
;

OUTITEM:
      OUTMSG 
      {
          quadr("OUT", "MSG", "", $1);
      }
    | IDF
      {
          if(!estDeclare($1)) err_sem("Variable non declaree",$1);
          if(estTableau($1)) err_sem("Tableau sans indice",$1);
          
          quadr("OUT", "IDF", "", $1);
      }
    | IDF croou EXPRESSION crofer
      {
          if(!estDeclare($1)) err_sem("Tableau non declare",$1);
          if(!estTableau($1)) err_sem("Pas un tableau",$1);
          if(strcmp($3.type,"INTEGER")!=0) err_sem("Indice non entier",$1);
          
          char tmp[50];
          sprintf(tmp, "%s[%s]", $1, $3.name);
          quadr("OUT", "TAB", "", tmp);
      }
    | CONSTVAL
      {
          quadr("OUT", "CONST", "", $1.name);
      }
;
    
/* EXPRESSIONS */

EXPRESSION:
    EXPRESSION ADD EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Addition invalide","");
        strcpy($$.type, (strcmp($1.type,"FLOAT")==0 || strcmp($3.type,"FLOAT")==0) ? "FLOAT":"INTEGER");
        
        char* t = newTemp();
        quadr("+", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION SUB EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Soustraction invalide","");
        strcpy($$.type, (strcmp($1.type,"FLOAT")==0 || strcmp($3.type,"FLOAT")==0) ? "FLOAT":"INTEGER");
        
        char* t = newTemp();
        quadr("-", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION MUL EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Multiplication invalide","");
        strcpy($$.type, (strcmp($1.type,"FLOAT")==0 || strcmp($3.type,"FLOAT")==0) ? "FLOAT":"INTEGER");
        
        char* t = newTemp();
        quadr("*", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION DIV EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Division invalide","");
        if($3.is_const && atof($3.name) == 0.0) err_sem("Division par zero","");
        strcpy($$.type, "FLOAT");
        
        char* t = newTemp();
        quadr("/", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION sup EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr(">", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION supegal EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr(">=", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION inf EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr("<", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION infegal EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr("<=", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION egal EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr("==", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION noegal EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr("!=", $1.name, $3.name, t);
        strcpy($$.name, t);
        $$.is_const = 0;
    }

  | EXPRESSION AND EXPRESSION
    {
      if(strcmp($1.type,"BOOL")!=0 || strcmp($3.type,"BOOL")!=0) err_sem("AND invalide","");
      strcpy($$.type, "BOOL");
      
      char* t = newTemp();
      quadr("AND", $1.name, $3.name, t);
      strcpy($$.name, t);
      $$.is_const = 0;
    }

  | EXPRESSION OR EXPRESSION
    {
      if(strcmp($1.type,"BOOL")!=0 || strcmp($3.type,"BOOL")!=0) err_sem("OR invalide","");
      strcpy($$.type, "BOOL");
      
      char* t = newTemp();
      quadr("OR", $1.name, $3.name, t);
      strcpy($$.name, t);
      $$.is_const = 0;
    }

  | NON EXPRESSION
    {
      if(strcmp($2.type,"BOOL")!=0) err_sem("NON invalide","");
      strcpy($$.type, "BOOL");
      
      char* t = newTemp();
      quadr("NOT", $2.name, "", t);
      strcpy($$.name, t);
      $$.is_const = 0;
    }

  | IDF
    {
        if(!estDeclare($1)) err_sem("Variable non declaree",$1);
        if(estTableau($1)) err_sem("Tableau sans indice",$1);

        strcpy($$.type, getTypeEntite($1));
        strcpy($$.name, $1);
        $$.is_const = 0;
    }

  | IDF croou EXPRESSION crofer
    {
        if(!estDeclare($1)) err_sem("Tableau non declare",$1);
        if(!estTableau($1)) err_sem("Pas un tableau",$1);
        if(strcmp($3.type,"INTEGER")!=0) err_sem("Indice non entier",$1);

        strcpy($$.type, getTypeEntite($1));
        sprintf($$.name, "%s[%s]", $1, $3.name);
        $$.is_const = 0;
    }

  | CONSTVAL
    { $$ = $1; }

  | parou EXPRESSION parfer
    { $$ = $2; }
;

%%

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
