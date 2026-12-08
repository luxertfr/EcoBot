#include "simulation.h"

void init_console(void);

void restaurer_console(void);

void afficher_jeu(TypeCase grille[NB_LIGNES][NB_COLONNES], int connu[NB_LIGNES][NB_COLONNES], Position drone, Position robot, int robot_dechets, int nb_dechets, int nb_collectes);