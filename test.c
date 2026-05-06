#include "test.h"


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
	init_grille(tab);
	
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
		
		
		if(victoire(tab, joueur)){ //victoire == 1
			affiche_grille(tab);
			if (joueur == 'X'){
				printf("%s a gagné !\n", nom1);
			}else{
				printf("%s a gagné !\n", nom2);
			}
			break;
		}
		animation_chute(tab, col - 1, joueur);
		
		if (egalite(tab)) {
			affiche_grille(tab);
			printf("Match nul !\n");
			break;
		}
		
		
		if(joueur == 'X'){ //changement de joueur
			joueur = 'O';
			nom_joueur = nom2;
		}
		else{
			joueur = 'X';
			nom_joueur = nom1;
		}
	}
	return 0; 
}
