#ifndef TS1_H
#define TS1_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 53

typedef struct
{
    int state;
    char name[20];
    char code[20];
    char type[20];
    float val;
    char position[25];
    int declared;
    int isArray;
    int size;
} element;

typedef struct tabIDF
{
    element elm;
    struct tabIDF *suiv;
} tabIDF;

typedef struct
{
    int state;
    char name[20];
    char type[20];
} elt;

typedef struct tabSepMc
{
    elt elm;
    struct tabSepMc *suiv;
} tabSepMc;

extern tabIDF *tab[HASH_SIZE];
extern tabSepMc *tabSeparateur;
extern tabSepMc *tabMotCle;

void rechercher(char entite[], char code[], char type[], float val, int y, char position[]);
void declarerEntite(char entite[], char code[], char type[], float val, char position[], int isArray, int size);
int doubleDeclaration(char entite[], char position[]);
int estDeclare(char entite[]);
int estConst(char entite[]);
int estTableau(char entite[]);
char *getTypeEntite(char entite[]);
int incompatibiliteDeType(char var[], char typeval[]);
void afficher(void);

#ifdef TS1_IMPLEMENTATION

tabIDF *tab[HASH_SIZE] = {0};
tabSepMc *tabSeparateur = NULL;
tabSepMc *tabMotCle = NULL;

static unsigned hashFunction(const char *s)
{
    unsigned h = 0;
    while (*s)
        h = (h * 31u) + (unsigned char)(*s++);
    return h % HASH_SIZE;
}

static tabIDF *chercherIDF(const char *name)
{
    unsigned h = hashFunction(name);
    tabIDF *cur = tab[h];
    while (cur)
    {
        if (strcmp(cur->elm.name, name) == 0)
            return cur;
        cur = cur->suiv;
    }
    return NULL;
}

static tabIDF *ajouterIDF(const char *entite, const char *code, const char *type,
                          float val, const char *position, int declared, int isArray, int size)
{
    unsigned h = hashFunction(entite);
    tabIDF *n = (tabIDF *)malloc(sizeof(tabIDF));
    n->elm.state = 1;
    strncpy(n->elm.name, entite, sizeof(n->elm.name) - 1);
    n->elm.name[sizeof(n->elm.name) - 1] = '\0';
    strncpy(n->elm.code, code, sizeof(n->elm.code) - 1);
    n->elm.code[sizeof(n->elm.code) - 1] = '\0';
    strncpy(n->elm.type, type, sizeof(n->elm.type) - 1);
    n->elm.type[sizeof(n->elm.type) - 1] = '\0';
    strncpy(n->elm.position, position, sizeof(n->elm.position) - 1);
    n->elm.position[sizeof(n->elm.position) - 1] = '\0';
    n->elm.val = val;
    n->elm.declared = declared;
    n->elm.isArray = isArray;
    n->elm.size = size;
    n->suiv = tab[h];
    tab[h] = n;
    return n;
}

static void insererMotCle(const char *entite, const char *code)
{
    tabSepMc *n = (tabSepMc *)malloc(sizeof(tabSepMc));
    n->elm.state = 1;
    strncpy(n->elm.name, entite, sizeof(n->elm.name) - 1);
    n->elm.name[sizeof(n->elm.name) - 1] = '\0';
    strncpy(n->elm.type, code, sizeof(n->elm.type) - 1);
    n->elm.type[sizeof(n->elm.type) - 1] = '\0';
    n->suiv = tabMotCle;
    tabMotCle = n;
}

static void insererSeparateur(const char *entite, const char *code)
{
    tabSepMc *n = (tabSepMc *)malloc(sizeof(tabSepMc));
    n->elm.state = 1;
    strncpy(n->elm.name, entite, sizeof(n->elm.name) - 1);
    n->elm.name[sizeof(n->elm.name) - 1] = '\0';
    strncpy(n->elm.type, code, sizeof(n->elm.type) - 1);
    n->elm.type[sizeof(n->elm.type) - 1] = '\0';
    n->suiv = tabSeparateur;
    tabSeparateur = n;
}

