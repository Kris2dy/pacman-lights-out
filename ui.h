/*
 * File: ui.h
 * Purpose: ncurses setup, cleanup and drawing.
 */
#ifndef UI_H
#define UI_H

#include "actors.h"

void init_screen(void);
void close_screen(void);
void draw_frame(GameState *game_state);

#endif
