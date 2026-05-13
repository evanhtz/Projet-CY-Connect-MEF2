#include "main.h"

int jouer_coup(char tab[LIGNE][COLONNE], int col, char joueur){
    if(COLONNE <0||COLONNE >7){
        printf("Erreur ");
        return 0;
    }
  for(int i=LIGNE-1; i>=0; i--){
    
    if(tab[LIGNE][COLONNE]==' '){
      tab[LIGNE][COLONNE]=joueur;
      return 1; 
    }
  }
  return 0; 
}
      
