#define _MATH_H
#include "REL/m609dll/m609.h"

/* The first state of each stage piece (fn_1_E4D4). */
typedef struct M609BlockInit_s {
    s16 no; /* 0x00 */
    s16 pointType; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HuVecF vel; /* 0x10 */
    HuVecF range; /* 0x1C */
    HuVecF moveRange; /* 0x28 */
    HuVecF size; /* 0x34 */
    s16 mdlNo; /* 0x40 */
    s16 colMdlNo; /* 0x42 */
} M609_BLOCKINIT; /* size 0x44 */

s32 lbl_1_bss_6D88[39];

s32 fn_1_D1CC(void)
{
    s32 fileTbl[39][2] = {
        { DATANUM(DATA_m609, 0x00), DATANUM(DATA_m609, 0x01) },
        { DATANUM(DATA_m609, 0x02), DATANUM(DATA_m609, 0x02) },
        { DATANUM(DATA_m609, 0x03), DATANUM(DATA_m609, 0x03) },
        { DATANUM(DATA_m609, 0x04), DATANUM(DATA_m609, 0x05) },
        { DATANUM(DATA_m609, 0x06), DATANUM(DATA_m609, 0x07) },
        { DATANUM(DATA_m609, 0x08), DATANUM(DATA_m609, 0x08) },
        { DATANUM(DATA_m609, 0x09), DATANUM(DATA_m609, 0x09) },
        { DATANUM(DATA_m609, 0x0A), DATANUM(DATA_m609, 0x0A) },
        { DATANUM(DATA_m609, 0x0B), DATANUM(DATA_m609, 0x0B) },
        { DATANUM(DATA_m609, 0x0C), DATANUM(DATA_m609, 0x0C) },
        { DATANUM(DATA_m609, 0x0D), DATANUM(DATA_m609, 0x0D) },
        { DATANUM(DATA_m609, 0x0E), DATANUM(DATA_m609, 0x0E) },
        { DATANUM(DATA_m609, 0x0F), DATANUM(DATA_m609, 0x0F) },
        { DATANUM(DATA_m609, 0x10), DATANUM(DATA_m609, 0x10) },
        { DATANUM(DATA_m609, 0x11), DATANUM(DATA_m609, 0x11) },
        { DATANUM(DATA_m609, 0x12), DATANUM(DATA_m609, 0x12) },
        { DATANUM(DATA_m609, 0x13), DATANUM(DATA_m609, 0x13) },
        { DATANUM(DATA_m609, 0x14), DATANUM(DATA_m609, 0x14) },
        { DATANUM(DATA_m609, 0x15), DATANUM(DATA_m609, 0x15) },
        { DATANUM(DATA_m609, 0x16), DATANUM(DATA_m609, 0x16) },
        { DATANUM(DATA_m609, 0x17), DATANUM(DATA_m609, 0x17) },
        { DATANUM(DATA_m609, 0x18), DATANUM(DATA_m609, 0x18) },
        { DATANUM(DATA_m609, 0x19), DATANUM(DATA_m609, 0x19) },
        { DATANUM(DATA_m609, 0x1A), DATANUM(DATA_m609, 0x1A) },
        { DATANUM(DATA_m609, 0x1B), DATANUM(DATA_m609, 0x1B) },
        { DATANUM(DATA_m609, 0x1C), DATANUM(DATA_m609, 0x1C) },
        { DATANUM(DATA_m609, 0x1D), DATANUM(DATA_m609, 0x1D) },
        { DATANUM(DATA_m609, 0x1E), DATANUM(DATA_m609, 0x1E) },
        { DATANUM(DATA_m609, 0x1F), DATANUM(DATA_m609, 0x1F) },
        { DATANUM(DATA_m609, 0x20), DATANUM(DATA_m609, 0x20) },
        { DATANUM(DATA_m609, 0x21), DATANUM(DATA_m609, 0x21) },
        { DATANUM(DATA_m609, 0x22), DATANUM(DATA_m609, 0x22) },
        { DATANUM(DATA_m609, 0x23), DATANUM(DATA_m609, 0x23) },
        { DATANUM(DATA_m609, 0x24), DATANUM(DATA_m609, 0x24) },
        { DATANUM(DATA_m609, 0x25), DATANUM(DATA_m609, 0x25) },
        { DATANUM(DATA_m609, 0x26), DATANUM(DATA_m609, 0x26) },
        { DATANUM(DATA_m609, 0x27), DATANUM(DATA_m609, 0x27) },
        { DATANUM(DATA_m609, 0x29), DATANUM(DATA_m609, 0x28) },
        { DATANUM(DATA_m609, 0x2A), DATANUM(DATA_m609, 0x2A) }
    };
    s32 i;
    s32 j;
    MGACTOR_PARAM param;

    if (lbl_1_bss_30.time == 0) {
        j = 0;
    } else if (lbl_1_bss_30.time == 1) {
        j = 1;
    }
    for (i = 0; i < 39; i++) {
        lbl_1_bss_6D88[i] = fileTbl[i][j];
    }
    fn_1_3C0();
    fn_1_11E2C();
    fn_1_1661C();
    lbl_1_bss_8BC[4].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8BC[4].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_8BC[4].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_8BC[4].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_8BC[4].mdlId, 0);
    Hu3DModelAttrSet(lbl_1_bss_8BC[4].mdlId, HU3D_MOTATTR_SHAPE_LOOP);
    Hu3DMotionShapeTimeSet(lbl_1_bss_8BC[4].mdlId, 0.0f);
    Hu3DMotionShapeSpeedSet(lbl_1_bss_8BC[4].mdlId, 1.0f);
    lbl_1_bss_8BC[4].pos.x = 0.0f;
    lbl_1_bss_8BC[4].pos.y = 0.0f;
    lbl_1_bss_8BC[4].pos.z = 0.0f;
    lbl_1_bss_8BC[4].rot.x = 0.0f;
    lbl_1_bss_8BC[4].rot.y = 0.0f;
    lbl_1_bss_8BC[4].rot.z = 0.0f;
    lbl_1_bss_8BC[5].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[1], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8BC[5].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_8BC[5].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_8BC[5].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_8BC[5].mdlId, 7);
    Hu3DModelShadowMapSet(lbl_1_bss_8BC[5].mdlId);
    Hu3DMotionTimeSet(lbl_1_bss_8BC[5].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_8BC[5].mdlId, 0.0f);
    lbl_1_bss_8BC[5].pos.x = 0.0f;
    lbl_1_bss_8BC[5].pos.y = 0.0f;
    lbl_1_bss_8BC[5].pos.z = 0.0f;
    lbl_1_bss_8BC[5].rot.x = 0.0f;
    lbl_1_bss_8BC[5].rot.y = 0.0f;
    lbl_1_bss_8BC[5].rot.z = 0.0f;
    lbl_1_bss_8BC[7].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[2], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8BC[7].mdlId, HU3D_ATTR_DISPOFF);
    if (lbl_1_bss_30.time == 0) {
        Hu3DModelAttrReset(lbl_1_bss_8BC[7].mdlId, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelCameraSet(lbl_1_bss_8BC[7].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_8BC[7].mdlId, 7);
    Hu3DMotionTimeSet(lbl_1_bss_8BC[7].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_8BC[7].mdlId, 0.0f);
    lbl_1_bss_8BC[7].pos.x = 0.0f;
    lbl_1_bss_8BC[7].pos.y = 0.0f;
    lbl_1_bss_8BC[7].pos.z = 0.0f;
    lbl_1_bss_8BC[7].rot.x = 0.0f;
    lbl_1_bss_8BC[7].rot.y = 0.0f;
    lbl_1_bss_8BC[7].rot.z = 0.0f;
    lbl_1_bss_8BC[8].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[3], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8BC[8].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_8BC[8].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_8BC[8].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_8BC[8].mdlId, 5);
    Hu3DModelAttrSet(lbl_1_bss_8BC[8].mdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(lbl_1_bss_8BC[8].mdlId, 1.0f);
    Hu3DMotionTimeSet(lbl_1_bss_8BC[8].mdlId, 0.0f);
    lbl_1_bss_8BC[8].pos.x = 0.0f;
    lbl_1_bss_8BC[8].pos.y = 0.0f;
    lbl_1_bss_8BC[8].pos.z = 0.0f;
    lbl_1_bss_8BC[8].rot.x = 0.0f;
    lbl_1_bss_8BC[8].rot.y = 0.0f;
    lbl_1_bss_8BC[8].rot.z = 0.0f;
    if (lbl_1_bss_30.time == 1) {
        lbl_1_bss_8BC[10].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[8], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8BC[10].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_8BC[10].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_8BC[10].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8BC[10].mdlId, 1);
        Hu3DMotionSpeedSet(lbl_1_bss_8BC[10].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_8BC[10].mdlId, 0.0f);
        lbl_1_bss_8BC[10].pos.x = 0.0f;
        lbl_1_bss_8BC[10].pos.y = 0.0f;
        lbl_1_bss_8BC[10].pos.z = 0.0f;
        lbl_1_bss_8BC[10].rot.x = 0.0f;
        lbl_1_bss_8BC[10].rot.y = 0.0f;
        lbl_1_bss_8BC[10].rot.z = 0.0f;
    }
    for (i = 28; i <= 31; i++) {
        lbl_1_bss_8BC[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[10], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_8BC[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8BC[i].mdlId, 5);
        Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
        lbl_1_bss_8BC[i].pos.x = 0.0f;
        lbl_1_bss_8BC[i].pos.y = 0.0f;
        lbl_1_bss_8BC[i].pos.z = 0.0f;
        lbl_1_bss_8BC[i].rot.x = 0.0f;
        lbl_1_bss_8BC[i].rot.y = 0.0f;
        lbl_1_bss_8BC[i].rot.z = 0.0f;
    }
    fn_1_E4D4();
    fn_1_F8A8();
    fn_1_FDE0();
    for (i = 32, j = 0; i <= 45; i++, j++) {
        lbl_1_bss_4.colMdlId[j] = lbl_1_bss_8BC[i].mdlId;
    }
    MgActorColMapInit(lbl_1_bss_4.colMdlId, 14, 24);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = fn_1_C9A8;
    param.correctHookParam = 0;
    param.correctHook = fn_1_CA6C;
    for (i = 0; i < 4; i++) {
        param.param = i;
        lbl_1_bss_4.player[i] = MgPlayerCreate(lbl_1_bss_24C[i].playerNo, &param, 4, 1, -29, NULL);
        lbl_1_bss_8BC[i].mdlId = lbl_1_bss_4.player[i]->actor->mdlId;
        lbl_1_bss_4.player[i]->actor->pos.x = lbl_1_bss_24C[i].pos.x;
        lbl_1_bss_4.player[i]->actor->pos.y = lbl_1_bss_24C[i].pos.y;
        lbl_1_bss_4.player[i]->actor->pos.z = lbl_1_bss_24C[i].pos.z;
        lbl_1_bss_4.player[i]->actor->rotY = lbl_1_bss_24C[i].rot.y;
        Hu3DModelShadowSet(lbl_1_bss_4.player[i]->actor->mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_4.player[i]->actor->mdlId);
        Hu3DModelLayerSet(lbl_1_bss_4.player[i]->actor->mdlId, 5);
        CharModelStepSet(lbl_1_bss_24C[i].charNo, 1);
        MgPlayerVibrateCreate(lbl_1_bss_4.player[i]);
        lbl_1_bss_24C[i].unk6F = 0;
    }
    CharEffectLayerSet(5);
    fn_1_2DF4();
    fn_1_10FC();
    fn_1_2780();
    lbl_1_bss_30.unk170 = 7.0f;
    lbl_1_bss_30.unk178 = 1.3f;
    lbl_1_bss_30.unk18C = 1;
    lbl_1_bss_30.unk188 = -5500.0f;
    lbl_1_bss_30.unk70[0][0].x = 0.0f;
    lbl_1_bss_30.unk70[0][0].y = 0.0f;
    lbl_1_bss_30.unk70[0][0].z = 100.0f;
    lbl_1_bss_30.unk70[0][1].x = 0.0f;
    lbl_1_bss_30.unk70[0][1].y = 0.0f;
    lbl_1_bss_30.unk70[0][1].z = 0.0f;
    lbl_1_bss_30.unk70[0][2].x = 0.0f;
    lbl_1_bss_30.unk70[0][2].y = 0.0f;
    lbl_1_bss_30.unk70[0][2].z = 0.0f;
    lbl_1_bss_30.unk70[0][3].x = 0.0f;
    lbl_1_bss_30.unk70[0][3].y = 0.0f;
    lbl_1_bss_30.unk70[0][3].z = 0.0f;
    lbl_1_bss_30.unk70[1][0].x = -100.0f;
    lbl_1_bss_30.unk70[1][0].y = 0.0f;
    lbl_1_bss_30.unk70[1][0].z = 100.0f;
    lbl_1_bss_30.unk70[1][1].x = 100.0f;
    lbl_1_bss_30.unk70[1][1].y = 0.0f;
    lbl_1_bss_30.unk70[1][1].z = 100.0f;
    lbl_1_bss_30.unk70[1][2].x = 0.0f;
    lbl_1_bss_30.unk70[1][2].y = 0.0f;
    lbl_1_bss_30.unk70[1][2].z = 0.0f;
    lbl_1_bss_30.unk70[1][3].x = 0.0f;
    lbl_1_bss_30.unk70[1][3].y = 0.0f;
    lbl_1_bss_30.unk70[1][3].z = 0.0f;
    lbl_1_bss_30.unk70[2][0].x = -200.0f;
    lbl_1_bss_30.unk70[2][0].y = 0.0f;
    lbl_1_bss_30.unk70[2][0].z = 100.0f;
    lbl_1_bss_30.unk70[2][1].x = 0.0f;
    lbl_1_bss_30.unk70[2][1].y = 0.0f;
    lbl_1_bss_30.unk70[2][1].z = 100.0f;
    lbl_1_bss_30.unk70[2][2].x = 200.0f;
    lbl_1_bss_30.unk70[2][2].y = 0.0f;
    lbl_1_bss_30.unk70[2][2].z = 100.0f;
    lbl_1_bss_30.unk70[2][3].x = 0.0f;
    lbl_1_bss_30.unk70[2][3].y = 0.0f;
    lbl_1_bss_30.unk70[2][3].z = 0.0f;
    lbl_1_bss_30.unk70[3][0].x = -300.0f;
    lbl_1_bss_30.unk70[3][0].y = 0.0f;
    lbl_1_bss_30.unk70[3][0].z = 100.0f;
    lbl_1_bss_30.unk70[3][1].x = -100.0f;
    lbl_1_bss_30.unk70[3][1].y = 0.0f;
    lbl_1_bss_30.unk70[3][1].z = 100.0f;
    lbl_1_bss_30.unk70[3][2].x = 100.0f;
    lbl_1_bss_30.unk70[3][2].y = 0.0f;
    lbl_1_bss_30.unk70[3][2].z = 100.0f;
    lbl_1_bss_30.unk70[3][3].x = 300.0f;
    lbl_1_bss_30.unk70[3][3].y = 0.0f;
    lbl_1_bss_30.unk70[3][3].z = 100.0f;
    for (i = 0, j = 350; i < 8; i++, j -= 100) {
        lbl_1_bss_30.unk140[i] = j;
    }
    lbl_1_bss_30.unk6B[0] = lbl_1_bss_30.unk6B[1] = lbl_1_bss_30.unk6B[2] = lbl_1_bss_30.unk6B[3] = -1;
    {
        GXColor color = { 255, 255, 255, 255 };
        HuVecF pos = { 0.0f, 1000.0f, 1000.0f };
        HuVecF dir = { 0.0f, -0.5f, -0.5f };

        Hu3DModelLightBitReset(lbl_1_bss_8BC[0].mdlId, lbl_1_bss_6BF8.id);
        Hu3DModelLightBitReset(lbl_1_bss_8BC[1].mdlId, lbl_1_bss_6BF8.id);
        Hu3DModelLightBitReset(lbl_1_bss_8BC[2].mdlId, lbl_1_bss_6BF8.id);
        Hu3DModelLightBitReset(lbl_1_bss_8BC[3].mdlId, lbl_1_bss_6BF8.id);
        CharLightCreateV(&pos, &dir, &color);
        CharLightInfinitytSet();
    }
    return 0;
}

s32 fn_1_E424(void)
{
    s32 result = 0;

    fn_1_670();
    fn_1_101AC();
    if (lbl_1_bss_30.unk08 >= 6) {
        result = 1;
    }
    fn_1_2780();
    return result;
}

s16 fn_1_E474(void)
{
    s32 result = 0;

    if (GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        fn_1_4CF8(8, 30);
        fn_1_459C();
    }
    fn_1_670();
    fn_1_101AC();
    fn_1_2780();
    return result;
}

void fn_1_E4D4(void)
{
    s16 hitFileTbl[14] = { 11, 11, 11, 12, 12, 13, 13, 13, 14, 14, 14, 14, 15, 16 };
    s16 blockFileTbl[34] = {
        17, 17, 17, 17, 30, 18, 18, 18, 18, 18, 19, 19, 19, 19, 20, 20, 21,
        21, 22, 22, 23, 23, 24, 24, 25, 25, 26, 26, 27, 27, 28, 28, 29, 29
    };
    s16 motFileTbl[64] = {
        31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31,
        32, 32, 32, 32, 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33,
        33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34, 34, 34, 34, 34,
        34, 34, 34, 34, 34, 34, 34, 34, 35, 35, 35, 35, 36, 36, 36, 36
    };
    M609_BLOCKINIT blockTbl[34] = {
        { 0, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 200.0f }, 46, 32 },
        { 1, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 200.0f }, 47, 33 },
        { 2, 1, { 350.0f, 0.0f, 0.0f }, { 0.0f, -0.25f, 0.0f }, { 300.0f, 0.0f, 0.0f }, { 350.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 200.0f }, 51, 35 },
        { 3, 1, { -350.0f, 0.0f, 0.0f }, { 0.0f, 0.25f, 0.0f }, { -300.0f, 0.0f, 0.0f }, { -250.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 200.0f }, 52, 36 },
        { 4, 2, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 100.0f }, 56, 37 },
        { 5, 3, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 60, -1 },
        { 6, 3, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 64, -1 },
        { 7, 3, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 61, -1 },
        { 8, 3, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 200.0f }, 65, -1 },
        { 9, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 200.0f }, 48, -1 },
        { 10, 8, { 100.0f, 0.0f, 0.0f }, { 0.0f, -0.3f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 76, -1 },
        { 11, 9, { 100.0f, 0.0f, 0.0f }, { 0.0f, -0.3f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 0.0f }, 78, -1 },
        { 12, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 200.0f }, 49, -1 },
        { 13, 5, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 68, -1 },
        { 14, 5, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 72, -1 },
        { 15, 5, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 69, -1 },
        { 16, 5, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 200.0f }, 73, -1 },
        { 17, 1, { 100.0f, 0.0f, 0.0f }, { 0.0f, -0.3f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 200.0f }, 53, -1 },
        { 18, 1, { -100.0f, 0.0f, 0.0f }, { 0.0f, 0.3f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -100.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 200.0f }, 54, -1 },
        { 19, 8, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 77, -1 },
        { 20, 9, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 0.0f }, 79, -1 },
        { 21, 7, { 250.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 70, -1 },
        { 22, 7, { 250.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 74, -1 },
        { 23, 7, { 250.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 71, -1 },
        { 24, 7, { 250.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 200.0f }, 75, -1 },
        { 25, 6, { -250.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 62, -1 },
        { 26, 6, { -250.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 66, -1 },
        { 27, 6, { -250.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 63, -1 },
        { 28, 6, { -250.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 200.0f }, 67, -1 },
        { 29, 2, { 100.0f, 0.0f, 0.0f }, { 0.0f, -0.3f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 100.0f }, 57, -1 },
        { 30, 2, { -100.0f, 0.0f, 0.0f }, { 0.0f, 0.3f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 100.0f }, 58, -1 },
        { 31, 2, { 100.0f, 0.0f, 0.0f }, { 0.0f, -0.3f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 100.0f }, 59, -1 },
        { 32, 1, { 0.0f, 0.0f, 0.0f }, { 0.0f, -0.5f, 0.0f }, { 0.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 200.0f }, { 200.0f, 0.0f, 200.0f }, 55, -1 },
        { 33, 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 400.0f, 0.0f, 200.0f }, 50, -1 }
    };
    s16 motTbl[18][4] = {
        { 80, 81, 82, 83 },
        { 84, 85, 86, 87 },
        { 88, 89, 90, 91 },
        { 96, 97, 98, 99 },
        { 100, 101, 102, 103 },
        { 92, 93, 94, 95 },
        { 80, 81, 82, 83 },
        { 84, 85, 86, 87 },
        { 104, 105, 106, 107 },
        { 108, 109, 110, 111 },
        { 112, 113, 114, 115 },
        { 116, 117, 118, 119 },
        { 136, 137, 138, 139 },
        { 140, 141, 142, 143 },
        { 120, 121, 122, 123 },
        { 124, 125, 126, 127 },
        { 128, 129, 130, 131 },
        { 132, 133, 134, 135 }
    };
    s16 i;
    s16 j;
    s16 k;

    blockTbl[0].pos.z = -2930.0f;
    blockTbl[1].pos.z = blockTbl[0].pos.z - 600.0f;
    blockTbl[2].pos.z = blockTbl[1].pos.z - 600.0f;
    blockTbl[3].pos.z = blockTbl[1].pos.z - 600.0f;
    blockTbl[4].pos.z = blockTbl[3].pos.z - 500.0f;
    blockTbl[5].pos.z = blockTbl[4].pos.z - 350.0f;
    blockTbl[6].pos.z = blockTbl[5].pos.z - 100.0f;
    blockTbl[7].pos.z = blockTbl[6].pos.z - 100.0f;
    blockTbl[8].pos.z = blockTbl[7].pos.z - 100.0f;
    blockTbl[9].pos.z = blockTbl[8].pos.z - 450.0f;
    blockTbl[10].pos.z = blockTbl[9].pos.z - 600.0f;
    blockTbl[11].pos.z = blockTbl[10].pos.z - 400.0f;
    blockTbl[12].pos.z = blockTbl[11].pos.z - 700.0f;
    blockTbl[13].pos.z = blockTbl[12].pos.z - 450.0f;
    blockTbl[14].pos.z = blockTbl[13].pos.z - 100.0f;
    blockTbl[15].pos.z = blockTbl[14].pos.z - 100.0f;
    blockTbl[16].pos.z = blockTbl[15].pos.z - 100.0f;
    blockTbl[17].pos.z = blockTbl[16].pos.z - 450.0f;
    blockTbl[18].pos.z = blockTbl[17].pos.z - 600.0f;
    blockTbl[19].pos.z = blockTbl[18].pos.z - 600.0f;
    blockTbl[20].pos.z = blockTbl[19].pos.z - 400.0f;
    blockTbl[21].pos.z = blockTbl[20].pos.z - 450.0f;
    blockTbl[22].pos.z = blockTbl[21].pos.z - 100.0f;
    blockTbl[23].pos.z = blockTbl[22].pos.z - 100.0f;
    blockTbl[24].pos.z = blockTbl[23].pos.z - 100.0f;
    blockTbl[25].pos.z = blockTbl[21].pos.z;
    blockTbl[26].pos.z = blockTbl[22].pos.z;
    blockTbl[27].pos.z = blockTbl[23].pos.z;
    blockTbl[28].pos.z = blockTbl[24].pos.z;
    blockTbl[29].pos.z = blockTbl[24].pos.z - 300.0f;
    blockTbl[30].pos.z = blockTbl[29].pos.z - 400.0f;
    blockTbl[31].pos.z = blockTbl[30].pos.z - 400.0f;
    blockTbl[32].pos.z = blockTbl[31].pos.z - 600.0f;
    blockTbl[33].pos.z = blockTbl[32].pos.z - 700.0f;
    for (k = 32, i = 0; k <= 45; k++, i++) {
        lbl_1_bss_8BC[k].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[hitFileTbl[i]], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8BC[k].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_8BC[k].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8BC[k].mdlId, 0);
        Hu3DMotionSpeedSet(lbl_1_bss_8BC[k].mdlId, 0.0f);
        lbl_1_bss_8BC[k].pos.x = 0.0f;
        lbl_1_bss_8BC[k].pos.y = -10000.0f;
        lbl_1_bss_8BC[k].pos.z = 0.0f;
        lbl_1_bss_8BC[k].rot.x = 0.0f;
        lbl_1_bss_8BC[k].rot.y = 0.0f;
        lbl_1_bss_8BC[k].rot.z = 0.0f;
        lbl_1_bss_8BC[k].unk0E = -1;
        lbl_1_bss_8BC[k].unk90 = hitFileTbl[i] - 11;
        for (j = 0; j < 4; j++) {
            lbl_1_bss_8BC[k].motId[j] = motTbl[i][j];
        }
    }
    k = i;
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_30.unk192[j][i] = motTbl[k][i];
        }
        k++;
    }
    for (k = 46, i = 0; k <= 79; k++, i++) {
        lbl_1_bss_8BC[k].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[blockFileTbl[i]], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8BC[k].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_8BC[k].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8BC[k].mdlId, 1);
        Hu3DModelShadowMapSet(lbl_1_bss_8BC[k].mdlId);
        Hu3DMotionSpeedSet(lbl_1_bss_8BC[k].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_8BC[k].mdlId, 0.0f);
        lbl_1_bss_8BC[k].pos.x = 0.0f;
        lbl_1_bss_8BC[k].pos.y = 0.0f;
        lbl_1_bss_8BC[k].pos.z = 0.0f;
        lbl_1_bss_8BC[k].rot.x = 0.0f;
        lbl_1_bss_8BC[k].rot.y = 0.0f;
        lbl_1_bss_8BC[k].rot.z = 0.0f;
        lbl_1_bss_8BC[k].unk90 = blockFileTbl[i] - 17;
        lbl_1_bss_8BC[k].unk98 = 0.3f;
    }
    k = 9;
    lbl_1_bss_8BC[k].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[7], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8BC[k].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_8BC[k].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_8BC[k].mdlId, 5);
    Hu3DMotionSpeedSet(lbl_1_bss_8BC[k].mdlId, 0.0f);
    Hu3DMotionTimeSet(lbl_1_bss_8BC[k].mdlId, 0.0f);
    lbl_1_bss_8BC[k].pos.x = 0.0f;
    lbl_1_bss_8BC[k].pos.y = 0.0f;
    lbl_1_bss_8BC[k].pos.z = 0.0f;
    lbl_1_bss_8BC[k].rot.x = 0.0f;
    lbl_1_bss_8BC[k].rot.y = 0.0f;
    lbl_1_bss_8BC[k].rot.z = 0.0f;
    for (k = 11; k <= 16; k++) {
        lbl_1_bss_8BC[k].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[9], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8BC[k].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_8BC[k].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8BC[k].mdlId, 7);
        Hu3DMotionSpeedSet(lbl_1_bss_8BC[k].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_8BC[k].mdlId, 0.0f);
        lbl_1_bss_8BC[k].pos.x = 0.0f;
        lbl_1_bss_8BC[k].pos.y = 0.0f;
        lbl_1_bss_8BC[k].pos.z = 0.0f;
        lbl_1_bss_8BC[k].rot.x = 0.0f;
        lbl_1_bss_8BC[k].rot.y = 0.0f;
        lbl_1_bss_8BC[k].rot.z = 0.0f;
    }
    for (k = 80, i = 0; k <= 143; k++, i++) {
        lbl_1_bss_8BC[k].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[motFileTbl[i]], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8BC[k].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_8BC[k].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8BC[k].mdlId, 5);
        Hu3DMotionSpeedSet(lbl_1_bss_8BC[k].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_8BC[k].mdlId, 0.0f);
        lbl_1_bss_8BC[k].pos.x = 0.0f;
        lbl_1_bss_8BC[k].pos.y = 0.0f;
        lbl_1_bss_8BC[k].pos.z = 0.0f;
        lbl_1_bss_8BC[k].rot.x = 0.0f;
        lbl_1_bss_8BC[k].rot.y = 0.0f;
        lbl_1_bss_8BC[k].rot.z = 0.0f;
        lbl_1_bss_8BC[k].unk0E = -1;
    }
    lbl_1_bss_8BC[50].unk90 = 13;
    lbl_1_bss_8BC[6].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[4], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8BC[6].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_8BC[6].mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_8BC[6].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_8BC[6].mdlId, 7);
    Hu3DMotionSpeedSet(lbl_1_bss_8BC[6].mdlId, 1.0f);
    Hu3DMotionTimeSet(lbl_1_bss_8BC[6].mdlId, 1.0f);
    lbl_1_bss_8BC[6].pos.x = 0.0f;
    lbl_1_bss_8BC[6].pos.y = 0.0f;
    lbl_1_bss_8BC[6].pos.z = 0.0f;
    lbl_1_bss_8BC[6].rot.x = 0.0f;
    lbl_1_bss_8BC[6].rot.y = 0.0f;
    lbl_1_bss_8BC[6].rot.z = 0.0f;
    for (k = 0; k < 34; k++) {
        lbl_1_bss_8BC[blockTbl[k].mdlNo].unk08 = blockTbl[k].no;
        lbl_1_bss_8BC[blockTbl[k].mdlNo].unk0A = blockTbl[k].mdlNo;
        lbl_1_bss_8BC[blockTbl[k].mdlNo].unk0C = blockTbl[k].pointType;
        lbl_1_bss_8BC[blockTbl[k].mdlNo].unk0E = blockTbl[k].colMdlNo;
        lbl_1_bss_8BC[blockTbl[k].mdlNo].pos = blockTbl[k].pos;
        lbl_1_bss_8BC[blockTbl[k].mdlNo].unk48 = blockTbl[k].vel;
        lbl_1_bss_8BC[blockTbl[k].mdlNo].unk60 = blockTbl[k].range;
        lbl_1_bss_8BC[blockTbl[k].mdlNo].unk54 = blockTbl[k].moveRange;
        lbl_1_bss_8BC[blockTbl[k].mdlNo].unk84 = blockTbl[k].size;
        if (lbl_1_bss_8BC[blockTbl[k].mdlNo].unk48.y <= 0.0f) {
            lbl_1_bss_8BC[blockTbl[k].mdlNo].unk04 = 0;
        } else {
            lbl_1_bss_8BC[blockTbl[k].mdlNo].unk04 = 1;
        }
    }
}

