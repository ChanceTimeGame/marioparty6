/* sphere.cpp -- the sphere collision tests. */
#include "REL/m605DLL/sphere.h"

static const char rcsid[] = "$Id: sphere.cpp,v 1.8.2.1 2004/06/04 03:56:51 shohyama Exp $";

/* math.h's sqrtf, whose constants are in the file's own pool here */
extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

static inline float VecMag(const Vec *v)
{
    return VECMag(v);
}

static inline float VecDot(const Vec *a, const Vec *b)
{
    return VECDotProduct(a, b);
}

static inline Vec *VecScale(const Vec *src, Vec *dst, float s)
{
    VECScale(src, dst, s);
    return dst;
}

static inline void VecAdd(const Vec *a, const Vec *b, Vec *out)
{
    VECAdd(a, b, out);
}

static inline float Square(const float &x)
{
    return x * x;
}

/* do the spheres overlap? */
bool HitCheckSphere(CSphere *a, CSphere *b)
{
    float sum;
    Vec d;

    VECSubtract(&a->m_pos, &b->m_pos, &d);
    sum = a->radius() + b->radius();
    return VecMag(&d) < sum;
}

/* pushes two overlapping spheres apart by k of the overlap: ratio of it moves a, the rest b */
bool HitPushSphere(CSphere *a, CSphere *b, float ratio, float k)
{
    float dist, sum, ratioA, ratioB;
    Vec d, t;

    sum = a->radius() + b->radius();
    VECSubtract(&b->m_pos, &a->m_pos, &d);
    dist = VecMag(&d);
    if (dist >= sum) {
        return false;
    }
    ratioA = ratio;
    ratioB = 1.0f - ratio;
    if (dist < 0.0000001f) {
        d.x = 1.0f;
        d.y = 0.0f;
        d.z = 0.0f;
        dist = 1.0f;
    }
    VECScale(&d, &d, k * (sum - dist) / dist);
    VecAdd(VecScale(&d, &t, -ratioA), &a->m_pos, &a->m_pos);
    VecAdd(VecScale(&d, &t, ratioB), &b->m_pos, &b->m_pos);
    return true;
}

/* when do two moving spheres first touch? time is 0 at the From positions and 1 at the To positions, and may lie
 * outside that range. Spheres that never touch give the root of a negative number as it is. */
bool HitMoveSphere(float *time, CSphere *aFrom, CSphere *aTo, CSphere *bFrom, CSphere *bTo)
{
    Vec moveA, moveB, diff, move;
    float a, b, d;

    VECSubtract(&aTo->m_pos, &aFrom->m_pos, &moveA);
    VECSubtract(&bTo->m_pos, &bFrom->m_pos, &moveB);
    VECSubtract(&moveA, &moveB, &move);
    a = VecDot(&move, &move);
    if (a > -0.000001f && a < 0.000001f) {
        return false;
    }
    VECSubtract(&aFrom->m_pos, &bFrom->m_pos, &diff);
    b = VecDot(&diff, &move);
    d = Square(b) - a * (VecDot(&diff, &diff) - Square(aTo->radius() + bTo->radius()));
    *time = (-b - sqrtf(d)) / a;
    return true;
}
