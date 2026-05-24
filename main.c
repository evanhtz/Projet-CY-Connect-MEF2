#include "main.h"


 int saisie_entier() {
    int valeur;
    while (scanf("%d", &valeur) != 1) {
        while (getchar() != '\n');
        printf("\033[31mErreur de saisie : tu dois entrer un nombre !\033[0m\nReessaie : ");
    }
    return valeur;
}

// Sécurité pour forcer la saisie de lettres uniquement (pas de chiffres)
void saisie_nom(char *nom) {
    int valide;
    do {
        valide = 1;
        scanf("%49s", nom);

        // On vérifie chaque caractère du mot saisi
        for (int i = 0; nom[i] != '\0'; i++) {
            // Si le caractère n'est ni une minuscule ni une majuscule
            if (!((nom[i] >= 'a' && nom[i] <= 'z') || (nom[i] >= 'A' && nom[i] <= 'Z'))) {
                valide = 0;
                break; // On arrête la vérification, le mot est invalide
            }
        }

        if (valide == 0) {
            printf("\033[31mErreur : Le nom ne doit contenir que des lettres (sans accents ni chiffres).\033[0m\nReessaie : ");
        }
    } while (valide == 0);
}

int main(){
    srand(time(NULL));
    char joueur = 'X';
    int col;
    int ligne_pion;
    char nom1[50];
    char nom2[50];
    char *nom_joueur = nom1;

    printf("\033[2J\033[H");

    printf("Nom du joueur 1 (X) : ");
    saisie_nom(nom1); // Utilisation de notre nouvelle sécurité

    printf("Nom du joueur 2 (O) : ");
    saisie_nom(nom2); // Utilisation de notre nouvelle sécurité

    char tab[LIGNE][COLONNE];
    creer_grille(tab);
    pion_fixe(tab);

    while(1){
        printf("\033[2J\033[H");

        printf("\n=== TOUR DE %s (%c) ===\n", nom_joueur, joueur);
        affiche_grille(tab);

        // --- ÉTAPE 1 : LE JOUEUR PLACE SON PION ---
        do{
            printf("%s, choisis une colonne (1 a 8) : ", nom_joueur);
            col = saisie_entier();

            if (col < 1 || col > 8) {
                printf("\033[31mErreur : La colonne doit etre entre 1 et 8.\033[0m\n");
                ligne_pion = -1;
                continue;
            }

            ligne_pion = jouer_coup(tab, col - 1, joueur);

            if (ligne_pion == -1){
                printf("\033[31mColonne pleine. Reessaie.\033[0m\n");
            }
        } while(ligne_pion == -1);

        printf("\033[2J\033[H");
        printf("\n--- PION PLACE ---\n");
        affiche_grille(tab);

        // --- ÉTAPE 2 : LE PIVOT ALEATOIRE ---
        int taille = zone();
        printf("Le programme a fixe une zone de rotation de %dx%d !\n", taille, taille);

        int l_pivot, c_pivot, sens;
        int pivot_valide = 0;
        int demi = taille / 2;

        do {
            // Saisie ultra-sécurisée de la LIGNE
            do {
                printf("Choisis la LIGNE du centre du pivot (%d a %d) : ", demi + 1, LIGNE - demi);
                l_pivot = saisie_entier();
                if (l_pivot < demi + 1 || l_pivot > LIGNE - demi) {
                    printf("\033[31mErreur : La ligne est hors des limites autorisees !\033[0m\n");
                }
            } while (l_pivot < demi + 1 || l_pivot > LIGNE - demi);

            // Saisie ultra-sécurisée de la COLONNE
            do {
                printf("Choisis la COLONNE du centre du pivot (%d a %d) : ", demi + 1, COLONNE - demi);
                c_pivot = saisie_entier();
                if (c_pivot < demi + 1 || c_pivot > COLONNE - demi) {
                    printf("\033[31mErreur : La colonne est hors des limites autorisees !\033[0m\n");
                }
            } while (c_pivot < demi + 1 || c_pivot > COLONNE - demi);

            // On vérifie maintenant si le pion est bien à l'intérieur
            pivot_valide = verifier_pivot(l_pivot - 1, c_pivot - 1, taille, ligne_pion, col - 1);

            if (pivot_valide == 0) {
                printf("\033[31mInvalide ! Ton pion fraichement joue n'est pas dans cette zone.\033[0m\n");
            }
        } while (pivot_valide == 0);

        // --- ÉTAPE 3 : ROTATION ET GRAVITÉ ---
        do {
            printf("Sens de rotation (1 = droite, 2 = gauche) : ");
            sens = saisie_entier();

            if (sens != 1 && sens != 2) {
                printf("\033[31mErreur : Tu dois taper 1 (droite) ou 2 (gauche).\033[0m\n");
            }
        } while (sens != 1 && sens != 2);

        tourner_zone(tab, l_pivot - 1, c_pivot - 1, taille, sens);

        printf("\033[2J\033[H");
        printf("\n--- APRES ROTATION ---\n");
        affiche_grille(tab);

        appliquer_gravite(tab);

        // --- ÉTAPE 4 : VÉRIFICATION DE LA VICTOIRE ---
        if(victoire(tab, joueur)){
            printf("\033[2J\033[H");
            printf("\n--- RESULTAT FINAL ---\n");
            affiche_grille(tab);
            printf("\n\033[32mBRAVO ! %s a gagne la partie !\033[0m\n", nom_joueur);
            break;
        }

        // Changement de joueur
        if(joueur == 'X'){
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



