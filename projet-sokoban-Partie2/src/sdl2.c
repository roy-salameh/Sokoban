 /** @file sdl2.c
 * @brief Module qui gère la grille de jeu et les entrées clavier en mode graphique
 * @version 0.2
 * @date 2022-12-19
 * 
 * @copyright Copyright (c) 2022
 * 
 */

#include "sdl2.h"

SDLContext context;

void sdl_init() {
  int const width  = 1280;
  int const height = 720;
  context = (SDLContext){NULL, NULL, .width = 0, .height = 0, .font = NULL};

  if (SDL_Init(SDL_INIT_VIDEO)) {
    fprintf(stdout,"Échec de l'initialisation de la SDL (%s)\n",SDL_GetError());
    return;
  }

  SDL_Window *window =
      SDL_CreateWindow("Sokoban", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN);
  if (!window) {
    fprintf(stderr,"Erreur de création de la fenêtre: %s\n",SDL_GetError());
    return;
  }

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    fprintf(stderr, "Erreur de création du renderer: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return;
  }

  TTF_Init();
  TTF_Font *font = TTF_OpenFont(
      "/usr/share/fonts/truetype/freefont/FreeSans.ttf", 22);

  context = (SDLContext){
      .window = window, .renderer = renderer,
      .width = width, .height = height, .font = font};
}

void display_sdl2(Grid *g){
  /* Taille fixe des cases (identique quel que soit le niveau).
   * La grille est centrée dans la fenêtre. */
  int tile = 48;
  int offsetX = (context.width  - g->column_number * tile) / 2;
  int offsetY = (context.height - g->row_number    * tile) / 2;

  /* Fond gris foncé derrière la grille */
  SDL_SetRenderDrawColor(context.renderer, 50, 50, 50, 255);
  SDL_RenderClear(context.renderer);

  SDL_Rect rect = { .w = tile, .h = tile };

  int i, j;
  for (i = 0; i < g->row_number; i++) {
    for (j = 0; j < g->column_number; j++) {
      rect.x = offsetX + j * tile;
      rect.y = offsetY + i * tile;

      if (g->game_grid[i][j] == WALL)
        SDL_SetRenderDrawColor(context.renderer, 187, 101, 45, 255);
      else if (g->game_grid[i][j] == PLAYER)
        SDL_SetRenderDrawColor(context.renderer, 255, 0, 0, 255);
      else if (g->game_grid[i][j] == BOX)
        SDL_SetRenderDrawColor(context.renderer, 0, 255, 255, 255);
      else if (g->game_grid[i][j] == NONE)
        SDL_SetRenderDrawColor(context.renderer, 255, 255, 255, 255);
      else if (g->game_grid[i][j] == GOAL)
        SDL_SetRenderDrawColor(context.renderer, 0, 0, 0, 255);

      SDL_RenderFillRect(context.renderer, &rect);
    }
  }

  /* --- Légende en bas de la fenêtre --- */
  if (context.font) {
    /* Définition des 4 entrées : couleur + libellé */
    struct { Uint8 r, g, b; const char *label; } items[] = {
      { 255,   0,   0, "Joueur" },
      {   0, 255, 255, "Boite"  },
      {   0,   0,   0, "Cible"  },
      { 187, 101,  45, "Mur"    },
    };
    int n = 4;
    int sq = 22;           /* taille du petit carré coloré */
    int pad = 10;          /* espace entre carré et texte  */
    int gap = 40;          /* espace entre chaque entrée   */
    int legend_y = context.height - sq - 14;

    /* Calcul de la largeur totale pour centrer */
    int total_w = 0;
    for (int k = 0; k < n; k++) {
      int tw, th;
      TTF_SizeUTF8(context.font, items[k].label, &tw, &th);
      total_w += sq + pad + tw + (k < n-1 ? gap : 0);
    }
    int cur_x = (context.width - total_w) / 2;

    SDL_Color white = {255, 255, 255, 255};
    for (int k = 0; k < n; k++) {
      /* Carré coloré */
      SDL_Rect sq_rect = { cur_x, legend_y, sq, sq };
      SDL_SetRenderDrawColor(context.renderer,
                             items[k].r, items[k].g, items[k].b, 255);
      SDL_RenderFillRect(context.renderer, &sq_rect);
      /* Bordure blanche pour le carré noir (cible) */
      SDL_SetRenderDrawColor(context.renderer, 255, 255, 255, 255);
      SDL_RenderDrawRect(context.renderer, &sq_rect);

      cur_x += sq + pad;

      /* Texte */
      SDL_Surface *surf = TTF_RenderUTF8_Blended(
          context.font, items[k].label, white);
      if (surf) {
        SDL_Texture *tex =
            SDL_CreateTextureFromSurface(context.renderer, surf);
        SDL_Rect dst = { cur_x,
                         legend_y + (sq - surf->h) / 2,
                         surf->w, surf->h };
        SDL_FreeSurface(surf);
        if (tex) {
          SDL_RenderCopy(context.renderer, tex, NULL, &dst);
          SDL_DestroyTexture(tex);
          cur_x += dst.w;
        }
      }
      cur_x += gap;
    }
  }

  SDL_RenderPresent(context.renderer);
}

