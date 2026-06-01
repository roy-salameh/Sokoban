#ifndef LEVELGEN_HEADER
#define LEVELGEN_HEADER
#include "grid.h"

/**
 * @brief Génère un niveau de jeu aléatoire et solvable
 *
 * @param g La grille à remplir
 * @param difficulty La difficulté du niveau généré
 */
void generate_level(Grid *g, int difficulty);

#endif
