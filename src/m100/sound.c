#ifdef BUILD_M100

#include <stdint.h>
#include "vid.h"
#include "../platform-specific/sound.h"

// The ROM's SOUND: the 8155 timer divides 2.4576 MHz, so the divisor is
// 2457600 / Hz; lengths are 1/50 s. m100_tone() puts the serial port back.
#define C5 4697
#define E5 3728
#define G5 3135
#define C6 2349

void initSound() {}

void soundJoinGame()   { m100_tone(C5, 4); m100_tone(G5, 6); }
void soundMyTurn()     { m100_tone(G5, 4); m100_tone(C6, 6); }
void soundGameDone()   { m100_tone(C6, 4); m100_tone(G5, 4); m100_tone(C5, 8); }
void soundDealCard()   { m100_tone(C6, 1); }
void soundTick()       { m100_tone(C6, 1); }
void soundPlayerJoin() { m100_tone(E5, 3); }
void soundPlayerLeft() { m100_tone(C5, 3); }
void soundSelectMove() { m100_tone(G5, 2); }
void soundCursor()     { m100_tone(E5, 1); }
void soundCursorInvalid() { m100_tone(C5 * 2, 2); }
void soundTakeChip(uint16_t counter) { (void)counter; m100_tone(C6, 1); }

#endif /* BUILD_M100 */
