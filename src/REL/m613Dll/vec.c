#include "REL/m613Dll/m613.h"
#include "math.h"
#include "humath.h"

BOOL fn_1_10C5C(HuVecF *src, HuVecF *dst)
{
    if (PSVECSquareMag(src) <= 0.001) {
        dst->x = 0.01f * (frandmod(20) - 10.0f);
        dst->z = 0.01f * (frandmod(20) - 10.0f);
        dst->y = frandmod(1) ? 0.01f : -0.01f;
        PSVECNormalize(dst, dst);
        return FALSE;
    } else {
        PSVECNormalize(src, dst);
    }
    return TRUE;
}

BOOL fn_1_10DB4(f32 a, f32 b, f32 *dst)
{
    if ((-0.000001 <= a && a <= 0.000001) || (-0.000001 <= b && b <= 0.000001)) {
        *dst = 0.0f;
        return FALSE;
    }
    *dst = a / b;
    return TRUE;
}

f64 fn_1_10E3C(f64 x, f64 y)
{
    f64 angle = acos(x / sqrtf(x * x + y * y));

    angle = 180.0 * (angle / M_PI);
    if (y < 0.0) {
        angle = 360.0 - angle;
    }
    return angle;
}
