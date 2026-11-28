/*
 * File: maze.c
 * Author: El-hanan Sam
 * Purpose: Maze layout, wall lookups and random open cells.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "maze.h"

/*
 * Author: El-hanan Sam
 * Purpose: The hand-editable maze: '#' is a wall, '.' is a Pac-Dot and
 *          ' ' is an empty path. The dots spell CCSU in connected
 *          letters. It must contain exactly TOTAL_DOTS dots.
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

/*
 * Author: El-hanan Sam
 * Purpose: Stops the program at startup if any row is the wrong width or
 *          the dot count is wrong.
 */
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

/*
 * Author: El-hanan Sam
 * Purpose: Puts the power pellets on random empty cells.
 */
static void place_power_pellets(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    for (int count = 0; count < POWER_PELLET_COUNT; count++) {
        Position cell = pick_random_open_cell(maze_grid);
        maze_grid[cell.row][cell.col] = POWER_PELLET_SYMBOL;
    }
}

/*
 * Author: El-hanan Sam
 * Purpose: Checks the layout, then copies it into the game grid.
 */
void load_maze(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    check_maze_layout();

    /* The grid stores exactly MAZE_SIZE characters per row, with no '\0'. */
    for (int row = 0; row < MAZE_SIZE; row++) {
        memcpy(maze_grid[row], MAZE_LAYOUT[row], MAZE_SIZE);
    }

    place_power_pellets(maze_grid);
}

/*
 * Author: El-hanan Sam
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
 * Author: El-hanan Sam
 * Purpose: Picks a random empty cell other than Pac-Man's start.
 */
Position pick_random_open_cell(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    Position cell;
    bool is_start_cell;

    do {
        cell.row = rand() % MAZE_SIZE;
        cell.col = rand() % MAZE_SIZE;
        is_start_cell = cell.row == PACMAN_START_ROW &&
                        cell.col == PACMAN_START_COL;
    } while (maze_grid[cell.row][cell.col] != ' ' || is_start_cell);

    return cell;
}

/*
 * Author: El-hanan Sam
 * Purpose: Reports whether a cell is inside Pac-Man's circle of light.
 */
bool is_cell_lit(Position pacman, int row, int col)
{
    int row_distance = row - pacman.row;
    int col_distance = col - pacman.col;

    /* Comparing squared distances avoids needing a square root. */
    return row_distance * row_distance + col_distance * col_distance
           <= LIGHT_RADIUS * LIGHT_RADIUS;
}

/*
 * Author: El-hanan Sam
 * Purpose: Records every wall that is currently inside the light.
 */
void remember_visible_walls(char maze_grid[MAZE_SIZE][MAZE_SIZE],
                            bool is_wall_seen[MAZE_SIZE][MAZE_SIZE],
                            Position pacman)
{
    for (int row = 0; row < MAZE_SIZE; row++) {
        for (int col = 0; col < MAZE_SIZE; col++) {
            if (is_wall(maze_grid, row, col) &&
                is_cell_lit(pacman, row, col)) {
                is_wall_seen[row][col] = true;
            }
        }
    }
}

/*
 * Author: El-hanan Sam
 * Purpose: Reports whether a cell should be drawn at full brightness:
 *          during a flare, if it holds a power pellet, or if it is lit.
 */
bool is_cell_visible(char maze_grid[MAZE_SIZE][MAZE_SIZE], Position pacman,
                     int row, int col, bool is_flare_active)
{
    return is_flare_active ||
           maze_grid[row][col] == POWER_PELLET_SYMBOL ||
           is_cell_lit(pacman, row, col);
}
