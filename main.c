#include "main.h"

int main(){
	srand(time(NULL));
    char joueur = 'X';
	int col;
	int ok;
	int ligne_pion;
	char nom1[50];
	char nom2[50];
	char *nom_joueur = nom1;

	printf("Nom du joueur 1 : ");
	scanf("%s", nom1);

	printf("Nom du joueur 2 : ");
	scanf("%s", nom2);

  	char tab[LIGNE][COLONNE];
  	creer_grille(tab);
	pion_fixe(tab);

	while(1){
        affiche_grille(tab);

        // --- ÉTAPE 1 : LE JOUEUR PLACE SON PION ---
        do{
            printf("%s, choisis une colonne (1 a 8) : \n", nom_joueur);
            scanf("%d", &col);

            // jouer_coup renvoie maintenant la ligne, ou -1 si c'est raté
            ligne_pion = jouer_coup(tab, col - 1, joueur);

            if (ligne_pion == -1){
                printf("Colonne invalide ou pleine.\n");
            }
        } while(ligne_pion == -1);

        // --- ÉTAPE 2 : LE PIVOT ---
        int taille = zone();
        printf("L'ordinateur a choisi une zone de %dx%d pour le pivot !\n", taille, taille);

        int l_pivot, c_pivot, sens;
        int pivot_valide = 0;

        do {
            // On demande les coordonnées (de 1 à 6 et de 1 à 8 pour faire simple pour le joueur)
			int demi= taille/2;
            printf("Choisis la LIGNE du centre du pivot (%d a %d) : ", demi +1, LIGNE - demi);
            scanf("%d", &l_pivot);
            printf("Choisis la COLONNE du centre du pivot (%d a %d) : ", demi + 1, COLONNE - demi);
            scanf("%d", &c_pivot);

            // On fait -1 pour s'adapter au tableau de l'ordinateur qui commence à 0
            pivot_valide = verifier_pivot(l_pivot - 1, c_pivot - 1, taille, ligne_pion, col - 1);

            if (pivot_valide == 0) {
                printf("Invalide ! Le carre sort du plateau ou ton pion n'est pas dedans.\n");
            }
        } while (pivot_valide == 0);

        // --- Sécurité pour le sens de rotation ---
        do {
            printf("Sens de rotation (1 = droite, 2 = gauche) : ");
            scanf("%d", &sens);

            if (sens != 1 && sens != 2) {
                printf("Erreur : Tu dois taper 1 pour la droite ou 2 pour la gauche.\n");
            }
        } while (sens != 1 && sens != 2);
        // ON TOURNE ET ON FAIT TOMBER LES PIONS ---
        tourner_zone(tab, l_pivot - 1, c_pivot - 1, taille, sens);
        appliquer_gravite(tab);

        // --- ÉTAPE 4 : VÉRIFICATION DE LA VICTOIRE ---
        if(victoire(tab, joueur)){
            affiche_grille(tab);
            if (joueur == 'X'){
                printf("%s a gagne !\n", nom1);
            }else{
                printf("%s a gagne !\n", nom2);
            }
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
