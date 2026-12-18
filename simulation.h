#ifndef SIMULATION_H
#define SIMULATION_H

#define NB_LIGNES 20
#define NB_COLONNES 40

#define MAX_DECHETS 10
#define MAX_CENTRES 2
#define MAX_ROBOTS 3
#define MAX_OBSTACLES 10

#define CAPACITE_MAX 3


typedef enum {
    LIBRE,
    OBSTACLE,
    CENTRE,
    DECHET
} TypeCase;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int nb_dechets;
} Robot;

void initialiser_grille(
    TypeCase grille[NB_LIGNES][NB_COLONNES]
);

void apparaitre_elements(
    TypeCase grille[NB_LIGNES][NB_COLONNES], 
    TypeCase type, 
    int *compteur, 
    int max
);

void apparaitre_robots(
    TypeCase grille[NB_LIGNES][NB_COLONNES], 
    Robot robots[], 
    int *nb_robots
);

void deplacer_entite(
    TypeCase grille[NB_LIGNES][NB_COLONNES],
    Position *entite, 
    int dx, 
    int dy
);

void detecter_dechets(TypeCase grille[NB_LIGNES][NB_COLONNES], 
    int connu[NB_LIGNES][NB_COLONNES],
    Position entite
);

void recuperer_dechets(
    TypeCase grille[NB_LIGNES][NB_COLONNES], 
    int connu[NB_LIGNES][NB_COLONNES], 
    int *nb_dechets,
    int *robot_dechets, 
    Position entite
);

void deposer_dechets(TypeCase grille[NB_LIGNES][NB_COLONNES], 
    int connu[NB_LIGNES][NB_COLONNES], 
    int *nb_collectes, 
    int *robot_dechets, 
    Position entite
);

void deplacer_robot_auto(
    TypeCase grille[NB_LIGNES][NB_COLONNES], 
    int connu[NB_LIGNES][NB_COLONNES], 
    Robot *robot, 
    int *compteur_dechets, 
    int *nb_collectes
);


#endif