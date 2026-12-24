#include "REL/m613Dll/m613.h"
#include "math.h"
#include "string.h"

s16 lbl_1_bss_0;
s32 lbl_1_bss_4;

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

s32 fn_1_8C(HuVecF *pos, HuVecF *vel, f32 radius1, HuVecF *center, f32 radius2, f32 rate)
{
    HuVecF dir;
    f32 dot;

    if (pos->x == center->x) {
        pos->x += 0.001f;
    }
    if (pos->z == center->z) {
        pos->z += 0.001f;
    }
    if (fn_1_0(*pos, radius1, *center, radius2)) {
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

s32 fn_1_28C(HuVecF pos1, HuVecF *vel1, f32 radius1, HuVecF pos2, HuVecF *vel2, f32 radius2)
{
    HuVecF work;
    HuVecF move1;
    HuVecF move2;
    HuVecF dir;
    f32 t;
    f32 mag;
    f32 rate;

    if (!fn_1_E8C(&pos1, vel1, radius1, &pos2, vel2, radius2, &t)) {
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
    rate = 0.5f;
    move1 = *vel1;
    PSVECScale(vel1, vel1, t);
    PSVECScale(&move1, &move1, 1.0f - t);
    PSVECAdd(&pos1, vel1, &pos1);
    move2 = *vel2;
    PSVECScale(vel2, vel2, t);
    PSVECScale(&move2, &move2, 1.0f - t);
    PSVECAdd(&pos2, vel2, &pos2);
    PSVECSubtract(&pos1, &pos2, &dir);
    fn_1_10C5C(&dir, &dir);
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

s32 fn_1_70C(HuVecF pos1, f32 angle, f32 radius1, HuVecF vel1, HuVecF pos2, f32 radius2, HuVecF *vel2)
{
    HuVecF work;
    HuVecF dir;
    f32 t;
    f32 mag;

    if (!fn_1_E8C(&pos1, &vel1, radius1, &pos2, vel2, radius2, &t)) {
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
    {
        HuVecF axisZ = { 0.0f, 0.0f, 1.0f };
        HuVecF axisX = { 1.0f, 0.0f, 0.0f };
        HuVecF hit1;
        HuVecF hit2;
        HuVecF move;
        f32 dotX;
        f32 rate = lbl_1_bss_0;

        PSVECScale(&vel1, &vel1, t);
        PSVECAdd(&pos1, &vel1, &hit1);
        move = *vel2;
        PSVECScale(vel2, vel2, t);
        PSVECScale(&move, &move, 1.0f - t);
        PSVECAdd(&pos2, vel2, &hit2);
        PSVECSubtract(&hit2, &hit1, &dir);
        fn_1_10C5C(&dir, &dir);
        fn_1_1138(0.0f, 45.0f + angle, 0.0f, axisZ, &axisZ);
        fn_1_1138(0.0f, 45.0f + angle, 0.0f, axisX, &axisX);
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
        fn_1_1138(0.0f, angle, 0.0f, dir, &dir);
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

s32 fn_1_E8C(HuVecF *pos1, HuVecF *vel1, f32 radius1, HuVecF *pos2, HuVecF *vel2, f32 radius2, f32 *t)
{
    HuVecF pos;
    HuVecF vel;
    f32 a;
    f32 b;
    f32 c;
    f32 d;

    PSVECSubtract((HuVecF *)&pos1, (HuVecF *)&pos2, &pos);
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

M613LIGHT lbl_1_data_0[2] = {
    { 0, { 0.0f, 3000.0f, 3000.0f }, { 0.0f, -1.0f, -1.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } },
    { 0, { 0.0f, 3000.0f, 3000.0f }, { 0.0f, -1.0f, -1.0f }, { 0x40, 0x40, 0x40, 0x40 } },
};
s32 lbl_1_bss_8;
M613POINT *lbl_1_bss_C;
HSF_BITMAP *lbl_1_bss_10;
HSF_BITMAP *lbl_1_bss_14;
HSF_BITMAP *lbl_1_bss_18;
M613STAGE lbl_1_bss_1C;

void fn_1_11F8(void)
{
    s16 mgTime = GWMgTimeGet();
    HSF_DATA *hsf;
    HSF_BITMAP *bitmap;
    s16 i;
    s16 j;
    s32 count;

    if (mgTime == 0) {
        lbl_1_data_0[0].lightId = Hu3DGLightCreateV(&lbl_1_data_0[0].pos, &lbl_1_data_0[0].dir, &lbl_1_data_0[0].color);
        Hu3DGLightStaticSet(lbl_1_data_0[0].lightId, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_data_0[0].lightId);
        lbl_1_data_0[1].lightId = lbl_1_data_0[0].lightId;
    }
    else {
        lbl_1_data_0[1].lightId = Hu3DGLightCreateV(&lbl_1_data_0[1].pos, &lbl_1_data_0[1].dir, &lbl_1_data_0[1].color);
        Hu3DGLightStaticSet(lbl_1_data_0[1].lightId, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_data_0[1].lightId);
        lbl_1_data_0[0].lightId = lbl_1_data_0[1].lightId;
    }
    if (mgTime == 0) {
        lbl_1_bss_1C.mdlId[1] = Hu3DModelCreateData(M613_FILE(0));
        lbl_1_bss_1C.mdlId[0] = Hu3DModelCreateData(M613_FILE(2));
        lbl_1_bss_1C.mdlId[2] = Hu3DModelCreateData(M613_FILE(4));
    }
    else {
        lbl_1_bss_1C.mdlId[1] = Hu3DModelCreateData(M613_FILE(1));
        lbl_1_bss_1C.mdlId[0] = Hu3DModelCreateData(M613_FILE(3));
        lbl_1_bss_1C.mdlId[2] = Hu3DModelCreateData(M613_FILE(5));
    }
    Hu3DModelAttrSet(lbl_1_bss_1C.mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1C.mdlId[1], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1C.mdlId[2], HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_1C.mdlId[0], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_1C.mdlId[1], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_1C.mdlId[2], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_1C.mdlId[0], 0);
    Hu3DModelLayerSet(lbl_1_bss_1C.mdlId[1], 2);
    Hu3DModelLayerSet(lbl_1_bss_1C.mdlId[2], 4);
    lbl_1_bss_1C.flushNo = 0;
    Hu3DModelShadowMapSet(lbl_1_bss_1C.mdlId[0]);
    count = 655;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            lbl_1_bss_1C.cell[i][j] = count;
        }
    }
    lbl_1_bss_18 = NULL;
    lbl_1_bss_14 = NULL;
    lbl_1_bss_10 = NULL;
    hsf = Hu3DData[lbl_1_bss_1C.mdlId[1]].hsf;
    for (i = 0; i < hsf->attributeNum; i++) {
        bitmap = hsf->attribute[i].bitmap;
        if (mgTime == 0) {
            if (strcmp(bitmap->name, "m613glass") == 0 && !lbl_1_bss_18) {
                lbl_1_bss_18 = bitmap;
            }
            else if (strcmp(bitmap->name, "m613glassG") == 0 && !lbl_1_bss_14) {
                lbl_1_bss_14 = bitmap;
            }
            else if (strcmp(bitmap->name, "m613wm") == 0 && !lbl_1_bss_10) {
                lbl_1_bss_10 = bitmap;
            }
        }
        else {
            if (strcmp(bitmap->name, "m613Nglass") == 0 && !lbl_1_bss_18) {
                lbl_1_bss_18 = bitmap;
            }
            else if (strcmp(bitmap->name, "m613NglassG") == 0 && !lbl_1_bss_14) {
                lbl_1_bss_14 = bitmap;
            }
            else if (strcmp(bitmap->name, "m613wm") == 0 && !lbl_1_bss_10) {
                lbl_1_bss_10 = bitmap;
            }
        }
    }
    fn_1_3948();
    for (i = 0, j = 0; i < 256; i++) {
        fn_1_3578(lbl_1_bss_18, i, j, 0);
        fn_1_3578(lbl_1_bss_14, i, j, 0);
        fn_1_3578(lbl_1_bss_10, i, j, 0);
    }
    for (i = 0, j = 255; i < 256; i++) {
        fn_1_3578(lbl_1_bss_18, i, j, 0);
        fn_1_3578(lbl_1_bss_14, i, j, 0);
        fn_1_3578(lbl_1_bss_10, i, j, 0);
    }
    for (i = 0, j = 0; j < 256; j++) {
        fn_1_3578(lbl_1_bss_18, i, j, 0);
        fn_1_3578(lbl_1_bss_14, i, j, 0);
        fn_1_3578(lbl_1_bss_10, i, j, 0);
    }
    for (i = 255, j = 0; j < 256; j++) {
        fn_1_3578(lbl_1_bss_18, i, j, 0);
        fn_1_3578(lbl_1_bss_14, i, j, 0);
        fn_1_3578(lbl_1_bss_10, i, j, 0);
    }
}

void fn_1_18FC(void)
{
    if ((lbl_1_bss_1C.flushNo & 3) == 1) {
        DCStoreRangeNoSync(lbl_1_bss_18->data, lbl_1_bss_18->sizeX * lbl_1_bss_18->sizeY * lbl_1_bss_18->pixSize / 8);
    }
    if ((lbl_1_bss_1C.flushNo & 3) == 2) {
        DCStoreRangeNoSync(lbl_1_bss_14->data, lbl_1_bss_14->sizeX * lbl_1_bss_14->sizeY * lbl_1_bss_14->pixSize / 8);
    }
    if ((lbl_1_bss_1C.flushNo & 3) == 3) {
        DCStoreRangeNoSync(lbl_1_bss_10->data, lbl_1_bss_10->sizeX * lbl_1_bss_10->sizeY * lbl_1_bss_10->pixSize / 4 / 2);
    }
    lbl_1_bss_1C.flushNo++;
}

void fn_1_1A7C(void)
{
    s16 mgTime = GWMgTimeGet();

    Hu3DModelAttrSet(lbl_1_bss_1C.mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1C.mdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1C.mdlId[1], HU3D_ATTR_DISPOFF);
    if (mgTime == 0) {
        lbl_1_bss_1C.mdlId[3] = Hu3DModelCreateData(M613_FILE(6));
        lbl_1_bss_1C.mdlId[4] = Hu3DModelCreateData(M613_FILE(8));
    }
    else {
        lbl_1_bss_1C.mdlId[3] = Hu3DModelCreateData(M613_FILE(7));
        lbl_1_bss_1C.mdlId[4] = Hu3DModelCreateData(M613_FILE(9));
    }
    Hu3DModelAttrSet(lbl_1_bss_1C.mdlId[3], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1C.mdlId[4], HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_1C.mdlId[3], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_1C.mdlId[4], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_1C.mdlId[3], 0);
    Hu3DModelLayerSet(lbl_1_bss_1C.mdlId[4], 2);
    Hu3DModelShadowMapSet(lbl_1_bss_1C.mdlId[3]);
}

void fn_1_1C24(s16 x, s16 y)
{
    s16 row;
    s16 col;

    if (y >= 0 && y < 256 && x >= 0 && x < 256) {
        x = 255 - x;
        row = x / 25.6f;
        col = y / 25.6f;
        lbl_1_bss_1C.cell[row][col]--;
        if (lbl_1_bss_1C.cell[row][col] < 0) {
            lbl_1_bss_1C.cell[row][col] = 0;
        }
    }
}

s16 fn_1_1D7C(void)
{
    return 10;
}

s16 fn_1_1D84(void)
{
    return 10;
}

s16 fn_1_1D8C(f32 z)
{
    f32 scale = 3.90625f;
    f32 max = 500.0f;

    if (z > max) {
        z = max;
    }
    if (z < -max) {
        z = -max;
    }
    z *= -1.0f;
    z = 128.0f + z / scale;
    z = 255 - (s16)z;
    z /= 25.6f;
    return z;
}

s16 fn_1_1E64(f32 x)
{
    f32 scale = 3.90625f;
    f32 max = 500.0f;

    if (x > max) {
        x = max;
    }
    if (x < -max) {
        x = -max;
    }
    x = 128.0f + x / scale;
    x /= 25.6f;
    return x;
}

s16 fn_1_1EF4(s16 row, s16 col)
{
    if (col >= 0 && col < 10 && row >= 0 && row < 10) {
        return lbl_1_bss_1C.cell[row][col];
    }
    return 0;
}

void fn_1_1F54(s16 row, s16 col, HuVecF *pos)
{
    f32 scaleX = 3.90625f;
    f32 scaleZ = 3.90625f;

    pos->x = pos->y = pos->z = 0.0f;
    pos->x = 25.6f * col;
    pos->x = pos->x - 128.0f;
    pos->x = pos->x * scaleX;
    pos->z = 25.6f * row;
    pos->z = 255.0f - pos->z;
    pos->z = pos->z - 128.0f;
    pos->z = pos->z * scaleZ;
    pos->z *= -1.0f;
    pos->x += 12.8f;
    pos->z += 12.8f;
}

s32 fn_1_20D0(HuVecF *pos1, HuVecF *pos2, HuVecF *pos3, HuVecF *pos4)
{
    s32 result = 0;
    f32 scaleX = 3.90625f;
    f32 scaleZ = 3.90625f;
    HuVecF pos[4];
    HuVecF uv[4];
    s16 i;

    pos[0] = *pos1;
    pos[1] = *pos2;
    pos[2] = *pos3;
    pos[3] = *pos4;
    for (i = 0; i < 4; i++) {
        pos[i].z *= -1.0f;
        uv[i].x = 128.0f + pos[i].x / scaleX;
        uv[i].z = 128.0f + pos[i].z / scaleZ;
    }
    fn_1_2434(lbl_1_bss_18, uv[0].x, uv[0].z, uv[1].x, uv[1].z, uv[2].x, uv[2].z, uv[3].x, uv[3].z, 0);
    result = fn_1_2434(lbl_1_bss_14, uv[0].x, uv[0].z, uv[1].x, uv[1].z, uv[2].x, uv[2].z, uv[3].x, uv[3].z, 0);
    fn_1_2434(lbl_1_bss_10, uv[0].x, uv[0].z, uv[1].x, uv[1].z, uv[2].x, uv[2].z, uv[3].x, uv[3].z, 1);
    return result;
}

#define DRAW_LINE(xa, ya, xb, yb)                                                                          \
    i = 0;                                                                                                 \
    pos.x = xa;                                                                                            \
    pos.y = ya;                                                                                            \
    pos.z = 0.0f;                                                                                          \
    dir.x = xb - xa;                                                                                       \
    dir.y = yb - ya;                                                                                       \
    dir.z = 0.0f;                                                                                          \
    fn_1_10C5C(&dir, &dir);                                                                                \
    while (xb - 1 > (s32)pos.x || (s32)pos.x > xb + 1 || yb - 1 > (s32)pos.y || (s32)pos.y > yb + 1) {     \
        dot = pos;                                                                                           \
        if (dot.x < 0.0f) {                                                                                \
            dot.x = 0.0f;                                                                                  \
        }                                                                                                  \
        if (dot.x >= w) {                                                                                  \
            dot.x = w - 1;                                                                                 \
        }                                                                                                  \
        if (dot.y < 0.0f) {                                                                                \
            dot.y = 0.0f;                                                                                  \
        }                                                                                                  \
        if (dot.y >= h) {                                                                                  \
            dot.y = h - 1;                                                                                 \
        }                                                                                                  \
        fn_1_3998(dot.x, dot.y);                                                                           \
        if (fn_1_3578(bitmap, dot.x, dot.y, mode)) {                                                       \
            result++;                                                                                      \
        }                                                                                                  \
        i++;                                                                                               \
        pos.x = xa + dir.x * i;                                                                            \
        pos.y = ya + dir.y * i;                                                                            \
        pos.z = 0.0f;                                                                                      \
    }                                                                                                      \
    fn_1_3998(dot.x, dot.y);                                                                               \
    if (fn_1_3578(bitmap, dot.x, dot.y, mode)) {                                                           \
        result++;                                                                                          \
    }

s32 fn_1_2434(HSF_BITMAP *bitmap, s16 x1, s16 y1, s16 x2, s16 y2, s16 x3, s16 y3, s16 x4, s16 y4, s16 mode)
{
    HuVecF dir;
    HuVecF pos;
    HuVecF dot;
    s32 i;
    s32 result = 0;
    s16 w = bitmap->sizeX;
    s16 h = bitmap->sizeY;

    fn_1_3984();
    DRAW_LINE(x1, y1, x2, y2)
    DRAW_LINE(x2, y2, x3, y3)
    DRAW_LINE(x3, y3, x4, y4)
    DRAW_LINE(x4, y4, x1, y1)
    i = fn_1_3894(bitmap, mode);
    result += i;
    fn_1_3984();
    return result;
}

s32 fn_1_3578(HSF_BITMAP *bitmap, s16 x, s16 y, s16 mode)
{
    s32 w = bitmap->sizeX;
    s32 h = bitmap->sizeY;
    u8 *data = bitmap->data;
    s32 ofs;
    s32 block;

    if (x >= 0 && x < w && y >= 0 && y < h) {
        if (mode == 0) {
            block = (x >> 2) + (y >> 2) * (w >> 2);
            ofs = ((y & 3) << 2) + (x & 3);
            ofs = (block << 4) + ofs;
            ofs *= 2;
            if (data[ofs] == 0) {
                data[ofs] = 0;
                data[ofs + 1] = 0;
            }
            else {
                data[ofs] = 0;
                data[ofs + 1] = 0;
                if (bitmap == lbl_1_bss_14) {
                    fn_1_1C24(y, x);
                }
                return 1;
            }
        }
        if (mode == 1) {
            block = (x >> 3) + (y >> 3) * (w >> 3);
            ofs = ((y & 7) << 3) + (x & 7);
            ofs = (block << 6) + ofs;
            block = ofs >> 1;
            if (ofs & 1) {
                if ((data[block] & 0xF) == 0) {
                    data[block] = data[block] & 0xF0;
                }
                else {
                    data[block] = data[block] & 0xF0;
                    return 1;
                }
            }
            else {
                if ((data[block] & 0xF0) == 0) {
                    data[block] = data[block] & 0xF;
                }
                else {
                    data[block] = data[block] & 0xF;
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 fn_1_3894(HSF_BITMAP *bitmap, s16 mode)
{
    s32 result = 0;
    s16 minY = fn_1_3A10();
    s16 maxY = fn_1_3A9C();
    s16 minX;
    s16 maxX;
    s32 i;
    s32 j;

    for (i = minY; i <= maxY; i++) {
        minX = fn_1_3B28(i);
        maxX = fn_1_3BD4(i);
        for (j = minX; j <= maxX; j++) {
            if (fn_1_3578(bitmap, j, i, mode)) {
                result++;
            }
        }
    }
    return result;
}

void fn_1_3948(void)
{
    lbl_1_bss_C = HuMemDirectMallocNum(HEAP_HEAP, 300 * sizeof(M613POINT), HU_MEMNUM_OVL);
    fn_1_3984();
}

void fn_1_3984(void)
{
    lbl_1_bss_8 = 0;
}

void fn_1_3998(s16 x, s16 y)
{
    if (lbl_1_bss_C) {
        lbl_1_bss_C[lbl_1_bss_8].x = x;
        lbl_1_bss_C[lbl_1_bss_8].y = y;
        lbl_1_bss_8++;
    }
}

s16 fn_1_3A10(void)
{
    s16 min = 2500;
    s16 i;

    for (i = 0; i < lbl_1_bss_8; i++) {
        if (min > lbl_1_bss_C[i].y) {
            min = lbl_1_bss_C[i].y;
        }
    }
    return min;
}

s16 fn_1_3A9C(void)
{
    s16 max = -1;
    s16 i;

    for (i = 0; i < lbl_1_bss_8; i++) {
        if (max < lbl_1_bss_C[i].y) {
            max = lbl_1_bss_C[i].y;
        }
    }
    return max;
}

s16 fn_1_3B28(s16 y)
{
    s16 min = 2500;
    s16 i;

    for (i = 0; i < lbl_1_bss_8; i++) {
        if (min > lbl_1_bss_C[i].x && y == lbl_1_bss_C[i].y) {
            min = lbl_1_bss_C[i].x;
        }
    }
    return min;
}

s16 fn_1_3BD4(s16 y)
{
    s16 max = -1;
    s16 i;

    for (i = 0; i < lbl_1_bss_8; i++) {
        if (max < lbl_1_bss_C[i].x && y == lbl_1_bss_C[i].y) {
            max = lbl_1_bss_C[i].x;
        }
    }
    return max;
}

s32 lbl_1_data_78[5] = { 0x930000, 0x930037, 0x930021, 0x930027, 0x930028 };
HuVecF lbl_1_data_8C[4] = {
    { -600.0f, 0.0f, -449.0f },
    { 600.0f, 0.0f, -449.0f },
    { -600.0f, 0.0f, 449.0f },
    { 600.0f, 0.0f, 449.0f },
};
HuVecF lbl_1_data_BC[4] = {
    { -300.0f, -16.0f, -100.0f },
    { -100.0f, -16.0f, -100.0f },
    { 100.0f, -16.0f, -100.0f },
    { 300.0f, -16.0f, -100.0f },
};
f32 lbl_1_data_EC[4] = { 90.0f, 270.0f, 90.0f, 270.0f };
M613MOTION lbl_1_data_FC[6] = {
    { 0, 8.0f, HU3D_MOTATTR_LOOP },
    { 1, 8.0f, HU3D_MOTATTR_LOOP },
    { 2, 8.0f, HU3D_MOTATTR_LOOP },
    { 2, 8.0f, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV },
    { 3, 8.0f, HU3D_MOTATTR_LOOP },
    { 4, 8.0f, HU3D_MOTATTR_LOOP },
};
s16 lbl_1_bss_F8;
s32 lbl_1_bss_FC[4];
s32 lbl_1_bss_10C[4];
M613PLAYER lbl_1_bss_11C[4];

void fn_1_3C80(s16 playerNo, s16 motNo)
{
    s16 no;

    if (playerNo < 0 || playerNo >= 4 || motNo < 0 || motNo >= 6) {
        return;
    }
    if (motNo != lbl_1_bss_11C[playerNo].motNo) {
        no = lbl_1_data_FC[motNo].motNo;
        if (no != -1) {
            if (lbl_1_data_FC[motNo].shiftTime <= 1.0f) {
                CharMotionSet(lbl_1_bss_11C[playerNo].charNo, lbl_1_bss_11C[playerNo].motId[no]);
                Hu3DModelAttrReset(lbl_1_bss_11C[playerNo].modelId, Hu3DModelMotionAttrGet(lbl_1_bss_11C[playerNo].modelId));
                CharModelAttrSet(lbl_1_bss_11C[playerNo].charNo, lbl_1_data_FC[motNo].attr);
            }
            else {
                CharMotionShiftSet(lbl_1_bss_11C[playerNo].charNo, lbl_1_bss_11C[playerNo].motId[no], 0.0f, lbl_1_data_FC[motNo].shiftTime, lbl_1_data_FC[motNo].attr);
            }
        }
        lbl_1_bss_11C[playerNo].motNo = motNo;
    }
}

void fn_1_3EB0(s16 playerNo)
{
    HuVecF pos;
    Mtx rot;
    Mtx temp;

    PSMTXRotRad(rot, 'x', MTXDegToRad(lbl_1_bss_11C[playerNo].rot.x));
    PSMTXRotRad(temp, 'y', MTXDegToRad(lbl_1_bss_11C[playerNo].rot.y));
    PSMTXConcat(temp, rot, rot);
    PSMTXRotRad(temp, 'z', MTXDegToRad(lbl_1_bss_11C[playerNo].rot.z));
    PSMTXConcat(temp, rot, rot);
    PSMTXMultVecSR(rot, &lbl_1_bss_11C[playerNo].hookPos, &pos);
    PSVECAdd(&lbl_1_bss_11C[playerNo].pos, &pos, &pos);
    Hu3DModelPosSetV(lbl_1_bss_11C[playerNo].modelId, &pos);
}

void fn_1_3FFC(f32 rotX, f32 rotY, f32 rotZ, HuVecF src, HuVecF *dst)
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

void fn_1_40BC(HuVecF *pos1, HuVecF *pos2, HuVecF *unused, HuVecF *pos3, HuVecF *out)
{
    HuVecF dir1;
    HuVecF dir2;
    f32 rate1;
    f32 rate2;

    out->x = out->y = out->z = 0.0f;
    PSVECSubtract(pos2, pos1, &dir1);
    PSVECSubtract(pos3, pos1, &dir2);
    rate1 = frandmod(10) / 10.0f;
    rate2 = frandmod(10) / 10.0f;
    PSVECScale(&dir1, &dir1, rate1);
    PSVECScale(&dir2, &dir2, rate2);
    PSVECAdd(pos1, &dir1, pos1);
    PSVECAdd(pos1, &dir2, out);
}

void fn_1_4208(void)
{
    s16 mgTime = GWMgTimeGet();
    s32 i;
    s32 j;
    HuVecF hookPos;
    Mtx mtx;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_FC[i] = -1;
        lbl_1_bss_11C[i].playerNo = i;
        lbl_1_bss_11C[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_11C[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_11C[i].grpNo = GwPlayerConf[i].grpNo;
        lbl_1_bss_11C[i].type = GwPlayerConf[i].type;
        lbl_1_bss_11C[i].comDif = GwPlayerConf[i].comDif;
        lbl_1_bss_11C[i].aliveF = 1;
        lbl_1_bss_11C[i].state = 7;
        lbl_1_bss_11C[i].unk2C = 0;
        lbl_1_bss_11C[i].unk30 = 0;
        lbl_1_bss_11C[i].unk5C = 0;
        lbl_1_bss_11C[i].vel.x = lbl_1_bss_11C[i].vel.y = lbl_1_bss_11C[i].vel.z = 0.0f;
        lbl_1_bss_11C[i].accel.x = lbl_1_bss_11C[i].accel.y = lbl_1_bss_11C[i].accel.z = 0.0f;
        lbl_1_bss_11C[i].unk34 = 0;
        lbl_1_bss_11C[i].modelId = CharModelCreate(lbl_1_bss_11C[i].charNo, 4);
        for (j = 0; j < 5; j++) {
            lbl_1_bss_11C[i].motId[j] = CharMotionCreate(lbl_1_bss_11C[i].charNo, lbl_1_data_78[j]);
        }
        CharMotionDataClose(lbl_1_bss_11C[i].charNo);
        lbl_1_bss_11C[i].motNo = 1;
        CharMotionSet(lbl_1_bss_11C[i].charNo, lbl_1_bss_11C[i].motId[1]);
        CharModelAttrSet(lbl_1_bss_11C[i].charNo, HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_11C[i].modelId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_11C[i].modelId, 1);
        Hu3DModelShadowSet(lbl_1_bss_11C[i].modelId);
        lbl_1_bss_11C[i].radius = 50.0f;
        lbl_1_bss_11C[i].height = CharModelHeightGet(lbl_1_bss_11C[i].charNo);
        if (mgTime == 0) {
            lbl_1_bss_11C[i].cartMdlId = Hu3DModelCreateData(M613_FILE(10));
            lbl_1_bss_11C[i].cartMdlId2 = Hu3DModelCreateData(M613_FILE(11));
        }
        else {
            lbl_1_bss_11C[i].cartMdlId = Hu3DModelCreateData(M613_FILE(10));
            lbl_1_bss_11C[i].cartMdlId2 = Hu3DModelCreateData(M613_FILE(12));
        }
        Hu3DModelAttrSet(lbl_1_bss_11C[i].cartMdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(lbl_1_bss_11C[i].cartMdlId2, HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_11C[i].cartMdlId, HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_11C[i].cartMdlId2, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_11C[i].cartMdlId, 1);
        Hu3DModelLayerSet(lbl_1_bss_11C[i].cartMdlId2, 1);
        Hu3DModelShadowSet(lbl_1_bss_11C[i].cartMdlId);
        lbl_1_bss_11C[i].unk7C = 65.0f;
        Hu3DMotionCalc(lbl_1_bss_11C[i].modelId);
        Hu3DMotionCalc(lbl_1_bss_11C[i].cartMdlId);
        Hu3DModelObjPosGet(lbl_1_bss_11C[i].cartMdlId, "m613_kari-a", &lbl_1_bss_11C[i].bladePosA);
        Hu3DModelObjPosGet(lbl_1_bss_11C[i].cartMdlId, "m613_kari-b", &lbl_1_bss_11C[i].bladePosB);
        Hu3DModelObjPosGet(lbl_1_bss_11C[i].cartMdlId, "m613_kari-itemhook-r", &hookPos);
        lbl_1_bss_11C[i].pos = lbl_1_data_8C[i];
        lbl_1_bss_11C[i].rot.x = lbl_1_bss_11C[i].rot.z = 0.0f;
        lbl_1_bss_11C[i].rot.y = lbl_1_data_EC[i];
        Hu3DModelPosSetV(lbl_1_bss_11C[i].cartMdlId, &lbl_1_bss_11C[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].cartMdlId, &lbl_1_bss_11C[i].rot);
        Hu3DModelPosSetV(lbl_1_bss_11C[i].cartMdlId2, &lbl_1_bss_11C[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].cartMdlId2, &lbl_1_bss_11C[i].rot);
        Hu3DModelObjPosGet(lbl_1_bss_11C[i].modelId, CharModelItemHookGet(lbl_1_bss_11C[i].charNo, 4, 0), &lbl_1_bss_11C[i].hookPos);
        hookPos.x = hookPos.y = lbl_1_bss_11C[i].hookPos.x = lbl_1_bss_11C[i].hookPos.y = 0.0f;
        if (lbl_1_bss_11C[i].hookPos.z > 0.0f) {
            lbl_1_bss_11C[i].hookPos.z *= -1.0f;
        }
        lbl_1_bss_11C[i].hookPos.z += hookPos.z;
        fn_1_3EB0(i);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].modelId, &lbl_1_bss_11C[i].rot);
        lbl_1_bss_11C[i].stkX = lbl_1_bss_11C[i].stkY = 0;
        lbl_1_bss_11C[i].btn = lbl_1_bss_11C[i].btnDown = 0;
        lbl_1_bss_11C[i].unk9E = 0;
    }
    CharEffectLayerSet(3);
    if (mgTime == 0) {
        HuVecF pos;
        HuVecF dir;
        GXColor color;
        s16 lightId;

        pos.x = 0.0f;
        pos.y = 3000.0f;
        pos.z = 0.0f;
        dir.x = 0.0f;
        dir.y = -1.0f;
        dir.z = 0.0f;
        color.r = color.g = color.b = color.a = 0xFF;
        lightId = CharLightCreateV(&pos, &dir, &color);
    }
    fn_1_DAE8();
}

s32 fn_1_4D38(s16 frameNo)
{
    s16 i;
    s16 unused;
    f32 pan;

    for (i = 0, unused = 0; i < 4; i++) {
        switch (lbl_1_bss_11C[i].state) {
            case 7:
                if (frameNo == 0 && i == 0) {
                    lbl_1_bss_10C[0] = HuAudFXPlay(0x6A7);
                    lbl_1_bss_10C[1] = HuAudFXPlay(0x6A8);
                    lbl_1_bss_10C[2] = HuAudFXPlay(0x6A9);
                    lbl_1_bss_10C[3] = HuAudFXPlay(0x6AA);
                }
                if (frameNo >= 45) {
                    lbl_1_bss_11C[i].state = 8;
                }
                break;
            case 8:
                lbl_1_bss_11C[i].btn = PAD_BUTTON_A;
                if (frameNo >= 120) {
                    lbl_1_bss_11C[i].state = 9;
                }
                break;
            case 9:
                lbl_1_bss_11C[i].btn = PAD_BUTTON_A;
                if (frameNo >= 140) {
                    lbl_1_bss_11C[i].state = 10;
                }
                break;
            case 10:
                lbl_1_bss_11C[i].btn = PAD_BUTTON_A;
                if (frameNo >= 155) {
                    lbl_1_bss_11C[i].state = 11;
                }
                break;
            case 11:
            default:
                lbl_1_bss_11C[i].state = 11;
                break;
        }
        pan = 1000.0f;
        pan = (lbl_1_bss_11C[i].pos.x - -500.0f) / pan;
        pan = 32.0f + 64.0f * pan;
        HuAudFXPanning(lbl_1_bss_10C[i], pan);
    }
    fn_1_5178();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state != 11) {
            break;
        }
    }
    if (i >= 4) {
        return 1;
    }
    return 0;
}

void fn_1_5038(void)
{
    fn_1_5178();
}

void fn_1_5058(void)
{
    s16 i;
    f32 pan;

    fn_1_D61C();
    fn_1_DD54();
    fn_1_5178();
    for (i = 0; i < 4; i++) {
        pan = 1000.0f;
        pan = (lbl_1_bss_11C[i].pos.x - -500.0f) / pan;
        pan = 32.0f + 64.0f * pan;
        HuAudFXPanning(lbl_1_bss_10C[i], pan);
        if (lbl_1_bss_FC[i] >= 0) {
            HuAudFXPanning(lbl_1_bss_FC[i], pan);
        }
    }
}

void fn_1_5178(void)
{
    s16 soundF[4][2];
    HuVecF pos1;
    HuVecF hook1;
    HuVecF vel1;
    HuVecF pos2;
    HuVecF hook2;
    HuVecF vel2;
    HuVecF diff;
    HuVecF dir;
    s16 hitF[4];
    f32 cartR1;
    f32 charR1;
    f32 cartR2;
    f32 charR2;
    f32 work;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        fn_1_9C7C(i);
        hitF[i] = 0;
        soundF[i][0] = soundF[i][1] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y + lbl_1_bss_11C[i].accel.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    lbl_1_bss_0 = 0;
                    if (fn_1_70C(pos1, lbl_1_bss_11C[i].rot.y, cartR1, vel1, pos2, cartR2, &vel2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        fn_1_DBDC(i);
                        fn_1_DBDC(j);
                        hitF[i] = hitF[j] = 1;
                        soundF[i][0] = soundF[j][0] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    lbl_1_bss_0 = 0;
                    if (fn_1_28C(pos1, &vel1, cartR1, hook2, &vel2, charR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        fn_1_DBDC(i);
                        hitF[i] = hitF[j] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_28C(hook1, &vel1, charR1, pos2, &vel2, cartR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        fn_1_DBDC(j);
                        hitF[i] = hitF[j] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_28C(hook1, &vel1, charR1, hook2, &vel2, charR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                    }
                }
            }
        }
    }
    for (i = 3; i >= 0; i--) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y + lbl_1_bss_11C[i].accel.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i; j >= 0; j--) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    lbl_1_bss_0 = 0;
                    if (fn_1_70C(pos1, lbl_1_bss_11C[i].rot.y, cartR1, vel1, pos2, cartR2, &vel2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        hitF[i] = hitF[j] = 1;
                        soundF[i][0] = soundF[j][0] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    lbl_1_bss_0 = 0;
                    if (fn_1_28C(pos1, &vel1, cartR1, hook2, &vel2, charR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        hitF[i] = hitF[j] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_28C(hook1, &vel1, charR1, pos2, &vel2, cartR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        hitF[i] = hitF[j] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_28C(hook1, &vel1, charR1, hook2, &vel2, charR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                    }
                }
            }
        }
    }
    lbl_1_bss_0 = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            PSVECAdd(&pos1, &vel1, &pos1);
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y + lbl_1_bss_11C[i].accel.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i + 1; j < 4; j++) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    PSVECAdd(&pos2, &vel2, &pos2);
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, hook2, charR2)) {
                        lbl_1_bss_11C[j].accel.y = 0.0f;
                        hitF[i] = hitF[j] = 0;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    PSVECAdd(&pos2, &vel2, &pos2);
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, hook2, charR2)) {
                        lbl_1_bss_11C[j].accel.y = 0.0f;
                    }
                }
            }
        }
    }
    for (i = 3; i >= 0; i--) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            PSVECAdd(&pos1, &vel1, &pos1);
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y + lbl_1_bss_11C[i].accel.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i - 1; j >= 0; j--) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    PSVECAdd(&pos2, &vel2, &pos2);
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, hook2, charR2)) {
                        lbl_1_bss_11C[j].accel.y = 0.0f;
                        hitF[i] = hitF[j] = 0;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    PSVECAdd(&pos2, &vel2, &pos2);
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, hook2, charR2)) {
                        lbl_1_bss_11C[j].accel.y = 0.0f;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            pos1.y = vel1.y = 0.0f;
            PSVECAdd(&pos1, &vel1, &pos1);
            fn_1_10C5C(&vel1, &hook1);
            pos2.x = 0.0f;
            pos2.y = 0.0f;
            pos2.z = -500.0f;
            vel2.x = 0.0f;
            vel2.y = 0.0f;
            vel2.z = 1.0f;
            if (pos1.z < pos2.z + cartR1 && vel1.z < 0.0f) {
                vel1.z = 0.0f;
                fn_1_DCF4(i);
                charR1 = PSVECDotProduct(&vel2, &hook1);
                if (charR1 < -0.1) {
                    hitF[i] = 1;
                    soundF[i][1] = 1;
                }
            }
            pos2.x = 0.0f;
            pos2.y = 0.0f;
            pos2.z = 500.0f;
            vel2.x = 0.0f;
            vel2.y = 0.0f;
            vel2.z = -1.0f;
            if (pos1.z > pos2.z - cartR1 && vel1.z > 0.0f) {
                vel1.z = 0.0f;
                fn_1_DCF4(i);
                charR1 = PSVECDotProduct(&vel2, &hook1);
                if (charR1 < -0.1) {
                    hitF[i] = 1;
                    soundF[i][1] = 1;
                }
            }
            pos2.x = -500.0f;
            pos2.y = 0.0f;
            pos2.z = 0.0f;
            vel2.x = 1.0f;
            vel2.y = 0.0f;
            vel2.z = 0.0f;
            if (pos1.x < pos2.x + cartR1 && vel1.x < 0.0f) {
                vel1.x = 0.0f;
                fn_1_DCF4(i);
                charR1 = PSVECDotProduct(&vel2, &hook1);
                if (charR1 < -0.1) {
                    hitF[i] = 1;
                    soundF[i][1] = 1;
                }
            }
            pos2.x = 500.0f;
            pos2.y = 0.0f;
            pos2.z = 0.0f;
            vel2.x = -1.0f;
            vel2.y = 0.0f;
            vel2.z = 0.0f;
            if (pos1.x > pos2.x - cartR1 && vel1.x > 0.0f) {
                vel1.x = 0.0f;
                fn_1_DCF4(i);
                charR1 = PSVECDotProduct(&vel2, &hook1);
                if (charR1 < -0.1) {
                    hitF[i] = 1;
                    soundF[i][1] = 1;
                }
            }
            lbl_1_bss_11C[i].vel = vel1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i + 1; j < 4; j++) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, pos2, cartR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = lbl_1_bss_11C[j].pos.x - lbl_1_bss_11C[i].pos.x;
                        diff.y = lbl_1_bss_11C[j].pos.y - lbl_1_bss_11C[i].pos.y;
                        diff.z = lbl_1_bss_11C[j].pos.z - lbl_1_bss_11C[i].pos.z;
                        fn_1_10C5C(&diff, &dir);
                        work = lbl_1_bss_11C[i].unk7C + lbl_1_bss_11C[j].unk7C;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        lbl_1_bss_11C[j].pos.x = dir.x + lbl_1_bss_11C[i].pos.x;
                        lbl_1_bss_11C[j].pos.y = dir.y + lbl_1_bss_11C[i].pos.y;
                        lbl_1_bss_11C[j].pos.z = dir.z + lbl_1_bss_11C[i].pos.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, hook2, charR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = hook2.x - pos1.x;
                        diff.y = hook2.y - pos1.y;
                        diff.z = hook2.z - pos1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = cartR1 + charR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = pos1.x + dir.x - hook2.x;
                        diff.y = pos1.y + dir.y - hook2.y;
                        diff.z = pos1.z + dir.z - hook2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, pos2, cartR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = pos2.x - hook1.x;
                        diff.y = pos2.y - hook1.y;
                        diff.z = pos2.z - hook1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = charR1 + cartR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = hook1.x + dir.x - pos2.x;
                        diff.y = hook1.y + dir.y - pos2.y;
                        diff.z = hook1.z + dir.z - pos2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, hook2, charR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = hook2.x - hook1.x;
                        diff.y = hook2.y - hook1.y;
                        diff.z = hook2.z - hook1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = charR1 + charR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = hook1.x + dir.x - hook2.x;
                        diff.y = hook1.y + dir.y - hook2.y;
                        diff.z = hook1.z + dir.z - hook2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                }
            }
        }
    }
    for (i = 3; i >= 0; i--) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i - 1; j >= 0; j--) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, pos2, cartR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = pos2.x - pos1.x;
                        diff.y = pos2.y - pos1.y;
                        diff.z = pos2.z - pos1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = cartR1 + cartR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        lbl_1_bss_11C[j].pos.x = pos1.x + dir.x;
                        lbl_1_bss_11C[j].pos.y = pos1.y + dir.y;
                        lbl_1_bss_11C[j].pos.z = pos1.z + dir.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, hook2, charR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = hook2.x - pos1.x;
                        diff.y = hook2.y - pos1.y;
                        diff.z = hook2.z - pos1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = cartR1 + charR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = pos1.x + dir.x - hook2.x;
                        diff.y = pos1.y + dir.y - hook2.y;
                        diff.z = pos1.z + dir.z - hook2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, pos2, cartR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = pos2.x - hook1.x;
                        diff.y = pos2.y - hook1.y;
                        diff.z = pos2.z - hook1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = charR1 + cartR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = hook1.x + dir.x - pos2.x;
                        diff.y = hook1.y + dir.y - pos2.y;
                        diff.z = hook1.z + dir.z - pos2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, hook2, charR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = hook2.x - hook1.x;
                        diff.y = hook2.y - hook1.y;
                        diff.z = hook2.z - hook1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = charR1 + charR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = hook1.x + dir.x - hook2.x;
                        diff.y = hook1.y + dir.y - hook2.y;
                        diff.z = hook1.z + dir.z - hook2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            work = fn_1_99A4(pos1, vel1, cartR1, 0);
            lbl_1_bss_11C[i].pos.z -= work;
            work = fn_1_99A4(pos1, vel1, cartR1, 1);
            lbl_1_bss_11C[i].pos.z -= work;
            work = fn_1_99A4(pos1, vel1, cartR1, 2);
            lbl_1_bss_11C[i].pos.x -= work;
            work = fn_1_99A4(pos1, vel1, cartR1, 3);
            lbl_1_bss_11C[i].pos.x -= work;
        }
    }
    for (i = 0; i < 4; i++) {
        if (hitF[i] != 0 && ((lbl_1_bss_11C[i].btn & (PAD_BUTTON_A | PAD_BUTTON_B)) || lbl_1_bss_11C[i].stkX != 0)) {
            lbl_1_bss_11C[i].unk9E++;
        }
        else {
            lbl_1_bss_11C[i].unk9E = 0;
        }
        if (lbl_1_bss_11C[i].unk9E % 60 == 1) {
            omVibrate(i, 20, 7, 3);
            if (soundF[i][0] != 0) {
                work = 1000.0f;
                work = (lbl_1_bss_11C[i].pos.x - -500.0f) / work;
                work = 32.0f + 64.0f * work;
                HuAudFXPanning(HuAudFXPlay(0x6B0), work);
            }
            if (soundF[i][1] != 0) {
                work = 1000.0f;
                work = (lbl_1_bss_11C[i].pos.x - -500.0f) / work;
                work = 32.0f + 64.0f * work;
                HuAudFXPanning(HuAudFXPlay(0x6B1), work);
            }
        }
    }
    fn_1_B4A8();
}
