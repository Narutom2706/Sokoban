#ifndef VOID_H
#define VOID_H

#define LARGEUR 10
#define HAUTEUR 10

#define MUR '#'
#define JOUEUR 'o'
#define CAISSE 'X'
#define CIBLE '.'
#define VIDE ' '

void initialiser_plateau(char **plateau, int *x_joueur, int *y_joueur, int *x_caisse, int *y_caisse, int *x_cible, int *y_cible);
void afficher_plateau(char **plateau);
void deplacer_joueur(char **plateau, int *x_joueur, int *y_joueur, int *x_caisse, int *y_caisse, int x_cible, int y_cible);
int verifier_victoire(int x_caisse, int y_caisse, int x_cible, int y_cible);
int verifier_defaite(char **plateau, int x_caisse, int y_caisse);
void sauvegarder_plateau(char **plateau);

#endif // 