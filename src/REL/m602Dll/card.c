#define _MATH_H
#include "REL/m602Dll/m602.h"

/* CodeWarrior emits .bss in reverse definition order. */
M602_CARD lbl_1_bss_A0[3];


ANIMDATA *lbl_1_bss_8C[5];

M602_ROUND lbl_1_bss_3C[10];

s16 lbl_1_bss_3A;

s16 lbl_1_bss_38;

s16 lbl_1_bss_34[2];

s16 lbl_1_bss_32;

s16 lbl_1_bss_30;

s16 lbl_1_bss_2E;

s16 lbl_1_bss_2C;

s16 lbl_1_bss_2A;

u8 lbl_1_bss_28;

ANIMDATA *lbl_1_bss_24;

s16 lbl_1_bss_20;

s32 lbl_1_data_E8[5] = {
    DATANUM(DATA_m602, 15),
    DATANUM(DATA_m602, 16),
    DATANUM(DATA_m602, 17),
    DATANUM(DATA_m602, 18),
    DATANUM(DATA_m602, 19),
};

float lbl_1_data_FC[7] = { 0.0f, 0.0f, 0.0f, 1000.0f, 0.0f, 0.0f, -1000.0f };

s32 lbl_1_data_118 = -1;

s32 lbl_1_data_11C[2] = { DATANUM(DATA_m602, 6), DATANUM(DATA_m602, 7) };

