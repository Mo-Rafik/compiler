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

void err_sem(const char *msg, const char *entite)
{
    fprintf(stderr,"Erreur semantique ligne %d colonne %d (%s) : %s\n",
            line, colo, entite, msg);
    exit(1);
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
            err_sem("double declaration",pendingIds[i]);

        declarerEntite(pendingIds[i],"IDF",type,0,saveFnom,0,0);
    }
    clear_pending();
}
%}

%union {
    int entier;
    float reel;
    char* str;
}

/* TOKENS */
%token <str> IDF OUTMSG
%token <entier> ENTIER ENTIER_SGN
%token <reel> REEL REEL_SGN

%token mc_BEGPROJ mc_SETUP mc_RUN mc_ENDPROJ
%token mc_DEFINE mc_CONST mc_INTEGER mc_FLOAT
%token mc_IF mc_THEN mc_ELSE mc_ENDIF
%token mc_LOOP mc_WHILE mc_ENDLOOP
%token mc_FOR mc_IN mc_TO mc_ENDFOR
%token mc_INPUT mc_OUT

%token AFF ADD SUB MUL DIV
%token parou parfer acou acfer pvg dpt croou crofer vergule pt bar
%token OR AND NON
%token sup supegal inf infegal egal noegal

%type <str> TYPE EXPRESSION  LVALUE CONSTVAL

%left OR
%left AND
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
    mc_BEGPROJ IDF pvg
    mc_SETUP dpt DECL
    mc_RUN dpt acou INSTLIST acfer
    mc_ENDPROJ pvg
    {
        printf("Programme syntaxiquement correct\n");
        YYACCEPT;
    }
;

/* DECLARATIONS */

/* DECLARATIONS */

DECL:
      /* Cas 1 : Une seule variable sans initialisation */
      mc_DEFINE IDF dpt TYPE pvg
      {
          add_pending($2);
          declare_pending_vars($4);
      }

      /* Cas 2 : Liste de plusieurs variables (au moins deux) */
    | mc_DEFINE IDF bar VARLIST dpt TYPE pvg
      {
          add_pending($2);
          declare_pending_vars($6);
      }

      /* Cas 3 : Initialisation (uniquement pour une seule variable) */
    | mc_DEFINE IDF dpt TYPE AFF CONSTVAL pvg
      {
          if(doubleDeclaration($2,saveFnom))
              err_sem("double declaration",$2);

          if(!type_compatible($4,$6))
              err_sem("type incompatible",$2);

          declarerEntite($2,"IDF",$4,lastConstVal,saveFnom,0,0);
      }

    | mc_DEFINE IDF dpt croou TYPE pvg ENTIER crofer pvg
      {
          if($7<=0)
              err_sem("taille tableau invalide",$2);

          declarerEntite($2,"TAB",$5,0,saveFnom,1,$7);
      }

    | mc_CONST IDF dpt TYPE AFF CONSTVAL pvg
      {
          if(doubleDeclaration($2,saveFnom))
              err_sem("double declaration",$2);

          if(!type_compatible($4,$6))
              err_sem("type incompatible constante",$2);

          declarerEntite($2,"CONST",$4,lastConstVal,saveFnom,0,0);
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
      ENTIER      { lastConstVal=$1; $$="INTEGER"; }
    | REEL        { lastConstVal=$1; $$="FLOAT"; }
    | ENTIER_SGN  { lastConstVal=$1; $$="INTEGER"; }
    | REEL_SGN    { lastConstVal=$1; $$="FLOAT"; }
;

/* INSTRUCTIONS */

INSTLIST:
      INST INSTLIST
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
        if(!type_compatible($1,$3))
            err_sem("incompatibilite type","");
    }
;

/* VARIABLE */

LVALUE:
    IDF
    {
        if(!estDeclare($1))
            err_sem("variable non declaree",$1);

        if(estConst($1))
            err_sem("modification constante interdite",$1);

        $$ = getTypeEntite($1);
    }

  | IDF croou EXPRESSION crofer
    {
        if(!estDeclare($1))
            err_sem("tableau non declare",$1);

        if(!estTableau($1))
            err_sem("pas un tableau",$1);

        if(strcmp($3,"INTEGER")!=0)
            err_sem("indice doit etre entier",$1);

        $$ = getTypeEntite($1);
    }
;

/* IF */

