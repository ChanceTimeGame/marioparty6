#include "REL/m613Dll/m613.h"
#include "math.h"
#include "string.h"

s16 lbl_1_bss_0;
s32 lbl_1_bss_4;

s32 fn_1_0(HuVecF pos1, f32 radius1, HuVecF pos2, f32 radius2)
{
    f32 radius = radius1 + radius2;
    f32 dist;

    radius *= radius;
    PSVECSubtract(&pos1, &pos2, &pos1);
    dist = PSVECSquareMag(&pos1);
    if (dist < radius) {
        return 1;
    }
    return 0;
}

s32 fn_1_8C(HuVecF *pos, HuVecF *vel, HuVecF *center, f32 radius1, f32 radius2, f32 rate)
{
    HuVecF dir;
    HuVecF pos1;
    HuVecF pos2;
    f32 dot;

    if (pos->x == center->x) {
        pos->x += 0.001f;
    }
    if (pos->z == center->z) {
        pos->z += 0.001f;
    }
    pos1.x = pos->x;
    pos1.y = pos->y;
    pos1.z = pos->z;
    pos2.x = center->x;
    pos2.y = center->y;
    pos2.z = center->z;
    if (fn_1_0(pos1, radius1, pos2, radius2)) {
        PSVECSubtract(pos, center, &dir);
        fn_1_10C5C(&dir, &dir);
        dot = PSVECDotProduct(&dir, vel);
        PSVECScale(&dir, &dir, dot);
        PSVECSubtract(vel, &dir, vel);
        if (dot >= 0.0f) {
            PSVECAdd(vel, &dir, vel);
        }
        else {
            rate = 1.0f - rate;
            PSVECScale(vel, vel, rate);
        }
        return 1;
    }
    return 0;
}

s32 fn_1_28C(HuVecF *pos1, HuVecF *vel1, HuVecF *pos2, HuVecF *vel2, f32 radius1, f32 radius2)
{
    HuVecF work;
    HuVecF move1;
    HuVecF move2;
    HuVecF dir;
    f32 t;
    f32 mag;
    f32 rate;
    f32 a;
    f32 b;

    if (!fn_1_E8C(pos1, vel1, pos2, vel2, &t, radius1, radius2)) {
        PSVECSubtract(pos1, pos2, &work);
        mag = PSVECSquareMag(&work);
        if (mag > (radius1 + radius2) * (radius1 + radius2)) {
            return 0;
        }
        else {
            t = 0.0f;
        }
    }
    a = (-0.0001f <= t && t <= 0.0f) ? (t = 0.0f) : 0.0f;
    b = (1.0001f >= t && t >= 1.0f) ? (t = 1.0f) : 0.0f;
    if (t < 0.0f || t > 1.0f) {
        PSVECSubtract(pos1, pos2, &work);
        mag = PSVECSquareMag(&work);
        if (mag > (radius1 + radius2) * (radius1 + radius2)) {
            return 0;
        }
        else {
            t = 0.0f;
        }
    }
    rate = 0.5f;
    move1.x = vel1->x;
    move1.y = vel1->y;
    move1.z = vel1->z;
    PSVECScale(vel1, vel1, t);
    PSVECScale(&move1, &move1, 1.0f - t);
    PSVECAdd(pos1, vel1, pos1);
    move2.x = vel2->x;
    move2.y = vel2->y;
    move2.z = vel2->z;
    PSVECScale(vel2, vel2, t);
    PSVECScale(&move2, &move2, 1.0f - t);
    PSVECAdd(pos2, vel2, pos2);
    PSVECSubtract(pos1, pos2, &dir);
    fn_1_10C5C(&dir, &dir);
    mag = PSVECDotProduct(&dir, &move1);
    work.x = dir.x;
    work.y = dir.y;
    work.z = dir.z;
    PSVECScale(&work, &work, mag);
    PSVECSubtract(&move1, &work, &work);
    if (mag >= 0.0f) {
        PSVECAdd(vel1, &move1, vel1);
    }
    else {
        PSVECScale(&work, &work, rate);
        PSVECAdd(vel1, &work, vel1);
    }
    PSVECScale(&dir, &dir, -1.0f);
    mag = PSVECDotProduct(&dir, &move2);
    work.x = dir.x;
    work.y = dir.y;
    work.z = dir.z;
    PSVECScale(&work, &work, mag);
    PSVECSubtract(&move2, &work, &work);
    if (mag >= 0.0f) {
        PSVECAdd(vel2, &move2, vel2);
    }
    else {
        PSVECScale(&work, &work, rate);
        PSVECAdd(vel2, &work, vel2);
    }
    return 1;
}