M602_CAMERA lbl_1_data_124[3] = {
    {
        1,
        20.0f, 10.0f, 5000.0f, 0.6666667f,
        0.0f, 0.0f, 192.0f, 288.0f, 0.0f, 1.0f,
        { 0.0f, 0.0f, 1800.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        2,
        20.0f, 10.0f, 5000.0f, 0.6666667f,
        192.0f, 0.0f, 192.0f, 288.0f, 0.0f, 1.0f,
        { 0.0f, 0.0f, 1800.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        4,
        20.0f, 10.0f, 5000.0f, 0.6666667f,
        384.0f, 0.0f, 192.0f, 288.0f, 0.0f, 1.0f,
        { 0.0f, 0.0f, 1800.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
};

M602_CAMERA lbl_1_data_214 = {
    4,
    20.0f, 10.0f, 5000.0f, 0.9791667f,
    0.0f, 0.0f, 576.0f, 576.0f, 0.0f, 1.0f,
    { 0.0f, -19.0f, 1200.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, -19.0f, 0.0f },
};

const HuVecF lbl_1_rodata_60 = { 0.0f, 0.0f, -160.0f };

const HuVecF lbl_1_rodata_6C = { 1.1f, 1.1f, 1.1f };

const HuVecF lbl_1_rodata_78 = { 0.0f, 0.0f, 200.0f };

const HuVecF lbl_1_rodata_84 = { 0.0f, 0.0f, -140.0f };

const HuVecF lbl_1_rodata_90 = { 0.7f, 0.8f, 0.05f };

const HuVecF lbl_1_rodata_9C = { 0.9f, 1.15f, 0.05f };

s16 fn_1_178C(void)
{
    return lbl_1_bss_20;
}

void fn_1_179C(void)
{
    s32 i;
    s32 j;
    u16 camBit;
    s16 layer;
    s32 size;

    for (i = 0; i < 3; i++) {
        Hu3DCameraCreate(lbl_1_data_124[i].bit);
        Hu3DCameraViewportSet(lbl_1_data_124[i].bit, lbl_1_data_124[i].vpX, lbl_1_data_124[i].vpY, lbl_1_data_124[i].vpW, lbl_1_data_124[i].vpH, lbl_1_data_124[i].vpNear, lbl_1_data_124[i].vpFar);
        Hu3DCameraPerspectiveSet(lbl_1_data_124[i].bit, lbl_1_data_124[i].fov, lbl_1_data_124[i].near, lbl_1_data_124[i].far, lbl_1_data_124[i].aspect);
        Hu3DCameraScissorSet(lbl_1_data_124[i].bit, lbl_1_data_124[i].vpX, lbl_1_data_124[i].vpY, lbl_1_data_124[i].vpW, lbl_1_data_124[i].vpH);
        Hu3DCameraPosSetV(lbl_1_data_124[i].bit, &lbl_1_data_124[i].pos, &lbl_1_data_124[i].up, &lbl_1_data_124[i].target);
    }
    for (i = 0; i < 5; i++) {
        lbl_1_bss_8C[i] = HuSprAnimDataRead(lbl_1_data_E8[i]);
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_A0[i].face = 0;
        lbl_1_bss_A0[i].bank = 0;
        lbl_1_bss_A0[i].time = 0;
        lbl_1_bss_A0[i].speed = 0.0f;
        lbl_1_bss_A0[i].unk48 = -1;
        lbl_1_bss_A0[i].unk4C = -1;
        for (j = 0; j < 5; j++) {
            lbl_1_bss_A0[i].modelId[j] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 0), HU_MEMNUM_OVL, HEAP_MODEL));
            if (i == 0) {
                camBit = 1;
            }
            if (i == 1) {
                camBit = 2;
            }
            if (i == 2) {
                camBit = 4;
            }
            layer = 5;
            Hu3DModelCameraSet(lbl_1_bss_A0[i].modelId[j], camBit);
            Hu3DModelLayerSet(lbl_1_bss_A0[i].modelId[j], layer);
            lbl_1_bss_A0[i].pos.x = lbl_1_bss_A0[i].pos.y = lbl_1_bss_A0[i].pos.z = 0.0f;
            lbl_1_bss_A0[i].rot.x = lbl_1_bss_A0[i].rot.z = 0.0f;
            lbl_1_bss_A0[i].rot.y = 180.0f;
            lbl_1_bss_A0[i].scale.x = lbl_1_bss_A0[i].scale.y = lbl_1_bss_A0[i].scale.z = 1.0f;
            Hu3DModelPosSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].pos);
            Hu3DModelRotSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].rot);
            Hu3DModelScaleSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].scale);
            lbl_1_bss_A0[i].animId[j] = Hu3DAnimCreate(lbl_1_bss_8C[j], lbl_1_bss_A0[i].modelId[j], "602_card");
            Hu3DAnimBankSet(lbl_1_bss_A0[i].animId[j], lbl_1_bss_A0[i].bank);
            if (j != lbl_1_bss_A0[i].face) {
                Hu3DModelAttrSet(lbl_1_bss_A0[i].modelId[j], HU3D_ATTR_DISPOFF);
            }
        }
    }
    Hu3DCameraLayerHookSet(8, 0, fn_1_2250);
    lbl_1_bss_3A = Hu3DModelCreateData(DATANUM(DATA_m602, 4));
    Hu3DModelCameraSet(lbl_1_bss_3A, 8);
    Hu3DModelLayerSet(lbl_1_bss_3A, 0);
    lbl_1_bss_24 = HuSprAnimMake(576, 288, ANIM_BMP_RGBA8);
    lbl_1_bss_24->bmp->palData = NULL;
    lbl_1_bss_24->bmp->palNum = 0;
    size = GXGetTexBufferSize(576, 288, GX_TF_RGBA8, GX_FALSE, 0);
    lbl_1_bss_24->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    lbl_1_bss_38 = Hu3DAnimCreate(lbl_1_bss_24, lbl_1_bss_3A, "test");
    lbl_1_bss_32 = 0;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_34[i] = Hu3DModelCreateData(lbl_1_data_11C[i]);
        Hu3DModelAmbSet(lbl_1_bss_34[i], 1.0f, 1.0f, 1.0f);
        if (i != 0) {
            Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_MOTATTR_LOOP);
        }
        Hu3DModelPosSet(lbl_1_bss_34[i], lbl_1_rodata_60.x, lbl_1_rodata_60.y, lbl_1_rodata_60.z);
        Hu3DModelScaleSet(lbl_1_bss_34[i], lbl_1_rodata_6C.x, lbl_1_rodata_6C.y, lbl_1_rodata_6C.z);
        Hu3DModelCameraSet(lbl_1_bss_34[i], 7);
        Hu3DModelLayerSet(lbl_1_bss_34[i], 4);
    }
    lbl_1_bss_30 = Hu3DModelCreateData(DATANUM(DATA_m602, 8));
    Hu3DModelAttrSet(lbl_1_bss_30, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_30, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_30, lbl_1_rodata_78.x, lbl_1_rodata_78.y, lbl_1_rodata_78.z);
    Hu3DModelScaleSet(lbl_1_bss_30, lbl_1_rodata_90.x, lbl_1_rodata_90.y, lbl_1_rodata_90.z);
    Hu3DModelCameraSet(lbl_1_bss_30, 7);
    Hu3DModelLayerSet(lbl_1_bss_30, 6);
    Hu3DMotionSpeedSet(lbl_1_bss_30, 4.0f);
    fn_1_39D0();
    lbl_1_bss_20 = 0;
    Hu3DBGColorSet(0, 178, 235);
    lbl_1_bss_2E = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 9), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_2E, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_2E, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_2E, 4);
    Hu3DModelLayerSet(lbl_1_bss_2E, 5);
}

