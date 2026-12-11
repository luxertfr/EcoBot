#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

#include "affichage.h"
#include "simulation.h"

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    srand(time(NULL));

    TypeCase grille[NB_LIGNES][NB_COLONNES];
    int connu[NB_LIGNES][NB_COLONNES] = {0};

    Position drone = {5, 5};
    // Position robot= {10, 10};

    Robot robots[MAX_ROBOTS];

    int compteur_dechets = 0;
    int compteur_centres = 0;
    int compteur_obstacles = 0;


    int nb_collectes = 0;
    int nb_dechets = 0;
    int nb_robots = 0;
    

    int continuer = 1;
    int mode;
    char touche;

    // Initialisation
    initialiser_grille(grille);
    init_console();

    // Apparition
    for (int k = 0; k < MAX_DECHETS; k++) {
        apparaitre_elements(grille, DECHET, &compteur_dechets, MAX_DECHETS);
    }

    for (int i = 0; i < MAX_ROBOTS; i++) {
        apparaitre_robots(grille, robots, &nb_robots);
    }
    
    for (int i = 0; i < MAX_CENTRES; i++) {
        apparaitre_elements(grille, CENTRE, &compteur_centres, MAX_CENTRES);
    }

    for (int u = 0; u < MAX_OBSTACLES; u++){
        apparaitre_elements(grille, OBSTACLE, &compteur_obstacles, MAX_OBSTACLES);
    }

    while (continuer) {
        if (_kbhit()){
            touche = _getch();

            switch (touche)
            {
                case 'z': case 'Z':
                    deplacer_entite(grille, &drone, -1, 0);
                    detecter_dechets(grille, connu, drone);
                    break;
                case 's': case 'S':
                    deplacer_entite(grille, &drone, 1, 0);
                    detecter_dechets(grille, connu, drone);
                    break;
                case 'q': case 'Q':
                    deplacer_entite(grille, &drone, 0, -1);
                    detecter_dechets(grille, connu, drone);
                    break;
                case 'd': case 'D':
                    deplacer_entite(grille, &drone, 0, 1);
                    detecter_dechets(grille, connu, drone);
                    break;
                case 'i': case 'I':
                    if (mode == 0){
                        deplacer_entite(grille, &robots[0].pos, -1, 0);
                        recuperer_dechets(grille, connu, &compteur_dechets, &robots[0].nb_dechets, robots[0].pos);
                        deposer_dechets(grille, connu, &nb_collectes, &robots[0].nb_dechets, robots[0].pos);
                    }
                    break;
                    
                case 'k': case 'K':
                    if (mode == 0){
                        deplacer_entite(grille, &robots[0].pos, 1, 0);
                        recuperer_dechets(grille, connu, &compteur_dechets, &robots[0].nb_dechets, robots[0].pos);
                        deposer_dechets(grille, connu, &nb_collectes, &robots[0].nb_dechets, robots[0].pos);
                    }
                    break;
                case 'j': case 'J':
                    if (mode == 0) {
                        deplacer_entite(grille, &robots[0].pos, 0, -1);
                        recuperer_dechets(grille, connu, &compteur_dechets, &robots[0].nb_dechets, robots[0].pos);
                        deposer_dechets(grille, connu, &nb_collectes, &robots[0].nb_dechets, robots[0].pos);
                    }
                    break;
                case 'l': case 'L':
                    if (mode == 0) {
                        deplacer_entite(grille, &robots[0].pos, 0, 1);
                        recuperer_dechets(grille, connu, &compteur_dechets, &robots[0].nb_dechets, robots[0].pos);
                        deposer_dechets(grille, connu, &nb_collectes, &robots[0].nb_dechets, robots[0].pos);
                    }
                    break;
                case 9:
                    if (mode == 1){
                        mode = 0;
                    } else {
                        mode = 1;
                        for (int i = 0; i < MAX_ROBOTS; i++)
                            deplacer_robot_auto(grille, connu, &robots[i]);
                    }
                    break;

                case 27:
                    continuer = 0;
                    break;
            }
            afficher_jeu(grille, connu, drone, robots, nb_robots, nb_dechets, nb_collectes);
        }
        
    }


    restaurer_console();
    return 0;
}