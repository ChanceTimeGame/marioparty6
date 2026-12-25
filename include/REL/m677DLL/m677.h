/* m677.h -- the game's constants. Every file that includes this header has its own copy. */
#ifndef M677DLL_M677_H
#define M677DLL_M677_H

#include "REL/m677DLL/util.h"

/* a speed per second to a speed per frame */
template <class T>
T SpeedToFrame(T speed)
{
    return 1.0 / 60.0 * speed;
}

/* cm per second squared to cm per frame squared */
inline double AccelToFrame(double accel)
{
    return accel / 60.0 / 60.0;
}

template <class T>
inline T Square(const T &x)
{
    return x * x;
}

static const int s_gameTime = SecToFrame(10);
static const float s_gravity = AccelToFrame(Meter(9.80665));

#endif
