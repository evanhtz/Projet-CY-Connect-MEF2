#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <>

#define LIGNE 6
#define COLONNE 8

void creer_grille(char tab[LIGNE][COLONNE]);
void affiche_grille(char tab[LIGNE][COLONNE]);
void pion_fixe(char tab[LIGNE][COLONNE]);
int jouer_coup(char tab[LIGNE][COLONNE], int col, char joueur);
