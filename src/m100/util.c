#ifdef BUILD_M100

#include <stdint.h>
#include <stdlib.h>
#include "../platform-specific/graphics.h"
#include "../platform-specific/util.h"

// The ROM keeps the clock chip's time at F923H, a digit a byte: seconds
// (units, tens), minutes (units, tens), ... It changes once a second, which is
// all the move timer needs (it shows whole seconds).
#define CLOCK ((volatile uint8_t *)0xF923)

static uint16_t timerBase;

static uint16_t seconds(void)
{
  return ((CLOCK[3] & 15) * 10 + (CLOCK[2] & 15)) * 60 +
         (CLOCK[1] & 15) * 10 + (CLOCK[0] & 15);
}

void resetTimer(void)
{
  timerBase = seconds();
}

// Sixtieths of a second since resetTimer(), a second at a time
int getTime(void)
{
  uint16_t now = seconds();
  if (now < timerBase)
    now += 3600;
  return (int)((now - timerBase) * 60);
}

// Back to the FujiNet launcher: the kernel's CORUN gets control when the app
// exits, closes the network session and the port
void quit(void)
{
  resetGraphics();
  exit(0);
}

#endif /* BUILD_M100 */
