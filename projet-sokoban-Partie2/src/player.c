/**
 * @file player.c
 * @brief Module qui controle le joueur
 * @version 0.3
 * @date 2022-12-19
 *
 * @copyright Copyright (c) 2022
 */
#include "grid.h"
#include <stdlib.h>
#include <stdio.h>


void move_player(Grid *g, enum Direction d) {
    int ox = g->j.x, oy = g->j.y;
    int dx = 0, dy = 0;

    switch (d) {
        case TOP:    dy = -1; break;
        case BOTTOM: dy =  1; break;
        case LEFT:   dx = -1; break;
        case RIGHT:  dx =  1; break;
    }

    int ax = ox + dx, ay = oy + dy;        /* case adjacente */
    enum CaseType adj = g->game_grid[ay][ax];

    if (adj == WALL) return;              

    if (adj == BOX) {
        int bx = ax + dx, by = ay + dy;   /* destination de la boîte */
        enum CaseType dest = g->game_grid[by][bx];
        if (dest == WALL || dest == BOX) return; /* boîte bloquée */

     
        if (g->goal_layer[ay][ax]) g->nb_cib_atteintes--; 
        if (g->goal_layer[by][bx]) g->nb_cib_atteintes++;

        g->game_grid[by][bx] = BOX;
    }

    g->game_grid[oy][ox] = g->goal_layer[oy][ox] ? GOAL : NONE;

    g->j.x = ax;
    g->j.y = ay;
    g->game_grid[ay][ax] = PLAYER;
}

bool points_recouverts(Grid *g){
    return g->nb_cib_atteintes == g->nb_cibles;
}

void reset_player_state(void){
   
}
