/* m655.h -- the game's constants. Every file that includes this header has its own copy. */
#ifndef M655DLL_M655_H
#define M655DLL_M655_H

#include "REL/m655DLL/util.h"

static int s_gameTime = SecToFrame(10);
static float s_gravity = AccelToFrame(MeterToCm(9.80665));

#endif
