%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "syn.tab.h"
#include "TS1.h"

extern YYSTYPE yylval;
int line = 1, colo = 1;

static void maj_pos(const char *txt)
{
    int i;
    for ( i = 0; txt[i] != '\0'; i++)
    {
        if (txt[i] == '\n')
        {
            line++;
            colo = 1;
        }
        else
        {
            colo++;
        }
    }
}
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
"BeginProject"      { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_BEGPROJ; }
"Setup"             { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_SETUP; }
"Run"               { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_RUN; }
"EndProject"        { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ENDPROJ; }

"define"            { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_DEFINE; }
"const"             { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_CONST; }
"integer"           { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_INTEGER; }
"float"             { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_FLOAT; }

"if"                { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_IF; }
"then"              { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_THEN; }
"else"              { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ELSE; }
"endIf"             { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ENDIF; }

"loop"              { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_LOOP; }
"while"             { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_WHILE; }
"endloop"           { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ENDLOOP; }

"for"               { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_FOR; }
"in"                { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_IN; }
"to"                { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_TO; }
"endfor"           { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_ENDFOR; }

"input"             { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_INPUT; }
"out"            { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return mc_OUT; }

"AND"               { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return AND; }
"OR"                { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return OR; }
"NON"               { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Mot cle"," ",0,1," "); return NON; }

{outmsg}            { colo += yyleng; yylval.str = strdup(yytext); return OUTMSG; }

{entier_sgn}        {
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
                            printf("erreur lexicale ligne %d colonne %d : entier signe hors intervalle.\n", line, colo);
                            exit(1);
                        }
                        yylval.entier = v;
                        rechercher(yytext,"CONST","INTEGER",v,0,"GLOBAL");
                        return ENTIER_SGN;
                    }

{entier}            {
                        colo += yyleng;
                        int v = atoi(yytext);
                        if (v < -32768 || v > 32767) {
                            printf("erreur lexicale ligne %d colonne %d : entier hors intervalle.\n", line, colo);
                            exit(1);
                        }
                        yylval.entier = v;
                        rechercher(yytext,"CONST","INTEGER",v,0,"GLOBAL");
                        return ENTIER;
                    }

{reel_sgn}          {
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
                        colo += yyleng;
                        yylval.reel = atof(yytext);
                        rechercher(yytext,"CONST","FLOAT",yylval.reel,0,"GLOBAL");
                        return REEL;
                    }

{idf}               {
                        colo += yyleng;
                        if (yyleng > 14) {
                            printf("erreur lexicale ligne %d colonne %d : identificateur trop long (%s).\n", line, colo, yytext);
                            exit(1);
                        }
                        yylval.str = strdup(yytext);
                        rechercher(yytext,"IDF"," ",0,0,"GLOBAL");
                        return IDF;
                    }

"<-"                { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return AFF; }
"="                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return AFF; }

"=="                { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return egal; }
"!="                { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return noegal; }
">="                { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return supegal; }
"<="                { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return infegal; }
">"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return sup; }
"<"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return inf; }

"+"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return ADD; }
"-"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return SUB; }
"*"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return MUL; }
"/"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return DIV; }

"("                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return parou; }
")"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return parfer; }
"{"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return acou; }
"}"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return acfer; }
";"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return pvg; }
":"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return dpt; }
"["                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return croou; }
"]"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return crofer; }
","                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return vergule; }
"."                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return pt; }
"|"                 { colo += yyleng; yylval.str = strdup(yytext); rechercher(yytext,"Separateur"," ",0,2," "); return bar; }

"%%"[^\n]*          { colo += yyleng; }

"//*"               { colo += yyleng; BEGIN(COMMENT); }
<COMMENT>"*//"      { colo += yyleng; BEGIN(INITIAL); }
<COMMENT>\n         { line++; colo = 1; }
<COMMENT>.          { colo++; }

{space}             { colo += yyleng; }
{saut}              { line += yyleng; colo = 1; }

.                   {
                        printf("%s erreur lexicale ligne %d colonne %d\n", yytext, line, colo);
                        exit(1);
                    }
%%
