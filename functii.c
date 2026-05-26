#include "functii.h"

/* ── Task 1 ── */

Nod *creareNod(const Echipa *ech) {
    Nod *n = (Nod *)malloc(sizeof(Nod));
    if (!n) return NULL;
    n->echipa = *ech;
    n->echipa.jucatori = (Jucator *)malloc(ech->numJuc * sizeof(Jucator));
    if (!n->echipa.jucatori) { free(n); return NULL; }
    memcpy(n->echipa.jucatori, ech->jucatori, ech->numJuc * sizeof(Jucator));
    n->next = NULL;
    return n;
}

void adaugaNoduri(Nod **cap, const Echipa *ech) {
    Nod *nodnou = creareNod(ech);
    if (*cap == NULL) { *cap = nodnou; return; }
    Nod *cur = *cap;
    while (cur->next) cur = cur->next;
    cur->next = nodnou;
}

int dimLista(const Nod *cap) {
    int cnt = 0;
    while (cap) { cnt++; cap = cap->next; }
    return cnt;
}

int putere2(int n) {
    int p = 1;
    while (p * 2 <= n) p *= 2;
    return p;
}

void stergeScoreMini(Nod **cap) {
    if (!*cap) return;

    double scorMini = (*cap)->echipa.scor;
    Nod *cur = (*cap)->next;
    while (cur) {
        if (cur->echipa.scor < scorMini)
            scorMini = cur->echipa.scor;
        cur = cur->next;
    }

    Nod *ant = NULL;
    Nod *ultiAnt = NULL;
    Nod *ultiNod = NULL;
    cur = *cap;
    while (cur) {
        if (cur->echipa.scor == scorMini) {
            ultiAnt = ant;
            ultiNod = cur;
        }
        ant = cur;
        cur = cur->next;
    }

    if (ultiNod) {
        if (ultiAnt == NULL)
            *cap = ultiNod->next;
        else
            ultiAnt->next = ultiNod->next;
        free(ultiNod->echipa.jucatori);
        free(ultiNod);
    }
}

void afisareInversa(const Nod *cap, FILE *fout) {
    if (!cap) return;
    afisareInversa(cap->next, fout);
    fprintf(fout, "%s\n", cap->echipa.nume);
}

void elibereazaLista(Nod *cap) {
    while (cap) {
        Nod *urmator = cap->next;
        free(cap->echipa.jucatori);
        free(cap);
        cap = urmator;
    }
}

/* ── Task 2 - Coada ── */

void initCoada(Coada *c) {
    c->inceput = c->sfarsit = NULL;
}

void adaugaMeci(Coada *c, const Echipa *e1, const Echipa *e2) {
    NodCoada *n = (NodCoada *)malloc(sizeof(NodCoada));
    if (!n) return;

    n->echipa1 = *e1;
    n->echipa1.jucatori = (Jucator *)malloc(e1->numJuc * sizeof(Jucator));
    memcpy(n->echipa1.jucatori, e1->jucatori, e1->numJuc * sizeof(Jucator));

    n->echipa2 = *e2;
    n->echipa2.jucatori = (Jucator *)malloc(e2->numJuc * sizeof(Jucator));
    memcpy(n->echipa2.jucatori, e2->jucatori, e2->numJuc * sizeof(Jucator));

    n->next = NULL;
    if (!c->sfarsit) { c->inceput = c->sfarsit = n; return; }
    c->sfarsit->next = n;
    c->sfarsit = n;
}

int scoateMeci(Coada *c, Echipa *e1, Echipa *e2) {
    if (!c->inceput) return 0;
    NodCoada *n = c->inceput;
    *e1 = n->echipa1;
    *e2 = n->echipa2;
    c->inceput = n->next;
    if (!c->inceput) c->sfarsit = NULL;
    free(n);
    return 1;
}

/* ── Task 2 - Stiva ── */

void initStiva(Stiva *s) {
    s->varf = NULL;
}

void push(Stiva *s, const Echipa *e) {
    NodStiva *n = (NodStiva *)malloc(sizeof(NodStiva));
    if (!n) return;
    n->echipa = *e;
    n->echipa.jucatori = (Jucator *)malloc(e->numJuc * sizeof(Jucator));
    memcpy(n->echipa.jucatori, e->jucatori, e->numJuc * sizeof(Jucator));
    n->next = s->varf;
    s->varf = n;
}

int pop(Stiva *s, Echipa *e) {
    if (!s->varf) return 0;
    NodStiva *n = s->varf;
    *e = n->echipa;
    s->varf = n->next;
    free(n);
    return 1;
}

int dimStiva(const Stiva *s) {
    int cnt = 0;
    NodStiva *cur = s->varf;
    while (cur) { cnt++; cur = cur->next; }
    return cnt;
}

void elibereazaEchipa(Echipa *e) {
    if (e && e->jucatori) {
        free(e->jucatori);
        e->jucatori = NULL;
    }
}

/* ── Task 3 - BST ── */

NodArbore *inserareArbore(NodArbore *radacina, const Echipa *echipa) {
    if (!radacina) {
        NodArbore *nou = (NodArbore *)malloc(sizeof(NodArbore));
        if (!nou) return NULL;
        nou->echipa = *echipa;
        nou->echipa.jucatori = (Jucator *)malloc(echipa->numJuc * sizeof(Jucator));
        memcpy(nou->echipa.jucatori, echipa->jucatori, echipa->numJuc * sizeof(Jucator));
        nou->stanga = nou->dreapta = NULL;
        return nou;
    }

    int cmp;
    if (echipa->scor > radacina->echipa.scor)
        cmp = 1;
    else if (echipa->scor < radacina->echipa.scor)
        cmp = -1;
    else
        cmp = strcmp(echipa->nume, radacina->echipa.nume);

    if (cmp > 0)
        radacina->dreapta = inserareArbore(radacina->dreapta, echipa);
    else
        radacina->stanga = inserareArbore(radacina->stanga, echipa);

    return radacina;
}

void afisareDescrescator(const NodArbore *radacina, FILE *fout) {
    if (!radacina) return;
    afisareDescrescator(radacina->dreapta, fout);
    fprintf(fout, "%-34s-  %.2f\n", radacina->echipa.nume, radacina->echipa.scor);
    afisareDescrescator(radacina->stanga, fout);
}

void elibereazaArbore(NodArbore *radacina) {
    if (!radacina) return;
    elibereazaArbore(radacina->stanga);
    elibereazaArbore(radacina->dreapta);
    free(radacina->echipa.jucatori);
    free(radacina);
}