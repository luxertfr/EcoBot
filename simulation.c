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

void apparaitre_obstacles(TypeCase grille[NB_LIGNES][NB_COLONNES], int *nb_obstacles){
    if (*nb_obstacles >= MAX_OBSTACLES){
        return;
    }

    int x, y;
    do {
        x = rand() % NB_LIGNES;
        y = rand() % NB_COLONNES;
    } while (grille[x][y] != LIBRE);

    grille[x][y] = OBSTACLE;
    (*nb_obstacles)++;

}

void deplacer_entite(TypeCase grille[NB_LIGNES][NB_COLONNES], Position *entite, int dx, int dy) {
    int nx = entite->x + dx;
    int ny = entite->y + dy;
    if (nx >= 0 && nx < NB_LIGNES && ny >= 0 && ny < NB_COLONNES) {
        if (grille[nx][ny] != OBSTACLE){
            entite->x = nx;
            entite->y = ny;
        }
    }

}

void detecter_dechets(TypeCase grille[NB_LIGNES][NB_COLONNES], int connu[NB_LIGNES][NB_COLONNES],Position entite){

    for (int i = -1; i<2; i++){
        for (int j = -1; j<2; j++){
            int nx = entite.x + i;
            int ny = entite.y + j;
            if (nx >= 0 && nx < NB_LIGNES && ny >= 0 && ny < NB_COLONNES) {
                if (grille[nx][ny] == DECHET) {
                    connu[nx][ny] = 1; 
                }
            }
            
        }
    }

}

void recuperer_dechets(TypeCase grille[NB_LIGNES][NB_COLONNES], int connu[NB_LIGNES][NB_COLONNES], int *nb_dechets, int *robot_dechets, Position entite){
    if((grille[entite.x][entite.y] == DECHET) && (*robot_dechets < CAPACITE_MAX) && (connu[entite.x][entite.y] == 1)){
        *nb_dechets -= 1;
        *robot_dechets += 1;
        grille[entite.x][entite.y] = LIBRE;
        connu[entite.x][entite.y] = 0;
    }
}

void deposer_dechets(TypeCase grille[NB_LIGNES][NB_COLONNES], int connu[NB_LIGNES][NB_COLONNES], int *nb_collectes, int *robot_dechets, Position entite){
    if(grille[entite.x][entite.y] == CENTRE && *robot_dechets > 0){
        *nb_collectes += *robot_dechets;
        *robot_dechets = 0;
    }
}

void deplacer_robot_auto(TypeCase grille[NB_LIGNES][NB_COLONNES],int connu[NB_LIGNES][NB_COLONNES], Position *robot, int mode) {

    

}