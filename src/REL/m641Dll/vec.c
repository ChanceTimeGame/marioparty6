#include "REL/m641Dll/m641.h"
#include "math.h"
#include "humath.h"

BOOL fn_1_146B8(HuVecF *src, HuVecF *dst)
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

void fn_1_14810(f32 rotX, f32 rotY, f32 rotZ, HuVecF src, HuVecF *dst)
{
    Mtx mtx;
    Mtx rotMtx;

    MTXRotDeg(mtx, 'x', rotX);
    MTXRotDeg(rotMtx, 'y', rotY);
    MTXConcat(rotMtx, mtx, mtx);
    MTXRotDeg(rotMtx, 'z', rotZ);
    MTXConcat(rotMtx, mtx, mtx);
    MTXMultVecSR(mtx, &src, dst);
}

f64 fn_1_148D0(f64 x, f64 y)
{
    f64 angle = acos(x / sqrtf(x * x + y * y));

    angle = 180.0 * (angle / M_PI);
    if (y < 0.0) {
        angle = 360.0 - angle;
    }
    return angle;
}
