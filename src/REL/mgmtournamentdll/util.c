/* text 0xE378-0xE590, .rodata 0x228-0x250: vector helpers */
#define _MATH_H
#include "humath.h"
#include "REL/mgmtournamentdll/mgmtournament.h"

/* frandmod is called unprototyped (signed conversions) */
int frandmod();

BOOL fn_1_E378(HuVecF *src, HuVecF *dst)
{
    if (VECSquareMag(src) <= 0.001) {
        dst->x = 0.01f * (frandmod(20) - 10.0f);
        dst->z = 0.01f * (frandmod(20) - 10.0f);
        dst->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(dst, dst);
        return FALSE;
    } else {
        VECNormalize(src, dst);
        return TRUE;
    }
}

void fn_1_E4D0(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst)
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
