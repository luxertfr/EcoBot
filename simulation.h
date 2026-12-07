#define NB_LIGNES 20
#define NB_COLONNES 40
#define MAX_DECHETS 10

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

void initialiser_grille(TypeCase grille[NB_LIGNES][NB_COLONNES]);

void apparaitre_dechet(TypeCase grille[NB_LIGNES][NB_COLONNES], int *nb_dechets);