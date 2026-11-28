/*
 * Purpose: Maze layout, wall lookups and random open cells.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "maze.h"

/*
 * Purpose: The hand-editable maze: '#' is a wall, '.' is a Pac-Dot and
 *          ' ' is an empty path. It must contain exactly TOTAL_DOTS dots.
 */
static const char *const MAZE_LAYOUT[MAZE_SIZE] = {
    "##############################",
    "#                            #",
    "# ##### ###### ###### ###### #",
    "# ##### ###### ###### ###### #",
    "#                            #",
    "# ##### ###### ###### # ###  #",
    "# ##....###....##.....#.###. #",
    "# #..#####..####..###.#.###. #",
    "# #.######.#####.####.#.###. #",
    "# ..#####..#####.######.###. #",
    "# .######.######.######.###. #",
    "# .######.######..#####.###. #",
    "# .######.#######..####.###. #",
    "# .######.########...##.###. #",
    "# .######.##########..#.###. #",
    "# .######.###########.#.###. #",
    "# .######.###########.#.###. #",
    "# ..#####..#####.####.#.###. #",
    "# #.######.#####.###..#.###. #",
    "# #..#####..####.##..##..#.. #",
    "# ##.........................#",
    "# ## ###### ####### ##### ## #",
    "# ## ###### ####### ##### ## #",
    "# ##......................## #",
    "# ## ###### ####### ##### ## #",
    "#                            #",
    "# ##### ###### ###### ###### #",
    "# ##### ###### ###### ###### #",
    "#                            #",
    "##############################",
};


static void check_maze_layout(void)
{
    int dot_count = 0;

    for (int row = 0; row < MAZE_SIZE; row++) {
        /* A missing row is NULL, so test that before measuring it. */
        if (MAZE_LAYOUT[row] == NULL ||
            strlen(MAZE_LAYOUT[row]) != MAZE_SIZE) {
            fprintf(stderr, "Maze error: row %d must be %d characters\n",
                    row, MAZE_SIZE);
            exit(EXIT_FAILURE);
        }
        for (int col = 0; col < MAZE_SIZE; col++) {
            if (MAZE_LAYOUT[row][col] == '.') {
                dot_count++;
            }
        }
    }

    if (dot_count != TOTAL_DOTS) {
        fprintf(stderr, "Maze error: found %d dots, expected %d\n",
                dot_count, TOTAL_DOTS);
        exit(EXIT_FAILURE);
    }
}


void load_maze(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    check_maze_layout();

    /* The grid stores exactly MAZE_SIZE characters per row, with no '\0'. */
    for (int row = 0; row < MAZE_SIZE; row++) {
        memcpy(maze_grid[row], MAZE_LAYOUT[row], MAZE_SIZE);
    }
}

/*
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
  * Purpose: Chooses a random cell that is not a wall.
 */
Position pick_random_open_cell(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    /* TODO: pick a random open cell. */
    (void)maze_grid;
    Position start = { PACMAN_START_ROW, PACMAN_START_COL };
    return start;
}
