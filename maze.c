/*
 * File: maze.c
 * Purpose: Maze layout, wall lookups and random open cells.
 */
#include <string.h>
#include "maze.h"

/*
 * Author: <full name>
 * Purpose: Fills the grid with the starting maze.
 */
void load_maze(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    /* TODO: replace with the hand-designed 30 x 30 layout and place dots. */
    memset(maze_grid, ' ', MAZE_SIZE * MAZE_SIZE);
}

/*
 * Author: <full name>
 * Purpose: Reports whether a cell is a wall or outside the maze.
 */
bool is_wall(char maze_grid[MAZE_SIZE][MAZE_SIZE], int row, int col)
{
    if (row < 0 || row >= MAZE_SIZE || col < 0 || col >= MAZE_SIZE) {
        return true;
    }
    return maze_grid[row][col] == '#';
}

/*
 * Author: <full name>
 * Purpose: Chooses a random cell that is not a wall.
 */
Position pick_random_open_cell(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    /* TODO: pick a random open cell. */
    (void)maze_grid;
    Position start = { PACMAN_START_ROW, PACMAN_START_COL };
    return start;
}
