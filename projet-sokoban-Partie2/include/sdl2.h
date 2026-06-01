#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "grid.h"

typedef struct SDLContext {
  SDL_Window *window;
  SDL_Renderer *renderer;
  int width;
  int height;
  TTF_Font *font;
} SDLContext;


/* @brief 
 * Initialise une variable global `context` de type SDLContext
 *
 * Si il y a erreur pendant l'intialisation:
 *  context.window = NULL
 *  ou 
 *  context.renderer = NULL
 *
 * Les deux cas sont à testé !
 * 
 */
void sdl_init();

/**
 * @brief Affiche la grille dans la fenêtre de jeu
 * 
 * @param g La grille à afficher
 */
void display_sdl2(Grid *g);


/**
 * @brief Renvoie une variable correspondant au type d'action effectuée par l'utilisateur
 * 
 * @return enum Event La variable correspondant à l'action de l'utilisateur
 */

enum Event event_sdl2();


/**
 * nettoie la variable global context
 */
void sdl_quit();

/**
 * @brief Affiche un écran de fin dans la fenêtre SDL2.
 *
 * Vert si le joueur a gagné, rouge sinon.
 * Attend une touche : Entrée = rejouer / niveau suivant, Échap = quitter.
 *
 * @param won  true si le joueur a gagné
 * @return     true pour rejouer, false pour quitter
 */
bool sdl_end_screen(bool won);
