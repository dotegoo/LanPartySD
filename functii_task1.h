#ifndef FUNCTII_TASK1_H
#define FUNCTII_TASK1_H
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct Player {
    char firstName[50];
    char lastName[50];
    int points;
} Player;

typedef struct Team {
    char name[100];
    int playerCount;
    Player *players;
    double score;
    int order;
} Team;

typedef struct Node {
    Team team;
    struct Node *next;
} Node;

Node *creareNod(Team team);
void adaugaSfarsit(Node **head, Team team);
int marimeLista(Node *head);
Node *inversareLista(Node *head);
int ceaMaiMarePutDoi(int n);
void stergeUltimaEchipa(Node **head);
Team citesteEchipa(FILE *f, int order);
void elibereazaMem(Node *head);

#endif
