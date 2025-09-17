#ifndef DISPLAY_H
#define DISPLAY_H

#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include "config.h"

extern Adafruit_SH1106G display;

void initDisplay();

// drawing
void draw_HUD();
void draw_frame();
void draw_game_over_screen();
void draw_playfield();
void draw_playfield_border();
void draw_fruit_cell(uint8_t gx, uint8_t gy);
void draw_cell_fill(uint8_t gx, uint8_t gy);
void drawBoldRect(int x, int y, int w, int h);
void drawThinHUDBorder();

// splash
void showSplashAndCountdown();

#endif // DISPLAY_H