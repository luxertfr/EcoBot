#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "simulation.h"

void init_console(void);

void restaurer_console(void);

void afficher_jeu(TypeCase grille[NB_LIGNES][NB_COLONNES], int connu[NB_LIGNES][NB_COLONNES], Position drone, Robot robots[], int nb_robots, int compteur_dechets, int nb_collectes);

#endif