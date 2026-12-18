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
void deplacer_robot_auto(TypeCase grille[NB_LIGNES][NB_COLONNES], int connu[NB_LIGNES][NB_COLONNES], Robot *robot, int *compteur_dechets, int *nb_collectes) {
    Position file[NB_LIGNES * NB_COLONNES];
    int debut = 0, fin = 0;

    int dechet_connu_present = 0;
    for (int i = 0; i < NB_LIGNES; i++) {
        for (int j = 0; j < NB_COLONNES; j++) {
            if (grille[i][j] == DECHET && connu[i][j] == 1) {
                dechet_connu_present = 1;
                break;
            }
        }
        if (dechet_connu_present) break;
    }
    
    int visite[NB_LIGNES][NB_COLONNES] = {0};
    Position parent[NB_LIGNES][NB_COLONNES];

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    file[fin++] = robot->pos;
    visite[robot->pos.x][robot->pos.y] = 1;

    Position cible = {-1, -1};
    int trouve = 0;
    int rentrer_centre = (robot->nb_dechets >= CAPACITE_MAX || (!dechet_connu_present && robot->nb_dechets > 0));

    while (debut < fin) {
        Position courant = file[debut++];

        if (courant.x != robot->pos.x || courant.y != robot->pos.y) {
            if (rentrer_centre && grille[courant.x][courant.y] == CENTRE) {
                cible = courant;
                trouve = 1;
                break;
            } 
            else if (!rentrer_centre && grille[courant.x][courant.y] == DECHET && connu[courant.x][courant.y] == 1) {
                cible = courant;
                trouve = 1;
                break;
            }
        }

        for (int i = 0; i < 4; i++) {
            int nx = courant.x + dx[i];
            int ny = courant.y + dy[i];

            if (nx >= 0 && nx < NB_LIGNES && ny >= 0 && ny < NB_COLONNES && !visite[nx][ny]) {
                if (grille[nx][ny] != OBSTACLE && (rentrer_centre || grille[nx][ny] != CENTRE)) {
                    visite[nx][ny] = 1;
                    parent[nx][ny] = courant;
                    file[fin++] = (Position){nx, ny};
                }
            }
        }
    }

    int move_x = 0, move_y = 0;
    int peut_bouger = 0;

    if (trouve) {
        Position etape = cible;
        while (parent[etape.x][etape.y].x != robot->pos.x || parent[etape.x][etape.y].y != robot->pos.y) {
            etape = parent[etape.x][etape.y];
        }
        move_x = etape.x - robot->pos.x;
        move_y = etape.y - robot->pos.y;
        peut_bouger = 1;
    } else {
        int dir = rand() % 4;
        for (int i = 0; i < 4; i++) {
            int d = (dir + i) % 4;
            int nx = robot->pos.x + dx[d];
            int ny = robot->pos.y + dy[d];
            if (nx >= 0 && nx < NB_LIGNES && ny >= 0 && ny < NB_COLONNES && grille[nx][ny] != OBSTACLE && grille[nx][ny] != CENTRE) {
                move_x = dx[d];
                move_y = dy[d];
                peut_bouger = 1;
                break;
            }
        }
    }

    if (peut_bouger) {
        deplacer_entite(grille, &robot->pos, move_x, move_y);
        recuperer_dechets(grille, connu, compteur_dechets, &robot->nb_dechets, robot->pos);
        deposer_dechets(grille, connu, nb_collectes, &robot->nb_dechets, robot->pos);
    }
}