void fn_1_F8A8(void)
{
    s16 i;
    s16 no;

    for (i = 144, no = 0; i <= 152; i++, no++) {
        if (i == 144) {
            lbl_1_bss_8BC[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[37], HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            lbl_1_bss_8BC[i].mdlId = Hu3DModelLink(lbl_1_bss_8BC[144].mdlId);
        }
        Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_8BC[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8BC[i].mdlId, 7);
        lbl_1_bss_8BC[i].pos.x = 0.0f;
        lbl_1_bss_8BC[i].pos.y = -10000.0f;
        lbl_1_bss_8BC[i].pos.z = 0.0f;
        lbl_1_bss_8BC[i].rot.x = 0.0f;
        lbl_1_bss_8BC[i].rot.y = 0.0f;
        lbl_1_bss_8BC[i].rot.z = 0.0f;
        lbl_1_bss_8BC[i].unk0E = -1;
        if (lbl_1_bss_30.time == 1) {
            Hu3DModelScaleSet(lbl_1_bss_8BC[i].mdlId, 1.5f, 1.5f, 1.5f);
            if (i == 144) {
                lbl_1_bss_0.unk00 = Hu3DJointMotion(lbl_1_bss_8BC[i].mdlId, HuDataSelHeapReadNum(DATANUM(DATA_m609, 0x2B), HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DMotionSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_0.unk00);
            Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 1.0f);
            Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, fn_1_31F8(100.0f));
            lbl_1_bss_30.unk164 = 0.0f;
            lbl_1_bss_30.unk168 = 50.0f;
            lbl_1_bss_30.unk16C = 0.0f;
        }
    }
    lbl_1_bss_8BC[153].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[38], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_8BC[153].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_8BC[153].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_8BC[153].mdlId, 7);
    lbl_1_bss_8BC[153].pos.x = 0.0f;
    lbl_1_bss_8BC[153].pos.y = -10000.0f;
    lbl_1_bss_8BC[153].pos.z = 0.0f;
    lbl_1_bss_8BC[153].rot.x = 0.0f;
    lbl_1_bss_8BC[153].rot.y = 0.0f;
    lbl_1_bss_8BC[153].rot.z = 0.0f;
    lbl_1_bss_8BC[153].unk0E = -1;
    lbl_1_bss_0.unk02 = Hu3DJointMotion(lbl_1_bss_8BC[153].mdlId, HuDataSelHeapReadNum(DATANUM(DATA_m609, 0x2C), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_8BC[153].mdlId, lbl_1_bss_0.unk02);
    Hu3DModelAttrSet(lbl_1_bss_8BC[153].mdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(lbl_1_bss_8BC[153].mdlId, 1.0f);
    Hu3DMotionTimeSet(lbl_1_bss_8BC[153].mdlId, 0.0f);
}

void fn_1_FDE0(void)
{
    s16 i;

    for (i = 17; i <= 21; i++) {
        lbl_1_bss_8BC[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[5], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_8BC[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8BC[i].mdlId, 5);
        Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
        lbl_1_bss_8BC[i].pos.x = 0.0f;
        lbl_1_bss_8BC[i].pos.y = 0.0f;
        lbl_1_bss_8BC[i].pos.z = 0.0f;
        lbl_1_bss_8BC[i].rot.x = 0.0f;
        lbl_1_bss_8BC[i].rot.y = 0.0f;
        lbl_1_bss_8BC[i].rot.z = 0.0f;
    }
    for (i = 22; i <= 26; i++) {
        lbl_1_bss_8BC[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_6D88[6], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_8BC[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8BC[i].mdlId, 5);
        Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
        lbl_1_bss_8BC[i].pos.x = 0.0f;
        lbl_1_bss_8BC[i].pos.y = 0.0f;
        lbl_1_bss_8BC[i].pos.z = 0.0f;
        lbl_1_bss_8BC[i].rot.x = 0.0f;
        lbl_1_bss_8BC[i].rot.y = 0.0f;
        lbl_1_bss_8BC[i].rot.z = 0.0f;
    }
}

s32 fn_1_101AC(void)
{
    s16 i;
    s32 result = 0;
    s16 count = 0;
    s16 mdlNo;
    s16 vol;
    float time;
    float value;
    float rate;

    switch (lbl_1_bss_30.unk08) {
        case 0:
            if (lbl_1_bss_30.unk10 == 5) {
                fn_1_46F8(8, 5, NULL);
            }
            if (lbl_1_bss_30.unk10++ > 60) {
                fn_1_46F8(7, 4, NULL);
                lbl_1_bss_30.unk10 = 0;
                lbl_1_bss_30.unk08++;
            }
            break;
        case 1:
            fn_1_46F8(0, 5, NULL);
            Hu3DMotionSpeedSet(lbl_1_bss_8BC[5].mdlId, 1.0f);
            for (i = 0; i < 4; i++) {
                M609_MOTSTART(i, 6, 0.0f, 1.0f, 0, HU3D_MOTATTR_LOOP);
                omVibrate(lbl_1_bss_24C[i].playerNo, 20, 7, 3);
            }
            lbl_1_bss_30.unk08++;
            break;
        case 2:
            if (lbl_1_bss_70C[0].time >= 25.0f) {
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_70C[i].speed = 0.0f;
                    lbl_1_bss_70C[i].curSpeed = -1.0f;
                }
                fn_1_46F8(1, 5, NULL);
                lbl_1_bss_30.unk08++;
            }
            break;
        case 3:
            if (lbl_1_bss_24C[0].pos.y < 50.0f && lbl_1_bss_30.unk18D == 0) {
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_24C[i].pos.y = 50.0f;
                    M609_MOTSET(i, 4, 0.0f, 20.0f, 0, HU3D_MOTATTR_LOOP);
                    CharModelLandDustCreate(lbl_1_bss_24C[i].charNo, &lbl_1_bss_24C[i].pos);
                    lbl_1_bss_24C[i].unk72 = 0;
                    lbl_1_bss_24C[i].unk73 = 0;
                    mdlNo = lbl_1_bss_8BC[32].motId[i];
                    lbl_1_bss_8BC[46].unkA0 = -1.0f;
                    Hu3DModelAttrReset(lbl_1_bss_8BC[mdlNo].mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionTimeSet(lbl_1_bss_8BC[mdlNo].mdlId, 0.0f);
                    Hu3DMotionSpeedSet(lbl_1_bss_8BC[mdlNo].mdlId, 1.0f);
                    lbl_1_bss_8BC[mdlNo].unk02 = 1;
                    lbl_1_bss_8BC[mdlNo].unk0E = 46;
                    lbl_1_bss_8BC[mdlNo].pos = lbl_1_bss_8BC[32].pos;
                    omVibrate(lbl_1_bss_24C[i].playerNo, 20, 7, 3);
                }
                fn_1_46F8(2, 5, NULL);
                lbl_1_bss_30.unk18D = 1;
            } else if (lbl_1_bss_30.unk18D == 0) {
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_24C[i].unk48.y -= 1.0f;
                    lbl_1_bss_24C[i].pos.y += lbl_1_bss_24C[i].unk48.y;
                }
            }
            count = fn_1_30D8(&CRot.x, 60.0f, -44.0f, -81.0f);
            if (lbl_1_bss_24C[0].pos.y <= 50.0f && count == 0) {
                lbl_1_bss_30.unk08++;
            }
            break;
        case 4:
            lbl_1_bss_30.unk08++;
            break;
        case 5:
            time = 60.0f;
            count += fn_1_30D8(&Center.x, time, 0.0f, 257.0f);
            count += fn_1_30D8(&Center.y, time, 1454.0f, 350.0f);
            count += fn_1_30D8(&Center.z, time, -1850.0f, 274.0f);
            count += fn_1_30D8(&CRot.x, time, -81.0f, -42.0f);
            count += fn_1_30D8(&CRot.y, time, 0.0f, 30.0f);
            count += fn_1_30D8(&CRot.z, time, 0.0f, 0.0f);
            count += fn_1_30D8(&CZoom, time, 812.0f, 1587.0f);
            if (count == 0) {
                lbl_1_bss_30.unk188 = -2050.0f;
                for (i = 46; i <= 152; i++) {
                    lbl_1_bss_8BC[i].unk02 = 0;
                    Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
                    if (i >= 144 && i <= 152) {
                        lbl_1_bss_8BC[i].unk0E = -1;
                    }
                }
                Hu3DModelAttrSet(lbl_1_bss_8BC[5].mdlId, HU3D_ATTR_DISPOFF);
                lbl_1_bss_30.unk08++;
            }
            break;
        case 6:
            if (lbl_1_bss_30.unk10++ > 40) {
                for (i = 0; i < 4; i++) {
                    M609_MOTSTART(i, 5, 0.0f, 1.0f, 0, HU3D_MOTATTR_LOOP);
                }
                lbl_1_bss_30.unk10 = 0;
                lbl_1_bss_30.unk08++;
            }
            break;
        case 7:
            if (lbl_1_bss_70C[0].time >= 28.9f) {
                for (i = 0; i < 4; i++) {
                    M609_MOTSTART(i, 0, 0.0f, 1.0f, HU3D_MOTATTR_LOOP, 0);
                }
                lbl_1_bss_30.unk08++;
            }
            break;
        case 8:
            if (lbl_1_bss_30.unk10++ > 1) {
                lbl_1_bss_30.unk10 = 0;
                lbl_1_bss_30.unk08++;
            }
            break;
        case 9:
            lbl_1_bss_30.unk10++;
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_30.unk10 == i * 5 + 1) {
                    M609_MOTSET(i, 1, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                    lbl_1_bss_24C[i].unk58 = 10.0f;
                }
                if ((lbl_1_bss_24C[i].rot.y += lbl_1_bss_24C[i].unk58) >= 180.0f) {
                    lbl_1_bss_24C[i].rot.y = 180.0f;
                    lbl_1_bss_24C[i].unk58 = 180.0f;
                    M609_MOTSET(i, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                    if (i == 3) {
                        lbl_1_bss_30.unk10 = 0;
                        lbl_1_bss_30.unk08++;
                    }
                }
            }
            break;
        case 10:
            result = 1;
            break;
    }
    rate = (float)lbl_1_bss_30.volMax / 2124.0f;
    value = 1850.0f + Center.z;
    value *= rate;
    vol = value;
    fn_1_4C68(7, vol);
    if (lbl_1_bss_6B6C.target.z >= 0.0f) {
        lbl_1_bss_6B6C.target.z = 0.0f;
    } else {
        lbl_1_bss_6B6C.target.z = lbl_1_bss_24C[0].pos.z;
    }
    if (lbl_1_bss_30.unk18C != 0) {
        fn_1_6974();
    }
    if (lbl_1_bss_30.unk18D != 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_24C[i].pos.y = 50.0f + lbl_1_bss_8BC[46].pos.y;
            lbl_1_bss_24C[i].pos.z += lbl_1_bss_30.unk170;
        }
    }
    return result;
}
