/* misc_rotarc.cpp -- the shortest turn between two directions. */
#include "REL/m623DLL/rotarc.h"

static const char rcsid[] = "$Id: misc_rotarc.cpp,v 1.23 2004/09/09 12:24:38 saf Exp $";

void QuatRotArc(Quaternion *q, const Vec *from, const Vec *to)
{
    Vec a, b, c;
    PSVECNormalize(from, &a);
    PSVECNormalize(to, &b);
    float d = PSVECDotProduct(&a, &b);
    double t = d;
    double s = sqrt(2.0 + 2.0 * t);
    q->w = s / 2.0;
    s = 1.0 / s;
    PSVECCrossProduct(&a, &b, &c);
    q->x = c.x * s;
    q->y = c.y * s;
    q->z = c.z * s;
}