void fn_1_2250(s16 layerNo)
{
    Hu3DFbCopyExec(0, 0, 576, 288, GX_TF_RGBA8, 0, lbl_1_bss_24->bmp->data);
    Hu3DZClear();
}

void fn_1_22A0(void)
{
    HuSprAnimKill(lbl_1_bss_24);
    lbl_1_bss_24 = NULL;
}

void fn_1_22DC(void)
{
    s32 i;
    s32 j;
    s16 num;
    u8 face;

    num = 0;
    if (lbl_1_bss_A0[0].unk50 > 0 || lbl_1_bss_A0[1].unk50 > 0 || lbl_1_bss_A0[2].unk50 > 0) {
        do {
            face = (u8)frand() % 5;
        } while (face == lbl_1_bss_28);
    }
    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_A0[i].unk48 >= 0 && lbl_1_bss_A0[i].unk4C >= 0 && lbl_1_bss_A0[i].unk50 > 0) {
            lbl_1_bss_A0[i].unk50--;
            if (lbl_1_bss_A0[i].unk50 <= 0) {
                fn_1_3FD0(i, lbl_1_bss_A0[i].unk48, lbl_1_bss_A0[i].unk4C);
                lbl_1_bss_A0[i].unk48 = -1;
                lbl_1_bss_A0[i].unk4C = -1;
                lbl_1_bss_A0[i].unk50 = 0;
            } else if (fn_1_2E3C(i) & 4) {
                fn_1_3FD0(i, face, 0);
            } else {
                lbl_1_bss_28 = lbl_1_bss_A0[i].face;
            }
        }
        if (lbl_1_bss_A0[i].time > 0) {
            lbl_1_bss_A0[i].rot.y += lbl_1_bss_A0[i].speed;
            if (lbl_1_bss_A0[i].rot.y >= 360.0f) {
                lbl_1_bss_A0[i].rot.y -= 360.0f;
            }
            if (lbl_1_bss_A0[i].rot.y <= -360.0f) {
                lbl_1_bss_A0[i].rot.y += 360.0f;
            }
            lbl_1_bss_A0[i].time--;
            if (lbl_1_bss_A0[i].time <= 0) {
                lbl_1_bss_A0[i].time = 0;
                lbl_1_bss_A0[i].speed = 0.0f;
                if ((-90.0f <= lbl_1_bss_A0[i].rot.y && lbl_1_bss_A0[i].rot.y <= 90.0f) || lbl_1_bss_A0[i].rot.y <= -270.0f || 270.0f <= lbl_1_bss_A0[i].rot.y) {
                    lbl_1_bss_A0[i].rot.y = 0.0f;
                } else {
                    lbl_1_bss_A0[i].rot.y = 180.0f;
                }
            }
            for (j = 0; j < 5; j++) {
                Hu3DModelRotSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].rot);
            }
            num++;
        }
    }
    if (num < 3) {
        Hu3DModelPosSet(lbl_1_bss_30, lbl_1_rodata_84.x, lbl_1_rodata_84.y, lbl_1_rodata_84.z);
        Hu3DModelScaleSet(lbl_1_bss_30, lbl_1_rodata_9C.x, lbl_1_rodata_9C.y, lbl_1_rodata_9C.z);
        Hu3DModelAttrReset(lbl_1_bss_30, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(lbl_1_bss_30, 2.0f);
    } else {
        Hu3DModelPosSet(lbl_1_bss_30, lbl_1_rodata_78.x, lbl_1_rodata_78.y, lbl_1_rodata_78.z);
        Hu3DModelScaleSet(lbl_1_bss_30, lbl_1_rodata_90.x, lbl_1_rodata_90.y, lbl_1_rodata_90.z);
        Hu3DModelAttrReset(lbl_1_bss_30, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(lbl_1_bss_30, 4.0f);
    }
    if (lbl_1_bss_32 != 0) {
        Hu3DModelAttrSet(lbl_1_bss_34[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_34[1], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_34[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_34[1], HU3D_ATTR_DISPOFF);
    }
    lbl_1_bss_32--;
    if (lbl_1_bss_32 < 0) {
        lbl_1_bss_32 = 0;
    }
}

void fn_1_2998(void)
{
    s16 time;
    s16 turns;

    time = frand() % 60 + 90;
    turns = time / 10;
    (turns % 2) ? turns-- : 0;
    if (lbl_1_bss_20 == 0) {
        turns++;
    }
    lbl_1_bss_20++;
    if (lbl_1_bss_20 > 10) {
        lbl_1_bss_20 = 10;
    }
    fn_1_2BB0(time, turns);
    turns = 0.5f + (360.0f / lbl_1_bss_A0[0].speed) * ((turns - 1) / 2.0f);
    fn_1_2CBC(lbl_1_bss_20, turns);
}

s16 fn_1_2B28(void)
{
    s16 result;

    result = fn_1_2D5C();
    if (result != 3) {
        fn_1_2C00(result, 90, 2);
        if (result == 0) {
            return 0;
        }
        if (result == 1) {
            return 1;
        }
        if (result == 2) {
            return 2;
        }
    }
    return 1;
}

void fn_1_2BB0(s16 time, s16 turns)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        fn_1_2C00(i, time, turns);
    }
}

void fn_1_2C00(s16 no, s16 time, s16 turns)
{
    if (no < 0 || no > 2) {
        return;
    }
    lbl_1_bss_A0[no].time = time;
    lbl_1_bss_A0[no].speed = (180.0f * turns) / time;
}

void fn_1_2CBC(s16 round, s32 delay)
{
    s32 i;

    round -= 1;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_A0[i].unk48 = lbl_1_bss_3C[round].face;
        lbl_1_bss_A0[i].unk4C = lbl_1_bss_3C[round].bank[i];
        lbl_1_bss_A0[i].unk50 = delay;
    }
}

