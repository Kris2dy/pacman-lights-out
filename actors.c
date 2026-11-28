/*
 * File: actors.c
 * Purpose: Pac-Man and ghost movement, catching, and the power mode timer.
 */
#include <string.h>
#include "actors.h"

/*
 * Author: Kiareliz Berrios
 * Purpose: Resets the game state for a new round.
 */
void init_game(GameState *game_state)
{
    memset(game_state, 0, sizeof(*game_state));
    load_maze(game_state->maze_grid);
    game_state->pacman.row = PACMAN_START_ROW;
    game_state->pacman.col = PACMAN_START_COL;
    game_state->dots_remaining = TOTAL_DOTS;
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Moves Pac-Man one cell in the direction of the key pressed.
 */
void move_pacman(GameState *game_state, int key)
{
    /* TODO: arrow keys and WASD, eating dots and pellets. */
    (void)game_state;
    (void)key;
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Moves every ghost one step in a random open direction.
 */
void move_ghosts(Ghost ghost_list[], int ghost_count,
                 char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    /* TODO: random movement, no reversing except at dead ends. */
    (void)ghost_list;
    (void)ghost_count;
    (void)maze_grid;
}
