#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "affichage.h"
#include "simulation.h"

#define NB_LIGNES    20
#define NB_COLONNES  40

void debug_afficher(TypeCase grille[NB_LIGNES][NB_COLONNES]) {
    for (int i = 0; i < NB_LIGNES; i++) {
        for (int j = 0; j < NB_COLONNES; j++) {
            if (grille[i][j] == LIBRE) printf(".");
            else if (grille[i][j] == OBSTACLE) printf("#");
            else if (grille[i][j] == CENTRE) printf("C");
            else if (grille[i][j] == DECHET) printf("d");
        }
        printf("\n");
    }
    printf("----------------------------------------\n");
}

int main(void)
{
    srand(time(NULL));
    TypeCase grille[NB_LIGNES][NB_COLONNES];
    int nb_dechets = 0;

    // Initialisation
    initialiser_grille(grille);
    debug_afficher(grille);

    return 0;
}