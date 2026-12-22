





#ifndef M604DLL_MTX64_H
#define M604DLL_MTX64_H

#include "REL/m604DLL/misc.h"
#include "REL/m604DLL/assert.h"

namespace m604 {






































































































Vec64 *Normalize(const Vec64 *v, Vec64 *out)
{
    double mag = Mag(v);
    assert(mag != 0.0);
    return Scale(v, out, 1.0 / mag);
}

Vec64 *Scale(const Vec64 *v, Vec64 *out, double s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
    return out;
}

Vec64 *Scale2(const Vec64 *v, Vec64 *out, double s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
    return out;
}

double Mag(const Vec64 *v)
{
    return sqrt(MagSq(v));
}

double MagSq(const Vec64 *v)
{
    return Dot(v, v);
}

Vec64 *Cross(const Vec64 *a, const Vec64 *b, Vec64 *out)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    return out;
}

double Dot(const Vec64 *a, const Vec64 *b)
{
    return a->z * b->z + (a->x * b->x + a->y * b->y);
}

double Dot2(const Vec64 *a, const Vec64 *b)
{
    return a->z * b->z + (a->x * b->x + a->y * b->y);
}

double DotV(const Vec64 *a, const Vec *b)
{
    return a->z * b->z + (a->x * b->x + a->y * b->y);
}

Vec64 *Sub(const Vec *a, const Vec *b, Vec64 *out)
{
    out->x = (double)a->x - b->x;
    out->y = (double)a->y - b->y;
    out->z = (double)a->z - b->z;
    return out;
}

Vec64 *Add(const Vec *a, const Vec64 *b, Vec64 *out)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    return out;
}

} // namespace m604

#endif
