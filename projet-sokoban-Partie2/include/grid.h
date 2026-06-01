#ifndef GRID_HEADER
#define GRID_HEADER
#include "player.h"

/**
 * @enum CaseType
 * @brief Enum contenant les caractères formant la grille 
 * 
 */
enum CaseType{
	WALL = '#',
	BOX = '$',
	PLAYER = '@',
	GOAL = '.',
	NONE = ' '
};

/**
 * @enum Event
 * @brief enum contenant les événements clavier à prendre en compte et le clique gauche sur la croix de sortie
 * 
 */
enum Event{
  Quit, 
  Left, 
  Right, 
  Up, 
  Down, 
  None,
};

/**
 * @struct Grid grid.h
 * @brief Cette structure contient les informations 
 * concernant la grille du jeu et son contenu
 */
typedef struct grid{
	enum CaseType** game_grid;  ///< Tableau contenant les entités présentes dans le jeu
	int **goal_layer;           ///< 1 si la case est une cible (permanent), 0 sinon
	int column_number; ///< Nombre de colonne de game_grid
	int row_number; ///< Nombre de ligne de game_grid
	int nb_cibles; ///< Nombre de cibles à atteindre
	int nb_cib_atteintes; ///< Nombre de cibles déjà atteintes
	Player j;
}Grid;

/**
 * @brief Lit un fichier texte et remplit la structure de type Grid
 * 
 * @param file_path Le fichier texte à lire
 * @param g La grille à remplir
 * Effet de bord: modification de g passé en paramètre
 */
void init_level(const char* file_path, Grid *g);


/**
 * @brief Affiche la grille
 * 
 * @param g La grille à afficher
 */
void display(Grid *g);

/**
 * @brief Libère l'espace mémoire occupé par game_grid de la structure g entrée en paramètre
 * 
 * @param g La grille dont on va libérer l'espace mémoire 
 */
void free_grid(Grid g);

/**
 * @brief Renvoie une variable correspondant au type d'action effectuée par l'utilisateur
 * 
 * @return enum Event La variable correspondant à l'action de l'utilisateur
 */
enum Event event();

#endif
