/* geom.h -- flat shapes and their collision tests (geom.cpp). The assert stays on its retail line. */
#ifndef M610DLL_GEOM_H
#define M610DLL_GEOM_H

#include "REL/m610DLL/assert.h"
#include "REL/m610DLL/game.h"

/* a point on the floor: y is the space's z. Size 8 */
struct CVector2 {
    CVector2() {}
    CVector2(float px, float py)
    {
        x = px;
        y = py;
    }

    float x; /* 0x0 */
    float y; /* 0x4 */
};

/* Four corners in order, one after the other around the shape.
 * HitCheckQuad finds two shapes that overlap: either a corner of one is inside the other, or two of
 * their sides cross.
 *
 * Size 0x20 */
struct CQuad {
    CQuad() {}
    const CVector2 &operator[](int i) const
    {
        assert((i >= 0) && (i < 4));
        return m_point[i];
    }

    CVector2 m_point[4]; /* 0x00 */
};

bool HitCheckQuad(const CQuad &a, const CQuad &b);

#endif
