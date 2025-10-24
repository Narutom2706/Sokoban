#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "void.h"

int main() {
    srand(time(NULL));

    char **plateau;
    int x_joueur, y_joueur, x_caisse, y_caisse, x_cible, y_cible;
    
    plateau = (char **)malloc(HAUTEUR * sizeof(char *)); // Creation du plateau
    if (plateau == NULL) return 1; // Vérification de l'allocation
    for (int i = 0; i < HAUTEUR; i++) {
        plateau[i] = (char *)malloc(LARGEUR * sizeof(char));
        if (plateau[i] == NULL) return 1; 
    }
    
    initialiser_plateau(plateau, &x_joueur, &y_joueur, &x_caisse, &y_caisse, &x_cible, &y_cible);

    while (1) {
        afficher_plateau(plateau);

        if (verifier_victoire(x_caisse, y_caisse, x_cible, y_cible)) {
            printf("Felicitations. Vous avez gagner, j'ai rien a dire de plus :| \n");
            break;
        }

        if (verifier_defaite(plateau, x_caisse, y_caisse)) {
            printf("Dommage La caisse est bloquer. Vous avez perdu. Vous etes nul :D\n");
            break;
        }

        deplacer_joueur(plateau, &x_joueur, &y_joueur, &x_caisse, &y_caisse, x_cible, y_cible);
    }
    
    sauvegarder_plateau(plateau);
    printf("L'etat final du plateau a ete enregistre dans end.txt\n");

    // Libération de la mémoire 
    for (int i = 0; i < HAUTEUR; i++) {
        free(plateau[i]);
    }
    free(plateau);

    return 0;
}