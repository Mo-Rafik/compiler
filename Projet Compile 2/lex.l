%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "syn.tab.h"
#include "TS1.h"

extern YYSTYPE yylval;
int token_col = 1;
int line = 1, colo = 1;


%}

%x COMMENT

chiffre     [0-9]
lettre      [a-zA-Z]
idf         {lettre}({lettre}|{chiffre})*(_({lettre}|{chiffre})+)*
entier      {chiffre}+
entier_sgn  \([[:space:]]*[+-][[:space:]]*{chiffre}+[[:space:]]*\)
reel        {chiffre}+"."{chiffre}+
reel_sgn    \([[:space:]]*[+-][[:space:]]*{chiffre}+"."{chiffre}+[[:space:]]*\)
space       [ \t\r]+
saut        \n+
outmsg      \"[^\"\n]*\"
comment1    "%%"[^\n]*
%%
"BeginProject"      { token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_BEGPROJECT; }
"Setup"             {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_SETUP; }
"Run"               {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_RUN; }
"EndProject"        {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ENDPROJECT; }

"define"            {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_DEFINE; }
"const"             {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_CONST; }
"integer"           {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_INTEGER; }
"float"             {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_FLOAT; }

"if"                {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_IF; }
"then"              {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_THEN; }
"else"              {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ELSE; }
"endIf"             {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ENDIF; }

"loop"              {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_LOOP; }
"while"             {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_WHILE; }
"endloop"           {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ENDLOOP; }

"for"               {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_FOR; }
"in"                {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_IN; }
"to"                {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_TO; }
"endfor"           {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ENDFOR; }


"out"            {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_OUT; }

"AND"               {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return AND; }
"OR"                {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return OR; }
"NON"               {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return NON; }

{outmsg}            {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); return OUTMSG; }

{entier_sgn}        {   
                        token_col = colo;
                        colo += yyleng;
                        char tmp[64];
                        int j = 0;
                        int i ;
                        for ( i = 0; yytext[i]; i++)
                            if (yytext[i] != '(' && yytext[i] != ')' && yytext[i] != ' ')
                                tmp[j++] = yytext[i];
                        tmp[j] = '\0';
                        int v = atoi(tmp);
                        if (v < -32768 || v > 32767) {
                            printf("erreur lexicale, ligne %d, colonne %d, entier signe hors intervalle.\n", line, token_col);
                            exit(1);
                        }
                        yylval.entier = v;
                        rechercher(yytext,"CONST","INTEGER",v,0,"GLOBAL");
                        return ENTIER_SGN;
                    }

{entier}            {
                        token_col = colo;
                        colo += yyleng;
                        int v = atoi(yytext);
                        if (v < -32768 || v > 32767) {
                            printf("erreur lexicale, ligne %d, colonne %d, entier hors intervalle.\n", line, token_col);
                            exit(1);
                        }
                        yylval.entier = v;
                        rechercher(yytext,"CONST","INTEGER",v,0,"GLOBAL");
                        return ENTIER;
                    }

{reel_sgn}          {
                        token_col = colo;
                        colo += yyleng;
                        char tmp[64];
                        int j = 0;
                        int i;
                        for ( i = 0; yytext[i]; i++)
                            if (yytext[i] != '(' && yytext[i] != ')' && yytext[i] != ' ')
                                tmp[j++] = yytext[i];
                        tmp[j] = '\0';
                        yylval.reel = atof(tmp);
                        rechercher(yytext,"CONST","FLOAT",yylval.reel,0,"GLOBAL");
                        return REEL_SGN;
                    }

{reel}              {
                        token_col = colo;
                        colo += yyleng;
                        yylval.reel = atof(yytext);
                        rechercher(yytext,"CONST","FLOAT",yylval.reel,0,"GLOBAL");
                        return REEL;
                    }

{idf}               {
                        token_col = colo;
                        colo += yyleng;
                        if (yyleng > 14) {
                            printf("erreur lexicale, ligne %d, colonne %d,  identificateur trop long (%s).\n", line, token_col, yytext);
                            exit(1);
                        }
                        yylval.str = strdup(yytext);
                        rechercher(yytext,"IDF"," ",0,0,"GLOBAL");
                        return IDF;
                    }

"<-"                {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return AFF; }
"="                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return AFF; }

"=="                {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return egal; }
"!="                {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return noegal; }
">="                {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return supegal; }
"<="                {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return infegal; }
">"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return sup; }
"<"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return inf; }

"+"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return ADD; }
"-"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return SUB; }
"*"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return MUL; }
"/"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return DIV; }

"("                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return parou; }
")"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return parfer; }
"{"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return acou; }
"}"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return acfer; }
";"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return pvg; }
":"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return dpt; }
"["                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return croou; }
"]"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return crofer; }
","                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return vergule; }
"."                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return pt; }
"|"                 {token_col = colo; colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return bar; }

"%%"[^\n]*          {token_col = colo; colo += yyleng; }

"//*"               {token_col = colo; colo += yyleng; BEGIN(COMMENT); }
<COMMENT>"*//"      {token_col = colo; colo += yyleng; BEGIN(INITIAL); }
<COMMENT>\n         { line++; colo = 1; }
<COMMENT>.          { colo++; }

{space}             {colo += yyleng; }
{saut}              { line += yyleng; colo = 1; }

.                   {
                        printf("Erreur lexicale, ligne %d, colonne %d : '%s'\n",
                          line, token_col, yytext);

                        colo += yyleng;
                        return ERROR;
                    }
%%
