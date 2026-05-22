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

int verifier_pivot(int l_pivot, int c_pivot, int taille, int l_pion, int c_pion) {
    int demi = taille / 2; 

    // Vérifier si le carré sort du plateau
    if (l_pivot - demi < 0 || l_pivot + demi >= LIGNE) {
        return 0; 
    }
    if (c_pivot - demi < 0 || c_pivot + demi >= COLONNE) {
        return 0; 
    }

    // Vérifier si le pion est bien DANS le carré
    if (l_pion < l_pivot - demi || l_pion > l_pivot + demi) {
        return 0; 
    }
    if (c_pion < c_pivot - demi || c_pion > c_pivot + demi) {
        return 0; 
    }

    return 1; // Tout est bon !
}

void tourner_zone(char tab[LIGNE][COLONNE], int l_pivot, int c_pivot, int taille, int sens) {
    int demi = taille / 2;
    int l_debut = l_pivot - demi;
    int c_debut = c_pivot - demi;

    char temp[5][5]; // Tableau brouillon

    // 1. On copie la zone
    for(int i = 0; i < taille; i++) {
        for(int j = 0; j < taille; j++) {
            temp[i][j] = tab[l_debut + i][c_debut + j];
        }
    }

    // 2. On réécrit en tournant
    for(int i = 0; i < taille; i++) {
        for(int j = 0; j < taille; j++) {
            if (sens == 1) { 
                // Tourner à droite
                tab[l_debut + j][c_debut + taille - 1 - i] = temp[i][j];
            } else { 
                // Tourner à gauche
                tab[l_debut + taille - 1 - j][c_debut + i] = temp[i][j];
            }
        }
    }
}
void appliquer_gravite(char tab[LIGNE][COLONNE]) {
    for (int c = 0; c < COLONNE; c++) {
        // On remonte depuis l'avant-dernière ligne
        for (int l = LIGNE - 2; l >= 0; l--) {
            
            // Si c'est un pion qui peut tomber (on ignore les '@')
            if (tab[l][c] == 'X' || tab[l][c] == 'O') {
                
                int pos = l;
                
                // Tant que la case d'en dessous est vide et qu'on ne touche pas le fond
                while (pos < LIGNE - 1 && tab[pos + 1][c] == ' ') {
                    tab[pos + 1][c] = tab[pos][c]; // Le pion descend
                    tab[pos][c] = ' ';             // L'ancienne case se vide
                    pos++;
                }
            }
        }
    }
}
