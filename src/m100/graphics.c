#ifdef BUILD_M100

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "vid.h"
#include "../platform-specific/graphics.h"
#include "../platform-specific/util.h"
#include "../misc.h"

// The bottom row is the status bar
#define STATUS_Y (HEIGHT - 1)
#define PLAY_ROWS (HEIGHT - STATUS_LINES)

// Cards are drawn whole, never overlapped
bool always_render_full_cards = 1;

unsigned char colorMode;

uint8_t cycleNextColor()
{
  return colorMode;
}

void setColorMode(unsigned char mode)
{
  colorMode = mode;
}

void enableDoubleBuffer()
{
  vid_direct(false);
}

void disableDoubleBuffer()
{
  vid_flush();
  vid_direct(true);
}

void drawBuffer()
{
  vid_flush();
}

void drawTextAt(unsigned char x, unsigned char y, const char *s)
{
  vid_text(x, y, s, V_PLAIN);
}

void drawText(unsigned char x, unsigned char y, const char *s)
{
  vid_text(x, y, s, V_PLAIN);
}

void clearStatusBar()
{
  vid_fill(0, STATUS_Y, WIDTH, ' ', V_PLAIN);
}

void drawStatusTextAt(unsigned char x, const char *s)
{
  vid_text(x, STATUS_Y, s, V_PLAIN);
}

void drawStatusText(const char *s)
{
  clearStatusBar();
  drawStatusTextAt(0, s);
}

void drawStatusTimer()
{
}

void drawChip(unsigned char x, unsigned char y)
{
  vid_put(x, y, G_CHIP, V_PLAIN);
}

void drawBlank(unsigned char x, unsigned char y)
{
  vid_put(x, y, ' ', V_PLAIN);
}

void m100TextCursor(unsigned char x, unsigned char y)
{
  vid_put(x, y, G_BLOCK, V_PLAIN);
}

// The active player's name is inverse
void m100ActiveName(unsigned char x, unsigned char y, unsigned char w)
{
  vid_reattr(x, y, w, V_INVERT);
}

static void frame(unsigned char x, unsigned char y, unsigned char w, unsigned char h)
{
  static unsigned char i;

  vid_put(x, y, G_TL, V_PLAIN);
  vid_fill(x + 1, y, w, G_HORIZ, V_PLAIN);
  vid_put(x + w + 1, y, G_TR, V_PLAIN);
  for (i = 1; i <= h; i++)
  {
    vid_put(x, y + i, G_VERT, V_PLAIN);
    vid_put(x + w + 1, y + i, G_VERT, V_PLAIN);
  }
  vid_put(x, y + h + 1, G_BL, V_PLAIN);
  vid_fill(x + 1, y + h + 1, w, G_HORIZ, V_PLAIN);
  vid_put(x + w + 1, y + h + 1, G_BR, V_PLAIN);
}

void drawBox(unsigned char x, unsigned char y, unsigned char w, unsigned char h)
{
  frame(x, y, w, h);
}

// Leaves the status bar, which a screen may set before clearing the table
void resetScreen()
{
  static unsigned char y;

  for (y = 0; y < PLAY_ROWS; y++)
    vid_fill(0, y, WIDTH, ' ', V_PLAIN);
}

static unsigned char suit_glyph(char s)
{
  switch (s)
  {
  case 'h':
    return G_HEART;
  case 'd':
    return G_DIAMOND;
  case 'c':
    return G_CLUB;
  }
  return G_SPADE;
}

// A card is its rank and suit in inverse, like a white card on the table.
// The player's own hole card, which the others can't see, has a bar after
// it; a face-down card is a checkerboard.
void drawCard(unsigned char x, unsigned char y, unsigned char partial, const char *s, unsigned char isHidden)
{
  static uint8_t rank;

  (void)partial;

  if (s[0] == '?')
  {
    vid_put(x, y, G_BACK, V_PLAIN);
    vid_put(x + 1, y, G_BACK, V_PLAIN);
    vid_put(x + 2, y, ' ', V_PLAIN);
    return;
  }

  rank = s[0];
  if (rank == 't')
    rank = 'T';
  else if (rank >= 'a' && rank <= 'z')
    rank -= 32;

  vid_put(x, y, rank, V_INVERT);
  vid_put(x + 1, y, suit_glyph(s[1]), V_INVERT);
  vid_put(x + 2, y, isHidden ? G_BAR : ' ', V_PLAIN);
}

// The move cursor on the status bar is inverse; elsewhere a rule
void drawLine(unsigned char x, unsigned char y, unsigned char w)
{
  if (y != STATUS_Y)
  {
    vid_fill(x, y, w, G_RULE, V_PLAIN);
    return;
  }
  vid_reattr(x, y, w, V_INVERT);
}

void hideLine(unsigned char x, unsigned char y, unsigned char w)
{
  if (y != STATUS_Y)
  {
    vid_fill(x, y, w, ' ', V_PLAIN);
    return;
  }
  vid_reattr(x, y, w, V_PLAIN);
}

// The four suits in the corners of the play area
void drawBorder()
{
  vid_put(0, 0, G_SPADE, V_PLAIN);
  vid_put(WIDTH - 1, 0, G_HEART, V_PLAIN);
  vid_put(0, PLAY_ROWS - 1, G_DIAMOND, V_PLAIN);
  vid_put(WIDTH - 1, PLAY_ROWS - 1, G_CLUB, V_PLAIN);
}

void drawLogo()
{
  static unsigned char x, y;

  y = 1;
  x = WIDTH / 2 - 12;
  frame(x, y, 22, 2);
  vid_text(x + 5, y + 1, "F U J I N E T", V_PLAIN);
  vid_text(x + 6, y + 2, "5 CARD STUD", V_PLAIN);
  vid_put(x + 2, y + 1, G_SPADE, V_PLAIN);
  vid_put(x + 21, y + 1, G_HEART, V_PLAIN);
  vid_put(x + 2, y + 2, G_DIAMOND, V_PLAIN);
  vid_put(x + 21, y + 2, G_CLUB, V_PLAIN);
}

void initGraphics()
{
  vid_init();
}

void resetGraphics()
{
  vid_exit();
}

// No vertical sync: a frame is a sixtieth of a second of busy waiting after
// the screen is brought up to date. The ROM scans the keyboard on its own
// timer interrupt, so keys pressed meanwhile wait in its buffer.
void waitvsync()
{
  vid_flush();
  m100_delay(16);
}

#endif /* BUILD_M100 */
