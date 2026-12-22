#ifndef M604DLL_MISC_H
#define M604DLL_MISC_H

#include "REL/m604DLL/game.h"

namespace m604 {

/* mtx64.h: 3 doubles (0x18) */
struct Vec64 {
    double x;
    double y;
    double z;
};

/* n.p + d = 0; GC: n +0, d +0x18 (0x20) */
struct Plane64 {
    Vec64 n;
    double d;
};




inline Vec &VecSub(const Vec *a, const Vec *b, Vec *d)
{
    PSVECSubtract(a, b, d);
    return *d;
}

inline Vec &VecScale(const Vec *v, Vec *d, float s)
{
    PSVECScale(v, d, s);
    return *d;
}

inline Vec &VecAdd(const Vec *a, const Vec *b, Vec *d)
{
    PSVECAdd(a, b, d);
    return *d;
}

inline float VecMag(const Vec *v)
{
    return PSVECMag(v);
}

inline float VecDot(const Vec *a, const Vec *b)
{
    return PSVECDotProduct(a, b);
}


Vec Spring(const Vec *a, const Vec *b, const Vec *bPrev, float s, float k, float damp, float rest);

void QuatRotArc(Quaternion *q, const Vec *from, const Vec *to);

void QuatGetAxis(Vec *out, const Quaternion *q, int axis);

void VecReflect(Vec *out, const Vec *n, const Vec *v);

void PlaneFromPoints(Plane64 *pl, const Vec *a, const Vec *b, const Vec *c);

double PlaneDist(const Plane64 *pl, const Vec *p);

void SegPlane(Vec *out, const Vec *a, double da, const Vec *b, double db);

bool InTriangle(const Vec *a, const Vec *b, const Vec *c, const Vec *p, const Vec64 *n);


Vec64 *Normalize(const Vec64 *v, Vec64 *out);
Vec64 *Scale(const Vec64 *v, Vec64 *out, double s);
Vec64 *Scale2(const Vec64 *v, Vec64 *out, double s);
double Mag(const Vec64 *v);
double MagSq(const Vec64 *v);
Vec64 *Cross(const Vec64 *a, const Vec64 *b, Vec64 *out);
double Dot(const Vec64 *a, const Vec64 *b);
double Dot2(const Vec64 *a, const Vec64 *b);
double DotV(const Vec64 *a, const Vec *b);
Vec64 *Sub(const Vec *a, const Vec *b, Vec64 *out);
Vec64 *Add(const Vec *a, const Vec64 *b, Vec64 *out);

} // namespace m604

#endif
