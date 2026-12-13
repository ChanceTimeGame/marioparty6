/* Retail keeps math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
#include "REL/m630dll/m630.h"
#include "game/frand.h"

#define M_PI 3.141592653589793

double acos(double x);

static inline float acosf(float x)
{
    return (float)acos((double)x);
}

void fn_1_78A4(M630_PLAYER *player)
{
    Mtx camMtx;
    HuVecF vel;
    HuVecF dir;
    float angle;
    float mag;
    float magXZ;

    vel.x = HuPadStkX[player->padNo] / 5.6f;
    vel.y = 0.0f;
    vel.z = HuPadStkY[player->padNo] / 5.6f;
    fn_1_7C34(camMtx, 1);
    MTXMultVec(camMtx, &vel, &vel);
    player->pos.x += vel.x;
    player->pos.y += vel.y;
    player->pos.z += vel.z;
    mag = vel.z * vel.z + (vel.x * vel.x + vel.y * vel.y);
    if (mag >= 0.001) {
        fn_1_7EF4(&vel, &dir);
        if (dir.z > 1.0f) {
            dir.z = 1.0f;
        }
        else if (dir.z < -1.0f) {
            dir.z = -1.0f;
        }
        angle = acosf(dir.z);
        if (dir.x < 0.0f) {
            angle = -angle;
        }
        player->rotY = (180.0f * angle) / M_PI;
    }
    magXZ = vel.x * vel.x + vel.z * vel.z;
    if (magXZ > 25.0f) {
        if (player->curMotId != 2) {
            CharMotionShiftSet(player->charNo, player->motId[2], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->curMotId = 2;
        }
    }
    else if (magXZ > 0.001) {
        if (player->curMotId != 1) {
            CharMotionShiftSet(player->charNo, player->motId[1], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->curMotId = 1;
        }
    }
    else {
        if (player->curMotId != 0) {
            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->curMotId = 0;
        }
    }
}

void fn_1_7C34(Mtx mtx, s32 camBit)
{
    HuVecF eye;
    HuVecF center;
    HuVecF camUp;
    HuVecF x;
    HuVecF y;
    HuVecF z;
    HuVecF tmp;
    HuVecF dir;
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    Hu3DCameraPosGet(camBit, &pos, &up, &target);
    eye.x = pos.x;
    eye.y = pos.y;
    eye.z = pos.z;
    center.x = target.x;
    center.y = target.y;
    center.z = target.z;
    camUp.x = up.x;
    camUp.y = up.y;
    camUp.z = up.z;
    x.x = 1.0f;
    x.y = 0.0f;
    x.z = 0.0f;
    y.x = 0.0f;
    y.y = 1.0f;
    y.z = 0.0f;
    z.x = 0.0f;
    z.y = 0.0f;
    z.z = 1.0f;
    VECSubtract(&center, &eye, &dir);
    tmp = dir;
    tmp.y = 0.0f;
    if (VECSquareMag(&tmp) < 0.001) {
        tmp = dir;
        dir = camUp;
        VECScale(&tmp, &camUp, -1.0f);
    }
    dir.y = 0.0f;
    fn_1_7EF4(&dir, &dir);
    if (VECDotProduct(&y, &camUp) < 0.0f) {
        y.y *= -1.0f;
        z.z *= -1.0f;
    }
    VECCrossProduct(&dir, &y, &x);
    z = dir;
    mtx[0][0] = x.x;
    mtx[0][1] = x.y;
    mtx[0][2] = x.z;
    mtx[0][3] = 0.0f;
    mtx[1][0] = y.x;
    mtx[1][1] = y.y;
    mtx[1][2] = y.z;
    mtx[1][3] = 0.0f;
    mtx[2][0] = z.x;
    mtx[2][1] = z.y;
    mtx[2][2] = z.z;
    mtx[2][3] = 0.0f;
}

s32 fn_1_7EF4(HuVecF *in, HuVecF *out)
{
    s32 result;

    if (VECSquareMag(in) < 0.000001) {
        out->x = 0.01f * (frandmod(20) - 10.0f);
        out->z = 0.01f * (frandmod(20) - 10.0f);
        out->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(out, out);
        result = FALSE;
    }
    else {
        VECNormalize(in, out);
        result = TRUE;
    }
    return result;
}
