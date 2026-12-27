#ifdef BUILD_M100

#include "vars.h"

// The OSI C1P's 48x12 seats (src/osic1p/vars.c), unchanged.
// Seat 0 is the player. Three columns: left seats at 0, the centre ones at 17
// (a hand is 14 cells wide) and right ones at 45, whose name and purse end in
// column 47. The bets sit by the name row, on the side of the hand that has
// room.
unsigned char playerXMaster[] = { 17, 0, 0, 0, 17, 45, 45, 45 };
unsigned char playerYMaster[] = { 10, 10, 6, 2, 2, 2, 6, 10 };

char playerDirMaster[] = { 1, 1, 1, 1, 1, -1, -1, -1 };
char playerBetXMaster[] = { 10, 10, 10, 10, 10, -6, -6, -6 };
char playerBetYMaster[] = { -2, -2, -2, -2, -2, -2, -2, -2 };

// Seats to use for each player count, indexes into the arrays above
//                               2                3                4
char playerCountIndex[] = {0,4,0,0,0,0,0,0, 0,2,6,0,0,0,0,0, 0,2,4,6,0,0,0,0,
// 5                6                 7                8
   0,2,3,5,6,0,0,0, 0,2,3,4,5,6,0,0,  0,2,3,4,5,6,7,0, 0,1,2,3,4,5,6,7};

#endif /* BUILD_M100 */
