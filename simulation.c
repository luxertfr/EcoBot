#include "simulation.h"
#include <stdlib.h>

void initialiser_grille(TypeCase grille[NB_LIGNES][NB_COLONNES]){
    for (int i = 0; i < NB_LIGNES; i++) {
        for (int j = 0; j < NB_COLONNES; j++) {
            if (i == 0 || i == NB_LIGNES - 1 || j == 0 || j == NB_COLONNES - 1){
                grille[i][j] = OBSTACLE;
            }
            else {
                grille[i][j] = LIBRE;
            }
        }
    }
}

void apparaitre_dechets(TypeCase grille[NB_LIGNES][NB_COLONNES], int *nb_dechets){
    if (*nb_dechets >= MAX_DECHETS){
        return;
    }

    int x, y;
    do {
        x = rand() % NB_LIGNES;
        y = rand() % NB_COLONNES;
    } while (grille[x][y] != LIBRE);

    grille[x][y] = DECHET;
    (*nb_dechets)++;

}

void apparaitre_centre(TypeCase grille[NB_LIGNES][NB_COLONNES], int *nb_centres){
    if (*nb_centres >= MAX_CENTRES){
        return;
    }

    int x, y;
    do {
        x = rand() % NB_LIGNES;
        y = rand() % NB_COLONNES;
    } while (grille[x][y] != LIBRE);

    grille[x][y] = CENTRE;
    (*nb_centres)++;
}