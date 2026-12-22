/* util.h -- small helpers of the game's files. */
#ifndef M624DLL_UTIL_H
#define M624DLL_UTIL_H

#include "REL/m624DLL/game.h"

/* metres to centimetres, the unit of the game's space */
inline float MeterToUnit(double m)
{
    return 100.0 * m;
}

inline int MeterToUnit(int m)
{
    return 100 * m;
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

/* vector operations that return their result, to be used in an expression */
inline Vec &VecNormalize(Vec *v)
{
    PSVECNormalize(v, v);
    return *v;
}

inline Vec &VecScale(Vec *v, float scale)
{
    PSVECScale(v, v, scale);
    return *v;
}

inline Vec &VecAdd(const Vec *a, const Vec *b, Vec *out)
{
    PSVECAdd(a, b, out);
    return *out;
}

inline float VecMag(const Vec *v)
{
    return PSVECMag(v);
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
