#ifdef BUILD_M100

#include "../platform-specific/input.h"

// A keyboard and nothing else: the keys are read with kbhit() and cgetc()
unsigned char readJoystick()
{
  return 0;
}

#endif /* BUILD_M100 */
