/*
 * File: ui.c
 * Purpose: ncurses setup, cleanup and drawing.
 */
#include <ncurses.h>
#include "ui.h"

/* The HUD takes screen rows 0 and 1, so the maze starts on row 2. */
#define MAZE_TOP_ROW 2
#define DANGER_BAR_WIDTH 10
#define END_MESSAGE_ROW (MAZE_TOP_ROW + MAZE_SIZE / 2)
#define END_MESSAGE_COL 14

/* Color pair numbers. */
enum {
    PAIR_WALL = 1,
    PAIR_DOT,
    PAIR_PELLET,
    PAIR_PACMAN,
    PAIR_GHOST,
    PAIR_SCARED_GHOST,
    PAIR_DANGER,
    PAIR_TEXT
};

/*
 * Author: Elhanan Sam
 * Modified by: Kiareliz Berrios, added colors
 * Purpose: Starts ncurses with non-blocking keyboard input.
 */
void init_screen(void)
{
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(TICK_MILLISECONDS);

    if (has_colors()) {
        start_color();
        use_default_colors();   /* keep the terminal's own background */
        init_pair(PAIR_WALL, COLOR_BLUE, -1);
        init_pair(PAIR_DOT, COLOR_WHITE, -1);
        init_pair(PAIR_PELLET, COLOR_YELLOW, -1);
        init_pair(PAIR_PACMAN, COLOR_YELLOW, -1);
        init_pair(PAIR_GHOST, COLOR_RED, -1);
        init_pair(PAIR_SCARED_GHOST, COLOR_CYAN, -1);
        init_pair(PAIR_DANGER, COLOR_RED, -1);
        init_pair(PAIR_TEXT, COLOR_WHITE, -1);
    }
}

/*
 * Author: Elhanan Sam
 * Purpose: Restores the terminal before the program exits.
 */