void rechercher(char entite[], char code[], char type[], float val, int y, char position[])
{
    if (y == 0)
    {
        tabIDF *n = chercherIDF(entite);
        if (!n)
            ajouterIDF(entite, code, type, val, position, 0, 0, 0);
    }
    else if (y == 1)
    {
        tabSepMc *cur = tabMotCle;
        while (cur && strcmp(cur->elm.name, entite) != 0)
            cur = cur->suiv;
        if (!cur)
            insererMotCle(entite, code);
    }
    else if (y == 2)
    {
        tabSepMc *cur = tabSeparateur;
        while (cur && strcmp(cur->elm.name, entite) != 0)
            cur = cur->suiv;
        if (!cur)
            insererSeparateur(entite, code);
    }
}

void declarerEntite(char entite[], char code[], char type[], float val, char position[], int isArray, int size)
{
    tabIDF *n = chercherIDF(entite);
    if (!n)
        n = ajouterIDF(entite, code, type, val, position, 1, isArray, size);
    else
    {
        strncpy(n->elm.code, code, sizeof(n->elm.code) - 1);
        n->elm.code[sizeof(n->elm.code) - 1] = '\0';
        strncpy(n->elm.type, type, sizeof(n->elm.type) - 1);
        n->elm.type[sizeof(n->elm.type) - 1] = '\0';
        strncpy(n->elm.position, position, sizeof(n->elm.position) - 1);
        n->elm.position[sizeof(n->elm.position) - 1] = '\0';
        n->elm.val = val;
        n->elm.declared = 1;
        n->elm.isArray = isArray;
        n->elm.size = size;
        n->elm.state = 1;
    }
}

int doubleDeclaration(char entite[], char position[])
{
    tabIDF *n = chercherIDF(entite);
    if (n && n->elm.declared && strcmp(n->elm.position, position) == 0)
        return 1;
    return 0;
}

int estDeclare(char entite[])
{
    tabIDF *n = chercherIDF(entite);
    return (n && n->elm.declared);
}

int estConst(char entite[])
{
    tabIDF *n = chercherIDF(entite);
    return (n && n->elm.declared && strcmp(n->elm.code, "CONST") == 0);
}

int estTableau(char entite[])
{
    tabIDF *n = chercherIDF(entite);
    return (n && n->elm.declared && n->elm.isArray);
}

char *getTypeEntite(char entite[])
{
    tabIDF *n = chercherIDF(entite);
    if (!n)
    {
        printf("Erreur: entite non trouvee\n");
        exit(1);
    }
    return n->elm.type;
}

int incompatibiliteDeType(char var[], char typeval[])
{
    tabIDF *n = chercherIDF(var);
    if (!n || !n->elm.declared)
        return 1;

    if (strcmp(n->elm.type, typeval) == 0)
        return 0;

    if (strcmp(n->elm.type, "FLOAT") == 0 && strcmp(typeval, "INTEGER") == 0)
        return 0;

    return 1;
}

void afficher(void)
{
    printf("\n\t============================== TABLE DES IDF ==============================\n");
    printf("\t| %-14s | %-10s | %-10s | %-10s | %-10s | %-10s |\n",
           "Nom", "Code", "Type", "Valeur", "Pos", "Tab");
    int i;       
    for ( i = 0; i < HASH_SIZE; i++)
    {
        tabIDF *cur = tab[i];
        while (cur)
        {
            printf("\t| %-14s | %-10s | %-10s | %-10.2f | %-10s | %-10d |\n",
                   cur->elm.name, cur->elm.code, cur->elm.type,
                   cur->elm.val, cur->elm.position, cur->elm.size);
            cur = cur->suiv;
        }
    }

    printf("\n\t============================== TABLE DES MOTS CLES ==============================\n");
    tabSepMc *m = tabMotCle;
    while (m)
    {
        printf("\t%-20s %-20s\n", m->elm.name, m->elm.type);
        m = m->suiv;
    }

    printf("\n\t============================== TABLE DES SEPARATEURS ==============================\n");
    tabSepMc *s = tabSeparateur;
    while (s)
    {
        printf("\t%-20s %-20s\n", s->elm.name, s->elm.type);
        s = s->suiv;
    }
}

#endif
#endif
