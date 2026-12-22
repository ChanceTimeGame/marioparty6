/* util.h -- small helpers of the game's files. */
#ifndef M624DLL_UTIL_H
#define M624DLL_UTIL_H

#include "REL/m624DLL/game.h"

/* minigame.h defines the same template: a file that needs both includes minigame.h first */
#ifndef M624DLL_MINIGAME_H
template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}
#endif

/* a speed per second to a speed per frame */
template <class T>
T SpeedToFrame(T speed)
{
    return 1.0 / 60.0 * speed;
}

/* the same for an acceleration */
inline float AccelToFrame(double accel)
{
    return accel / 60.0 / 60.0;
}

/* a length: the unit is the centimetre */
inline float Cm(float cm)
{
    return cm;
}

template <class T>
inline T Square(const T &x)
{
    return x * x;
}

template <class T>
inline T Clamp(T x, T min, T max)
{
    return x < min ? min : x > max ? max : x;
}

template <class T>
inline T Sign(const T &x)
{
    T zero(0);
    if (x == zero) {
        return zero;
    }
    return x < zero ? T(-1) : T(1);
}

/* counts a timer down; true on the frame that it reaches 0 */
inline bool CountDown(int &timer)
{
    bool end = false;
    if (timer > 0 && --timer == 0) {
        end = true;
    }
    return end;
}

inline Vec &SetVec(Vec *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

inline void MtxTrans(Mtx m, float x, float y, float z)
{
    PSMTXTrans(m, x, y, z);
}

inline void MtxTransApply(Mtx m, float x, float y, float z)
{
    PSMTXTransApply(m, m, x, y, z);
}

inline void MtxRotDeg(Mtx m, char axis, float deg)
{
    PSMTXRotRad(m, axis, MTXDegToRad(deg));
}

#endif
