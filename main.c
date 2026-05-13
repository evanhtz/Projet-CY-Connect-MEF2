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

	while(1){ //while infini
		affiche_grille(tab);
		
		do{
			printf("%s, choisis une colonne : \n", nom_joueur);
			scanf("%d", &col);
			
			ok = jouer_coup(tab, col -1, joueur);
		
			if (!ok){
				printf("colonne invalide\n");
			}
		}while(!ok); //ok == 0

  return 0; 
}
