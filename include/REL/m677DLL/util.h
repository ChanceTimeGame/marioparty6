/* util.h -- small helpers of the game's files: units, vectors, matrices. */
#ifndef M677DLL_UTIL_H
#define M677DLL_UTIL_H

#include "REL/m677DLL/game.h"
#include "REL/m677DLL/model.h"

template <class T>
T SecToFrame(T sec);

/* minigame.h defines the same template: a file that needs both includes minigame.h first */
#if !defined(M677DLL_MINIGAME_H)
template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}
#endif

/* metres to centimetres, the unit of the game's space */
template <class T>
inline T Meter(T m)
{
    return 100 * m;
}

inline float Abs(float x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

template <class T>
inline Vec &VecSet(Vec *v, T x, T y, T z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

inline float VecMag(const Vec *v)
{
    return PSVECMag(v);
}

inline void VecScale(Vec *v, float scale)
{
    PSVECScale(v, v, scale);
}

inline void VecNormalize(Vec *v)
{
    float len = VecMag(v);
    PSVECScale(v, v, 1.0f / len);
}

inline float VecDot(const Vec *a, const Vec *b)
{
    return PSVECDotProduct(a, b);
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

inline HU3D_MODELID GetModelId(const CModelHandle *model)
{
    return model->id();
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

#endif
