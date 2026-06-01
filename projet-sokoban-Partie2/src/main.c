/**
 * @file main.c
 * @author Salameh Roy
 * @brief Projet Sokoban — boucle principale avec génération de niveaux
 * @version 0.3
 * @date 2022-12-19
 *
 * @copyright Copyright (c) 2022
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sdl2.h"
#include "levelgen.h"

/**
 * @brief Joue une partie complète et renvoie true si le joueur a gagné.
 */
static bool run_game(Grid *g,
                     void (*handle_display)(Grid *),
                     enum Event (*handle_event)(void)) {
    handle_display(g);

    enum Event e = None;
    bool run = true;

    while (run) {
        if (points_recouverts(g)) { run = false; break; }
        e = handle_event();
        switch (e) {
            case Quit:  run = false;                              break;
            case Left:  move_player(g, LEFT);   handle_display(g); break;
            case Down:  move_player(g, BOTTOM); handle_display(g); break;
            case Up:    move_player(g, TOP);    handle_display(g); break;
            case Right: move_player(g, RIGHT);  handle_display(g); break;
            case None:  break;
        }
    }
    return points_recouverts(g);
}

int main(int argc, char *argv[]) {
    void (*handle_display)(Grid *g)  = NULL;
    enum Event (*handle_event)(void) = NULL;
    bool use_sdl = false;

    if (argc == 1 || (argc == 2 && strcmp(argv[1], "--console") == 0)) {
        handle_display = &display;
        handle_event   = &event;
    } else if (argc == 2 && strcmp(argv[1], "--sdl2") == 0) {
        handle_display = &display_sdl2;
        handle_event   = &event_sdl2;
        use_sdl        = true;
        sdl_init();
    } else {
        printf("Usage: %s [--console | --sdl2]\n", argv[0]);
        return 0;
    }

    srand((unsigned int)time(NULL));

    int difficulty = 0;

    while (1) {
        Grid g;

        if (difficulty == 0)
            init_level("level1.txt", &g);   /* premier niveau fixe */
        else
            generate_level(&g, difficulty); /* niveaux générés ensuite */

        printf("\n=== Niveau %d ===\n", difficulty + 1);

        bool won = run_game(&g, handle_display, handle_event);
        free_grid(g);
        reset_player_state();

        bool play_again;

        if (use_sdl) {
            /* Écran de fin dans la fenêtre SDL : Entrée = continuer, Échap = quitter */
            play_again = sdl_end_screen(won);
        } else {
            if (won)
                printf("\n\t\tFélicitations ! Niveau %d terminé !\n", difficulty + 1);
            else
                printf("\n\t\tDommage, mais vous pouvez réessayer !\n");
            printf("Rejouer ? (o/n) : ");
            fflush(stdout);
            char answer;
            scanf(" %c", &answer);
            play_again = (answer == 'o' || answer == 'O');
        }

        if (!play_again) break;
        if (won) difficulty++;
    }

    if (use_sdl) sdl_quit();
    return 0;
}
