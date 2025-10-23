#include <stdio.h>
#include <stdlib.h>
#include "void.h"

void initialiser_plateau(char plateau[HAUTEUR][LARGEUR]) {
    for (int y = 0; y < HAUTEUR; y++) {
        for (int x = 0; x < LARGEUR; x++) {
            if (y == 0 || y == HAUTEUR - 1 || x == 0 || x == LARGEUR - 1) {
                plateau[y][x] = MUR;
            } else {
                plateau[y][x] = VIDE;
            } 
        }
    }

    int x_cible = rand() % (LARGEUR - 2) + 1; 
    int y_cible = rand() % (HAUTEUR - 2) + 1; 
    
    plateau[y_cible][x_cible] = CIBLE;

    int x_joueur = rand() % (LARGEUR - 2) + 1; 
    int y_joueur = rand() % (HAUTEUR - 2) + 1; 
    
    plateau[y_joueur][x_joueur] = JOUEUR;

        plateau[y_cible][x_cible] = CIBLE;

    int x_caisse = rand() % 6 + 2;
    int y_caisse = rand() % 6 + 2;
    printf("%d\n", x_caisse);
    printf("%d\n", y_caisse);
    
    plateau[y_caisse][x_caisse] = CAISSE;
}


void afficher_plateau(char plateau[HAUTEUR][LARGEUR]) {

    printf("\n=== PLATEAU SOKOBAN ===\n\n");
    for (int y = 0; y < HAUTEUR; y++) {
        for (int x = 0; x < LARGEUR; x++) {
            printf("%c  ", plateau[y][x]);
        }
        printf("\n");
    }
    printf("\n");
}