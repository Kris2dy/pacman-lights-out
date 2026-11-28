/*
 * File: main.c
 * Purpose: Program entry point and game loop.
 */
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include "ui.h"

/*
 * Author: <full name>
 * Purpose: Sets up the game and runs the loop until the player quits.
 */
int main(void)
{
    GameState game_state;
    int key = 0;

    srand((unsigned int)time(NULL));
    init_game(&game_state);
    init_screen();

    while (key != 'q' && key != 'Q') {
        draw_frame(&game_state);
        key = getch();
        move_pacman(&game_state, key);
        move_ghosts(game_state.ghosts, GHOST_COUNT, game_state.maze_grid);
    }

    close_screen();
    return 0;
}
