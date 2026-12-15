/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m646Dll/m646.h"

#define M_PI 3.141592653589793

double atan2(double y, double x);


void fn_1_B3C0(HuVecF *pos, s32 seNo)
{
    s16 vol;
    s32 camBit;
    s16 pan;
    HuVecF pos2D;
    float t;

    camBit = 1;
    Hu3D3Dto2D(pos, camBit, &pos2D);
    if (pos2D.x > 608.0f) {
        pan = 80;
    }
    else if (pos2D.x < 32.0f) {
        pan = 48;
    }
    else {
        t = (pos2D.x - 32.0f) / 576.0f;
        pan = (int)(32.0f * t) + 48;
    }
    vol = 127;
    HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_B4BC(s32 seNo)
{
    return HuAudFXPlayVolPan(seNo, 127, 64);
}
