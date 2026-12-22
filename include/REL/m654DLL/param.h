/* param.h -- the game's length and gravity, and helpers for seconds and metres. Every file that includes this header has
 * its own copy of the two statics. The names are guesses. */
#ifndef M654DLL_PARAM_H
#define M654DLL_PARAM_H

#include "REL/m654DLL/game.h"

/* defined by minigame.h, or by sec.h for the files that do not include it */
template <class T>
T SecToFrame(T sec);

template <class T>
T MinToFrame(T min)
{
    return SecToFrame(60 * min);
}

/* a speed per second to one per frame */
template <class T>
T SecToFrameSpeed(T speed)
{
    return 1.0 / 60.0 * speed;
}

/* centimetres */
inline float Meter(double m)
{
    return 100.0 * m;
}

template <class T>
inline T Square(const T &x)
{
    return x * x;
}

static int s_gameTime = MinToFrame(1);
static float s_gravity = Meter(9.80665 / (60 * 60));

#endif
