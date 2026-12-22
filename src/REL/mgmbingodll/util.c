/* text 0x12A88-0x12CA0, .rodata 0x2E0-0x308: vector helpers */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#include "REL/mgmbingodll/mgmbingo.h"
#include "humath.h"

/* normalise src; a null vector gives a random direction and FALSE */
s32 fn_1_12A88(HuVecF *src, HuVecF *dst)
{
    if (VECSquareMag(src) <= 0.001) {
        dst->x = 0.01f * (frandmod(20) - 10.0f);
        dst->z = 0.01f * (frandmod(20) - 10.0f);
        dst->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(dst, dst);
        return FALSE;
    }
    VECNormalize(src, dst);
    return TRUE;
}

void fn_1_12BE0(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst)
{
    Mtx rotMtx;
    Mtx tmpMtx;

    MTXRotRad(rotMtx, 'x', MTXDegToRad(rotX));
    MTXRotRad(tmpMtx, 'y', MTXDegToRad(rotY));
    MTXConcat(tmpMtx, rotMtx, rotMtx);
    MTXRotRad(tmpMtx, 'z', MTXDegToRad(rotZ));
    MTXConcat(tmpMtx, rotMtx, rotMtx);
    MTXMultVecSR(rotMtx, &src, dst);
}
