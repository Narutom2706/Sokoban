#define VOID_H

#define LARGEUR 10
#define HAUTEUR 10

#define MUR '#'
#define JOUEUR 'o'
#define CAISSE 'X'
#define CIBLE '.'
#define VIDE ' '

void initialiser_plateau(char plateau[HAUTEUR][LARGEUR]);
void afficher_plateau(char plateau[HAUTEUR][LARGEUR]);