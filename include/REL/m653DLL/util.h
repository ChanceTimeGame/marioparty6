/* util.h -- small helpers of the game's files. */
#ifndef M653DLL_UTIL_H
#define M653DLL_UTIL_H

#include "REL/m653DLL/game.h"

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

/* per frame */
inline float Gravity() { return 100.0 * 9.80665 / (60.0 * 60.0); }

/* counts a timer down; true on the frame that it reaches 0 */
inline bool CountDown(int &timer)
{
    bool end = false;
    if (timer > 0 && --timer == 0) {
        end = true;
    }
    return end;
}

#endif
