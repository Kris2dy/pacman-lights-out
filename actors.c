/*
 * File: actors.c
 * Purpose: Pac-Man and ghost movement, catching, and the power mode timer.
 */
#define _POSIX_C_SOURCE 200809L
#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "actors.h"

static const int ROW_STEP[] = {0, -1, 1, 0, 0};   /* indexed by Direction */
static const int COL_STEP[] = {0, 0, 0, -1, 1};

/*
 * Author: Kiareliz Berrios
 * Purpose: Returns real clock time in seconds so timers do not depend on frame rate.
 */
double get_time_seconds(void)
{
    struct timespec now_spec;
    clock_gettime(CLOCK_MONOTONIC, &now_spec);
    return (double)now_spec.tv_sec + (double)now_spec.tv_nsec / 1e9;
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Returns the opposite direction (used to stop ghosts reversing).
 */
static Direction opposite_direction(Direction direction)
{
    switch (direction) {
        case DIR_UP:    return DIR_DOWN;
        case DIR_DOWN:  return DIR_UP;
        case DIR_LEFT:  return DIR_RIGHT;
        case DIR_RIGHT: return DIR_LEFT;
        default:        return DIR_NONE;
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Turns a key (arrows or WASD) into a Direction. Other keys give DIR_NONE.
 */
static Direction key_to_direction(int key)
{
    switch (key) {
        case KEY_UP:    case 'w': case 'W': return DIR_UP;
        case KEY_DOWN:  case 's': case 'S': return DIR_DOWN;
        case KEY_LEFT:  case 'a': case 'A': return DIR_LEFT;
        case KEY_RIGHT: case 'd': case 'D': return DIR_RIGHT;
        default:                            return DIR_NONE;
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: True if two positions are the same cell.
 */
static bool is_same_position(Position first, Position second)
{
    return first.row == second.row && first.col == second.col;
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Resets the game state for a new round: Pac-Man top left, ghosts spread
 *          out, dots counted from the maze.
 */
void init_game(GameState *game_state)
{
    memset(game_state, 0, sizeof(*game_state));
    load_maze(game_state->maze_grid);
    game_state->pacman.row = PACMAN_START_ROW;
    game_state->pacman.col = PACMAN_START_COL;
    game_state->pacman_previous_position = game_state->pacman;
    game_state->dots_remaining = count_dots_left(game_state->maze_grid);

    for (int i = 0; i < GHOST_COUNT; i++) {
        Ghost *ghost = &game_state->ghosts[i];
        ghost->position = pick_random_open_cell_far_from(game_state->maze_grid,
                                                         game_state->pacman,
                                                         GHOST_SPAWN_DISTANCE);
        ghost->previous_position = ghost->position;
        ghost->last_direction = DIR_NONE;
        ghost->is_alive = true;
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: True while a power pellet's 10 seconds have not run out.
 */
bool is_power_mode_active(const GameState *game_state, double now)
{
    return now < game_state->power_mode_end_time;
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Seconds of power mode left, for the HUD countdown. 0 when not powered up.
 */
double power_seconds_left(const GameState *game_state, double now)
{
    double seconds_left = game_state->power_mode_end_time - now;
    return seconds_left > 0.0 ? seconds_left : 0.0;
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Pass this to is_cell_visible as is_flare_active. True while the flare lights
 *          the maze. Solid at first, then blinks during the last FLICKER_SECONDS.
 */
bool is_flare_active_now(const GameState *game_state, double now)
{
    if (!is_power_mode_active(game_state, now)) {
        return false;
    }
    double seconds_left = power_seconds_left(game_state, now);
    if (seconds_left > FLICKER_SECONDS) {
        return true;
    }
    return ((int)(seconds_left / FLICKER_PERIOD_SECONDS)) % 2 == 0;
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Moves Pac-Man one cell in his current direction (set by the key pressed) if the
 *          way is open, then eats any dot or pellet there. A pellet starts the 10 s timer.
 */
static void move_pacman_at(GameState *game_state, int key, double now)
{
    Direction requested = key_to_direction(key);
    if (requested != DIR_NONE) {
        game_state->pacman_direction = requested;
    }
    game_state->pacman_previous_position = game_state->pacman;

    int new_row = game_state->pacman.row + ROW_STEP[game_state->pacman_direction];
    int new_col = game_state->pacman.col + COL_STEP[game_state->pacman_direction];
    if (game_state->pacman_direction == DIR_NONE ||
        is_wall(game_state->maze_grid, new_row, new_col)) {
        return;
    }
    game_state->pacman.row = new_row;
    game_state->pacman.col = new_col;

    char *cell = &game_state->maze_grid[new_row][new_col];
    if (*cell == DOT_SYMBOL) {
        *cell = EMPTY_SYMBOL;
        game_state->dots_remaining--;
        game_state->score += POINTS_PER_DOT;
    } else if (*cell == POWER_PELLET_SYMBOL) {
        *cell = EMPTY_SYMBOL;
        game_state->score += POINTS_PER_PELLET;
        game_state->power_mode_end_time = now + POWER_DURATION_SECONDS;
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Keeps the old move_pacman(game_state, key) call working.
 */
void move_pacman(GameState *game_state, int key)
{
    move_pacman_at(game_state, key, get_time_seconds());
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Moves every live ghost one step in a random open direction. Never stands
 *          still, and only reverses when it is in a dead end.
 */
void move_ghosts(Ghost ghost_list[], int ghost_count,
                 char maze_grid[MAZE_SIZE][MAZE_SIZE])
{
    for (int i = 0; i < ghost_count; i++) {
        Ghost *ghost = &ghost_list[i];
        if (!ghost->is_alive) {
            continue;
        }
        ghost->previous_position = ghost->position;

        Direction options[4];
        int option_count = 0;
        Direction reverse_direction = opposite_direction(ghost->last_direction);
        for (Direction direction = DIR_UP; direction <= DIR_RIGHT; direction++) {
            if (direction == reverse_direction) {
                continue;
            }
            if (!is_wall(maze_grid, ghost->position.row + ROW_STEP[direction],
                         ghost->position.col + COL_STEP[direction])) {
                options[option_count++] = direction;
            }
        }
        if (option_count == 0) {          /* dead end: turning around is allowed */
            options[option_count++] = reverse_direction;
        }

        Direction chosen = options[rand() % option_count];
        ghost->position.row += ROW_STEP[chosen];
        ghost->position.col += COL_STEP[chosen];
        ghost->last_direction = chosen;
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Brings back any eaten ghost whose 3 second wait is over, on a random cell far
 *          from Pac-Man.
 */
static void respawn_ghosts(GameState *game_state, double now)
{
    for (int i = 0; i < GHOST_COUNT; i++) {
        Ghost *ghost = &game_state->ghosts[i];
        if (ghost->is_alive || now < ghost->respawn_time) {
            continue;
        }
        ghost->position = pick_random_open_cell_far_from(game_state->maze_grid,
                                                         game_state->pacman,
                                                         GHOST_SPAWN_DISTANCE);
        ghost->previous_position = ghost->position;
        ghost->last_direction = DIR_NONE;
        ghost->is_alive = true;
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Catch check. A ghost catches Pac-Man if they share a cell or swapped cells this
 *          tick. While powered up the ghost is eaten instead; otherwise the game is lost.
 */
static void check_catches(GameState *game_state, double now)
{
    for (int i = 0; i < GHOST_COUNT; i++) {
        Ghost *ghost = &game_state->ghosts[i];
        if (!ghost->is_alive) {
            continue;
        }
        bool is_same_cell = is_same_position(ghost->position, game_state->pacman);
        bool is_swap = is_same_position(ghost->position, game_state->pacman_previous_position) &&
                       is_same_position(ghost->previous_position, game_state->pacman);
        if (!is_same_cell && !is_swap) {
            continue;
        }
        if (is_power_mode_active(game_state, now)) {
            ghost->is_alive = false;
            ghost->respawn_time = now + GHOST_RESPAWN_SECONDS;
            game_state->score += POINTS_PER_GHOST;
        } else {
            game_state->has_lost = true;
            return;
        }
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: One full tick: move Pac-Man, respawn ghosts, move ghosts, catch check, win check.
 *          If Pac-Man is caught on the same tick as the last dot, the catch wins.
 */
void update_game_tick(GameState *game_state, int key, double now)
{
    if (game_state->has_won || game_state->has_lost) {
        return;
    }
    move_pacman_at(game_state, key, now);
    respawn_ghosts(game_state, now);
    move_ghosts(game_state->ghosts, GHOST_COUNT, game_state->maze_grid);
    check_catches(game_state, now);
    if (!game_state->has_lost && game_state->dots_remaining == 0) {
        game_state->has_won = true;
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Danger meter value from 0.0 (nearest live ghost 12+ cells away) to 1.0 (adjacent).
 *          Counted even when the ghost is in the dark.
 */
double get_danger_level(const GameState *game_state)
{
    int nearest = DANGER_MAX_DISTANCE;
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (!game_state->ghosts[i].is_alive) {
            continue;
        }
        int distance = abs(game_state->ghosts[i].position.row - game_state->pacman.row) +
                       abs(game_state->ghosts[i].position.col - game_state->pacman.col);
        if (distance < nearest) {
            nearest = distance;
        }
    }
    if (nearest <= 1) {
        return 1.0;
    }
    return (double)(DANGER_MAX_DISTANCE - nearest) / (DANGER_MAX_DISTANCE - 1);
}
