#ifndef LOGO_H
#define LOGO_H

#include <Adafruit_SH110X.h>
#include <avr/pgmspace.h>

// Keep the original PROGMEM bitmap here
extern const unsigned char HUNGRY_SNAKE_LOGO[] PROGMEM;
#define HUNGRY_SNAKE_LOGO_W 128
#define HUNGRY_SNAKE_LOGO_H 64

#endif // LOGO_H