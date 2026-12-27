#ifdef BUILD_M100

#include <string.h>
#include "vid.h"
#include "font.h"

#define CELLS ((unsigned)WIDTH * HEIGHT)
#define PAGES 8                 // 8-pixel bands of the LCD
#define CELLS_PER_CHIP 10       // 50 columns of 5 pixels

static uint8_t vbuf[CELLS];
static uint8_t abuf[CELLS];
static uint8_t dirty[HEIGHT][(WIDTH + 7) / 8];
static bool direct;

// Top pixel line of each cell row
static const uint8_t row_top[HEIGHT] = { 0, 5, 10, 15, 21, 26, 31, 36, 42, 47, 52, 58 };
// Cell rows that reach into each 8-pixel page: the first and how many
static uint8_t page_row[PAGES], page_rows[PAGES];

static const uint8_t *glyph(uint8_t code)
{
  if (code >= 0x80)
  {
    code -= 0x80;
    if (code > G_BAR - 0x80)
      code = '?' - 0x20;
    else
      code += 0x40;
  }
  else
  {
    if (code >= 'a' && code <= 'z')
      code -= 32;
    if (code < 0x20 || code > 0x5F)
      code = '?';
    code -= 0x20;
  }
  return font + (unsigned)code * 5;
}

// The 5 LCD bytes of page p under cell column c
static void render(uint8_t p, uint8_t c)
{
  static uint8_t r, end, i, top, base, inv;
  static int8_t shift;
  static const uint8_t *g;
  static unsigned cell;

  memset(lcd_buf, 0, 5);
  base = p * 8;
  end = page_row[p] + page_rows[p];
  for (r = page_row[p]; r < end; r++)
  {
    cell = (unsigned)r * WIDTH + c;
    g = glyph(vbuf[cell]);
    inv = abuf[cell] ? 0x1F : 0;
    top = row_top[r];
    shift = (int8_t)(top - base);
    for (i = 0; i < 5; i++)
    {
      uint8_t bits = g[i] ^ inv;
      if (shift >= 0)
        lcd_buf[i] |= (uint8_t)(bits << shift);
      else
        lcd_buf[i] |= (uint8_t)(bits >> (uint8_t)(-shift));
    }
  }
  // page 0-3 is the top row of controllers, 4-7 the bottom
  lcd_chip = c / CELLS_PER_CHIP + (p >= 4 ? 5 : 0);
  lcd_addr = (uint8_t)((p & 3) << 6) | (uint8_t)((c % CELLS_PER_CHIP) * 5);
  lcd_out();
}

void vid_init(void)
{
  static uint8_t p, r, last;

  memset(page_rows, 0, sizeof(page_rows));
  for (r = 0; r < HEIGHT; r++)
  {
    // a row's 5 pixel lines fall in one page or straddle two
    last = (uint8_t)(row_top[r] + 4) >> 3;
    for (p = row_top[r] >> 3; p <= last; p++)
    {
      if (!page_rows[p])
        page_row[p] = r;
      page_rows[p]++;
    }
  }
  m100_cursor(false);
  memset(vbuf, ' ', sizeof(vbuf));
  memset(abuf, V_PLAIN, sizeof(abuf));
  memset(dirty, 0xFF, sizeof(dirty));
  direct = false;
  vid_flush();
}

void vid_exit(void)
{
  m100_cls();
  m100_cursor(true);
}

void vid_direct(bool on)
{
  direct = on;
}

void vid_flush(void)
{
  static uint8_t p, c, r, end, any;
  static uint8_t mask, byte;

  for (p = 0; p < PAGES; p++)
  {
    end = page_row[p] + page_rows[p];
    for (c = 0; c < WIDTH; c++)
    {
      byte = c >> 3;
      mask = 1 << (c & 7);
      any = 0;
      for (r = page_row[p]; r < end; r++)
        any |= dirty[r][byte] & mask;
      if (any)
        render(p, c);
    }
  }
  memset(dirty, 0, sizeof(dirty));
}

void vid_put(uint8_t x, uint8_t y, uint8_t code, uint8_t attr)
{
  static unsigned cell;

  if (x >= WIDTH || y >= HEIGHT)
    return;
  cell = (unsigned)y * WIDTH + x;
  if (vbuf[cell] == code && abuf[cell] == attr)
    return;
  vbuf[cell] = code;
  abuf[cell] = attr;
  dirty[y][x >> 3] |= 1 << (x & 7);
  if (direct)
    vid_flush();
}

void vid_fill(uint8_t x, uint8_t y, uint8_t width, uint8_t code, uint8_t attr)
{
  while (width--)
    vid_put(x++, y, code, attr);
}

static uint8_t to_cell(uint8_t code)
{
  switch (code)
  {
  case '{':
    return '(';
  case '}':
    return ')';
  case '~':
    return '-';
  case '`':
    return '\'';
  case '|':
    return '!';
  }
  if (code < 0x20)
    return ' ';
  return code > 0x7E ? '?' : code;
}

uint8_t vid_text(uint8_t x, uint8_t y, const char *s, uint8_t attr)
{
  while (*s)
    vid_put(x++, y, to_cell((uint8_t)*s++), attr);
  return x;
}

uint8_t vid_get(uint8_t x, uint8_t y)
{
  if (x >= WIDTH || y >= HEIGHT)
    return ' ';
  return vbuf[(unsigned)y * WIDTH + x];
}

void vid_reattr(uint8_t x, uint8_t y, uint8_t width, uint8_t attr)
{
  while (width--)
  {
    if (x < WIDTH)
      vid_put(x, y, vid_get(x, y), attr);
    x++;
  }
}

#endif /* BUILD_M100 */
