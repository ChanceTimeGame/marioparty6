/* util.h -- small helpers of the game's files: units, clamping, interpolation. */
#ifndef M672DLL_UTIL_H
#define M672DLL_UTIL_H

#include "REL/m672DLL/game.h"
#include "REL/m672DLL/cangle.h"
#include "REL/m672DLL/model.h"

template <class T>
T SecToFrame(T sec);

/* minigame.h defines the same template: a file that needs both includes minigame.h first, or defines
 * M672DLL_MINIGAME_AFTER when its constants come after m672.h's */
#if !defined(M672DLL_MINIGAME_H) && !defined(M672DLL_MINIGAME_AFTER)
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
inline T MeterToCm(T m)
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
    if (x < min) {
        return min;
    }
    if (x > max) {
        return max;
    }
    return x;
}

template <class T>
inline T Lerp(T a, T b, double t)
{
    return (1.0 - t) * a + t * b;
}

inline Vec &CopyVec(Vec &dst, const Vec &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return dst;
}

inline Vec &SetVec(Vec *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

/* the id of an object that is a model */
inline HU3D_MODELID ModelId(const CModel *model)
{
    return model->id();
}

inline float Length(const Vec &v)
{
    return PSVECMag(&v);
}

/* out is the way from b to a; returns its length */
inline float Distance(const Vec &a, const Vec &b, Vec &out)
{
    PSVECSubtract(&a, &b, &out);
    return Length(out);
}

inline float Dot(const Vec &a, const Vec &b)
{
    return PSVECDotProduct(&a, &b);
}

inline Vec &Normalize(Vec &v)
{
    PSVECNormalize(&v, &v);
    return v;
}

inline Vec &Scale(Vec &v, float s)
{
    PSVECScale(&v, &v, s);
    return v;
}

#endif
