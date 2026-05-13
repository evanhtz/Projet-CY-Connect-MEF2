#include "main.h"

int main(){
  char joueur = 'X';
	int col;
	int ok; 
	char nom1[50];
	char nom2[50];
	char *nom_joueur = nom1;
	
	printf("Nom du joueur 1 : ");
	scanf("%s", nom1);
	
	printf("Nom du joueur 2 : ");
	scanf("%s", nom2);
  char tab[LIGNE][COLONNE];
  
  creer_grille(tab[LIGNE][COLONNE]);
  remplir_grille(tab[LIGNE][COLONNE]);

  return 0; 
}
