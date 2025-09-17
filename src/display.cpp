#include "display.h"
#include "logo.h"
#include "game.h"
#include "config.h"
#include "buzzer.h"
#include <Wire.h>

// instantiate display object exactly as original
Adafruit_SH1106G display(SCREEN_W, SCREEN_H, &Wire, -1);

void initDisplay()
{
  display.begin(0x3C, true);
  display.setTextWrap(false);
}

int textWidthChars(const char *s, uint8_t textSize)
{
  int len = strlen(s);
  return len * 6 * textSize;
}

void drawBoldRect(int x, int y, int w, int h)
{
  display.drawRect(x, y, w, h, SH110X_WHITE);
  display.drawRect(x + 1, y + 1, w - 2, h - 2, SH110X_WHITE);
}
void drawThinHUDBorder() { display.drawRect(0, 0, SCREEN_W, HUD_H, SH110X_WHITE); }

void drawPauseIcon(int x, int y)
{
  display.fillRect(x, y, 2, 8, SH110X_WHITE);
  display.fillRect(x + 4, y, 2, 8, SH110X_WHITE);
}
void drawPlayIcon(int x, int y) { display.fillTriangle(x, y, x, y + 8, x + 6, y + 4, SH110X_WHITE); }
void drawSpeakerOnIcon(int x, int y)
{
  display.fillRect(x, y + 2, 3, 6, SH110X_WHITE);
  display.fillRect(x + 3, y + 3, 3, 4, SH110X_WHITE);
  display.drawLine(x + 7, y + 2, x + 10, y + 2, SH110X_WHITE);
  display.drawLine(x + 7, y + 4, x + 11, y + 4, SH110X_WHITE);
  display.drawLine(x + 7, y + 6, x + 10, y + 6, SH110X_WHITE);
}
void drawSpeakerMutedIcon(int x, int y)
{
  display.fillRect(x, y + 2, 3, 6, SH110X_WHITE);
  display.fillRect(x + 3, y + 3, 3, 4, SH110X_WHITE);
  display.drawLine(x + 1, y, x + 9, y + 8, SH110X_WHITE);
}

void draw_cell_fill(uint8_t gx, uint8_t gy)
{
  int px = PLAY_X + gx * CELL;
  int py = PLAY_Y + gy * CELL;
  if (px < 0 || py < 0 || px + CELL > SCREEN_W || py + CELL > SCREEN_H)
    return;
  display.fillRect(px, py, CELL, CELL, SH110X_WHITE);
}
void draw_fruit_cell(uint8_t gx, uint8_t gy)
{
  int px = PLAY_X + gx * CELL;
  int py = PLAY_Y + gy * CELL;
  if (px < 0 || py < 0 || px + CELL > SCREEN_W || py + CELL > SCREEN_H)
    return;
  int cx = px + CELL / 2;
  int cy = py + CELL / 2;
  int r = max(1, (int)CELL / 2);
  display.fillCircle(cx, cy, r, SH110X_WHITE);
}

void draw_HUD()
{
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(4, 1);
  display.print("LVL:");
  display.print(level);
  display.setCursor(44, 1);
  display.print("SCORE:");
  display.print(score);
  int iconX = SCREEN_W - 30;
  int iconY = 2;
  if (paused)
    drawPlayIcon(iconX, iconY);
  else
    drawPauseIcon(iconX, iconY);
  if (sound_enabled)
    drawSpeakerOnIcon(SCREEN_W - 20, 2);
  else
    drawSpeakerMutedIcon(SCREEN_W - 20, 2);
  drawThinHUDBorder();
}

void draw_playfield()
{
  draw_fruit_cell(food_x, food_y);
  for (int i = 0; i < snake_len; i++)
  {
    int gx = xs[i], gy = ys[i];
    int px = PLAY_X + gx * CELL, py = PLAY_Y + gy * CELL;
    if (i == 0)
      display.fillRect(px, py, CELL, CELL, SH110X_WHITE);
    else
      display.fillRoundRect(px, py, CELL, CELL, 1, SH110X_WHITE);
  }
}
void draw_playfield_border() { drawBoldRect(PLAY_X, PLAY_Y, PLAY_W, PLAY_H); }

void draw_frame()
{
  display.clearDisplay();
  draw_HUD();
  draw_playfield();
  if (paused)
  {
    int playW = PLAY_W, cx = PLAY_X + playW / 2, cy = PLAY_Y + PLAY_H / 2;
    int bar_w = 8, bar_h = 28, gap = 10;
    int left_x = cx - gap / 2 - bar_w, right_x = cx + gap / 2, top_y = cy - bar_h / 2;
    display.fillRect(left_x, top_y, bar_w, bar_h, SH110X_WHITE);
    display.fillRect(right_x, top_y, bar_w, bar_h, SH110X_WHITE);
  }
  draw_playfield_border();
  display.display();
}

void draw_game_over_screen()
{
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  char buf[32];
  snprintf(buf, sizeof(buf), "FINAL SCORE: %d", score);
  int fw = textWidthChars(buf, 1);
  int fx = (SCREEN_W - fw) / 2;
  display.setCursor(max(0, fx), 8);
  display.print(buf);
  display.setTextSize(2);
  const char go[] = "GAME OVER";
  int gow = textWidthChars(go, 2), gox = (SCREEN_W - gow) / 2;
  display.setCursor(max(0, gox), 26);
  display.print(go);
  display.setTextSize(1);
  const char r[] = "RESTART";
  int rw = textWidthChars(r, 1), rx = (SCREEN_W - rw) / 2;
  display.setCursor(max(0, rx), 52);
  display.print(r);
  display.display();
}

void showSplashAndCountdown()
{
  display.clearDisplay();
  display.drawBitmap(0, 0, HUNGRY_SNAKE_LOGO, HUNGRY_SNAKE_LOGO_W, HUNGRY_SNAKE_LOGO_H, SH110X_WHITE);
  display.display();
  playStartupBeep();

  delay(2000);

  display.clearDisplay();
  draw_HUD();
  draw_playfield();
  draw_playfield_border();
  display.display();

  int playW = PLAY_W, playH = PLAY_H, playLeft = PLAY_X, playTop = PLAY_Y;
  for (int n = 3; n >= 1; --n)
  {
    display.clearDisplay();
    draw_HUD();
    draw_playfield_border();
    display.setTextSize(4);
    display.setTextColor(SH110X_WHITE);
    char buf[4];
    snprintf(buf, sizeof(buf), "%d", n);
    int tw = textWidthChars(buf, 4);
    int fh = 8 * 4;
    int cx = playLeft + (playW - tw) / 2;
    int cy = playTop + (playH - fh) / 2;
    display.setCursor(max(playLeft, cx), max(playTop, cy));
    display.print(buf);
    display.display();
    playClickBeep();
    delay(1000);
  }

  display.clearDisplay();
  draw_HUD();
  draw_playfield_border();
  display.setTextSize(3);
  display.setTextColor(SH110X_WHITE);
  const char *g = "Go!";
  int gw = textWidthChars(g, 3);
  int gh = 8 * 3;
  int gx = playLeft + (playW - gw) / 2;
  int gy = playTop + (playH - gh) / 2;
  display.setCursor(max(playLeft, gx), max(playTop, gy));
  display.print(g);
  display.display();
  playClickBeep();
  delay(1000);

  display.clearDisplay();
  draw_frame();
}