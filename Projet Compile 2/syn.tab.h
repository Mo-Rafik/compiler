
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton interface for Bison's Yacc-like parsers in C
   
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
     mc_BEGPROJ = 264,
     mc_SETUP = 265,
     mc_RUN = 266,
     mc_ENDPROJ = 267,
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
     mc_INPUT = 283,
     mc_OUT = 284,
     AFF = 285,
     ADD = 286,
     SUB = 287,
     MUL = 288,
     DIV = 289,
     parou = 290,
     parfer = 291,
     acou = 292,
     acfer = 293,
     pvg = 294,
     dpt = 295,
     croou = 296,
     crofer = 297,
     vergule = 298,
     pt = 299,
     bar = 300,
     OR = 301,
     AND = 302,
     NON = 303,
     sup = 304,
     supegal = 305,
     inf = 306,
     infegal = 307,
     egal = 308,
     noegal = 309
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1676 of yacc.c  */
#line 110 "syn.y"

    int entier;
    float reel;
    char* str;
    /*  gérer le type ETle nom temporaire pour les quadruplets */
    struct {
        char type[20];
        char name[50];
    } expr_val;



/* Line 1676 of yacc.c  */
#line 119 "syn.tab.h"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;


