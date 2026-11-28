/*
 * File: maze.h
 Author:Elhanan Sam
 * Purpose: Maze layout, wall lookups and random open cells.
 */
#ifndef MAZE_H
#define MAZE_H

#include <stdbool.h>
#include "config.h"

typedef struct {
    int row;
    int col;
} Position;

void load_maze(char maze_grid[MAZE_SIZE][MAZE_SIZE]);
bool is_wall(char maze_grid[MAZE_SIZE][MAZE_SIZE], int row, int col);
Position pick_random_open_cell(char maze_grid[MAZE_SIZE][MAZE_SIZE]);

#endif
