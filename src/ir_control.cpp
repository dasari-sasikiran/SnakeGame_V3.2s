#include "ir_control.h"
#include "config.h"
#include "game.h"
#include "display.h"
#include "buzzer.h"

#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

static IRrecv irrecv(IR_PIN);
static decode_results results;

void initIR()
{
  irrecv.enableIRIn();
}

void handleIRInput()
{
  if (irrecv.decode(&results))
  {
    uint32_t irCode = results.value;

    if (irCode == IR_UP_CODE && direction != 2)
    {
      direction = 0;
      playClickBeep();
    }
    else if (irCode == IR_DOWN_CODE && direction != 0)
    {
      direction = 2;
      playClickBeep();
    }
    else if (irCode == IR_LEFT_CODE && direction != 1)
    {
      direction = 3;
      playClickBeep();
    }
    else if (irCode == IR_RIGHT_CODE && direction != 3)
    {
      direction = 1;
      playClickBeep();
    }
    else if (irCode == IR_PAUSE_CODE)
    {
      paused = !paused;
      playClickBeep();
      draw_frame();
    }
    else if (irCode == IR_RESET_CODE)
    {
      restart_with_splash();
    }
    else if (irCode == IR_SOUND_TOGGLE_CODE)
    {
      sound_enabled = !sound_enabled;
      draw_frame();
      if (sound_enabled)
        playClickBeep();
    }

    irrecv.resume();
  }
}