void close_screen(void)
{
    endwin();
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Draws one maze cell, CELL_WIDTH columns wide, at a maze row and column.
 *          Walls fill the whole cell; every other symbol sits in its left column.
 */
static void draw_cell(int row, int col, char symbol, int attributes)
{
    attron(attributes);
    for (int offset = 0; offset < CELL_WIDTH; offset++) {
        char to_draw = (offset == 0 || symbol == WALL_SYMBOL) ? symbol : ' ';
        mvaddch(MAZE_TOP_ROW + row, col * CELL_WIDTH + offset, to_draw);
    }
    attroff(attributes);
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Picks the color for a visible maze symbol (wall, dot, pellet or empty).
 */
static int symbol_attributes(char symbol)
{
    if (symbol == WALL_SYMBOL) {
        return COLOR_PAIR(PAIR_WALL) | A_BOLD;
    }
    if (symbol == POWER_PELLET_SYMBOL) {
        return COLOR_PAIR(PAIR_PELLET) | A_BOLD;
    }
    return COLOR_PAIR(PAIR_DOT);
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Draws the maze in the dark. Lit cells and glowing pellets are drawn normally,
 *          walls Pac-Man has already seen are drawn dim, and everything else stays black.
 */
static void draw_maze(GameState *game_state, bool is_flare_active)
{
    for (int row = 0; row < MAZE_SIZE; row++) {
        for (int col = 0; col < MAZE_SIZE; col++) {
            char symbol = game_state->maze_grid[row][col];
            if (is_cell_visible(game_state->maze_grid, game_state->pacman,
                                row, col, is_flare_active)) {
                draw_cell(row, col, symbol, symbol_attributes(symbol));
            } else if (game_state->is_wall_seen[row][col]) {
                draw_cell(row, col, WALL_SYMBOL, COLOR_PAIR(PAIR_WALL) | A_DIM);
            }
        }
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Draws each live ghost, but only if its cell is visible. Ghosts in the dark stay
 *          hidden. They turn blue while Pac-Man is powered up and can eat them.
 */
static void draw_ghosts(GameState *game_state, bool is_flare_active, double now)
{
    int ghost_pair = is_power_mode_active(game_state, now) ? PAIR_SCARED_GHOST : PAIR_GHOST;
    for (int i = 0; i < GHOST_COUNT; i++) {
        Ghost *ghost = &game_state->ghosts[i];
        if (!ghost->is_alive) {
            continue;
        }
        if (is_cell_visible(game_state->maze_grid, game_state->pacman,
                            ghost->position.row, ghost->position.col, is_flare_active)) {
            draw_cell(ghost->position.row, ghost->position.col, 'G',
                      COLOR_PAIR(ghost_pair) | A_BOLD);
        }
    }
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Draws the top two lines: title, dots left, score, danger meter and flare timer.
 */
static void draw_hud(const GameState *game_state, double now)
{
    attron(COLOR_PAIR(PAIR_TEXT));
    mvprintw(0, 0, "PAC-MAN: LIGHTS OUT   Dots left: %3d   Score: %d",
             game_state->dots_remaining, game_state->score);

    bool is_powered_up = is_power_mode_active(game_state, now);
    double danger = is_powered_up ? 0.0 : get_danger_level(game_state);
    int filled = (int)(danger * DANGER_BAR_WIDTH + 0.5);

    mvprintw(1, 0, "DANGER [");
    attroff(COLOR_PAIR(PAIR_TEXT));
    attron(COLOR_PAIR(PAIR_DANGER) | A_BOLD);
    for (int i = 0; i < DANGER_BAR_WIDTH; i++) {
        addch(i < filled ? '#' : ' ');
    }
    attroff(COLOR_PAIR(PAIR_DANGER) | A_BOLD);
    attron(COLOR_PAIR(PAIR_TEXT));
    addstr("]");
    if (is_powered_up) {
        attron(A_BOLD);
        printw("   FLARE: %.1fs", power_seconds_left(game_state, now));
        attroff(A_BOLD);
    }
    attroff(COLOR_PAIR(PAIR_TEXT));
}

/*
 * Author: Kiareliz Berrios
 * Purpose: Shows the win or lose message over the middle of the maze.
 */
static void draw_end_message(const GameState *game_state)
{
    attron(COLOR_PAIR(PAIR_TEXT) | A_BOLD | A_REVERSE);
    if (game_state->has_won) {
        mvprintw(END_MESSAGE_ROW, END_MESSAGE_COL, "  YOU WIN!  Score: %-6d  ",
                 game_state->score);
    } else {
        mvprintw(END_MESSAGE_ROW, END_MESSAGE_COL, "  GAME OVER  Score: %-6d  ",
                 game_state->score);
    }
    mvprintw(END_MESSAGE_ROW + 1, END_MESSAGE_COL, "  Press Q to quit         ");
    attroff(COLOR_PAIR(PAIR_TEXT) | A_BOLD | A_REVERSE);
}

/*
 * Author: Elhanan Sam
 * Modified by: Kiareliz Berrios, draws the dark maze, ghosts, flare, danger meter and end screens
 * Purpose: Draws the visible part of the maze and the HUD.
 */
void draw_frame(GameState *game_state)
{
    double now = get_time_seconds();
    bool is_flare_active = is_flare_active_now(game_state, now);

    remember_visible_walls(game_state->maze_grid, game_state->is_wall_seen,
                           game_state->pacman);

    erase();
    draw_hud(game_state, now);
    draw_maze(game_state, is_flare_active);
    draw_ghosts(game_state, is_flare_active, now);
    draw_cell(game_state->pacman.row, game_state->pacman.col, 'C',
              COLOR_PAIR(PAIR_PACMAN) | A_BOLD);

    if (game_state->has_won || game_state->has_lost) {
        draw_end_message(game_state);
    }
    mvprintw(MAZE_TOP_ROW + MAZE_SIZE, 0, "Arrows or WASD to move, Q to quit");
    refresh();
}