#include "functii_task1.h"

int main(int argc, char **argv) {
    if (argc < 4) {
        printf("Usage: %s c.in d.in out\n", argv[0]);
        return 1;
    }

    FILE *fc = fopen(argv[1], "r");
    if (!fc) {
        perror(argv[1]);
        return 1;
    }
    int task;
    fscanf(fc, "%d", &task);
    (void)task;
    fclose(fc);

    FILE *fd = fopen(argv[2], "r");
    if (!fd) {
        perror(argv[2]);
        return 1;
    }

    int teamCount;
    fscanf(fd, "%d", &teamCount);

    Node *list = NULL;

    for (int i = 0; i < teamCount; i++) {
        Team t = citesteEchipa(fd, i);
        adaugaSfarsit(&list, t);
    }

    fclose(fd);

    int target = ceaMaiMarePutDoi(teamCount);

    while (marimeLista(list) > target)
        stergeUltimaEchipa(&list);

    list = inversareLista(list);

    FILE *out = fopen(argv[3], "w");
    if (!out) {
        perror(argv[3]);
        elibereazaMem(list);
        return 1;
    }

    for (Node *p = list; p; p = p->next)
        fprintf(out, "%s\n", p->team.name);

    fclose(out);
    elibereazaMem(list);

    return 0;
}
