/* util.h -- small helpers of the game's files: units and vectors. */
#ifndef M672DLL_UTIL_H
#define M672DLL_UTIL_H

#include "REL/m672DLL/game.h"
#include "REL/m672DLL/model.h"

template <class T>
T SecToFrame(T sec);

/* minigame.h defines the same template: a file that needs both includes minigame.h first */
#ifndef M672DLL_MINIGAME_H
template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}
#endif

template <class T>
inline T MeterToCm(T m)
{
    return 100 * m;
}

inline Vec &SetVec(Vec *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

inline Vec &SetVec(Vec *v, const Vec &src)
{
    v->x = src.x;
    v->y = src.y;
    v->z = src.z;
    return *v;
}

inline Vec &CopyVec(Vec &dst, const Vec &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return dst;
}

/* the id of an object that is a model */
inline HU3D_MODELID ModelId(const CModel *model)
{
    return model->id();
}

inline Vec &Scale(Vec &v, float s)
{
    PSVECScale(&v, &v, s);
    return v;
}

inline float Length(const Vec &v)
{
    return PSVECMag(&v);
}

#endif