s16 fn_1_2D5C(void)
{
    if (lbl_1_bss_A0[0].face == lbl_1_bss_A0[1].face && lbl_1_bss_A0[0].bank == lbl_1_bss_A0[1].bank) {
        return 2;
    }
    if (lbl_1_bss_A0[0].face == lbl_1_bss_A0[2].face && lbl_1_bss_A0[0].bank == lbl_1_bss_A0[2].bank) {
        return 1;
    }
    if (lbl_1_bss_A0[1].face == lbl_1_bss_A0[2].face && lbl_1_bss_A0[1].bank == lbl_1_bss_A0[2].bank) {
        return 0;
    }
    return 3;
}

s16 fn_1_2E3C(s16 no)
{
    if (lbl_1_bss_A0[no].time == 0) {
        if ((-90.0f < lbl_1_bss_A0[no].rot.y && lbl_1_bss_A0[no].rot.y < 90.0f) || lbl_1_bss_A0[no].rot.y < -270.0f || 270.0f < lbl_1_bss_A0[no].rot.y) {
            return 2;
        }
        return 1;
    }
    if ((-90.0f < lbl_1_bss_A0[no].rot.y && lbl_1_bss_A0[no].rot.y < 90.0f) || lbl_1_bss_A0[no].rot.y < -270.0f || 270.0f < lbl_1_bss_A0[no].rot.y) {
        return 8;
    }
    return 4;
}

void fn_1_2FDC(s16 time)
{
    if (lbl_1_bss_32 <= 0) {
        lbl_1_bss_32 = time;
    }
}

