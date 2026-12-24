/* vector3.h -- operators for vectors. The names are guesses, except the file's and the assert's. */
#ifndef M610DLL_VECTOR3_H
#define M610DLL_VECTOR3_H

#include "REL/m610DLL/game.h"
#include "REL/m610DLL/assert.h"

/* a vector that is copied by component */
class CVector3 : public Vec {
public:
    CVector3() {}
    CVector3(const Vec &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
    CVector3(float px, float py, float pz)
    {
        x = px;
        y = py;
        z = pz;
    }
    CVector3 &operator=(const Vec &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    CVector3 &operator=(const CVector3 &v) { return *this = (const Vec &)v; }
};

inline CVector3 operator-(const Vec &v)
{
    return CVector3(-v.x, -v.y, -v.z);
}

inline Vec operator+(const Vec &a, const Vec &b)
{
    Vec r;
    PSVECAdd(&a, &b, &r);
    return r;
}

inline Vec operator-(const Vec &a, const Vec &b)
{
    Vec r;
    PSVECSubtract(&a, &b, &r);
    return r;
}

inline Vec operator*(const Vec &v, float s)
{
    Vec r;
    PSVECScale(&v, &r, s);
    return r;
}

typedef float real;

inline Vec operator/(const Vec &v, real s)
{
    Vec r;
#line 36 "vector3.h"
    assert(s != real(0));
    PSVECScale(&v, &r, 1.0f / s);
    return r;
}

#endif
