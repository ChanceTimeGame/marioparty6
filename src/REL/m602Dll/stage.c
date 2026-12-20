#define _MATH_H
#define M602_STAGE_C
#include "REL/m602Dll/m602.h"

s32 fn_1_4FE8(s16 no);

/* CodeWarrior emits .bss in reverse definition order. */
s16 lbl_1_bss_23C[3];


s16 lbl_1_bss_236[3];

s16 lbl_1_bss_234;

s16 lbl_1_bss_232;

s16 lbl_1_bss_202[24];

s16 lbl_1_bss_1A2[24][2];

s16 lbl_1_bss_1A0;

M602_LIGHT lbl_1_data_278 = { 0, { 0.0f, 1500.0f, 1000.0f }, { 0.0f, -1500.0f, -1000.0f }, { 255, 255, 255, 255 } };

HU3D_PARMAN_PARAM lbl_1_data_298 = {
    20, 0, 2.0f, 180.0f, 90.0f, { 0.0f, 0.001f, 0.0f }, 0.1f, 0.0f, 16.0f, 1.0f, 2,
    { { 255, 255, 255, 255 }, { 255, 255, 255, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 255, 255, 128 }, { 255, 255, 255, 128 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

s32 lbl_1_data_2E8[2] = { DATANUM(DATA_m602, 23), DATANUM(DATA_m602, 27) };

s32 lbl_1_data_2F0[2][2] = { { DATANUM(DATA_m602, 24), DATANUM(DATA_m602, 26) }, { DATANUM(DATA_m602, 28), DATANUM(DATA_m602, 30) } };

char *lbl_1_data_370[24] = {
    "f-1", "f-2", "f-3", "f-4", "f-5", "f-6", "f-7", "f-8", "f-9", "f-10", "f-11", "f-12",
    "f-13", "f-14", "f-15", "f-16", "f-17", "f-18", "f-19", "f-20", "f-21", "f-22", "f-23", "f-24",
};

void fn_1_411C(void)
{
    s16 i;
    s16 j;
    ANIMDATA *anim;

    lbl_1_data_278.id = Hu3DGLightCreateV(&lbl_1_data_278.pos, &lbl_1_data_278.target, &lbl_1_data_278.color);
    Hu3DGLightStaticSet(lbl_1_data_278.id, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_data_278.id);
    lbl_1_bss_23C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 1), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_23C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 2), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_23C[2] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 3), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_23C[0], 8);
    Hu3DModelCameraSet(lbl_1_bss_23C[1], 8);
    Hu3DModelCameraSet(lbl_1_bss_23C[2], 8);
    Hu3DModelLayerSet(lbl_1_bss_23C[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_23C[1], 2);
    Hu3DModelLayerSet(lbl_1_bss_23C[2], 0);
    Hu3DModelShadowMapSet(lbl_1_bss_23C[2]);
    for (i = 0; i < 3; i++) {
        lbl_1_bss_236[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 13), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_236[i], 8);
        Hu3DModelLayerSet(lbl_1_bss_236[i], 2);
        Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(lbl_1_bss_236[i], 1.2f);
    }
    Hu3DModelPosSet(lbl_1_bss_236[0], -400.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_236[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_236[2], 400.0f, 0.0f, 0.0f);
    lbl_1_bss_234 = 0;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m602, 14), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_232 = Hu3DParManCreate(anim, 40, &lbl_1_data_298);
    Hu3DParManAttrSet(lbl_1_bss_232, 0x13);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_232), 1);
    Hu3DParManRotSet(lbl_1_bss_232, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(lbl_1_bss_232), 4);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(lbl_1_bss_232), 6);
    Hu3DParManPosSet(lbl_1_bss_232, 0.0f, 120.0f, 1.0f);
    lbl_1_bss_1A0 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 12), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_1A0, 8);
    Hu3DModelLayerSet(lbl_1_bss_1A0, 1);
    Hu3DModelShadowSet(lbl_1_bss_1A0);
    for (i = 0; i < 24; i++) {
        if ((i >= 0 && i <= 3) || (i >= 4 && i <= 7) || (i >= 12 && i <= 15) || (i >= 16 && i <= 19)) {
            lbl_1_bss_202[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2E8[0], HU_MEMNUM_OVL, HEAP_MODEL));
            for (j = 0; j < 2; j++) {
                lbl_1_bss_1A2[i][j] = Hu3DJointMotion(lbl_1_bss_202[i], HuDataSelHeapReadNum(lbl_1_data_2F0[0][j], HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DModelShadowSet(lbl_1_bss_202[i]);
        } else {
            lbl_1_bss_202[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2E8[1], HU_MEMNUM_OVL, HEAP_MODEL));
            for (j = 0; j < 2; j++) {
                lbl_1_bss_1A2[i][j] = Hu3DJointMotion(lbl_1_bss_202[i], HuDataSelHeapReadNum(lbl_1_data_2F0[1][j], HU_MEMNUM_OVL, HEAP_MODEL));
            }
        }
        Hu3DModelCameraSet(lbl_1_bss_202[i], 8);
        Hu3DModelLayerSet(lbl_1_bss_202[i], 1);
        Hu3DMotionSet(lbl_1_bss_202[i], lbl_1_bss_1A2[i][0]);
        Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_MOTATTR_LOOP);
        if (i == 4 || i == 16) {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelHookSet(lbl_1_bss_1A0, lbl_1_data_370[i], lbl_1_bss_202[i]);
    }
    fn_1_48B4();
    fn_1_4A98();
}

