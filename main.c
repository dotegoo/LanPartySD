#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* ---------- Structuri ---------- */

typedef struct Player {
    char firstName[50];
    char secondName[100];  /* mai lung pentru nume compuse cu cratima */
    int points;
} Player;

typedef struct Team {
    char name[100];
    int playerCount;
    Player *players;
    double score;
} Team;

typedef struct Node {
    Team team;
    struct Node *next;
} Node;

/* ---------- Lista inlantuita ---------- */

Node *createNode(const Team *t) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) return NULL;
    n->team = *t;
    n->team.players = (Player *)malloc(t->playerCount * sizeof(Player));
    if (!n->team.players) {
        free(n);
        return NULL;
    }
    memcpy(n->team.players, t->players, t->playerCount * sizeof(Player));
    n->next = NULL;
    return n;
}

void appendNode(Node **head, const Team *t) {
    Node *newNode = createNode(t);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node *cur = *head;
    while (cur->next) cur = cur->next;
    cur->next = newNode;
}

int listSize(const Node *head) {
    int cnt = 0;
    while (head) { cnt++; head = head->next; }
    return cnt;
}

/* Cea mai apropiata putere a lui 2, mai mica sau egala cu n */
int prevPowerOf2(int n) {
    int p = 1;
    while (p * 2 <= n) p *= 2;
    return p;
}

/* Elimina ULTIMA echipa cu scorul minim din lista */
void removeMinScore(Node **head) {
    if (!*head) return;

    /* Gaseste scorul minim */
    double minScore = (*head)->team.score;
    Node *cur = (*head)->next;
    while (cur) {
        if (cur->team.score < minScore)
            minScore = cur->team.score;
        cur = cur->next;
    }

    /* Gaseste ULTIMA aparitie a scorului minim */
    Node *prev = NULL;
    Node *lastPrev = NULL;
    Node *lastNode = NULL;
    cur = *head;
    while (cur) {
        if (cur->team.score == minScore) {
            lastPrev = prev;
            lastNode = cur;
        }
        prev = cur;
        cur = cur->next;
    }

    /* Elimina lastNode */
    if (lastNode) {
        if (lastPrev == NULL)
            *head = lastNode->next;
        else
            lastPrev->next = lastNode->next;
        free(lastNode->team.players);
        free(lastNode);
    }
}

/* Afiseaza lista in ordine inversa (recursiv) */
void printReverse(const Node *head, FILE *fout) {
    if (!head) return;
    printReverse(head->next, fout);
    fprintf(fout, "%s\n", head->team.name);
}

/* ---------- Main ---------- */

int main(int argc, const char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s c.in d.in out.out\n", argv[0]);
        return 1;
    }

    /* Citeste cerinta din c.in - format: "1 0 0 0" */
    FILE *fc = fopen(argv[1], "r");
    if (!fc) { perror("c.in"); return 1; }
    int task;
    fscanf(fc, "%d", &task);
    fclose(fc);

    if (task != 1) {
        FILE *fout = fopen(argv[3], "w");
        if (fout) fclose(fout);
        return 0;
    }

    /* Citeste datele din d.in */
    FILE *fd = fopen(argv[2], "r");
    if (!fd) { perror("d.in"); return 1; }

    int numTeams;
    fscanf(fd, "%d", &numTeams);

    Node *list = NULL;

    for (int i = 0; i < numTeams; i++) {
        Team t;
        int n;

        /* Sari peste liniile goale */
        char line[200];
        do {
            if (!fgets(line, sizeof(line), fd)) break;
            /* elimina newline */
            int len = strlen(line);
            while (len > 0 && (line[len-1] == '\n' || line[len-1] == '\r'))
                line[--len] = '\0';
        } while (strlen(line) == 0);

        /* Parseaza "N NumeEchipa" */
        sscanf(line, "%d", &n);
        /* Numele echipei e restul dupa primul numar si spatiu */
        char *nameStart = line;
        while (*nameStart && *nameStart != ' ') nameStart++;
        if (*nameStart == ' ') nameStart++;
        strncpy(t.name, nameStart, sizeof(t.name) - 1);
        t.name[sizeof(t.name)-1] = '\0';
        /* Trim spatii trailing din numele echipei */
        { int nlen = strlen(t.name); while (nlen > 0 && (t.name[nlen-1] == ' ' || t.name[nlen-1] == '\t')) t.name[--nlen] = '\0'; }

        t.playerCount = n;
        t.players = (Player *)malloc(n * sizeof(Player));
        if (!t.players) {
            fprintf(stderr, "Memory allocation failed\n");
            fclose(fd);
            return 1;
        }

        double total = 0;
        for (int j = 0; j < n; j++) {
            char pline[200];
            do {
                if (!fgets(pline, sizeof(pline), fd)) break;
                int len = strlen(pline);
                while (len > 0 && (pline[len-1] == '\n' || pline[len-1] == '\r'))
                    pline[--len] = '\0';
            } while (strlen(pline) == 0);

            /* Ultimul token e punctajul, restul e nume+prenume */
            /* Gaseste ultimul spatiu */
            char *lastSpace = strrchr(pline, ' ');
            if (lastSpace) {
                t.players[j].points = atoi(lastSpace + 1);
                *lastSpace = '\0';
                /* Acum pline contine "Prenume Nume" */
                char *sp = strchr(pline, ' ');
                if (sp) {
                    *sp = '\0';
                    strncpy(t.players[j].firstName, pline, 49);
                    strncpy(t.players[j].secondName, sp+1, 99);
                } else {
                    strncpy(t.players[j].firstName, pline, 49);
                    t.players[j].secondName[0] = '\0';
                }
            }
            total += t.players[j].points;
        }
        t.score = total / n;

        appendNode(&list, &t);
        free(t.players);
    }
    fclose(fd);

    /* Elimina echipe pana cand numarul ramas e putere a lui 2 */
    int target = prevPowerOf2(numTeams);
    while (listSize(list) > target) {
        removeMinScore(&list);
    }

    /* Scrie rezultatul in ordine inversa */
    FILE *fout = fopen(argv[3], "w");
    if (!fout) { perror("out"); return 1; }

    printReverse(list, fout);
    fclose(fout);

    /* Elibereaza memoria */
    Node *cur = list;
    while (cur) {
        Node *tmp = cur;
        cur = cur->next;
        free(tmp->team.players);
        free(tmp);
    }

    return 0;
}