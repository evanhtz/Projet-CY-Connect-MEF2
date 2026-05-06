#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h> //effet pion qui tombe


#define LIGNE 6
#define COLONNE 7

void init_grille(char tab[LIGNE][COLONNE]);
void affiche_grille(char tab[LIGNE][COLONNE]);


int jouer_coup(char tab[LIGNE][COLONNE], int col, char joueur);
void animation_chute(char tab[LIGNE][COLONNE], int col, char joueur);


int horizontal(char tab[LIGNE][COLONNE], char joueur);
int vertical(char tab[LIGNE][COLONNE], char joueur);
int diag1(char tab[LIGNE][COLONNE], char joueur);
int diag2(char tab[LIGNE][COLONNE], char joueur);

int victoire(char tab[LIGNE][COLONNE], char joueur);
int egalite(char tab[LIGNE][COLONNE]);
