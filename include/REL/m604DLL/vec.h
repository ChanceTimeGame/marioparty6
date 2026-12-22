/* vec.h -- component-wise Vec setters. They return their target, so calls nest. */
#ifndef M604DLL_VEC_H
#define M604DLL_VEC_H

#include "REL/m604DLL/game.h"

inline Vec &SetVec(Vec *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

inline Vec &SetVec(Vec *dst, const Vec &src)
{
    dst->x = src.x;
    dst->y = src.y;
    dst->z = src.z;
    return *dst;
}

#endif
