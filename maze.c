/*
 * File: maze.c
 * Purpose: Builds the 30x30 maze (one of two layouts, chosen at random), places the 150 Pac-Dots and the 4 power
 *          pellets, and answers questions about the maze (walls, open cells,
 *          dots left).
 * Authors: Shania (world builder: maze layout, dots, pellets, open cells)
 *          Elhanan Sam (is_wall and the Lights Out visibility functions)
 */
#include <stdlib.h>
#include "maze.h"

/* How many random guesses to try before falling back to a full scan. */
#define MAX_RANDOM_PICK_TRIES 1000

/* How many hand-drawn maze layouts there are to pick from. */
#define MAZE_LAYOUT_COUNT 2

/*
 * Author: Shania
 * Purpose: The hand-drawn mazes. '#' is a wall and ' ' is an open corridor.
 *          Each one is left/right symmetric, every corridor connects to every
 *          other one, and there are no dead ends, so randomly moving ghosts
 *          never get stuck. Row 1, column 1 (top-left) is Pac-Man's start.
 *          load_maze picks one of these at random each game.
 */
static const char MAZE_LAYOUTS[MAZE_LAYOUT_COUNT][MAZE_SIZE][MAZE_SIZE + 1] = {
    /* Layout 1: the original maze */
    {
        "##############################",
        "#                            #",
        "# ### ##### ###### ##### ### #",
        "# ### ##### ###### ##### ### #",
        "#                            #",
        "# ### # ############## # ### #",
        "#     #     #    #     #     #",
        "##### ##### # ## # ##### #####",
        "##### #       ##       # #####",
        "##### # ### ###### ### # #####",
        "#       #            #       #",
        "# ##### # ####  #### # ##### #",
        "# #         #    #         # #",
        "# # ##### # # ## # # ##### # #",
        "#   #   # #   ##   # #   #   #",
        "### # # # ### ## ### # # # ###",
        "#     #       ##       #     #",
        "# ### ##### ###### ##### ### #",
        "#   #     #        #     #   #",
        "### ##### # ##  ## # ##### ###",
        "#         # #    # #         #",
        "# ##### # # # ## # # # ##### #",
        "#     # #     ##     # #     #",
        "##### # ##### ## ##### # #####",
        "#     #       ##       #     #",
        "# ### ##### ###### ##### ### #",
        "# #   #                #   # #",
        "# # # # ######  ###### # # # #",
        "#   #                    #   #",
        "##############################"
    },
    /* Layout 2: the second maze */
    {
        "##############################",
        "#                            #",
        "# # # #### # #### # #### # # #",
        "# # # #    #      #    # # # #",
        "#   # # ## ###  ### ## # #   #",
        "### #   #            #   # ###",
        "#   ### # ####  #### # ###   #",
        "# #     #    #  #    #     # #",
        "# ##### #### #  # #### ##### #",
        "#     #      #  #      #     #",
        "##### # #### #### #### # #####",
        "#     # #            # #     #",
        "# ### # # ####  #### # # ### #",
        "# #     # #        # #     # #",
        "# # ##### # ###### # ##### # #",
        "#   #     #        #     #   #",
        "# # # ### ####  #### ### # # #",
        "# #   #       ##       #   # #",
        "# ##### ##### ## ##### ##### #",
        "#       #     ##     #       #",
        "### # # # ### ## ### # # # ###",
        "#   # #   #   ##   #   # #   #",
        "# ### ##### # ## # ##### ### #",
        "#   #     # #    # #     #   #",
        "### ##### # ##  ## # ##### ###",
        "#         #        #         #",
        "# ####### # ##  ## # ####### #",
        "# #     #   #    #   #     # #",
        "#   ###   #   ##   #   ###   #",
        "##############################"
    }
};

/*
 * Author: Shania
 * Purpose: Tells whether (row, col) is Pac-Man's starting cell, so we never
 *          put a dot, pellet or ghost right on top of him.
 */
static bool is_pacman_start(int row, int col)
{
    return row == PACMAN_START_ROW && col == PACMAN_START_COL;
}

/*
 * Author: Shania
 * Purpose: Copies hand-drawn layout number layout_index into the game's maze
 *          grid, turning each character into a WALL_SYMBOL or an EMPTY_SYMBOL.
 */
static void copy_layout_into_grid(char maze_grid[MAZE_SIZE][MAZE_SIZE],
                                  int layout_index)
{
    for (int row = 0; row < MAZE_SIZE; row++) {
        for (int col = 0; col < MAZE_SIZE; col++) {
            bool is_layout_wall = (MAZE_LAYOUTS[layout_index][row][col] == '#');
            maze_grid[row][col] = is_layout_wall ? WALL_SYMBOL : EMPTY_SYMBOL;
        }
    }
}

/*
 * Author: Shania
 * Purpose: Counts the open cells that can hold a dot (every non-wall cell
 *          except Pac-Man's start).
 */
static int count_dot_spots(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    int dot_spot_count = 0;
    for (int row = 0; row < MAZE_SIZE; row++) {
        for (int col = 0; col < MAZE_SIZE; col++) {
            if (!is_wall(maze_grid, row, col) && !is_pacman_start(row, col)) {
                dot_spot_count++;
            }
        }
    }
    return dot_spot_count;
}

