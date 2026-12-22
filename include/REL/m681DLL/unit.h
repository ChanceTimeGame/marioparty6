/* unit.h -- times in frames and the gravity. */
#ifndef M681DLL_UNIT_H
#define M681DLL_UNIT_H

#include "REL/m681DLL/game.h"
#include <vector>

/* minigame.h defines SecToFrame too: a file that needs both includes minigame.h first, or defines
 * M681DLL_MINIGAME_LATER and includes it after this one (the order of their statics) */
#ifdef M681DLL_MINIGAME_LATER
template <class T>
T SecToFrame(T sec);
#elif !defined(M681DLL_MINIGAME_H)
template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}
#endif

template <class T>
T MinToFrame(T min)
{
    return SecToFrame(60 * min);
}

/* a speed given in seconds, for one frame; frames in seconds */
template <class T>
T PerSec(T a)
{
    return 1.0 / 60.0 * a;
}

/* a speed or an acceleration given in seconds, for one frame */
inline float PerFrame2(float a)
{
    return a / (60.0f * 60.0f);
}

/* a at 0, b at 1, without the fraction */
inline int LerpInt(double a, double b, float rate)
{
    return (1.0 - rate) * a + rate * b;
}

/* one step of a counter of frames; true when it reaches 0 */
inline bool CountDown(int &count)
{
    bool end = false;
    if (count > 0 && --count == 0) {
        end = true;
    }
    return end;
}

/* the bytes of a texture buffer */
inline void *GetData(std::vector<s8> &v)
{
    return v.begin();
}

/* every file that includes this header has its own copy; nothing reads them */
static int s_hour = MinToFrame(60);
static float s_gravity = PerFrame2(980.665f);

#endif
