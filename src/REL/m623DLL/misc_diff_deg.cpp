/* misc_diff_deg.cpp -- the difference of two angles in degrees. */
#include "REL/m623DLL/game.h"
#include "REL/m623DLL/angle.h"

static const char rcsid[] = "$Id: misc_diff_deg.cpp,v 1.23 2004/09/09 12:24:38 saf Exp $";

float SubAngle(float a, float b)
{
    int ia = DegToAngle(a);
    int ib = DegToAngle(b);
    int d = AngleSub(ia, ib);
    return AngleToDeg(d);
}

float SubAngleMax(float a, float b, float max)
{
    float d = SubAngle(a, b);
    float ret;
    if (d < -max) {
        ret = -max;
    } else if (d > max) {
        ret = max;
    } else {
        ret = d;
    }
    return ret;
}
