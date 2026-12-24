/* vector3.h -- CVector3: a vector with operators. The asserts stay on their retail lines. */
#ifndef M610DLL_VECTOR3_H
#define M610DLL_VECTOR3_H

#include "REL/m610DLL/assert.h"
#include "REL/m610DLL/game.h"

typedef float real;

struct CVector3 : public Vec {
    CVector3() {}
    CVector3(const Vec &v) : Vec(v) {}
    CVector3 &operator=(const CVector3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    CVector3 &operator+=(const CVector3 &v)
    {
        PSVECAdd(this, &v, this);
        return *this;
    }
    CVector3 &operator-=(const CVector3 &v)
    {
        PSVECSubtract(this, &v, this);
        return *this;
    }

    /* the length of a vector is a common divisor: a is read once */
    CVector3 &operator/=(const real &a)
    {
        real s = a;
        assert(s != real(0));
        PSVECScale(this, this, 1.0f / s);
        return *this;
    }

    CVector3 &operator*=(real s)
    {
        PSVECScale(this, this, s);
        return *this;
    }

    real length() const { return PSVECMag(this); }
    CVector3 &setSub(const CVector3 &a, const CVector3 &b)
    {
        PSVECSubtract(&a, &b, this);
        return *this;
    }
    CVector3 &setScale(const CVector3 &v, real s)
    {
        PSVECScale(&v, this, s);
        return *this;
    }

    void clear()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

/* the results are new vectors */
inline CVector3 operator-(const CVector3 &a, const CVector3 &b)
{
    CVector3 v;
    return v.setSub(a, b);
}

inline CVector3 operator*(const CVector3 &a, real s)
{
    CVector3 v;
    return v.setScale(a, s);
}

/* b is not 0 */
inline CVector3 operator/(const CVector3 &a, real b)
{
    assert(b != real(0));
    CVector3 v;
    return v.setScale(a, 1.0f / b);
}

#endif
