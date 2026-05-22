#include "main.h"

int jouer_coup(char tab[LIGNE][COLONNE], int col, char joueur) {
    if (col < 0 || col >= COLONNE) {
        return -1;
    }

    if(tab[0][col]!=' '){
        printf("Impossible , passage bloque \n");
        return -1;
    }
    
    for (int i = 0; i <LIGNE; i++) {
        if (i==LIGNE-1 || tab[i+1][col]!=' ') {
            tab[i][col] = joueur;
            return 1; 
        }
    }
    return -1; 
}

int check_horizontal(char tab[LIGNE][COLONNE], char joueur){
    for(int i=0; i<LIGNE; i++){
        for(int j=0; j<COLONNE-4; j++){
            if(tab[i][j] == joueur && tab[i][j+1] == joueur && tab[i][j+2] == joueur && tab[i][j+3] == joueur && tab[i][j+4] == joueur){
                return 1;
            }
        }
    }
    return 0; 
}

int check_vertical(char tab[LIGNE][COLONNE], char joueur){
    for(int i=0; i<LIGNE-4; i++){
        for(int j=0; j<COLONNE; j++){
            if(tab[i][j] == joueur && tab[i+1][j] == joueur && tab[i+2][j] == joueur && tab[i+3][j] == joueur && tab[i+4][j] == joueur){
                return 1;
            }
        }
    }
    return 0; 
}

// pour verifier la diagonale 
int check_diag1(char tab[LIGNE][COLONNE], char joueur){
    for(int i=0; i<LIGNE-4; i++){
        for(int j=0; j<COLONNE-4; j++){
            if(tab[i][j] == joueur && tab[i+1][j+1] == joueur && tab[i+2][j+2] == joueur && tab[i+3][j+3] == joueur && tab[i+4][j+4] == joueur){
                return 1;
            }
        }
    }
    return 0; 
}


// pour verifier la diagonale inverse
int check_diag2(char tab[LIGNE][COLONNE], char joueur){
    for(int i=4; i<LIGNE; i++){
        for(int j=0; j<COLONNE-4; j++){
            if(tab[i][j] == joueur && tab[i-1][j+1] == joueur && tab[i-2][j+2] == joueur && tab[i-3][j+3] == joueur && tab[i-4][j+4] == joueur){
                return 1;
            }
        }
    }
    return 0; 
}

int victoire(char tab[LIGNE][COLONNE], char joueur) {
    if (check_horizontal(tab, joueur) || check_vertical(tab, joueur) || check_diag1(tab, joueur) || check_diag2(tab, joueur)) {
            return 1;
    }
    return 0;
}

int zone() {
    int hasard = rand() % 2;
    if (hasard == 0) {
        return 3;
    } else {
        return 5;
    }
}
