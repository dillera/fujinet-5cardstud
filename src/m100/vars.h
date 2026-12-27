#ifdef BUILD_M100

#ifndef KEYMAP_H
#define KEYMAP_H

// The Tandy Model 100 / 102 with FujiNet, as a FujiNet kernel app (.CO
// streamed in by the kernel's launcher, see github.com/dillera/FujiM100).
//
// The LCD is 240x64 pixels. The ROM's text screen is 40x8, too short for the
// table, so the game draws its own 5x5-pixel cells: 48x12, the same grid as
// the OSI C1P's 48x12 layout, whose seat tables this port reuses
// (src/m100/vars.c). There is no color: inverse cells stand in for it.

#define _Packed   // sccz80 lays structs out byte by byte already

#define WIDTH 48
#define HEIGHT 12
#define STATUS_TIMER_WIDTH 0

// Cards never overlap, so there is no half card to draw
#define LEFT_JUSTIFY_PLAYER_PURSE 255

// Every seat, the player's own too, is a purse row, a name row and the cards
#define SEAT_YOU_AS_PLAYER 1

// A card is two cells and a gap: 5 take 15 columns, 3 hands across the table
#define CARD_W 3
#define CARD_SPREAD(n) ((n)/2*3)

// Seats are 3 rows (purse, name, cards): rows 0-2, 4-6 and 8-10, with the
// pot between the middle two. The status bar is row 11.
#define STATUS_LINES 1
#define POT_Y_MODIFIER -7
#define SHOW_MOVES 1
#define WIDE_SEATS 0

// The table list: a title, the header and rule, then one table to a row
#define TABLE_TITLE_ROW 0
#define TABLE_TOP 1
#define TABLE_ROW_HEIGHT 1
#define TABLE_EMPTY_ROW 4

// Rows a screen's fixed texts sit on
#define LEAVING_ROW 4
#define LEAVING_PROGRESS_ROW 6

// 12 rows: no spare line after the help's title
#define HOW_TO_PLAY_ROW_START 0
#define SKIP_FIRST_BUMP
#define HELP_TIGHT

#define QUERY_SUFFIX ""

#define TABLE_HINTS "ARROWS-MOVE ENTER-JOIN R-EFRESH H-ELP N-AME Q-UIT"

// ROM key codes (z88dk's console turns ENTER into \n)
#define KEY_LEFT_ARROW      0x1D
#define KEY_LEFT_ARROW_2    ','
#define KEY_LEFT_ARROW_3    '<'

#define KEY_RIGHT_ARROW     0x1C
#define KEY_RIGHT_ARROW_2   '.'
#define KEY_RIGHT_ARROW_3   '>'

#define KEY_UP_ARROW        0x1E
#define KEY_UP_ARROW_2      '-'
#define KEY_UP_ARROW_3      0xF1

#define KEY_DOWN_ARROW      0x1F
#define KEY_DOWN_ARROW_2    '='
#define KEY_DOWN_ARROW_3    0xF2

#define KEY_RETURN       0x0A
#define KEY_ESCAPE       0x1B
#define KEY_ESCAPE_ALT   0x03 // BREAK / CTRL-C
#define KEY_SPACE        0x20
#define KEY_BACKSPACE    0x08

// Keyboard only
#define JOY_UP(v)     (0)
#define JOY_DOWN(v)   (0)
#define JOY_LEFT(v)   (0)
#define JOY_RIGHT(v)  (0)
#define JOY_BTN_1(v)  (0)

// The cursor in a text field is a solid block, and the active player's name
// is inverse (src/m100/graphics.c)
#define drawTextCursor m100TextCursor
void m100TextCursor(unsigned char x, unsigned char y);
#define drawActiveName m100ActiveName
void m100ActiveName(unsigned char x, unsigned char y, unsigned char w);

#define LINE_ENDING 0x0A
#define ALT_LETTER_START 0x0
#define ALT_LETTER_END 0x0
#define ALT_LETTER_AND 0x0

// Screen specific player/bet coordinates (src/m100/vars.c)
extern unsigned char playerXMaster[];
extern unsigned char playerYMaster[];

extern char playerDirMaster[];
extern char playerBetXMaster[];
extern char playerBetYMaster[];

// Hard coded arrangement of players around the table by player count: index
// positions in the Master arrays above
extern char playerCountIndex[];

#endif /* KEYMAP_H */

#endif /* BUILD_M100 */
