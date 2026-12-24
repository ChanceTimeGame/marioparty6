#include "REL/m613Dll/m613.h"
#include "math.h"
#include "string.h"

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
    s16 count;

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
            if (strcmp(bitmap->name, "m613glass") == 0 && lbl_1_bss_18 == NULL) {
                lbl_1_bss_18 = bitmap;
            }
            else if (strcmp(bitmap->name, "m613glassG") == 0 && lbl_1_bss_14 == NULL) {
                lbl_1_bss_14 = bitmap;
            }
            else if (strcmp(bitmap->name, "m613wm") == 0 && lbl_1_bss_10 == NULL) {
                lbl_1_bss_10 = bitmap;
            }
        }
        else {
            if (strcmp(bitmap->name, "m613Nglass") == 0 && lbl_1_bss_18 == NULL) {
                lbl_1_bss_18 = bitmap;
            }
            else if (strcmp(bitmap->name, "m613NglassG") == 0 && lbl_1_bss_14 == NULL) {
                lbl_1_bss_14 = bitmap;
            }
            else if (strcmp(bitmap->name, "m613wm") == 0 && lbl_1_bss_10 == NULL) {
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
    z = 255.0f - z;
    return z / 25.6f;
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
    return x / 25.6f;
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
    pos->z = pos->z * -1.0f;
    pos->x += 12.8f;
    pos->z += 12.8f;
}

s32 fn_1_20D0(HuVecF pos1, HuVecF pos2, HuVecF pos3, HuVecF pos4)
{
    s32 result = 0;
    f32 scaleX = 3.90625f;
    f32 scaleZ = 3.90625f;
    HuVecF pos[4];
    HuVecF uv[4];
    s16 i;

    pos[0] = pos1;
    pos[1] = pos2;
    pos[2] = pos3;
    pos[3] = pos4;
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
    while (pos.x < xb - 1 || pos.x > xb + 1 || pos.y < yb - 1 || pos.y > yb + 1) {                         \
        dot.x = pos.x;                                                                                     \
        dot.y = pos.y;                                                                                     \
        dot.z = pos.z;                                                                                     \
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
    s16 w = bitmap->sizeX;
    s16 h = bitmap->sizeY;
    u8 *data = bitmap->data;
    s32 block;
    s32 ofs;

    if (x >= 0 && x < w && y >= 0 && y < h) {
        if (mode == 0) {
            block = (x >> 2) + (y >> 2) * (w >> 2);
            ofs = ((y & 3) << 2) + (x & 3);
            ofs += block * 16;
            ofs *= 2;
            if (data[ofs] != 0) {
                data[ofs] = 0;
                data[ofs + 1] = 0;
                if (bitmap == lbl_1_bss_14) {
                    fn_1_1C24(y, x);
                }
                return 1;
            }
            data[ofs] = 0;
            data[ofs + 1] = 0;
        }
        if (mode == 1) {
            block = (x >> 3) + (y >> 3) * (w >> 3);
            ofs = ((y & 7) << 3) + (x & 7);
            ofs += block * 64;
            block = ofs >> 1;
            if (ofs & 1) {
                if ((data[block] & 0xF) != 0) {
                    data[block] &= 0xF0;
                    return 1;
                }
                data[block] &= 0xF0;
            }
            else {
                if ((data[block] & 0xF0) != 0) {
                    data[block] &= 0xF;
                    return 1;
                }
                data[block] &= 0xF;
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
    s16 i;
    s16 j;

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
    if (lbl_1_bss_C != NULL) {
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
