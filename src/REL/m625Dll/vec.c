#include "REL/m625Dll/m625.h"

s32 fn_1_13318(HuVecF pos1, f32 radius1, HuVecF pos2, f32 radius2)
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

s32 fn_1_133A4(HuVecF pos, HuVecF *vel, f32 radius, HuVecF planePos, HuVecF normal, f32 rate)
{
    HuVecF diff;
    HuVecF work;
    HuVecF hitPos;
    f32 dot;
    f32 t;

    planePos.z = normal.z = 0.0f;
    PSVECSubtract(&pos, &planePos, &diff);
    dot = PSVECDotProduct(&normal, &diff);
    if (dot <= 0.0f) {
        return 0;
    }
    dot = PSVECDotProduct(&normal, vel);
    if (dot >= 0.0f) {
        return 0;
    }
    work = normal;
    PSVECScale(&work, &work, radius);
    PSVECAdd(&work, &planePos, &work);
    PSVECSubtract(&pos, &work, &diff);
    t = PSVECDotProduct(&normal, &diff);
    t = -t / dot;
    (-0.0001f <= t && t <= 0.0f) ? (t = 0.0f) : 0.0f;
    (1.0001f >= t && t >= 1.0f) ? (t = 1.0f) : 0.0f;
    if (0.0f <= t && t <= 1.0f) {
        hitPos = *vel;
        PSVECScale(&hitPos, &hitPos, t);
        PSVECAdd(&hitPos, &pos, &hitPos);
        work = normal;
        PSVECScale(&work, &work, radius);
        PSVECSubtract(&hitPos, &work, &hitPos);
        (rate < 0.0f) ? (rate = 0.0f) : 0.0f;
        (rate > 1.0f) ? (rate = 1.0f) : 0.0f;
        rate = 1.0f - rate;
        work = *vel;
        PSVECScale(&work, &work, 1.0f - t);
        PSVECScale(vel, vel, t);
        dot = PSVECDotProduct(&work, &normal);
        diff = normal;
        PSVECScale(&diff, &diff, dot);
        PSVECSubtract(&work, &diff, &work);
        PSVECScale(&work, &work, rate);
        PSVECAdd(vel, &work, vel);
        return 1;
    }
    return 0;
}

s32 fn_1_137DC(HuVecF pos1, HuVecF prev1, HuVecF *vel1, f32 radius1, f32 height1, HuVecF pos2, HuVecF prev2, HuVecF *vel2, f32 radius2, f32 height2)
{
    HuVecF diff;
    HuVecF next2;

    radius1 = 0.86f * (height1 / 2.0f);
    radius2 = 0.86f * (height2 / 2.0f);
    PSVECAdd(&pos1, (HuVecF *)&vel1, &diff);
    PSVECAdd(&pos2, (HuVecF *)&vel2, &next2);
    if (pos1.x == pos2.x) {
        pos1.x += 0.01f;
    }
    if (pos1.y == pos2.y) {
        pos1.y += 0.01f;
    }
    if (fn_1_13318(pos1, radius1, pos2, radius2)) {
        PSVECSubtract(&pos1, &pos2, &diff);
        if (diff.x < -0.01f || 0.01f < diff.x || diff.y < -0.01f || 0.01f < diff.y) {
            PSVECNormalize(&diff, &diff);
        } else {
            diff.x = diff.y = diff.z = 0.0f;
        }
        height1 = PSVECDotProduct(&diff, vel1);
        PSVECScale(&diff, &diff, height1);
        PSVECSubtract(vel1, &diff, vel1);
        if (height1 >= 0.0f) {
            PSVECAdd(vel1, &diff, vel1);
        }
        return 1;
    }
    return 0;
}

s32 fn_1_13AA8(f32 top, f32 bottom, f32 left, f32 right, HuVecF pos)
{
    if (left < pos.x && pos.x < right && bottom < pos.y && pos.y < top) {
        return 1;
    }
    return 0;
}
