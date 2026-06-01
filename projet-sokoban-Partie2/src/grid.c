 /** @file grid.c
 * @brief Module qui gère la grille de jeu et les entrées clavier
 * @version 0.2
 * @date 2022-12-19
 *
 * @copyright Copyright (c) 2022
 *
 */
#include "grid.h"
#include <stdlib.h>
#include <stdio.h>


void init_level(const char* file_path, Grid *g){
	FILE* file = fopen(file_path, "r");
	if(!file){
		fprintf(stderr, "Error %s not found", file_path);
		exit(-1);
	}

	char line[100] = {0};
	g->column_number = 0;
	g->row_number = 0;
	int number_goals = 0;

	fgets(line, 100, file);
	sscanf(line, "%d %d %d", &g->column_number, &g->row_number, &number_goals);
	g->nb_cibles = number_goals;

	//allocation des lignes du tableau game_grid de la structure g
	g->game_grid = malloc(g->row_number * sizeof(enum CaseType *));
	// allocation des colonnes de game_grid
	for(int i = 0; i < g->row_number; i++)
		g->game_grid[i] = malloc(g->column_number * sizeof(enum CaseType));

	//allocation du tableau goal_layer qui mémorise les positions des cibles
	g->goal_layer = malloc(g->row_number * sizeof(int *));
	for(int i = 0; i < g->row_number; i++)
		g->goal_layer[i] = calloc(g->column_number, sizeof(int));

	int current_row = 0;
	g->nb_cib_atteintes = 0;

	while(fgets(line, 100, file) != NULL){
		char* buffer = line;
		int current_column = 0;
		while(*buffer && *buffer != '\n'){
			g->game_grid[current_row][current_column] = *buffer;
			if (*buffer == '@'){
				g->j.x = current_column;
				g->j.y = current_row;
			}
			if (*buffer == '.'){
				g->goal_layer[current_row][current_column] = 1;
			}
			current_column++;
			buffer++;
		}
		current_row++;
	}
	fclose(file);
}

void display(Grid *g){
	int i, j;
	for(i = 0; i < g->row_number; i++){
		for(j = 0; j < g->column_number; j++)
			printf("%c", g->game_grid[i][j]);
		printf("\n");
	}
}

void free_grid(Grid g){
	for(int i = 0; i < g.row_number; i++){
		free(g.game_grid[i]);
		free(g.goal_layer[i]);
	}
	free(g.game_grid);
	free(g.goal_layer);
}

enum Event event(){
	char clavier = fgetc(stdin);
	enum Event e;
	switch(clavier){
		case 'q': e = Quit;  break;
		case 'k': e = Up;    break;
		case 'j': e = Down;  break;
		case 'h': e = Left;  break;
		case 'l': e = Right; break;
		default:  e = None;  break;
	}
	return e;
}