void fn_1_48B4(void)
{
    float start;
    s16 i;

    for (i = 0; i < 24; i++) {
        start = (u8)frand() % 20;
        Hu3DMotionShiftSet(lbl_1_bss_202[i], lbl_1_bss_1A2[i][1], start, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_4998(void)
{
    float start;
    s16 i;

    for (i = 0; i < 24; i++) {
        start = (u8)frand() % 60;
        Hu3DMotionShiftSet(lbl_1_bss_202[i], lbl_1_bss_1A2[i][0], start, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

s16 fn_1_4A80(void)
{
    lbl_1_bss_234 = 147;
    return 147;
}

void fn_1_4A98(void)
{
    lbl_1_bss_234 = 0;
}

void fn_1_4AAC(void)
{
    s16 i;

    if (lbl_1_bss_234 != 0 && lbl_1_bss_234 == 147) {
        HuAudFXPlay(1574);
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrReset(lbl_1_bss_236[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_236[i], 1.2f);
            Hu3DMotionTimeSet(lbl_1_bss_236[i], 0.0f);
        }
    }
    lbl_1_bss_234--;
    if (lbl_1_bss_234 <= 0) {
        lbl_1_bss_234 = 0;
    }
    if (lbl_1_bss_234 == 0) {
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_236[i], 1.2f);
        }
    }
}

void fn_1_4C84(void)
{
    Hu3DParManTimeLimitSet(lbl_1_bss_232, 480);
    Hu3DParManAttrReset(lbl_1_bss_232, 1);
    HuAudFXPlay(1577);
}

void fn_1_4CD0(s16 frameNo) { }


void fn_1_4CD4(void)
{
    s16 i;

    for (i = 0; i < 24; i++) {
        Hu3DModelAttrReset(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        if (i == 4 || i == 16) {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_4D68(void)
{
    s16 i;

    for (i = 0; i < 24; i++) {
        if ((i >= 0 && i <= 1) || (i >= 8 && i <= 9) || (i >= 12 && i <= 13) || (i >= 20 && i <= 21)) {
            Hu3DModelAttrReset(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_4E48(void)
{
    s16 i;

    for (i = 0; i < 24; i++) {
        if (i >= 0 && i <= 11 && i != 4) {
            Hu3DModelAttrReset(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_4EEC(void)
{
    s16 i;

    for (i = 0; i < 24; i++) {
        if (i >= 12 && i <= 23 && i != 16) {
            Hu3DModelAttrReset(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
    }
}

s32 fn_1_4F90(void)
{
    s32 num;
    s16 i;

    num = 0;
    for (i = 0; i < 4; i++) {
        num += fn_1_4FE8(i);
    }
    return num;
}
