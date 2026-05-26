#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifndef FUNCTII_H
#define FUNCTII_H

typedef struct Jucator {
    char nume[50];
    char prenume[100];
    int puncte;
} Jucator;

typedef struct Echipa {
    char nume[100];
    int numJuc;
    Jucator *jucatori;
    double scor;
} Echipa;

typedef struct Nod {
    Echipa echipa;
    struct Nod *next;
} Nod;

Nod *creareNod(const Echipa *ech);
void adaugaNoduri(Nod **cap, const Echipa *ech);
int dimLista(const Nod *cap);
int putere2(int n);
void stergeScoreMini(Nod **cap);
void afisareInversa(const Nod *cap, FILE *fout);
void elibereazaLista(Nod *cap);

typedef struct NodCoada {
    Echipa echipa1;
    Echipa echipa2;
    struct NodCoada *next;
} NodCoada;

typedef struct Coada {
    NodCoada *inceput;
    NodCoada *sfarsit;
} Coada;

typedef struct NodStiva {
    Echipa echipa;
    struct NodStiva *next;
} NodStiva;

typedef struct Stiva {
    NodStiva *varf;
} Stiva;

void initCoada(Coada *c);
void adaugaMeci(Coada *c, const Echipa *e1, const Echipa *e2);
int scoateMeci(Coada *c, Echipa *e1, Echipa *e2);
void initStiva(Stiva *s);
void push(Stiva *s, const Echipa *e);
int pop(Stiva *s, Echipa *e);
int dimStiva(const Stiva *s);
void elibereazaEchipa(Echipa *e);

/* Task 3 - BST */
typedef struct NodArbore {
    Echipa echipa;
    struct NodArbore *stanga;
    struct NodArbore *dreapta;
} NodArbore;

NodArbore *inserareArbore(NodArbore *radacina, const Echipa *echipa);
void afisareDescrescator(const NodArbore *radacina, FILE *fout);
void elibereazaArbore(NodArbore *radacina);

#endif