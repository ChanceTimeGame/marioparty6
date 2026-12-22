/* param.h -- the game's constants. Every file that includes this header has its own copy. */
#ifndef M639DLL_PARAM_H
#define M639DLL_PARAM_H

#include "REL/m639DLL/util.h"

static int s_maxTime = MinToFrame(5);
static int s_countTime = SecToFrame(30); /* the last seconds, shown counting down */
static float s_gravity = AccelToFrame(MeterToCm(9.80665));

#endif
