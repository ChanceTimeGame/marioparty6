/* param.h -- time and speed helpers, and two values that every file including this header has its own copy of.
 * SecToFrame's body is in minigame.h; frame.h has it for the files that do not include minigame.h. */
#ifndef M624DLL_PARAM_H
#define M624DLL_PARAM_H

#include "REL/m624DLL/game.h"

template <class T>
T SecToFrame(T sec);

/* a speed per second to one per frame */
template <class T>
T PerSec(T speed)
{
    return (1.0 / 60.0) * speed;
}

/* metres to centimetres, the unit of the game's space */
template <class T>
inline T Meter(T m)
{
    return 100 * m;
}

inline int TimeLimitInit() { return 30 * 60; }
inline float GravityInit() { return 100.0 * 9.80665 / (60.0 * 60.0); }

static int s_timeLimit = TimeLimitInit();
static float s_gravity = GravityInit(); /* per frame */

#endif
