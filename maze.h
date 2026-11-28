/*
 * File: maze.h
 * Purpose: Maze layout, wall lookups and random open cells.
 * Authors: Sam (starter interface), Shania (world builder: maze code)
 */
#ifndef MAZE_H
#define MAZE_H

#include <stdbool.h>
#include "config.h"

typedef struct {
    int row;
    int col;
} Position;

/* Fills maze_grid with the walls, 150 dots and 4 random power pellets. */
void load_maze(char maze_grid[MAZE_SIZE][MAZE_SIZE]);

/* True if (row, col) is a wall or outside the maze. */
bool is_wall(char maze_grid[MAZE_SIZE][MAZE_SIZE], int row, int col);

/* Returns a random cell that is not a wall and not Pac-Man's start. */
Position pick_random_open_cell(char maze_grid[MAZE_SIZE][MAZE_SIZE]);

/* Like pick_random_open_cell, but at least min_distance steps from avoid_position. */
Position pick_random_open_cell_far_from(char maze_grid[MAZE_SIZE][MAZE_SIZE],
                                        Position avoid_position, int min_distance);

/* Counts how many Pac-Dots are still in the maze (0 means Pac-Man won). */
int count_dots_left(char maze_grid[MAZE_SIZE][MAZE_SIZE]);

#endif
