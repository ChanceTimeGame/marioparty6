/* plane.h -- CPlane (plane.cpp): a plane as its unit normal and distance: dot(n, p) + m_d = 0. Size 0x10. */
#ifndef M605DLL_PLANE_H
#define M605DLL_PLANE_H

#include "REL/m605DLL/game.h"

class CPlane {
public:
    void set(const Vec *a, const Vec *b, const Vec *c); /* through three points */
    void set(const Vec *normal, const Vec *pos);

    Vec m_normal; /* 0x0 */
    float m_d;    /* 0xC */
};

#endif
