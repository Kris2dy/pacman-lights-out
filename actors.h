/*
 * File: actors.h
 * Purpose: Pac-Man, ghosts and shared game state.
 */
#ifndef ACTORS_H
#define ACTORS_H

#include <stdbool.h>
#include <time.h>
#include "maze.h"

typedef struct {
    Position position;
    Position previous_position;
    bool is_alive;
    time_t respawn_time;
} Ghost;

typedef struct {
    char maze_grid[MAZE_SIZE][MAZE_SIZE];
    bool is_wall_seen[MAZE_SIZE][MAZE_SIZE];
    Position pacman;
    Ghost ghosts[GHOST_COUNT];
    int dots_remaining;
    time_t power_mode_end_time;
    bool has_won;
    bool has_lost;
} GameState;

void init_game(GameState *game_state);
void move_pacman(GameState *game_state, int key);
void move_ghosts(Ghost ghost_list[], int ghost_count,
                 char maze_grid[MAZE_SIZE][MAZE_SIZE]);

#endif
