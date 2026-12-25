/* m677.h -- the game's constants. Every file that includes this header has its own copy. */
#ifndef M677DLL_M677_H
#define M677DLL_M677_H

#include "REL/m677DLL/util.h"

static const int s_gameTime = SecToFrame(10);
static const float s_gravity = AccelToFrame(MeterToCm(9.80665));

#endif
