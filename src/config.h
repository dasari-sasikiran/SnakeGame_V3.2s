#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// Display
#define SCREEN_W 128
#define SCREEN_H 64

// Layout
static const uint8_t HUD_H = 12;
static const uint8_t PLAY_X = 0;
static const uint8_t PLAY_Y = HUD_H;
static const uint8_t PLAY_W = SCREEN_W;
static const uint8_t PLAY_H = SCREEN_H - HUD_H;

static const uint8_t CELL = 4;
static const uint8_t CELL_SP = 2;

// Pins
#define BUZZER_PIN D5
#define IR_PIN D6

// WiFi (keep your originals)
extern const char *ssid;
extern const char *password;

// IR codes (kept same)
#define IR_UP_CODE 0xC00058
#define IR_DOWN_CODE 0xC00059
#define IR_LEFT_CODE 0xC0005A
#define IR_RIGHT_CODE 0xC0005B
#define IR_PAUSE_CODE 0xC0005C
#define IR_RESET_CODE 0xC0000C
#define IR_SOUND_TOGGLE_CODE 0xC0000D

// Game
#define MAX_LEN 300

#endif // CONFIG_H