#include "functii_task1.h"
#include <stdlib.h>
#include <string.h>

static void trimName(char *name) {
    name[strcspn(name, "\n")] = 0;

    int len = strlen(name);
    while (len > 0 && name[len - 1] == ' ')
        name[--len] = 0;
}

Node *creareNod(Team team) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->team = team;
    node->next = NULL;
    return node;
}

void adaugaSfarsit(Node **head, Team team) {
    Node *node = creareNod(team);

    if (*head == NULL) {
        *head = node;
        return;
    }

    Node *current = *head;
    while (current->next)
        current = current->next;

    current->next = node;
}

int marimeLista(Node *head) {
    int count = 0;

    while (head) {
        count++;
        head = head->next;
    }

    return count;
}

Node *inversareLista(Node *head) {
    Node *prev = NULL;
    Node *current = head;

    while (current) {
        Node *next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    return prev;
}

int ceaMaiMarePutDoi(int n) {
    int p = 1;
    while (p * 2 <= n)
        p *= 2;
    return p;
}

void stergeUltimaEchipa(Node **head) {
    if (!head || !*head)
        return;

    Node *worst = *head;

    for (Node *p = (*head)->next; p; p = p->next) {
        if (p->team.score < worst->team.score ||
            (p->team.score == worst->team.score &&
             p->team.order > worst->team.order)) {
            worst = p;
        }
    }

    Node *prev = NULL;
    Node *curr = *head;

    while (curr) {
        if (curr == worst) {
            if (prev)
                prev->next = curr->next;
            else
                *head = curr->next;

            free(curr->team.players);
            free(curr);
            return;
        }

        prev = curr;
        curr = curr->next;
    }
}

Team citesteEchipa(FILE *f, int order) {
    Team t;
    int n;

    fscanf(f, "%d ", &n);
    fgets(t.name, sizeof(t.name), f);
    trimName(t.name);

    t.playerCount = n;
    t.order = order;
    t.players = (Player *)malloc((size_t)n * sizeof(Player));

    double sum = 0;

    for (int i = 0; i < n; i++) {
        fscanf(f, "%s %s %d",
               t.players[i].firstName,
               t.players[i].lastName,
               &t.players[i].points);

        sum += t.players[i].points;
    }

    t.score = sum / n;
    return t;
}

void elibereazaMem(Node *head) {
    while (head) {
        Node *next = head->next;
        free(head->team.players);
        free(head);
        head = next;
    }
}
