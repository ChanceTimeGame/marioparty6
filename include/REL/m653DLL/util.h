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

template <class T>
inline T Square(const T &x)
{
    return x * x;
}

inline float Abs(float x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

inline float VecMag(const Vec *v)
{
    return PSVECMag(v);
}

template <class T>
inline Vec &VecSet(Vec *v, T x, T y, T z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

inline void VecScale(Vec *v, float scale)
{
    PSVECScale(v, v, scale);
}

inline void MtxTransApply(Mtx m, float x, float y, float z)
{
    PSMTXTransApply(m, m, x, y, z);
}

inline void MtxTransApply(Mtx m, const Vec &v)
{
    MtxTransApply(m, v.x, v.y, v.z);
}

inline void MtxRotDeg(Mtx m, char axis, float deg)
{
    PSMTXRotRad(m, axis, MTXDegToRad(deg));
}

/* a at 0, b at 1 */
inline float Lerp(float a, float b, double t)
{
    return (1.0 - t) * a + t * b;
}

#endif