s32 fn_1_3000(s32 initF)
{
    s16 i;
    s16 j;
    s16 num;

    num = 0;
    for (i = 0; i < 3; i++) {
        if (initF) {
            lbl_1_bss_2A = 0;
            lbl_1_bss_A0[i].time = 45;
            lbl_1_bss_A0[i].speed = 270 / lbl_1_bss_A0[i].time;
        }
        if (lbl_1_bss_A0[i].time > 0) {
            lbl_1_bss_A0[i].rot.y += lbl_1_bss_A0[i].speed;
            if (lbl_1_bss_A0[i].rot.y >= 360.0f) {
                lbl_1_bss_A0[i].rot.y -= 360.0f;
            }
            if (lbl_1_bss_A0[i].rot.y <= -360.0f) {
                lbl_1_bss_A0[i].rot.y += 360.0f;
            }
            lbl_1_bss_A0[i].time--;
            if (lbl_1_bss_A0[i].time <= 0) {
                lbl_1_bss_A0[i].time = 0;
                lbl_1_bss_A0[i].speed = 0.0f;
                if ((0.0f <= lbl_1_bss_A0[i].rot.y && lbl_1_bss_A0[i].rot.y <= 180.0f) || (-360.0f <= lbl_1_bss_A0[i].rot.y && lbl_1_bss_A0[i].rot.y <= -180.0f)) {
                    lbl_1_bss_A0[i].rot.y = 90.0f;
                } else {
                    lbl_1_bss_A0[i].rot.y = 270.0f;
                }
                for (j = 0; j < 5; j++) {
                    Hu3DModelAttrSet(lbl_1_bss_A0[i].modelId[j], HU3D_ATTR_DISPOFF);
                }
                num++;
            }
            for (j = 0; j < 5; j++) {
                Hu3DModelRotSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].rot);
            }
        }
    }
    Hu3DModelAttrSet(lbl_1_bss_30, HU3D_ATTR_DISPOFF);
    if (num >= 3) {
        lbl_1_bss_2A = 1;
    }
    if (lbl_1_bss_2A > 0) {
        if (lbl_1_bss_2A > 5) {
            return 1;
        }
        lbl_1_bss_2A++;
    }
    return 0;
}

s16 fn_1_34A4(s16 frameNo)
{
    float maxTime;
    s16 i;
    s16 num;

    if (frameNo == 0) {
        fn_1_3000(1);
        lbl_1_bss_2C = 0;
    } else {
        if (lbl_1_bss_2C < 0) {
            if (lbl_1_bss_2C == -1) {
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_ATTR_DISPOFF);
                }
                Hu3DCameraViewportSet(lbl_1_data_214.bit, lbl_1_data_214.vpX, lbl_1_data_214.vpY, lbl_1_data_214.vpW, lbl_1_data_214.vpH, lbl_1_data_214.vpNear, lbl_1_data_214.vpFar);
                Hu3DCameraPerspectiveSet(lbl_1_data_214.bit, lbl_1_data_214.fov, lbl_1_data_214.near, lbl_1_data_214.far, lbl_1_data_214.aspect);
                Hu3DCameraScissorSet(lbl_1_data_214.bit, lbl_1_data_214.vpX, lbl_1_data_214.vpY, lbl_1_data_214.vpW, lbl_1_data_214.vpH);
                Hu3DCameraPosSetV(lbl_1_data_214.bit, &lbl_1_data_214.pos, &lbl_1_data_214.up, &lbl_1_data_214.target);
                Hu3DModelAttrReset(lbl_1_bss_2E, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(lbl_1_bss_2E, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_2E, HU3D_MOTATTR_LOOP);
                HuAudFXPlay(1576);
                fn_1_4C84();
                lbl_1_bss_2C--;
            }
            if (lbl_1_bss_2C < -1) {
                maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_2E);
                if (1.0f + Hu3DMotionTimeGet(lbl_1_bss_2E) >= maxTime) {
                    lbl_1_bss_2C = -512;
                    Hu3DModelAttrSet(lbl_1_bss_2E, HU3D_MOTATTR_PAUSE);
                } else {
                    lbl_1_bss_2C = -20;
                }
            }
        }
        if (lbl_1_bss_2C > 0) {
            num = 0;
            for (i = 0; i < 2; i++) {
                if (Hu3DMotionTimeGet(lbl_1_bss_34[i]) <= 50.0f || 280.0f <= Hu3DMotionTimeGet(lbl_1_bss_34[i])) {
                    Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_MOTATTR_PAUSE);
                } else {
                    num++;
                }
            }
            if (num == 0) {
                lbl_1_bss_2C = -1;
            }
        }
        if (lbl_1_bss_2C == 0) {
            if ((num = fn_1_3000(0)) != 0) {
                lbl_1_bss_2C++;
            }
        }
    }
    fn_1_3908();
    if (lbl_1_bss_2C == -512) {
        return 1;
    }
    if (lbl_1_bss_2C == -1) {
        return -1;
    }
    return 0;
}

