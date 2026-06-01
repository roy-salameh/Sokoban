#ifndef PLAYER_HEADER
#define PLAYER_HEADER
#include <stdbool.h>


typedef struct grid Grid;

/**
 * @struct Player player.h
 * @brief Cette structure contient les coordonées donnant la position du joueur
 * 
 */
typedef struct  {
    int x;
    int y;
} Player;

/**
 * @enum Direction
 * @brief Enum contenant toutes les directions dans lesquelles le joueur peut se déplacer
 * 
 */
enum Direction {
    TOP = 'h',
    LEFT = 'j',
    RIGHT = 'k',
    BOTTOM = 'l'
};

/**
 * @brief Déplacer le joueur dans la grille
 * 
 * @param g Un pointeur de type Grid* contenant la position intiale du joueur
 * @param d La direction de déplacement du joueur
 * Effet de bord: modification de g passé en paramètre suite à la modification de l'emplacement de joueur
 */
void move_player (Grid *g, enum Direction d);

/**
 * @brief Vérifie que tous les points cibles sont recouverts
 * 
 * @param g Un pointeur sur la structure Grid 
 * @return Renvoie true si tous le nombre de points cibles recouverts est égal au nombre de points cibles total, false sinon
 */
bool points_recouverts(Grid *g);

/**
 * @brief Remet l'état interne du joueur à zéro entre deux parties.
 */
void reset_player_state(void);
#endif
