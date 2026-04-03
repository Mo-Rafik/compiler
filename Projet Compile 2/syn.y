%{
#define TS1_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TS1.h"

int yylex(void);
int yyerror(char *);
extern int line, colo;

char saveFnom[25] = "GLOBAL";
float lastConstVal = 0.0;
char lastConstType[20];

char pendingIds[100][20];
int pendingCount = 0;
int tailleTab = 0;


/* AJOUT : STRUCTURES ET FONCTIONS DES QUADRUPLETS  */


typedef struct {
    char opr[20];
    char op1[50];
    char op2[50];
    char res[50];
} Quad;

Quad quads[1000];
int qc = 0;
int cptTemp = 1;

void quadr(const char *opr, const char *op1, const char *op2, const char *res) {
    strcpy(quads[qc].opr, opr);
    strcpy(quads[qc].op1, op1);
    strcpy(quads[qc].op2, op2);
    strcpy(quads[qc].res, res);
    qc++;
}

void ajour_quad(int num_quad, int colon_quad, const char *val) {
    if (colon_quad == 1) strcpy(quads[num_quad].op1, val);
    else if (colon_quad == 2) strcpy(quads[num_quad].op2, val);
    else if (colon_quad == 3) strcpy(quads[num_quad].res, val);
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
      ENTIER      { lastConstVal=$1; strcpy($$.type, "INTEGER"); sprintf($$.name, "%d", $1); }
    | REEL        { lastConstVal=$1; strcpy($$.type, "FLOAT"); sprintf($$.name, "%f", $1); }
    | ENTIER_SGN  { lastConstVal=$1; strcpy($$.type, "INTEGER"); sprintf($$.name, "%d", $1); }
    | REEL_SGN    { lastConstVal=$1; strcpy($$.type, "FLOAT"); sprintf($$.name, "%f", $1); }
;

/* INSTRUCTIONS */

INSTLIST:
      INSTLIST INST
    | INSTLIST error pvg   { nbErrors++; yyerrok; }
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
        $<entier>$ = qc; /* Sauvegarde l'index de debut de boucle */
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
    }

  | EXPRESSION SUB EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Soustraction invalide","");
        strcpy($$.type, (strcmp($1.type,"FLOAT")==0 || strcmp($3.type,"FLOAT")==0) ? "FLOAT":"INTEGER");
        
        char* t = newTemp();
        quadr("-", $1.name, $3.name, t);
        strcpy($$.name, t);
    }

  | EXPRESSION MUL EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Multiplication invalide","");
        strcpy($$.type, (strcmp($1.type,"FLOAT")==0 || strcmp($3.type,"FLOAT")==0) ? "FLOAT":"INTEGER");
        
        char* t = newTemp();
        quadr("*", $1.name, $3.name, t);
        strcpy($$.name, t);
    }

  | EXPRESSION DIV EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Division invalide","");
        strcpy($$.type, "FLOAT");
        
        char* t = newTemp();
        quadr("/", $1.name, $3.name, t);
        strcpy($$.name, t);
    }

  | EXPRESSION sup EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr(">", $1.name, $3.name, t);
        strcpy($$.name, t);
    }

  | EXPRESSION supegal EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr(">=", $1.name, $3.name, t);
        strcpy($$.name, t);
    }

  | EXPRESSION inf EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr("<", $1.name, $3.name, t);
        strcpy($$.name, t);
    }

  | EXPRESSION infegal EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr("<=", $1.name, $3.name, t);
        strcpy($$.name, t);
    }

  | EXPRESSION egal EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr("==", $1.name, $3.name, t);
        strcpy($$.name, t);
    }

  | EXPRESSION noegal EXPRESSION
    {
        if(!est_num($1.type) || !est_num($3.type)) err_sem("Comparaison invalide","");
        strcpy($$.type, "BOOL");
        
        char* t = newTemp();
        quadr("!=", $1.name, $3.name, t);
        strcpy($$.name, t);
    }

  | EXPRESSION AND EXPRESSION
    {
      if(strcmp($1.type,"BOOL")!=0 || strcmp($3.type,"BOOL")!=0) err_sem("AND invalide","");
      strcpy($$.type, "BOOL");
      
      char* t = newTemp();
      quadr("AND", $1.name, $3.name, t);
      strcpy($$.name, t);
    }

  | EXPRESSION OR EXPRESSION
    {
      if(strcmp($1.type,"BOOL")!=0 || strcmp($3.type,"BOOL")!=0) err_sem("OR invalide","");
      strcpy($$.type, "BOOL");
      
      char* t = newTemp();
      quadr("OR", $1.name, $3.name, t);
      strcpy($$.name, t);
    }

  | NON EXPRESSION
    {
      if(strcmp($2.type,"BOOL")!=0) err_sem("NON invalide","");
      strcpy($$.type, "BOOL");
      
      char* t = newTemp();
      quadr("NOT", $2.name, "", t);
      strcpy($$.name, t);
    }

  | IDF
    {
        if(!estDeclare($1)) err_sem("Variable non declaree",$1);
        if(estTableau($1)) err_sem("Tableau sans indice",$1);

        strcpy($$.type, getTypeEntite($1));
        strcpy($$.name, $1);
    }

  | IDF croou EXPRESSION crofer
    {
        if(!estDeclare($1)) err_sem("Tableau non declare",$1);
        if(!estTableau($1)) err_sem("Pas un tableau",$1);
        if(strcmp($3.type,"INTEGER")!=0) err_sem("Indice non entier",$1);

        strcpy($$.type, getTypeEntite($1));
        sprintf($$.name, "%s[%s]", $1, $3.name);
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
        afficher_q();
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
