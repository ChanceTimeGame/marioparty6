/* plane.cpp -- CPlane: a plane from three points or from a normal and a point. */
#include "REL/m653DLL/plane.h"

static const char rcsid[] = "$Id: plane.cpp,v 1.22 2004/09/09 12:24:38 saf Exp $";

static inline float Dot(const Vec *a, const Vec *b)
{
    return VECDotProduct(a, b);
}

void CPlane::set(const Vec *a, const Vec *b, const Vec *c)
{
    Vec ab;
    Vec bc;

    VECSubtract(a, b, &ab);
    VECSubtract(b, c, &bc);
    VECCrossProduct(&ab, &bc, &m_normal);
    set(&m_normal, a);
}

void CPlane::set(const Vec *normal, const Vec *pos)
{
    VECNormalize(normal, &m_normal);
    m_d = -Dot(&m_normal, pos);
}
