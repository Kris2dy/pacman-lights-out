/*
 * File: maze.h
 * Authors: Elhanan Sam, Shania
 * Purpose: Maze layout, wall lookups, random open cells and Lights Out
 *          visibility.
 */
#ifndef MAZE_H
#define MAZE_H

#include <stdbool.h>
#include "config.h"

/*
 * Authors: Elhanan Sam (POWER_PELLET_SYMBOL), Shania (the other symbols)
 * Purpose: The character stored in each maze cell.
 */
#define WALL_SYMBOL         '#'
#define DOT_SYMBOL          '.'
#define POWER_PELLET_SYMBOL 'o'
#define EMPTY_SYMBOL        ' '

/*
 * Author: Elhanan Sam
 * Purpose: A row and column location in the maze.
 */
typedef struct {
    int row;
    int col;
} Position;

/*
 * Author: Elhanan Sam
 * Purpose: Maze functions used by other files.
 */
void load_maze(char maze_grid[MAZE_SIZE][MAZE_SIZE]);
bool is_wall(char maze_grid[MAZE_SIZE][MAZE_SIZE], int row, int col);
Position pick_random_open_cell(char maze_grid[MAZE_SIZE][MAZE_SIZE]);

/*
 * Author: Shania
 * Purpose: Extra maze helpers. The first picks a random open cell at least
 *          min_distance steps from avoid_position (for ghost spawns, use
 *          GHOST_SPAWN_DISTANCE). The second counts the Pac-Dots left.
 */
Position pick_random_open_cell_far_from(char maze_grid[MAZE_SIZE][MAZE_SIZE],
                                        Position avoid_position, int min_distance);
int count_dots_left(char maze_grid[MAZE_SIZE][MAZE_SIZE]);

/*
 * Author: Elhanan Sam
 * Purpose: Lights Out visibility functions used by the drawing code.
 */
bool is_cell_lit(Position pacman, int row, int col);
void remember_visible_walls(char maze_grid[MAZE_SIZE][MAZE_SIZE],
                            bool is_wall_seen[MAZE_SIZE][MAZE_SIZE],
                            Position pacman);
bool is_cell_visible(char maze_grid[MAZE_SIZE][MAZE_SIZE], Position pacman,
                     int row, int col, bool is_flare_active);

#endif
