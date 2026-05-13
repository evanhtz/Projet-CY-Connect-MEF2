#include "main.h"

int jouer_coup(char tab[LIGNE][COLONNE], int col, char joueur) {
    if (col < 0 || col >= COLONNE) {
        printf("Erreur\n");
        return 0;
    }
    
    for (int i = LIGNE - 1; i >= 0; i--) {
        if (tab[i][col] == ' ') {
            tab[i][col] = joueur;
            return 1; 
        }
    }
    
    printf("Erreur\n");
    return 0; 
}
      
