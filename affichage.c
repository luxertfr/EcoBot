#include <stdio.h>
#include <windows.h>

#include "simulation.h"

void init_console(void){
    SetConsoleOutputCP(CP_UTF8); 


    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    printf("\033[?25l"); 
    printf("\033[2J");   
}

void restaurer_console(void){
    printf("\033[?25h\033[0m\n");
}

void afficher_jeu(TypeCase grille[NB_LIGNES][NB_COLONNES], int connu[NB_LIGNES][NB_COLONNES], Position drone, Position robot, int robot_dechets, int nb_dechets, int nb_collectes){
    printf("\033[H");
    printf("  \033[1;36m=== ECOBOT : RESERVE NATURELLE ===\033[0m\n");
    printf("╔");
    for (int j = 0; j < NB_COLONNES * 2; j++) printf("═");
        printf("╗\n");

    for (int i = 0; i < NB_LIGNES; i++) {
        printf("║");
        for (int j = 0; j < NB_COLONNES; j++) {
            if (i == drone.x && j == drone.y) {
                printf("\033[46;30;1mDR\033[0m"); 
            } else if (i == robot.x && j == robot.y) {
                printf("\033[43;30;1mRO\033[0m"); 
            } else if (grille[i][j] == OBSTACLE) {
                printf("\033[42m  \033[0m");      
            } else if (grille[i][j] == CENTRE) {
                printf("\033[44;97;1mCC\033[0m"); 
            } else if (grille[i][j] == DECHET) {
                if (connu[i][j] == 1) {
                    printf("\033[41;97;1m!!\033[0m"); 
                } else {
                    printf("\033[100;37m? \033[0m");  
                }
            } else {
                printf("\033[100m  \033[0m");     
            }
        }
        printf("║");

        switch (i) {
            case 1:  printf("  \033[1;33m[ STATISTIQUES ]\033[0m"); break;
            case 3:  printf("  Dechets sur carte : \033[1m%2d\033[0m / %d   ", nb_dechets, MAX_DECHETS); break;
            case 4:  printf("  Dechets recycles  : \033[1;32m%2d\033[0m       ", nb_collectes); break;
            case 5:  printf("  Stockage Robot    : \033[1;36m%d / %d\033[0m    ", robot_dechets, CAPACITE_MAX); break;
            case 8:  printf("  \033[1;33m[ LEGENDE ]\033[0m"); break;
            case 10: printf("  \033[46;30mDR\033[0m Drone   \033[43;30mRO\033[0m Robot"); break;
            case 11: printf("  \033[41;97m!!\033[0m Detecte \033[100;37m? \033[0m Inconnu"); break;
            case 12: printf("  \033[44;97mCC\033[0m Centre  \033[42m  \033[0m Obstacle"); break;
            case 15: printf("  \033[1;33m[ COMMANDES ]\033[0m"); break;
            case 17: printf("  Drone   : Z Q S D"); break;
            case 18: printf("  Robot   : I J K L"); break;
            case 19: printf("  Quitter : ECHAP"); break;
        }
        printf("\n");
    }

    printf("╚");
    for (int j = 0; j < NB_COLONNES * 2; j++) printf("═");
    printf("╝\n");
}