/* m652.h -- the game's constants. Every file that includes this header has its own copy. */
#ifndef M652DLL_M652_H
#define M652DLL_M652_H

#include "REL/m652DLL/util.h"

static int s_maxTime = MinToFrame(5);
static int s_countTime = SecToFrame(30); /* the last seconds, shown counting down */
static float s_gravity = AccelToFrame(MeterToCm(9.80665));

#endif
