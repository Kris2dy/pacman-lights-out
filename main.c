/*
 * File: main.c
 * Purpose: Program entry point and game loop.
 */
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include "ui.h"

/*
 * Author: Elhanan Sam
 * Modified by: Kiareliz Berrios, shows the win or lose screen until the player quits
 * Purpose: Sets up the game and runs the loop until the player quits.
 */
int main(void)
{
    GameState game_state;
    int key = 0;

    srand((unsigned int)time(NULL));
    init_game(&game_state);
    init_screen();

    while (key != 'q' && key != 'Q' &&
           !game_state.has_won && !game_state.has_lost) {
        draw_frame(&game_state);
        key = getch();
        update_game_tick(&game_state, key, get_time_seconds());
    }

    if (game_state.has_won || game_state.has_lost) {
        draw_frame(&game_state);
        timeout(-1);
        while (key != 'q' && key != 'Q') {
            key = getch();
        }
    }

    close_screen();
    return 0;
}