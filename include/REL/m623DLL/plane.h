/* plane.h -- CPlane (plane.cpp): a plane as its unit normal and distance: dot(n, p) + m_d = 0. Size 0x10. */
#ifndef M623DLL_PLANE_H
#define M623DLL_PLANE_H

#include "REL/m623DLL/game.h"

/* a vector that is assigned by component */
class CVec : public Vec {
public:
    CVec &operator=(const Vec &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    CVec &operator=(const CVec &v) { return *this = (const Vec &)v; }
};

class CPlane {
public:
    void set(const Vec *a, const Vec *b, const Vec *c); /* through three points */
    void set(const Vec *normal, const Vec *pos);

    CVec m_normal; /* 0x0 */
    float m_d;    /* 0xC */
};

#endif
