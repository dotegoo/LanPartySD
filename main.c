#include "functii.h"

int main(int argc, const char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s c.in d.in out.out\n", argv[0]);
        return 1;
    }

    FILE *fc = fopen(argv[1], "r");
    if (!fc) { perror("c.in"); return 1; }
    int t1, t2, t3, extra;
    fscanf(fc, "%d %d %d %d", &t1, &t2, &t3, &extra);
    fclose(fc);

    FILE *fd = fopen(argv[2], "r");
    if (!fd) { perror("d.in"); return 1; }

    FILE *fout = fopen(argv[3], "w");
    if (!fout) { perror("out"); return 1; }

    Nod *list = NULL;

    if (t1) {
        int numEchipe;
        fscanf(fd, "%d", &numEchipe);

        for (int i = 0; i < numEchipe; i++) {
            Echipa t;
            int n;
            char linie[200];
            do {
                if (fgets(linie, sizeof(linie), fd) == NULL) break;
                int len = strlen(linie);
                while (len > 0 && (linie[len-1] == '\n' || linie[len-1] == '\r'))
                    linie[--len] = '\0';
            } while (strlen(linie) == 0);

            sscanf(linie, "%d", &n);
            char *numeStart = linie;
            while (*numeStart && *numeStart != ' ') numeStart++;
            if (*numeStart) *numeStart++ = '\0';
            strncpy(t.nume, numeStart, 99);
            t.nume[sizeof(t.nume)-1] = '\0';
            {
                int nlen = strlen(t.nume);
                while (nlen > 0 && (t.nume[nlen-1] == ' ' || t.nume[nlen-1] == '\t'))
                    t.nume[--nlen] = '\0';
            }
            t.numJuc = n;
            t.jucatori = (Jucator *)malloc(n * sizeof(Jucator));
            double total = 0;
            for (int j = 0; j < n; j++) {
                char pline[200];
                do {
                    if (!fgets(pline, sizeof(pline), fd)) break;
                    int len = strlen(pline);
                    while (len > 0 && (pline[len-1] == '\n' || pline[len-1] == '\r'))
                        pline[--len] = '\0';
                } while (strlen(pline) == 0);

                char *ultimLoc = strrchr(pline, ' ');
                if (ultimLoc) {
                    t.jucatori[j].puncte = atoi(ultimLoc + 1);
                    *ultimLoc = '\0';
                    char *sp = strchr(pline, ' ');
                    if (sp) {
                        *sp = '\0';
                        strncpy(t.jucatori[j].prenume, pline, 49);
                        strncpy(t.jucatori[j].nume, sp+1, 49);
                    } else {
                        strncpy(t.jucatori[j].prenume, pline, 49);
                        t.jucatori[j].nume[0] = '\0';
                    }
                }
                total += t.jucatori[j].puncte;
            }
            t.scor = total / n;
            adaugaNoduri(&list, &t);
            free(t.jucatori);
        }

        int tinta = putere2(dimLista(list));
        while (dimLista(list) > tinta)
            stergeScoreMini(&list);

        Nod *prev = NULL, *cur = list;
        while (cur) {
            Nod *urmator = cur->next;
            cur->next = prev;
            prev = cur;
            cur = urmator;
        }
        list = prev;

        if (!t2)
            for (Nod *cur = list; cur; cur = cur->next)
                fprintf(fout, "%s\n", cur->echipa.nume);
    }


    Echipa top8[8];
    int nrTop8 = 0;

    if (t2) {
        for (Nod *cur = list; cur; cur = cur->next)
            fprintf(fout, "%s\n", cur->echipa.nume);
        fprintf(fout, "\n");

        Coada c; initCoada(&c);
        Stiva s; initStiva(&s);

        for (Nod *it = list; it && it->next; it = it->next->next)
            adaugaMeci(&c, &it->echipa, &it->next->echipa);

        int runda = 1;
        int numEchipe = dimLista(list);

        while (numEchipe > 1) {
            fprintf(fout, "--- ROUND NO:%d\n", runda);
            for (NodCoada *nc = c.inceput; nc; nc = nc->next)
                fprintf(fout, "%-33s-%33s\n", nc->echipa1.nume, nc->echipa2.nume);
            fprintf(fout, "\n");

            Echipa e1, e2;
            while (scoateMeci(&c, &e1, &e2)) {
                Echipa castigator = (e1.scor > e2.scor) ? e1 : e2;

                Jucator *jucCopie = (Jucator *)malloc(castigator.numJuc * sizeof(Jucator));
                memcpy(jucCopie, castigator.jucatori, castigator.numJuc * sizeof(Jucator));
                castigator.jucatori = jucCopie;

                for (int j = 0; j < castigator.numJuc; j++)
                    castigator.jucatori[j].puncte += 1;

                double suma = 0;
                for (int j = 0; j < castigator.numJuc; j++)
                    suma += castigator.jucatori[j].puncte;
                castigator.scor = suma / castigator.numJuc;

                push(&s, &castigator);
                free(castigator.jucatori);
                elibereazaEchipa(&e1);
                elibereazaEchipa(&e2);
            }

            int cnt = dimStiva(&s);
            Echipa *castigatori = (Echipa *)malloc(cnt * sizeof(Echipa));
            int idx = 0;
            Echipa tmp;
            while (pop(&s, &tmp))
                castigatori[idx++] = tmp;

            fprintf(fout, "WINNERS OF ROUND NO:%d\n", runda);
            for (int i = 0; i < cnt; i++)
                fprintf(fout, "%-34s-  %.2f\n", castigatori[i].nume, castigatori[i].scor);

            numEchipe = cnt;
            if (numEchipe > 1 || t3) fprintf(fout, "\n");


            if (numEchipe == 8 && nrTop8 == 0) {
                for (int i = cnt - 1; i >= 0; i--) {
                    top8[nrTop8] = castigatori[i];
                    top8[nrTop8].jucatori = (Jucator *)malloc(castigatori[i].numJuc * sizeof(Jucator));
                    memcpy(top8[nrTop8].jucatori, castigatori[i].jucatori, castigatori[i].numJuc * sizeof(Jucator));
                    nrTop8++;
                }
            }

            for (int i = 0; i < cnt - 1; i += 2)
                adaugaMeci(&c, &castigatori[i], &castigatori[i+1]);

            for (int i = 0; i < cnt; i++)
                elibereazaEchipa(&castigatori[i]);
            free(castigatori);
            runda++;
        }
    }

    if (t3) {
        NodArbore *arbore = NULL;
        for (int i = 0; i < nrTop8; i++)
            arbore = inserareArbore(arbore, &top8[i]);

        fprintf(fout, "TOP 8 TEAMS:\n");
        afisareDescrescator(arbore, fout);
        elibereazaArbore(arbore);

        for (int i = 0; i < nrTop8; i++)
            elibereazaEchipa(&top8[i]);
    }

    fclose(fd);
    fclose(fout);
    elibereazaLista(list);

    return 0;
}