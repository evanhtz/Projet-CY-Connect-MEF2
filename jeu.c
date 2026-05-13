#include "main.h"

int jouer_coup(char tab[LIGNE][COLONNE], int col, char joueur){
  for(int i=; i>=0; i--){
    if(tab[i][COLONNE]==' '){
      tab[i][COLONNE]==joueur;
      return 1; 
    }
  }
  return 0; 
}
      
