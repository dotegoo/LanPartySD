#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Player {
	char* firstName;
	char* secondName;
	int points;
};
struct Team {
	float teamRating;
	int nrPlayers;
	char* teamName;
	Player* players;
};
struct Node {
	Team team;
	Struct Node* next;
};
int main()
{
return 0;
}
