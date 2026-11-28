
#include <string.h>
#include "maze.h"


void load_maze(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
  
    memset(maze_grid, ' ', MAZE_SIZE * MAZE_SIZE);
}


bool is_wall(char maze_grid[MAZE_SIZE][MAZE_SIZE], int row, int col)
{
    if (row < 0 || row >= MAZE_SIZE || col < 0 || col >= MAZE_SIZE) {
        return true;
    }
    return maze_grid[row][col] == '#';
}


Position pick_random_open_cell(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
   
    (void)maze_grid;
    Position start = { PACMAN_START_ROW, PACMAN_START_COL };
    return start;
}
