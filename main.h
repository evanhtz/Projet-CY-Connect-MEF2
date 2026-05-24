#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define LIGNE 6
#define COLONNE 8

void creer_grille(char tab[LIGNE][COLONNE]);
void affiche_grille(char tab[LIGNE][COLONNE]);
void pion_fixe(char tab[LIGNE][COLONNE]);
int jouer_coup(char tab[LIGNE][COLONNE], int col, char joueur);
int check_diag2(char tab[LIGNE][COLONNE], char joueur);
int check_diag1(char tab[LIGNE][COLONNE], char joueur);
int check_horizontal(char tab[LIGNE][COLONNE], char joueur);
int check_vertical(char tab[LIGNE][COLONNE], char joueur);
int victoire(char tab[LIGNE][COLONNE], char joueur);
int zone();
int verifier_pivot(int l_pivot, int c_pivot, int taille, int l_pion, int c_pion);
void tourner_zone(char tab[LIGNE][COLONNE], int l_pivot, int c_pivot, int taille, int sens) ;
void appliquer_gravite(char tab[LIGNE][COLONNE]) ;
int saisie_entier();
void saisie_nom(char *nom);

