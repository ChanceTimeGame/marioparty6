#include "REL/m641Dll/m641.h"
#include "math.h"
#include "string.h"

/* CodeWarrior emits .bss in reverse definition order. */
HuVecF lbl_1_bss_C;

HuVecF lbl_1_bss_0;

s32 fn_1_0(HuVecF pos1, f32 radius1, HuVecF pos2, f32 radius2)
{
    radius1 += radius2;
    radius1 *= radius1;
    PSVECSubtract(&pos1, &pos2, &pos1);
    radius2 = PSVECSquareMag(&pos1);
    if (radius2 < radius1) {
        return 1;
    }
    return 0;
}

s32 fn_1_8C(HuVecF pos1, HuVecF *vel1, f32 radius1, HuVecF pos2, HuVecF *vel2, f32 radius2)
{
    HuVecF work;
    HuVecF move1;
    HuVecF move2;
    HuVecF dir;
    f32 t;
    f32 mag;
    f32 rate;

    if (!fn_1_E10(&pos1, vel1, radius1, &pos2, vel2, radius2, &t)) {
        PSVECSubtract(&pos1, &pos2, &work);
        mag = PSVECSquareMag(&work);
        if (mag > (radius1 + radius2) * (radius1 + radius2)) {
            return 0;
        }
        else {
            t = 0.0f;
        }
    }
    (-0.0001f <= t && t <= 0.0f) ? (t = 0.0f) : 0.0f;
    (1.0001f >= t && t >= 1.0f) ? (t = 1.0f) : 0.0f;
    if (!(0.0f <= t && t <= 1.0f)) {
        PSVECSubtract(&pos1, &pos2, &work);
        mag = PSVECSquareMag(&work);
        if (mag > (radius1 + radius2) * (radius1 + radius2)) {
            return 0;
        }
        else {
            t = 0.0f;
        }
    }
    rate = 1.0f;
    move1 = *vel1;
    PSVECScale(vel1, vel1, t);
    PSVECScale(&move1, &move1, 1.0f - t);
    PSVECAdd(&pos1, vel1, &pos1);
    move2 = *vel2;
    PSVECScale(vel2, vel2, t);
    PSVECScale(&move2, &move2, 1.0f - t);
    PSVECAdd(&pos2, vel2, &pos2);
    PSVECAdd(&pos1, &pos2, &lbl_1_bss_0);
    PSVECScale(&lbl_1_bss_0, &lbl_1_bss_0, 0.5f);
    PSVECSubtract(&pos1, &pos2, &dir);
    fn_1_146B8(&dir, &dir);
    mag = PSVECDotProduct(&dir, &move1);
    work = dir;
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
    work = dir;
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

s32 fn_1_540(HuVecF pos1, f32 radius1, f32 height1, HuVecF *vel1, HuVecF pos2, f32 radius2, f32 height2, HuVecF *vel2)
{
    HuVecF center1;
    HuVecF center2;
    f32 y;

    center1 = pos1;
    center2 = pos2;
    center2.y += height2;
    y = (center1.y + center2.y) * 0.5f;
    center1.y = center2.y = y;
    if (pos1.y + radius1 > y) {
        center1.y = pos1.y + radius1;
    }
    else if (pos1.y + height1 - radius1 < y) {
        center1.y = pos1.y + height1 - radius1;
    }
    if (pos2.y + radius2 > y) {
        center2.y = pos2.y + radius2;
    }
    else if (pos2.y + height2 - radius2 < y) {
        center2.y = pos2.y + height2 - radius2;
    }
    if (fn_1_8C(center1, vel1, radius1, center2, vel2, radius2)) {
        lbl_1_bss_C = lbl_1_bss_0;
        return 1;
    }
    center1 = pos1;
    center2 = pos2;
    center1.y += height1;
    y = (center1.y + center2.y) * 0.5f;
    center1.y = center2.y = y;
    if (pos1.y + radius1 > y) {
        center1.y = pos1.y + radius1;
    }
    else if (pos1.y + height1 - radius1 < y) {
        center1.y = pos1.y + height1 - radius1;
    }
    if (pos2.y + radius2 > y) {
        center2.y = pos2.y + radius2;
    }
    else if (pos2.y + height2 - radius2 < y) {
        center2.y = pos2.y + height2 - radius2;
    }
    if (fn_1_8C(center1, vel1, radius1, center2, vel2, radius2)) {
        lbl_1_bss_C = lbl_1_bss_0;
        return 1;
    }
    return 0;
}

s32 fn_1_8C8(HuVecF pos1, f32 radius1, f32 height1, HuVecF pos2, f32 radius2, f32 height2)
{
    HuVecF center1;
    HuVecF center2;
    f32 y;

    center1 = pos1;
    center2 = pos2;
    center2.y += height2;
    y = (center1.y + center2.y) * 0.5f;
    center1.y = center2.y = y;
    if (pos1.y + radius1 > y) {
        center1.y = pos1.y + radius1;
    }
    else if (pos1.y + height1 - radius1 < y) {
        center1.y = pos1.y + height1 - radius1;
    }
    if (pos2.y + radius2 > y) {
        center2.y = pos2.y + radius2;
    }
    else if (pos2.y + height2 - radius2 < y) {
        center2.y = pos2.y + height2 - radius2;
    }
    if (fn_1_0(center1, radius1, center2, radius2)) {
        return 1;
    }
    center1 = pos1;
    center2 = pos2;
    center1.y += height1;
    y = (center1.y + center2.y) * 0.5f;
    center1.y = center2.y = y;
    if (pos1.y + radius1 > y) {
        center1.y = pos1.y + radius1;
    }
    else if (pos1.y + height1 - radius1 < y) {
        center1.y = pos1.y + height1 - radius1;
    }
    if (pos2.y + radius2 > y) {
        center2.y = pos2.y + radius2;
    }
    else if (pos2.y + height2 - radius2 < y) {
        center2.y = pos2.y + height2 - radius2;
    }
    if (fn_1_0(center1, radius1, center2, radius2)) {
        return 1;
    }
    return 0;
}

s32 fn_1_C80(HuVecF *pos1, HuVecF *dir1, HuVecF *pos2, HuVecF *dir2, f32 *t1, f32 *t2)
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

s32 fn_1_E10(HuVecF *pos1, HuVecF *vel1, f32 radius1, HuVecF *pos2, HuVecF *vel2, f32 radius2, f32 *t)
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