enum Event event_sdl2(){
  SDL_Event ev;
  enum Event e=None;
  //attend une entrée clavier qui sera stockée dans ev
  SDL_WaitEvent(&ev);
  //gère les actions correspondants à chaque entrée clavier
  if(ev.type==SDL_QUIT)
        e=Quit;
  else if(ev.type==SDL_KEYDOWN)
      switch(ev.key.keysym.sym){
        case SDLK_UP:
          e=Up;
            break;
        case SDLK_DOWN:
          e=Down;
            break;
        case SDLK_LEFT:
          e=Left;
            break;
        case SDLK_RIGHT:
          e=Right;
            break;
        default:
          e=None;
        }

     return e;
}

void sdl_quit() {
  if (context.font) { TTF_CloseFont(context.font); context.font = NULL; }
  TTF_Quit();
  SDL_DestroyWindow(context.window);
  SDL_DestroyRenderer(context.renderer);
  context.window = NULL;
  context.renderer = NULL;
  SDL_Quit();
}

/* Affiche une ligne de texte centrée horizontalement à la position y donnée. */
static void render_text(TTF_Font *font, const char *text,
                        SDL_Color color, int y) {
  SDL_Surface *surf = TTF_RenderUTF8_Blended(font, text, color);
  if (!surf) return;
  SDL_Texture *tex = SDL_CreateTextureFromSurface(context.renderer, surf);
  SDL_Rect dst = {
    (context.width  - surf->w) / 2,
    y,
    surf->w,
    surf->h
  };
  SDL_FreeSurface(surf);
  if (!tex) return;
  SDL_RenderCopy(context.renderer, tex, NULL, &dst);
  SDL_DestroyTexture(tex);
}

bool sdl_end_screen(bool won) {
  TTF_Font *font_big  = TTF_OpenFont("/usr/share/fonts/truetype/freefont/FreeSansBold.ttf", 64);
  TTF_Font *font_small= TTF_OpenFont("/usr/share/fonts/truetype/freefont/FreeSans.ttf",     36);

  /* Fond vert (victoire) ou rouge (défaite) */
  if (won)
    SDL_SetRenderDrawColor(context.renderer, 34, 139, 34, 255);
  else
    SDL_SetRenderDrawColor(context.renderer, 160, 30, 30, 255);
  SDL_RenderClear(context.renderer);

  SDL_Color white = {255, 255, 255, 255};

  if (font_big) {
    render_text(font_big,
                won ? "Félicitations !" : "Dommage...",
                white,
                context.height / 4);
    TTF_CloseFont(font_big);
  }
  if (font_small) {
    render_text(font_small,
                won ? "Appuyez sur Entrée pour le niveau suivant"
                    : "Appuyez sur Entrée pour réessayer",
                white,
                context.height / 2);
    render_text(font_small, "Échap pour quitter",
                white,
                context.height / 2 + 50);
    TTF_CloseFont(font_small);
  }

  SDL_RenderPresent(context.renderer);

  /* Attend la décision du joueur */
  SDL_Event ev;
  while (SDL_WaitEvent(&ev)) {
    if (ev.type == SDL_QUIT)
      return false;
    if (ev.type == SDL_KEYDOWN) {
      if (ev.key.keysym.sym == SDLK_RETURN ||
          ev.key.keysym.sym == SDLK_KP_ENTER)
        return true;
      if (ev.key.keysym.sym == SDLK_ESCAPE)
        return false;
    }
  }
  return false;
}
