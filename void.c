#include <stdio.h>
#include <stdlib.h>
#include "void.h"

void initialiser_plateau(char **plateau, int *x_joueur, int *y_joueur, int *x_caisse, int *y_caisse, int *x_cible, int *y_cible) {
    for (int y = 0; y < HAUTEUR; y++) {
        for (int x = 0; x < LARGEUR; x++) {
            if (y == 0 || y == HAUTEUR - 1 || x == 0 || x == LARGEUR - 1) {
                plateau[y][x] = MUR;
            } else {
                plateau[y][x] = VIDE;
            }
        }
    }

    *x_cible = rand() % (LARGEUR - 2) + 1;
    *y_cible = rand() % (HAUTEUR - 2) + 1;
    plateau[*y_cible][*x_cible] = CIBLE;

    do {
        *x_joueur = rand() % (LARGEUR - 2) + 1;
        *y_joueur = rand() % (HAUTEUR - 2) + 1;
    } while (plateau[*y_joueur][*x_joueur] != VIDE);
    plateau[*y_joueur][*x_joueur] = JOUEUR;

    do {
        *x_caisse = rand() % (LARGEUR - 6) + 2; // OUI LA CAISSE RESTERA ENTRE 6 ET 2 MEME SI ON CHANGE LA TAILLE DU TABLEAU MAIS JE M'EN FOU CA MARCHE
        *y_caisse = rand() % (HAUTEUR - 6) + 2;
    } while (plateau[*y_caisse][*x_caisse] != VIDE);
    plateau[*y_caisse][*x_caisse] = CAISSE;
}

void afficher_plateau(char **plateau) { //je penses que le nom de la fonction est assez explicite 
    printf("\n=== PLATEAU SOKOBAN ===\n\n");
    for (int y = 0; y < HAUTEUR; y++) {
        for (int x = 0; x < LARGEUR; x++) {
            printf("%c  ", plateau[y][x]);
        }
        printf("\n");
    }
    printf("\n");
}

void deplacer_joueur(char **plateau, int *x_joueur, int *y_joueur, int *x_caisse, int *y_caisse, int x_cible, int y_cible) {
    char direction;
    printf("Deplacement (z:haut, s:bas, q:gauche, d:droite) : ");
    scanf(" %c", &direction);

    int next_x = *x_joueur;
    int next_y = *y_joueur;

    if (direction == 'z') next_y--;
    else if (direction == 's') next_y++;
    else if (direction == 'q') next_x--;
    else if (direction == 'd') next_x++;
    else return;

    if (plateau[next_y][next_x] != MUR) {// Vérifie que la prochaine position n'est pas un mur
        if (next_x == *x_caisse && next_y == *y_caisse) {
            int caisse_next_x = *x_caisse + (next_x - *x_joueur);
            int caisse_next_y = *y_caisse + (next_y - *y_joueur);

            if (plateau[caisse_next_y][caisse_next_x] == VIDE || plateau[caisse_next_y][caisse_next_x] == CIBLE) {
                // L'ancienne case de la caisse/la cible redevient vide
                plateau[*y_caisse][*x_caisse] = (*y_caisse == y_cible && *x_caisse == x_cible) ? CIBLE : VIDE;
                *x_caisse = caisse_next_x;
                *y_caisse = caisse_next_y;
                plateau[*y_caisse][*x_caisse] = CAISSE;
            } else {
                return; // Mouvement de la caisse impossible
            }
        }
        
        plateau[*y_joueur][*x_joueur] = (*y_joueur == y_cible && *x_joueur == x_cible) ? CIBLE : VIDE;
        *x_joueur = next_x;
        *y_joueur = next_y;
        plateau[*y_joueur][*x_joueur] = JOUEUR;
    }
}

int verifier_victoire(int x_caisse, int y_caisse, int x_cible, int y_cible) {
    return (x_caisse == x_cible && y_caisse == y_cible);
}

int verifier_defaite(char **plateau, int x_caisse, int y_caisse) {
    // Vérifie si la caisse est bloquée dans un coin (entre deux murs)
    if ( (plateau[y_caisse-1][x_caisse] == MUR || plateau[y_caisse+1][x_caisse] == MUR) &&
         (plateau[y_caisse][x_caisse-1] == MUR || plateau[y_caisse][x_caisse+1] == MUR) ) {
        return 1; // La caisse est bloquée
    }
    return 0;
}

void sauvegarder_plateau(char **plateau) {
    FILE *fichier = fopen("end.txt", "w");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier de sauvegarde (si ta ce msg ça sent pas bon\n");
        return;
    }
    for (int y = 0; y < HAUTEUR; y++) {
        for (int x = 0; x < LARGEUR; x++) {
            fprintf(fichier, "%c ", plateau[y][x]);
        }
        fprintf(fichier, "\n");
    }
    fclose(fichier);
}