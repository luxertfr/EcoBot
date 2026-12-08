#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

#include "affichage.h"
#include "simulation.h"


void debug_afficher(TypeCase grille[NB_LIGNES][NB_COLONNES], int connu[NB_LIGNES][NB_COLONNES], Position drone, Position robot, int nb_collectes, int dechet_robot) {
    for (int i = 0; i < NB_LIGNES; i++) {
        for (int j = 0; j < NB_COLONNES; j++) {
            if (i == drone.x && j == drone.y)      printf("🚁");
            else if (i == robot.x && j == robot.y) printf("🤖");
            else if (grille[i][j] == OBSTACLE)     printf("🌲");
            else if (grille[i][j] == CENTRE)       printf("🏭");
            else if (grille[i][j] == DECHET && connu[i][j] == 1) printf("🗑️ "); 
            else if (grille[i][j] == DECHET && connu[i][j] == 0) printf("c"); 
            else                                   printf("⬜");
            
        }
        printf("\n");
    }
    printf("%d et %d", nb_collectes, dechet_robot);
    printf("----------------------------------------\n");
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    srand(time(NULL));

    TypeCase grille[NB_LIGNES][NB_COLONNES];
    int connu[NB_LIGNES][NB_COLONNES] = {0};

    Position drone = {5, 5};
    Position robot= {10, 10};

    int nb_dechets = 0;
    int nb_centres = 0;
    int nb_obstacles = 0;
    int nb_collectes = 0;

    int dechet_robot = 0;
    

    int continuer = 1;
    char touche;

    // Initialisation
    initialiser_grille(grille);
    init_console();

    // Apparition
    for (int k = 0; k < MAX_DECHETS; k++) {
        apparaitre_dechets(grille, &nb_dechets);
    }


    
    for (int p = 0; p < MAX_CENTRES; p++) {
        apparaitre_centre(grille, &nb_centres);
    }

    for (int u = 0; u < MAX_OBSTACLES; u++){
        apparaitre_obstacles(grille, &nb_obstacles);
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
                    deplacer_entite(grille, &robot, -1, 0);
                    recuperer_dechets(grille, connu, &nb_dechets, &dechet_robot, robot);
                    deposer_dechets(grille, connu, &nb_collectes, &dechet_robot, robot);
                    break;
                case 'k': case 'K':
                    deplacer_entite(grille, &robot, 1, 0);
                    recuperer_dechets(grille, connu, &nb_dechets, &dechet_robot, robot);
                    deposer_dechets(grille, connu, &nb_collectes, &dechet_robot, robot);
                    break;
                case 'j': case 'J':
                    deplacer_entite(grille, &robot, 0, -1);
                    recuperer_dechets(grille, connu, &nb_dechets, &dechet_robot, robot);
                    deposer_dechets(grille, connu, &nb_collectes, &dechet_robot, robot);
                    break;
                case 'l': case 'L':
                    deplacer_entite(grille, &robot, 0, 1);
                    recuperer_dechets(grille, connu, &nb_dechets, &dechet_robot, robot);
                    deposer_dechets(grille, connu, &nb_collectes, &dechet_robot, robot);
                    break;
                case 27:
                    continuer = 0;
                    break;
            }
            afficher_jeu(grille, connu, drone, robot,dechet_robot, nb_dechets, nb_collectes);
        }
        
    }


    restaurer_console();
    return 0;
}