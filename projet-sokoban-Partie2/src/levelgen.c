/**
 * @file levelgen.c
 * @brief Générateur de niveaux procédural pour Sokoban.
 *
 */

#include "levelgen.h"
#include <stdlib.h>

#define MAX_BOXES  3
#define MAX_CELLS  300   /* 17×15 = 255, marge de sécurité */

/* droite, gauche, bas, haut */
static const int DX[] = { 1, -1,  0,  0 };
static const int DY[] = { 0,  0,  1, -1 };

static void alloc_grid(Grid *g, int w, int h) {
    g->column_number = w;
    g->row_number    = h;
    g->game_grid = malloc(h * sizeof(enum CaseType *));
    for (int i = 0; i < h; i++)
        g->game_grid[i] = malloc(w * sizeof(enum CaseType));
    g->goal_layer = malloc(h * sizeof(int *));
    for (int i = 0; i < h; i++)
        g->goal_layer[i] = calloc(w, sizeof(int));
}

static void init_borders(Grid *g) {
    int w = g->column_number, h = g->row_number;
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++)
            g->game_grid[i][j] =
                (i == 0 || i == h-1 || j == 0 || j == w-1) ? WALL : NONE;
}

static int in_bounds(Grid *g, int x, int y) {
    return x > 0 && x < g->column_number - 1 &&
           y > 0 && y < g->row_number    - 1;
}

//parcourt la grille depuis (sx,sy) et renvoie le nombre de cases accessibles
static int count_reachable(Grid *g, int sx, int sy) {
    int w = g->column_number, h = g->row_number;
    int visited[MAX_CELLS];
    int qx[MAX_CELLS], qy[MAX_CELLS];
    for (int i = 0; i < w * h && i < MAX_CELLS; i++) visited[i] = 0;

    int head = 0, tail = 0, count = 0;
    qx[tail] = sx; qy[tail] = sy; tail++;
    visited[sy * w + sx] = 1;
    count = 1;

    while (head < tail) {
        int cx = qx[head], cy = qy[head]; head++;
        for (int d = 0; d < 4; d++) {
            int nx = cx + DX[d], ny = cy + DY[d];
            if (nx < 0 || nx >= w || ny < 0 || ny >= h) continue;
            int idx = ny * w + nx;
            if (idx >= MAX_CELLS || visited[idx]) continue;
            if (g->game_grid[ny][nx] == WALL) continue;
            visited[idx] = 1;
            qx[tail] = nx; qy[tail] = ny; tail++;
            count++;
        }
    }
    return count;
}

//ajoute des murs à l'intérieur de la grille en vérifiant que tout reste accessible
static void add_interior_walls(Grid *g, int num_walls) {
    int w = g->column_number, h = g->row_number;

    //nombre de cases libres au départ
    int total_free = (w - 2) * (h - 2);

    int added = 0;
    for (int tries = 0; tries < num_walls * 10 && added < num_walls; tries++) {
        int x = 2 + rand() % (w - 4);
        int y = 2 + rand() % (h - 4);
        if (g->game_grid[y][x] != NONE) continue;

        g->game_grid[y][x] = WALL;

        //cherche une case libre pour lancer le parcours
        int sx = -1, sy = -1;
        for (int i = 1; i < h-1 && sx == -1; i++)
            for (int j = 1; j < w-1 && sx == -1; j++)
                if (g->game_grid[i][j] == NONE) { sx = j; sy = i; }

        if (sx == -1 || count_reachable(g, sx, sy) < total_free - 1) {
            g->game_grid[y][x] = NONE; 
        } else {
            total_free--;
            added++;
        }
    }
}

void generate_level(Grid *g, int difficulty) {
    /* Grille plus grande dès le départ pour des niveaux vraiment difficiles */
    int w = 11 + (difficulty / 2) * 2;
    int h = 9  + (difficulty / 2) * 2;
    if (w > 19) w = 19;
    if (h > 15) h = 15;

    /* 1 boîte au début, +1 tous les 2 niveaux */
    int nb = 1 + difficulty / 2;
    if (nb > MAX_BOXES) nb = MAX_BOXES;

    /* Beaucoup plus de coups inverses pour éloigner vraiment les boîtes */
    int moves = 80 + difficulty * 25;
    if (moves > 350) moves = 350;

    /* Murs intérieurs : augmente avec la difficulté */
    int num_walls = 2 + difficulty * 2;
    int max_walls = ((w - 2) * (h - 2)) / 5; /* max 20 % de l'intérieur */
    if (num_walls > max_walls) num_walls = max_walls;

    int gx[MAX_BOXES], gy[MAX_BOXES];

    while (1) {
        alloc_grid(g, w, h);
        init_borders(g);
        g->nb_cibles        = nb;
        g->nb_cib_atteintes = 0;

        //ajout des murs intérieurs
        add_interior_walls(g, num_walls);

        //placement des boîtes sur les cibles (état résolu au départ)
        int placed = 0;
        for (int b = 0; b < nb; b++) {
            int x, y, ok = 0;
            for (int t = 0; t < 500 && !ok; t++) {
                x  = 2 + rand() % (w - 4);
                y  = 2 + rand() % (h - 4);
                ok = (g->game_grid[y][x] == NONE);
            }
            if (!ok) break;
            gx[b] = x; gy[b] = y;
            g->game_grid[y][x] = BOX;
            placed++;
        }
        if (placed < nb) { free_grid(*g); continue; }

        //placement du joueur dans une case libre
        int px = -1, py = -1;
        for (int t = 0; t < 500; t++) {
            int tx = 1 + rand() % (w - 2);
            int ty = 1 + rand() % (h - 2);
            if (g->game_grid[ty][tx] == NONE) { px = tx; py = ty; break; }
        }
        if (px == -1) { free_grid(*g); continue; }
        g->j.x = px; g->j.y = py;
        g->game_grid[py][px] = PLAYER;

        //application des coups inverses pour mélanger les boîtes
        for (int m = 0; m < moves; m++) {
            int vd[4], nv = 0;
            for (int d = 0; d < 4; d++) {
                int bx = g->j.x + DX[d], by = g->j.y + DY[d];
                int nx = g->j.x - DX[d], ny = g->j.y - DY[d];
                if (!in_bounds(g, bx, by) || g->game_grid[by][bx] != BOX) continue;
                if (!in_bounds(g, nx, ny) || g->game_grid[ny][nx] != NONE) continue;
                vd[nv++] = d;
            }
            if (nv == 0) continue;

            int d  = vd[rand() % nv];
            int bx = g->j.x + DX[d], by = g->j.y + DY[d];
            int nx = g->j.x - DX[d], ny = g->j.y - DY[d];

            g->game_grid[by][bx]          = NONE;
            g->game_grid[g->j.y][g->j.x]  = BOX;
            g->game_grid[ny][nx]           = PLAYER;
            g->j.x = nx; g->j.y = ny;
        }

        //marquage des cibles dans la grille et dans goal_layer
        int on_goal = 0;
        for (int b = 0; b < nb; b++) {
            g->goal_layer[gy[b]][gx[b]] = 1;
            if (g->game_grid[gy[b]][gx[b]] == BOX)
                on_goal++;
            else if (g->game_grid[gy[b]][gx[b]] != PLAYER)
                g->game_grid[gy[b]][gx[b]] = GOAL;
        }
        if (on_goal == 0) break;
        free_grid(*g);
    }
}
