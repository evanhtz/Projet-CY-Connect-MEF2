#include "main.h"

void creer_grille(char tab[LIGNE][COLONNE]){
    for(int i=0; i<LIGNE ; i++){
      	for(int j=0; j<COLONNE ; j++){
          	tab[i][j]=' ';
      }
    }
  }

void pion_fixe(char tab[LIGNE][COLONNE]){
    tab[0][0]='@';
    tab[0][7]='@';
    tab[5][0]='@';
    tab[5][7]='@';
}

void affiche_grille(char tab[LIGNE][COLONNE]){
	printf(" 1 2 3 4 5 6 7 8\n"); //numéros colonnes
	for (int i=0; i<LIGNE; i++){
		for (int j=0; j<COLONNE; j++){
			printf("|");
			if (tab[i][j] == 'X'){
				printf("\033[31mX\033[0m"); // X en rouge
			}else if (tab[i][j] == 'O'){
				printf("\033[33mO\033[0m"); // O en jaune
			}else{
				printf("%c",tab[i][j] );
			}
		}
		printf("|\n"); //fermer grille à droite
	}
	printf("\n\n"); //saut de ligne entre grilles
}

