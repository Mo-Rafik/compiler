#ifndef ASSEMBLY_GEN_H
#define ASSEMBLY_GEN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generate_assembly(const char* filename);

#ifdef ASSEMBLY_GEN_IMPLEMENTATION

/* On utilise les variables externes definies dans syn.y */
extern Quad quads[1000];
extern int qc;
extern int quad_active[1000];
extern int cptTemp;

/* Helpers internes */
static int est_operande_memoire(const char* op) {
    if (op[0] >= '0' && op[0] <= '9') return 0;
    if (op[0] == '-' && op[1] >= '0' && op[1] <= '9') return 0;
    return 1;
}

void generate_assembly(const char* filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Erreur lors de la creation de %s\n", filename);
        return;
    }

    fprintf(f, "; --- CODE ASSEMBLEUR 8086 GENERE ---\n");
    fprintf(f, ".MODEL SMALL\n");
    fprintf(f, ".STACK 100h\n\n");

    /* ========================= SEGMENT DE DONNEES ========================= */
    fprintf(f, ".DATA\n");

    /* 1. Declaration des variables depuis la table des symboles */
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        tabIDF *cur = tab[i];
        while (cur) {
            if (cur->elm.declared) {
                if (cur->elm.isArray) {
                    fprintf(f, "    %s DW %d DUP(0)\n", cur->elm.name, cur->elm.size);
                } else {
                    fprintf(f, "    %s DW ?\n", cur->elm.name);
                }
            }
            cur = cur->suiv;
        }
    }

    /* 2. Declaration des temporaires */
    for (i = 1; i < cptTemp; i++) {
        fprintf(f, "    T%d DW ?\n", i);
    }

    /* 3. Declaration des messages (OUT MSG) */
    for (i = 0; i < qc; i++) {
        if (quad_active[i] && strcmp(quads[i].opr, "OUT") == 0 && strcmp(quads[i].op1, "MSG") == 0) {
            /* On enleve les eventuels guillemets de quads[i].res et on ajoute $ */
            char msg[200];
            strcpy(msg, quads[i].res);
            /* Remplacement des guillemets si presents */
            int len = strlen(msg);
            if(len > 0 && msg[0] == '"') {
                memmove(msg, msg+1, len);
                len--;
            }
            if(len > 0 && msg[len-1] == '"') {
                msg[len-1] = '\0';
            }
            fprintf(f, "    MSG_%d DB \"%s$\"\n", i, msg);
        }
    }

    /* Message pour la ligne (retour a la ligne) */
    fprintf(f, "    newline DB 13, 10, '$'\n\n");

    /* ========================= SEGMENT DE CODE ========================= */
    fprintf(f, ".CODE\n");
    fprintf(f, "START:\n");
    fprintf(f, "    MOV AX, @DATA\n");
    fprintf(f, "    MOV DS, AX\n\n");

    for (i = 0; i < qc; i++) {
        /* On affiche toujours l'etiquette, meme si le quadruplet est inactif 
           pour eviter des erreurs de sauts vers un code supprime */
        fprintf(f, "QUAD_%d:\n", i);

        if (!quad_active[i]) continue;

        char *opr = quads[i].opr;
        char *op1 = quads[i].op1;
        char *op2 = quads[i].op2;
        char *res = quads[i].res;

        /* Traduction de l'affectation */
        if (strcmp(opr, "=") == 0) {
            if (est_operande_memoire(op1)) {
                fprintf(f, "    MOV AX, %s\n", op1);
                fprintf(f, "    MOV %s, AX\n", res);
            } else {
                fprintf(f, "    MOV %s, %s\n", res, op1);
            }
        }
        /* Traduction de l'addition */
        else if (strcmp(opr, "+") == 0) {
            fprintf(f, "    MOV AX, %s\n", op1);
            fprintf(f, "    ADD AX, %s\n", op2);
            fprintf(f, "    MOV %s, AX\n", res);
        }
        /* Traduction de la soustraction */
        else if (strcmp(opr, "-") == 0) {
            fprintf(f, "    MOV AX, %s\n", op1);
            fprintf(f, "    SUB AX, %s\n", op2);
            fprintf(f, "    MOV %s, AX\n", res);
        }
        /* Traduction de la multiplication */
        else if (strcmp(opr, "*") == 0) {
            fprintf(f, "    MOV AX, %s\n", op1);
            if (est_operande_memoire(op2)) {
                fprintf(f, "    IMUL %s\n", op2);
            } else {
                fprintf(f, "    MOV BX, %s\n", op2);
                fprintf(f, "    IMUL BX\n");
            }
            fprintf(f, "    MOV %s, AX\n", res);
        }
        /* Traduction de la division */
        else if (strcmp(opr, "/") == 0) {
            fprintf(f, "    MOV AX, %s\n", op1);
            fprintf(f, "    CWD\n"); /* Etend le signe de AX dans DX */
            if (est_operande_memoire(op2)) {
                fprintf(f, "    IDIV %s\n", op2);
            } else {
                fprintf(f, "    MOV BX, %s\n", op2);
                fprintf(f, "    IDIV BX\n");
            }
            fprintf(f, "    MOV %s, AX\n", res);
        }
        /* Traduction des sauts (BR = inconditionnel) */
        else if (strcmp(opr, "BR") == 0) {
            fprintf(f, "    JMP QUAD_%s\n", res);
        }
        /* BZ (Branch if Zero) */
        else if (strcmp(opr, "BZ") == 0) {
            fprintf(f, "    CMP %s, 0\n", op1);
            fprintf(f, "    JE QUAD_%s\n", res);
        }
        /* Comparaisons (<, >, <=, >=, ==, !=) */
        else if (strcmp(opr, "<") == 0 || strcmp(opr, ">") == 0 ||
                 strcmp(opr, "<=") == 0 || strcmp(opr, ">=") == 0 ||
                 strcmp(opr, "==") == 0 || strcmp(opr, "!=") == 0) {
            
            fprintf(f, "    MOV AX, %s\n", op1);
            fprintf(f, "    CMP AX, %s\n", op2);
            
            char saut[5];
            if (strcmp(opr, "<") == 0) strcpy(saut, "JL");
            else if (strcmp(opr, ">") == 0) strcpy(saut, "JG");
            else if (strcmp(opr, "<=") == 0) strcpy(saut, "JLE");
            else if (strcmp(opr, ">=") == 0) strcpy(saut, "JGE");
            else if (strcmp(opr, "==") == 0) strcpy(saut, "JE");
            else if (strcmp(opr, "!=") == 0) strcpy(saut, "JNE");

            fprintf(f, "    %s QUAD_%d_TRUE\n", saut, i);
            fprintf(f, "    MOV %s, 0\n", res); /* Condition fausse */
            fprintf(f, "    JMP QUAD_%d_END\n", i);
            fprintf(f, "QUAD_%d_TRUE:\n", i);
            fprintf(f, "    MOV %s, 1\n", res); /* Condition vraie */
            fprintf(f, "QUAD_%d_END:\n", i);
        }
        /* Operations logiques (AND, OR, NOT) */
        else if (strcmp(opr, "AND") == 0) {
            fprintf(f, "    MOV AX, %s\n", op1);
            if (est_operande_memoire(op2)) {
                fprintf(f, "    AND AX, %s\n", op2);
            } else {
                fprintf(f, "    MOV BX, %s\n", op2);
                fprintf(f, "    AND AX, BX\n");
            }
            fprintf(f, "    MOV %s, AX\n", res);
        }
        else if (strcmp(opr, "OR") == 0) {
            fprintf(f, "    MOV AX, %s\n", op1);
            if (est_operande_memoire(op2)) {
                fprintf(f, "    OR AX, %s\n", op2);
            } else {
                fprintf(f, "    MOV BX, %s\n", op2);
                fprintf(f, "    OR AX, BX\n");
            }
            fprintf(f, "    MOV %s, AX\n", res);
        }
        else if (strcmp(opr, "NOT") == 0) {
            /* Dans ce langage, NOT veut dire 0 devient 1 et autre devient 0 */
            fprintf(f, "    CMP %s, 0\n", op1);
            fprintf(f, "    JE QUAD_%d_NOT_TRUE\n", i);
            fprintf(f, "    MOV %s, 0\n", res);
            fprintf(f, "    JMP QUAD_%d_NOT_END\n", i);
            fprintf(f, "QUAD_%d_NOT_TRUE:\n", i);
            fprintf(f, "    MOV %s, 1\n", res);
            fprintf(f, "QUAD_%d_NOT_END:\n", i);
        }
        /* IN : Lecture d'un entier */
        else if (strcmp(opr, "IN") == 0) {
            fprintf(f, "    CALL READ_NUM\n");
            fprintf(f, "    MOV %s, AX\n", res);
        }
        /* OUT : Affichage */
        else if (strcmp(opr, "OUT") == 0) {
            if (strcmp(op1, "MSG") == 0) {
                fprintf(f, "    LEA DX, MSG_%d\n", i);
                fprintf(f, "    MOV AH, 09h\n");
                fprintf(f, "    INT 21H\n");
                
                /* Optionnel: Retour a la ligne apres le message, 
                   generalement bienvenu. Decommentez si desire. */
                fprintf(f, "    LEA DX, newline\n");
                fprintf(f, "    MOV AH, 09h\n");
                fprintf(f, "    INT 21H\n");
            } else {
                /* IDF, CONST, TAB */
                fprintf(f, "    MOV AX, %s\n", res);
                fprintf(f, "    CALL PRINT_NUM\n");
                /* Retour a la ligne apres un nombre */
                fprintf(f, "    LEA DX, newline\n");
                fprintf(f, "    MOV AH, 09h\n");
                fprintf(f, "    INT 21H\n");
            }
        }
    }

    /* Etiquette de fin de programme (si qqun saute au dernier QUAD) */
    fprintf(f, "QUAD_%d:\n", qc);

    /* Quitter le programme */
    fprintf(f, "\n    MOV AH, 4CH\n");
    fprintf(f, "    INT 21H\n\n");

    /* ========================= SOUS-PROGRAMMES ========================= */
    /* 1. Sous-programme d'affichage d'un entier (PRINT_NUM) */
    /* Entree: AX contient le nombre a afficher */
    fprintf(f, "; --- Sous-programme: Afficher un entier (AX) ---\n");
    fprintf(f, "PRINT_NUM PROC\n");
    fprintf(f, "    PUSH AX\n");
    fprintf(f, "    PUSH BX\n");
    fprintf(f, "    PUSH CX\n");
    fprintf(f, "    PUSH DX\n");
    fprintf(f, "    CMP AX, 0\n");
    fprintf(f, "    JGE PN_POSITIVE\n");
    fprintf(f, "    PUSH AX\n");
    fprintf(f, "    MOV DL, '-'\n");
    fprintf(f, "    MOV AH, 02h\n");
    fprintf(f, "    INT 21H\n");
    fprintf(f, "    POP AX\n");
    fprintf(f, "    NEG AX\n");
    fprintf(f, "PN_POSITIVE:\n");
    fprintf(f, "    MOV CX, 0\n");
    fprintf(f, "    MOV BX, 10\n");
    fprintf(f, "PN_LOOP1:\n");
    fprintf(f, "    MOV DX, 0\n");
    fprintf(f, "    DIV BX\n");
    fprintf(f, "    PUSH DX\n");
    fprintf(f, "    INC CX\n");
    fprintf(f, "    CMP AX, 0\n");
    fprintf(f, "    JNE PN_LOOP1\n");
    fprintf(f, "PN_LOOP2:\n");
    fprintf(f, "    POP DX\n");
    fprintf(f, "    ADD DL, 30h\n");
    fprintf(f, "    MOV AH, 02h\n");
    fprintf(f, "    INT 21H\n");
    fprintf(f, "    LOOP PN_LOOP2\n");
    fprintf(f, "    POP DX\n");
    fprintf(f, "    POP CX\n");
    fprintf(f, "    POP BX\n");
    fprintf(f, "    POP AX\n");
    fprintf(f, "    RET\n");
    fprintf(f, "PRINT_NUM ENDP\n\n");

    /* 2. Sous-programme de lecture d'un entier (READ_NUM) */
    /* Sortie: AX contient le nombre lu */
    fprintf(f, "; --- Sous-programme: Lire un entier (retour dans AX) ---\n");
    fprintf(f, "READ_NUM PROC\n");
    fprintf(f, "    PUSH BX\n");
    fprintf(f, "    PUSH CX\n");
    fprintf(f, "    PUSH DX\n");
    fprintf(f, "    MOV BX, 0\n");
    fprintf(f, "    MOV CX, 1 ; Signe (1=positif, -1=negatif)\n");
    fprintf(f, "    MOV AH, 01h\n");
    fprintf(f, "    INT 21H\n");
    fprintf(f, "    CMP AL, '-'\n");
    fprintf(f, "    JNE RN_CHECK_DIGIT\n");
    fprintf(f, "    MOV CX, -1\n");
    fprintf(f, "    JMP RN_READ_LOOP\n");
    fprintf(f, "RN_CHECK_DIGIT:\n");
    fprintf(f, "    CMP AL, 0Dh\n"); /* Entree / CR */
    fprintf(f, "    JE RN_END\n");
    fprintf(f, "    CMP AL, '0'\n");
    fprintf(f, "    JL RN_READ_LOOP\n");
    fprintf(f, "    CMP AL, '9'\n");
    fprintf(f, "    JG RN_READ_LOOP\n");
    fprintf(f, "    SUB AL, '0'\n");
    fprintf(f, "    MOV AH, 0\n");
    fprintf(f, "    MOV BX, AX\n");
    fprintf(f, "RN_READ_LOOP:\n");
    fprintf(f, "    MOV AH, 01h\n");
    fprintf(f, "    INT 21H\n");
    fprintf(f, "    CMP AL, 0Dh\n");
    fprintf(f, "    JE RN_END\n");
    fprintf(f, "    CMP AL, '0'\n");
    fprintf(f, "    JL RN_READ_LOOP\n");
    fprintf(f, "    CMP AL, '9'\n");
    fprintf(f, "    JG RN_READ_LOOP\n");
    fprintf(f, "    SUB AL, '0'\n");
    fprintf(f, "    MOV AH, 0\n");
    fprintf(f, "    PUSH AX\n");
    fprintf(f, "    MOV AX, BX\n");
    fprintf(f, "    MOV BX, 10\n");
    fprintf(f, "    MUL BX\n");
    fprintf(f, "    POP BX\n");
    fprintf(f, "    ADD BX, AX\n");
    fprintf(f, "    JMP RN_READ_LOOP\n");
    fprintf(f, "RN_END:\n");
    fprintf(f, "    MOV AX, BX\n");
    fprintf(f, "    CMP CX, -1\n");
    fprintf(f, "    JNE RN_RET\n");
    fprintf(f, "    NEG AX\n");
    fprintf(f, "RN_RET:\n");
    fprintf(f, "    POP DX\n");
    fprintf(f, "    POP CX\n");
    fprintf(f, "    POP BX\n");
    fprintf(f, "    RET\n");
    fprintf(f, "READ_NUM ENDP\n\n");

    fprintf(f, "END START\n");
    fclose(f);
    printf("--> Fichier %s genere avec succes.\n", filename);
}

#endif /* ASSEMBLY_GEN_IMPLEMENTATION */
#endif /* ASSEMBLY_GEN_H */
