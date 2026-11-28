/*
 * File: maze.h
 * Author: El-hanan Sam
 * Purpose: Maze layout, wall lookups and random open cells.
 */
#ifndef MAZE_H
#define MAZE_H

#include <stdbool.h>
#include "config.h"

#define POWER_PELLET_SYMBOL 'o'

/*
 * Author: El-hanan Sam
 * Purpose: A row and column location in the maze.
 */
typedef struct {
    int row;
    int col;
} Position;

/*
 * Author: El-hanan Sam
 * Purpose: Maze functions used by other files.
 */
void load_maze(char maze_grid[MAZE_SIZE][MAZE_SIZE]);
bool is_wall(char maze_grid[MAZE_SIZE][MAZE_SIZE], int row, int col);
Position pick_random_open_cell(char maze_grid[MAZE_SIZE][MAZE_SIZE]);

#endif
