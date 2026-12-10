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

void apparaitre_elements(TypeCase grille[NB_LIGNES][NB_COLONNES], TypeCase type, int *compteur, int max){
    if (*compteur >= max) {
        return;
    }
    int x, y;
    do {
        x = rand() % NB_LIGNES;
        y = rand() % NB_COLONNES;
    } while (grille[x][y] != LIBRE);
    
    grille[x][y] = type;
    (*compteur)++;
}

void apparaitre_robots(TypeCase grille[NB_LIGNES][NB_COLONNES], Robot robots[], int *nb_robots){
    if (*nb_robots >= MAX_ROBOTS) {
        return;
    }
    int x, y;
    int case_valide;

    do {
        case_valide = 1;
        x = rand() % NB_LIGNES;
        y = rand() % NB_COLONNES;

        if (grille[x][y] != LIBRE) {
            case_valide = 0;
        }

        for (int i = 0; i < *nb_robots; i++) {
            if (robots[i].pos.x == x && robots[i].pos.y == y) {
                case_valide = 0;
            }
        }
    } while (!case_valide);
    robots[*nb_robots].pos.x = x;
    robots[*nb_robots].pos.y = y;
    robots[*nb_robots].nb_dechets = 0;

    (*nb_robots)++;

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