s32 fn_1_70C(HuVecF *pos1, HuVecF *vel1, HuVecF *pos2, HuVecF *vel2, f32 angle, f32 radius1, f32 radius2)
{
    HuVecF work;
    HuVecF dir;
    HuVecF axisZ = { 0.0f, 0.0f, 1.0f };
    HuVecF axisX = { 1.0f, 0.0f, 0.0f };
    HuVecF hit1;
    HuVecF hit2;
    HuVecF move;
    HuVecF src1;
    HuVecF src2;
    HuVecF src3;
    f32 t;
    f32 mag;
    f32 rate;
    f32 a;
    f32 b;
    f32 dotX;

    if (!fn_1_E8C(pos1, vel1, pos2, vel2, &t, radius1, radius2)) {
        PSVECSubtract(pos1, pos2, &work);
        mag = PSVECSquareMag(&work);
        if (mag > (radius1 + radius2) * (radius1 + radius2)) {
            return 0;
        }
        else {
            t = 0.0f;
        }
    }
    a = (-0.0001f <= t && t <= 0.0f) ? (t = 0.0f) : 0.0f;
    b = (1.0001f >= t && t >= 1.0f) ? (t = 1.0f) : 0.0f;
    if (t < 0.0f || t > 1.0f) {
        PSVECSubtract(pos1, pos2, &work);
        mag = PSVECSquareMag(&work);
        if (mag > (radius1 + radius2) * (radius1 + radius2)) {
            return 0;
        }
        else {
            t = 0.0f;
        }
    }
    rate = lbl_1_bss_0;
    PSVECScale(vel1, vel1, t);
    PSVECAdd(pos1, vel1, &hit1);
    move.x = vel2->x;
    move.y = vel2->y;
    move.z = vel2->z;
    PSVECScale(vel2, vel2, t);
    PSVECScale(&move, &move, 1.0f - t);
    PSVECAdd(pos2, vel2, &hit2);
    PSVECSubtract(&hit2, &hit1, &dir);
    fn_1_10C5C(&dir, &dir);
    src1 = axisZ;
    fn_1_1138(0.0f, 45.0f + angle, 0.0f, src1, &axisZ);
    src2 = axisX;
    fn_1_1138(0.0f, 45.0f + angle, 0.0f, src2, &axisX);
    mag = PSVECDotProduct(&axisZ, &dir);
    dotX = PSVECDotProduct(&axisX, &dir);
    dir.x = dir.y = dir.z = 0.0f;
    if (mag > 0.0f && dotX < 0.0f) {
        dir.z = 1.0f;
    }
    else if (mag > 0.0f && dotX > 0.0f) {
        dir.x = 1.0f;
    }
    else if (mag < 0.0f && dotX < 0.0f) {
        dir.x = -1.0f;
    }
    else {
        dir.z = -1.0f;
    }
    src3 = dir;
    fn_1_1138(0.0f, angle, 0.0f, src3, &dir);
    t = PSVECDotProduct(&dir, &move);
    PSVECScale(&dir, &dir, t);
    PSVECSubtract(&move, &dir, &dir);
    if (t >= 0.0f) {
        PSVECAdd(vel2, &move, vel2);
    }
    else {
        PSVECScale(&dir, &dir, rate);
        PSVECAdd(vel2, &dir, vel2);
    }
    return 1;
}

s32 fn_1_CFC(HuVecF *pos1, HuVecF *dir1, HuVecF *pos2, HuVecF *dir2, f32 *t1, f32 *t2)
{
    HuVecF diff;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
    f32 det;

    PSVECSubtract(pos2, pos1, &diff);
    a = PSVECDotProduct(dir1, dir1);
    b = PSVECDotProduct(dir1, dir2);
    c = PSVECDotProduct(dir2, dir2);
    d = PSVECDotProduct(&diff, dir1);
    e = PSVECDotProduct(&diff, dir2);
    det = a * c - b * b;
    if (fabsf(det) < 0.000001) {
        return 0;
    }
    *t1 = (c * d - b * e) / det;
    *t2 = (b * d - a * e) / det;
    return 1;
}

s32 fn_1_E8C(HuVecF *pos1, HuVecF *vel1, HuVecF *pos2, HuVecF *vel2, f32 *t, f32 radius1, f32 radius2)
{
    HuVecF pos;
    HuVecF vel;
    f32 a;
    f32 b;
    f32 c;
    f32 d;

    PSVECSubtract(pos1, pos2, &pos);
    PSVECSubtract(vel1, vel2, &vel);
    b = PSVECDotProduct(&pos, &vel);
    a = PSVECSquareMag(&vel);
    c = PSVECSquareMag(&pos);
    if (-0.000001 < a && a < 0.000001) {
        return 0;
    }
    d = b * b - a * (c - (radius1 + radius2) * (radius1 + radius2));
    if (d < 0.0f) {
        return 0;
    }
    d = sqrt(d);
    *t = (-b - d) / a;
    return 1;
}

void fn_1_1138(f32 rotX, f32 rotY, f32 rotZ, HuVecF src, HuVecF *dst)
{
    Mtx rot;
    Mtx temp;

    PSMTXRotRad(rot, 'x', MTXDegToRad(rotX));
    PSMTXRotRad(temp, 'y', MTXDegToRad(rotY));
    PSMTXConcat(temp, rot, rot);
    PSMTXRotRad(temp, 'z', MTXDegToRad(rotZ));
    PSMTXConcat(temp, rot, rot);
    PSMTXMultVecSR(rot, &src, dst);
}
