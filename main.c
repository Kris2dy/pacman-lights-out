/*
 * File: main.c
 * Purpose: Program entry point and game loop.
 */
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include "ui.h"

/*
 * Author: <Elhanan Sam
 * Purpose: True if the key asks to quit the program.
 */
static bool is_quit_key(int key)
{
    return key == 'q' || key == 'Q';
}

/*
 * Author: Elhanan Sam
 * Purpose: True if the key asks to start a new game.
 */
static bool is_restart_key(int key)
{
    return key == 'r' || key == 'R';
}

/*
 * Author: Elhanan Sam
 * Purpose: True if the key asks to quit the program.
 */
static bool is_quit_key(int key)
{
    return key == 'q' || key == 'Q';
}

/*
 * Author: Elhanan Sam
 * Purpose: True if the key asks to start a new game.
 */
static bool is_restart_key(int key)
{
    return key == 'r' || key == 'R';
}

/*
 * Author: Elhanan Sam
 * Modified by: Kiareliz Berrios, shows the win or lose screen until the player quits
 * Modified by: <full name>, added restarting with R
 * Purpose: Sets up the game and runs the loop until the player quits.
 */
int main(void)
{
    GameState game_state;
    int key = 0;

    srand((unsigned int)time(NULL));
    init_screen();

    /* Each pass through this loop is one full game. */
    do {
        init_game(&game_state);
        timeout(TICK_MILLISECONDS);
        key = 0;

        while (!is_quit_key(key) && !is_restart_key(key) &&
               !game_state.has_won && !game_state.has_lost) {
            draw_frame(&game_state);
            key = getch();
            update_game_tick(&game_state, key, get_time_seconds());
        }

        if (game_state.has_won || game_state.has_lost) {
            draw_frame(&game_state);
            flushinp();             /* ignore keys pressed during play */
            timeout(-1);
            do {
                key = getch();
            } while (!is_quit_key(key) && !is_restart_key(key));
        }
    } while (is_restart_key(key));

    close_screen();
    return 0;
}
