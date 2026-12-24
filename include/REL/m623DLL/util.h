/* util.h -- small helpers of the game's files: units, clamping, interpolation. */
#ifndef M623DLL_UTIL_H
#define M623DLL_UTIL_H

#include "REL/m623DLL/game.h"
#include "REL/m623DLL/model.h"
#include "REL/m623DLL/sphere.h"

template <class T>
static T GetLineupX(int no, int num, T width);
template <class T>
T SecToFrame(T sec);

/* minigame.h defines the same template: a file that needs both includes minigame.h first */
#if !defined(M623DLL_MINIGAME_H)
template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}
#endif

template <class T>
inline T Min(T a, T b)
{
    return a < b ? a : b;
}

template <class T>
inline T Max(T a, T b)
{
    return a > b ? a : b;
}

inline float Sin(float x)
{
    return sin(x);
}

inline float Cos(float x)
{
    return cos(x);
}

/* a speed per second to a speed per frame */
inline float SpeedToFrame(float speed)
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

inline Vec &SetVec(Vec *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

inline Vec &CopyVec(Vec &dst, const Vec &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return dst;
}

/* moves a sphere */
inline void SetCenter(CSphere *sphere, const Vec &v)
{
    Vec *pos = &sphere->m_pos;
    CopyVec(*pos, v);
}

/* a vector made in place */
struct CVec3 : public Vec {
    CVec3(float px, float py, float pz)
    {
        x = px;
        y = py;
        z = pz;
    }
};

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

inline void Scale(const Vec &src, Vec &dst, float s)
{
    PSVECScale(&src, &dst, s);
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

inline Vec &Add(Vec &v, const Vec &a)
{
    PSVECAdd(&a, &v, &v);
    return v;
}

inline Vec &Scale(Vec &v, float s)
{
    PSVECScale(&v, &v, s);
    return v;
}

inline Vec &Subtract(Vec &v, const Vec &a)
{
    PSVECSubtract(&v, &a, &v);
    return v;
}

/* the place of number no of num in a row */
template <class T>
static T GetLineupX(int no, int num, T width)
{
    num--;
    return width * no - width * num / 2.0f;
}

inline HU3D_MODELID GetModelId(const CModelHandle *model)
{
    return model->id();
}

#endif
