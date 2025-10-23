#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "void.h" 

int main() {
    srand(time(NULL));

    char plateau[HAUTEUR][LARGEUR];

    initialiser_plateau(plateau);

    afficher_plateau(plateau);

    return 0;
}