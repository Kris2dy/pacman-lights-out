/*
 * File: config.h
 * Purpose: Constants shared by every part of the game.
 */
#ifndef CONFIG_H
#define CONFIG_H

#define MAZE_SIZE               30
#define TOTAL_DOTS              150
#define GHOST_COUNT             4
#define POWER_PELLET_COUNT      4
#define POWER_DURATION_SECONDS  10
#define FLICKER_SECONDS         2
#define LIGHT_RADIUS            4
#define GHOST_SPAWN_DISTANCE    8
#define GHOST_RESPAWN_SECONDS   3
#define PACMAN_START_ROW        1
#define PACMAN_START_COL        1
#define CELL_WIDTH              2
#define TICK_MILLISECONDS       150
/* Maze tiles: the character stored in each cell of maze_grid.
 * Added by Shania Pagan (world builder) for the maze code. */
#define WALL_TILE               '#'
#define DOT_TILE                '.'
#define POWER_PELLET_TILE       'O'
#define EMPTY_TILE              ' '
#endif
