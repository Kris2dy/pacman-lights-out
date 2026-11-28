/*
 * File: ui.c
 * Purpose: ncurses setup, cleanup and drawing.
 */
#include <ncurses.h>
#include "ui.h"

/*
 * Author: <full name>
 * Purpose: Starts ncurses with non-blocking keyboard input.
 */
void init_screen(void)
{
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(TICK_MILLISECONDS);
}

/*
 * Author: <full name>
 * Purpose: Restores the terminal before the program exits.
 */
void close_screen(void)
{
    endwin();
}

/*
 * Author: <full name>
 * Purpose: Draws the visible part of the maze and the HUD.
 */
void draw_frame(GameState *game_state)
{
    /* TODO: darkness, remembered walls, flare, ghosts and danger meter. */
    erase();
    mvprintw(0, 0, "PAC-MAN: LIGHTS OUT   Dots left: %d",
             game_state->dots_remaining);
    mvprintw(game_state->pacman.row + 1,
             game_state->pacman.col * CELL_WIDTH, "C");
    mvprintw(MAZE_SIZE + 2, 0, "Press Q to quit");
    refresh();
}
