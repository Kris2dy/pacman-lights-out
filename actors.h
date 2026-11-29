/*
 * File: actors.h
 * Purpose: Pac-Man, ghosts and shared game state.
 */
#ifndef ACTORS_H
#define ACTORS_H

#include <stdbool.h>
#include <time.h>
#include "maze.h"

typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef struct {
    Position position;
    Position previous_position;
    Direction last_direction;   /* used so ghosts do not reverse */
    bool is_alive;
    double respawn_time;        /* clock seconds; was time_t */
} Ghost;

typedef struct {
    char maze_grid[MAZE_SIZE][MAZE_SIZE];
    bool is_wall_seen[MAZE_SIZE][MAZE_SIZE];
    Position pacman;
    Position pacman_previous_position;
    Direction pacman_direction;
    Ghost ghosts[GHOST_COUNT];
    int dots_remaining;
    int score;
    double power_mode_end_time; /* clock seconds; was time_t */
    bool has_won;
    bool has_lost;
} GameState;

void init_game(GameState *game_state);
void move_pacman(GameState *game_state, int key);
void move_ghosts(Ghost ghost_list[], int ghost_count,
                 char maze_grid[MAZE_SIZE][MAZE_SIZE]);

/* New: call this once per tick instead of move_pacman + move_ghosts. */
void update_game_tick(GameState *game_state, int key, double now);

/* New: helpers for the HUD and the Lights Out drawing code. */
double get_time_seconds(void);
bool is_power_mode_active(const GameState *game_state, double now);
double power_seconds_left(const GameState *game_state, double now);
bool is_flare_active_now(const GameState *game_state, double now);
double get_danger_level(const GameState *game_state);

#endif
