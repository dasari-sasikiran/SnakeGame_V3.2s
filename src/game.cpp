#include "game.h"
#include "display.h"
#include "buzzer.h"
#include <Arduino.h>

uint8_t xs[MAX_LEN], ys[MAX_LEN];
uint16_t snake_len = 3;
int8_t direction = 1;
bool food_eaten = true;
uint8_t food_x = 0, food_y = 0;
bool game_over = false;
bool paused = false;
int score = 0;
int level = 1;
int snake_speed = 220;

void safeSpawnFood()
{
  if (!food_eaten)
    return;
  bool placed = false;
  int attempts = 0;
  int gridX = PLAY_W / CELL;
  int gridY = PLAY_H / CELL;
  while (!placed)
  {
    attempts++;
    if (attempts > 2000)
    {
      for (uint8_t yy = 0; yy < gridY && !placed; yy++)
      {
        for (uint8_t xx = 0; xx < gridX && !placed; xx++)
        {
          bool onSnake = false;
          for (int i = 0; i < snake_len; i++)
            if (xs[i] == xx && ys[i] == yy)
            {
              onSnake = true;
              break;
            }
          if (!onSnake)
          {
            food_x = xx;
            food_y = yy;
            food_eaten = false;
            placed = true;
            Serial.printf("Food (fallback) at %d,%d\n", food_x, food_y);
          }
        }
      }
      break;
    }
    uint8_t fx = random(1, gridX - 1), fy = random(1, gridY - 1);
    bool onSnake = false;
    for (int i = 0; i < snake_len; i++)
      if (xs[i] == fx && ys[i] == fy)
      {
        onSnake = true;
        break;
      }
    if (!onSnake)
    {
      food_x = fx;
      food_y = fy;
      food_eaten = false;
      placed = true;
      Serial.printf("Food at %d,%d\n", food_x, food_y);
    }
  }
}

void move_snake()
{
  for (int i = snake_len - 1; i > 0; i--)
  {
    xs[i] = xs[i - 1];
    ys[i] = ys[i - 1];
  }
  switch (direction)
  {
  case 0:
    ys[0]--;
    break;
  case 1:
    xs[0]++;
    break;
  case 2:
    ys[0]++;
    break;
  case 3:
    xs[0]--;
    break;
  }
  int head_x = xs[0], head_y = ys[0];
  int maxX = PLAY_W / CELL, maxY = PLAY_H / CELL;
  if (head_x < 0 || head_x >= maxX || head_y < 0 || head_y >= maxY)
  {
    Serial.println("Collision: wall");
    playGameOverBeep();
    game_over = true;
    draw_game_over_screen();
    return;
  }
  if (snake_len > 3)
    for (int i = 1; i < snake_len; i++)
      if (xs[i] == head_x && ys[i] == head_y)
      {
        Serial.println("Collision: self");
        playGameOverBeep();
        game_over = true;
        draw_game_over_screen();
        return;
      }
  if (head_x == (int)food_x && head_y == (int)food_y)
  {
    food_eaten = true;
    if (snake_len < MAX_LEN)
      snake_len++;
    score++;
    level = score / 5 + 1;
    int base = 220;
    int decrement = (level - 1) * 12;
    snake_speed = max(70, base - decrement);
    Serial.printf("Ate fruit: score=%d len=%d speed=%d level=%d\n", score, snake_len, snake_speed, level);
    playEatBeep();
  }
}

void restart_with_splash()
{
  // display shows splash & countdown
  showSplashAndCountdown();

  // reinitialize game
  snake_len = 3;
  score = 0;
  level = 1;
  snake_speed = 220;
  direction = random(0, 4);
  uint8_t hx = (PLAY_W / CELL) / 2;
  uint8_t hy = (PLAY_H / CELL) / 2;
  for (int i = 0; i < snake_len; i++)
  {
    xs[i] = hx - i;
    ys[i] = hy;
  }
  game_over = false;
  paused = false;
  food_eaten = true;
  safeSpawnFood();
  draw_frame();
}