IF_STATEMENT:
    mc_IF parou EXPRESSION parfer mc_THEN dpt
    acou INSTLIST acfer
    mc_ENDIF pvg
    %prec mc_THEN

  | mc_IF parou EXPRESSION parfer mc_THEN dpt
    acou INSTLIST acfer
    mc_ELSE acou INSTLIST acfer
    mc_ENDIF pvg
;

/* WHILE */

WHILE_STATEMENT:
    mc_LOOP mc_WHILE parou EXPRESSION parfer
    acou INSTLIST acfer
    mc_ENDLOOP pvg
;

/* FOR */

FOR_STATEMENT:
    mc_FOR IDF mc_IN EXPRESSION mc_TO EXPRESSION
    acou INSTLIST acfer
    mc_ENDFOR pvg
    {
        if(!estDeclare($2))
            err_sem("variable non declaree",$2);

        if(strcmp(getTypeEntite($2),"INTEGER")!=0)
            err_sem("for doit etre entier",$2);

        if(strcmp($4,"INTEGER")!=0 || strcmp($6,"INTEGER")!=0)
            err_sem("bornes for invalides",$2);
    }
;

/* INPUT / OUTPUT */

INPUT_STATEMENT:
    mc_INPUT parou LVALUE parfer pvg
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
    | IDF
    {
        if(!estDeclare($1))
            err_sem("variable non declaree",$1);

        if(estTableau($1))
            err_sem("tableau sans indice",$1);
    }
    | IDF croou EXPRESSION crofer
    {
        if(!estDeclare($1))
            err_sem("tableau non declare",$1);

        if(!estTableau($1))
            err_sem("pas un tableau",$1);

        if(strcmp($3,"INTEGER")!=0)
            err_sem("indice non entier",$1);
    }
    | CONSTVAL
;
    


/* EXPRESSIONS */

EXPRESSION:
    EXPRESSION ADD EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("addition invalide","");
        $$ = (strcmp($1,"FLOAT")==0 || strcmp($3,"FLOAT")==0) ? "FLOAT":"INTEGER";
    }

  | EXPRESSION SUB EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("soustraction invalide","");
        $$ = (strcmp($1,"FLOAT")==0 || strcmp($3,"FLOAT")==0) ? "FLOAT":"INTEGER";
    }

  | EXPRESSION MUL EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("multiplication invalide","");
        $$ = (strcmp($1,"FLOAT")==0 || strcmp($3,"FLOAT")==0) ? "FLOAT":"INTEGER";
    }

  | EXPRESSION DIV EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("division invalide","");
        $$ = "FLOAT";
    }

  | EXPRESSION sup EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("comparaison invalide","");
        $$ = "BOOL";
    }

  | EXPRESSION supegal EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("comparaison invalide","");
        $$ = "BOOL";
    }

  | EXPRESSION inf EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("comparaison invalide","");
        $$ = "BOOL";
    }

  | EXPRESSION infegal EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("comparaison invalide","");
        $$ = "BOOL";
    }

  | EXPRESSION egal EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("comparaison invalide","");
        $$ = "BOOL";
    }

  | EXPRESSION noegal EXPRESSION
    {
        if(!est_num($1) || !est_num($3))
            err_sem("comparaison invalide","");
        $$ = "BOOL";
    }

  | EXPRESSION AND EXPRESSION
   {
      if(strcmp($1,"BOOL")!=0 || strcmp($3,"BOOL")!=0)
        err_sem("AND invalide","");
      $$ = "BOOL";
    }

  | EXPRESSION OR EXPRESSION
   {
     if(strcmp($1,"BOOL")!=0 || strcmp($3,"BOOL")!=0)
         err_sem("OR invalide","");
     $$ = "BOOL";
    }

  | NON EXPRESSION
 {
    if(strcmp($2,"BOOL")!=0)
        err_sem("NON invalide","");
    $$ = "BOOL";
 }

  | IDF
    {
        if(!estDeclare($1))
            err_sem("variable non declaree",$1);

        if(estTableau($1))
            err_sem("tableau sans indice",$1);

        $$ = getTypeEntite($1);
    }

  | IDF croou EXPRESSION crofer
    {
        if(!estDeclare($1))
            err_sem("tableau non declare",$1);

        if(!estTableau($1))
            err_sem("pas un tableau",$1);

        if(strcmp($3,"INTEGER")!=0)
            err_sem("indice non entier",$1);

        $$ = getTypeEntite($1);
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
    afficher();
    return 0;
}

int yyerror(char *msg)
{
    printf("Erreur syntaxique ligne %d colonne %d : %s\n",line,colo,msg);
    return 1;
}

int yywrap()
{
    return 1;
}