void fn_1_3908(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (Hu3DMotionTimeGet(lbl_1_bss_34[i]) <= 50.0f || 280.0f <= Hu3DMotionTimeGet(lbl_1_bss_34[i])) {
            Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_MOTATTR_PAUSE);
        }
    }
}

void fn_1_39D0(void)
{
    s16 i;
    s16 tmp;
    s16 prev;
    s16 same;
    s16 prevSame;

    for (i = 0; i < 10; i++) {
        if (i == 0) {
            lbl_1_bss_3C[i].face = (u8)frand() % 5;
        } else {
            prev = i - 1;
            do {
                lbl_1_bss_3C[i].face = (u8)frand() % 5;
            } while (lbl_1_bss_3C[i].face == lbl_1_bss_3C[prev].face);
        }
        lbl_1_bss_3C[i].bank[0] = 0;
        lbl_1_bss_3C[i].bank[1] = (u8)frand() % 4 + 1;
        lbl_1_bss_3C[i].bank[2] = lbl_1_bss_3C[i].bank[(u8)frand() % 2];
        tmp = (u8)frand() % 10;
        if (tmp < 5) {
            tmp = lbl_1_bss_3C[i].bank[0];
            lbl_1_bss_3C[i].bank[0] = lbl_1_bss_3C[i].bank[1];
            lbl_1_bss_3C[i].bank[1] = tmp;
        }
        tmp = (u8)frand() % 10;
        if (tmp < 5) {
            tmp = lbl_1_bss_3C[i].bank[1];
            lbl_1_bss_3C[i].bank[1] = lbl_1_bss_3C[i].bank[2];
            lbl_1_bss_3C[i].bank[2] = tmp;
        }
        tmp = (u8)frand() % 10;
        if (tmp < 5) {
            tmp = lbl_1_bss_3C[i].bank[0];
            lbl_1_bss_3C[i].bank[0] = lbl_1_bss_3C[i].bank[2];
            lbl_1_bss_3C[i].bank[2] = tmp;
        }
    }
    prevSame = -1;
    same = prevSame;
    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_3C[i].bank[0] == lbl_1_bss_3C[i].bank[1]) {
            same = 2;
        } else if (lbl_1_bss_3C[i].bank[0] == lbl_1_bss_3C[i].bank[2]) {
            same = 1;
        } else {
            same = 0;
        }
        if (prevSame >= 0 && prevSame == same) {
            tmp = (u8)frand() % 100;
            if (tmp >= 4) {
                if (tmp < 52) {
                    tmp = same + 1;
                    if (tmp > 2) {
                        tmp = 0;
                    }
                    if (tmp < 0) {
                        tmp = 2;
                    }
                    prev = lbl_1_bss_3C[i].bank[same];
                    lbl_1_bss_3C[i].bank[same] = lbl_1_bss_3C[i].bank[tmp];
                    lbl_1_bss_3C[i].bank[tmp] = prev;
                } else {
                    tmp = same - 1;
                    if (tmp > 2) {
                        tmp = 0;
                    }
                    if (tmp < 0) {
                        tmp = 2;
                    }
                    prev = lbl_1_bss_3C[i].bank[same];
                    lbl_1_bss_3C[i].bank[same] = lbl_1_bss_3C[i].bank[tmp];
                    lbl_1_bss_3C[i].bank[tmp] = prev;
                }
            }
        }
        prevSame = same;
        same = -1;
    }
}

void fn_1_3FD0(s16 no, s16 face, s16 bank)
{
    s16 i;

    lbl_1_bss_A0[no].face = face;
    lbl_1_bss_A0[no].bank = bank;
    for (i = 0; i < 5; i++) {
        if (i != face) {
            Hu3DModelAttrSet(lbl_1_bss_A0[no].modelId[i], HU3D_ATTR_DISPOFF);
        }
        if (i == face) {
            Hu3DModelAttrReset(lbl_1_bss_A0[no].modelId[i], HU3D_ATTR_DISPOFF);
        }
        Hu3DAnimBankSet(lbl_1_bss_A0[no].animId[i], lbl_1_bss_A0[no].bank);
    }
}