/*
 * Author: Shania
 * Purpose: Places exactly TOTAL_DOTS dots, spread evenly over the open cells.
 *          We walk the cells in reading order; each cell moves a running
 *          "share" forward by TOTAL_DOTS / dot_spot_count, and a dot is
 *          dropped every time the share passes the next whole number.
 */
static void spread_dots_evenly(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    int dot_spot_count = count_dot_spots(maze_grid);
    int spots_seen = 0;
    int dots_placed = 0;

    for (int row = 0; row < MAZE_SIZE; row++) {
        for (int col = 0; col < MAZE_SIZE; col++) {
            if (is_wall(maze_grid, row, col) || is_pacman_start(row, col)) {
                continue;
            }
            spots_seen++;
            int dots_wanted_so_far = spots_seen * TOTAL_DOTS / dot_spot_count;
            if (dots_placed < dots_wanted_so_far) {
                maze_grid[row][col] = DOT_SYMBOL;
                dots_placed++;
            }
        }
    }
}

/*
 * Author: Shania
 * Purpose: Puts POWER_PELLET_COUNT power pellets on random empty cells
 *          (cells with no wall and no dot), so the dot count stays 150.
 *          The pellets land in different places every game.
 */
static void place_power_pellets(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    int pellets_placed = 0;
    while (pellets_placed < POWER_PELLET_COUNT) {
        Position spot = pick_random_open_cell(maze_grid);
        if (maze_grid[spot.row][spot.col] == EMPTY_SYMBOL) {
            maze_grid[spot.row][spot.col] = POWER_PELLET_SYMBOL;
            pellets_placed++;
        }
    }
}

/*
 * Author: Shania
 * Purpose: Builds a fresh maze for a new game: picks one of the layouts at
 *          random, then adds 150 evenly spread dots and 4 randomly placed
 *          power pellets. main() calls srand() first, so each game differs.
 */
void load_maze(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    int layout_index = rand() % MAZE_LAYOUT_COUNT;
    copy_layout_into_grid(maze_grid, layout_index);
    spread_dots_evenly(maze_grid);
    place_power_pellets(maze_grid);
}

/*
 * Author: Elhanan Sam
 * Purpose: Reports whether a cell is a wall or outside the maze, so nobody
 *          can walk through walls or off the edge.
 */
bool is_wall(char maze_grid[MAZE_SIZE][MAZE_SIZE], int row, int col)
{
    if (row < 0 || row >= MAZE_SIZE || col < 0 || col >= MAZE_SIZE) {
        return true;
    }
    return maze_grid[row][col] == WALL_SYMBOL;
}

/*
 * Author: Shania
 * Purpose: Picks a random cell that is not a wall and is not Pac-Man's
 *          start. Used for power pellets and ghost spawn spots.
 */
Position pick_random_open_cell(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    Position no_cell_avoided = { -MAZE_SIZE, -MAZE_SIZE };
    return pick_random_open_cell_far_from(maze_grid, no_cell_avoided, 0);
}

/*
 * Author: Shania
 * Purpose: Picks a random open cell that is at least min_distance steps
 *          (rows + columns) away from avoid_position. Ghosts can use this with
 *          GHOST_SPAWN_DISTANCE so they never spawn right next to Pac-Man.
 *          If no random guess works, it scans for the first cell that does.
 */
Position pick_random_open_cell_far_from(char maze_grid[MAZE_SIZE][MAZE_SIZE],
                                        Position avoid_position, int min_distance)
{
    for (int attempt = 0; attempt < MAX_RANDOM_PICK_TRIES; attempt++) {
        Position guess = { rand() % MAZE_SIZE, rand() % MAZE_SIZE };
        int distance = abs(guess.row - avoid_position.row)
                     + abs(guess.col - avoid_position.col);
        if (!is_wall(maze_grid, guess.row, guess.col)
            && !is_pacman_start(guess.row, guess.col)
            && distance >= min_distance) {
            return guess;
        }
    }

    /* Backup plan: take the first open cell that is far enough away. */
    for (int row = 0; row < MAZE_SIZE; row++) {
        for (int col = 0; col < MAZE_SIZE; col++) {
            int distance = abs(row - avoid_position.row) + abs(col - avoid_position.col);
            if (!is_wall(maze_grid, row, col) && !is_pacman_start(row, col)
                && distance >= min_distance) {
                Position found = { row, col };
                return found;
            }
        }
    }

    Position start = { PACMAN_START_ROW, PACMAN_START_COL };
    return start;
}

/*
 * Author: Shania
 * Purpose: Counts the Pac-Dots still left in the maze. When this reaches 0,
 *          Pac-Man has eaten them all and the player wins.
 */
int count_dots_left(char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    int dots_left = 0;
    for (int row = 0; row < MAZE_SIZE; row++) {
        for (int col = 0; col < MAZE_SIZE; col++) {
            if (maze_grid[row][col] == DOT_SYMBOL) {
                dots_left++;
            }
        }
    }
    return dots_left;
}

/*
 * Author: Elhanan Sam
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
 * Author: Elhanan Sam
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
 * Author: Elhanan Sam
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
