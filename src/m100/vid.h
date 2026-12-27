#ifdef BUILD_M100

/**
 * @file vid.h
 * @brief The Model 100's table screen: 48x12 cells of 5x5 pixels on the LCD.
 *
 * Drawing goes into a back buffer of cells (a glyph and an inverse flag);
 * vid_flush() redraws the LCD bytes under the cells that changed. Cell rows
 * are 5 pixels apart, with an extra blank pixel line above rows 4, 8 and 11
 * (between the seat tiers and above the status bar). The LCD is ten 50x32
 * controllers; a cell is never split between two of them.
 */

#ifndef M100_VID_H
#define M100_VID_H

#include <stdint.h>
#include <stdbool.h>
#include "vars.h"

// Glyphs beyond ASCII (src/m100/mkfont.py)
#define G_HEART   0x80
#define G_DIAMOND 0x81
#define G_CLUB    0x82
#define G_SPADE   0x83
#define G_BACK    0x84 // checkerboard: a face-down card
#define G_BLOCK   0x85 // a solid cell
#define G_RULE    0x86 // a horizontal rule through the cell's middle
#define G_TL      0x87 // box corners and sides, through the cell's middle
#define G_TR      0x88
#define G_BL      0x89
#define G_BR      0x8A
#define G_HORIZ   0x8B
#define G_VERT    0x8C
#define G_CHIP    0x8D
#define G_BAR     0x8E // a line down the cell's right edge

#define V_PLAIN   0
#define V_INVERT  1

void vid_init(void);
void vid_exit(void);
void vid_direct(bool on);
void vid_flush(void);
void vid_put(uint8_t x, uint8_t y, uint8_t code, uint8_t attr);
void vid_fill(uint8_t x, uint8_t y, uint8_t width, uint8_t code, uint8_t attr);
uint8_t vid_text(uint8_t x, uint8_t y, const char *s, uint8_t attr);
uint8_t vid_get(uint8_t x, uint8_t y);
void vid_reattr(uint8_t x, uint8_t y, uint8_t width, uint8_t attr);

// src/m100/m100.asm
extern uint8_t lcd_chip, lcd_addr;
extern uint8_t lcd_buf[5];
void lcd_out(void);                       // lcd_buf -> controller lcd_chip at lcd_addr
void m100_delay(uint8_t ms);              // busy wait, roughly ms milliseconds
void m100_tone(uint16_t divisor, uint8_t len);   // ROM SOUND; restores the UART
void m100_cls(void);                      // ROM CLS (text screen)
void m100_cursor(bool on);

#endif /* M100_VID_H */

#endif /* BUILD_M100 */
