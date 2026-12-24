/* The variety quiz with the turning cubes, which show an object together */
#include "REL/micquizishidll/ishi.h"
#include "math.h"

/* .bss comes out in reverse definition order */
s32 lbl_1_bss_1594; /* the state of the cubes */
ISHI_CUBE_ROT lbl_1_bss_1234[36];
s32 lbl_1_bss_1230; /* cubes per row */
OMOBJ *lbl_1_bss_122C;
OMOBJ *lbl_1_bss_1228;
HU3D_MODELID lbl_1_bss_1224;
ANIMDATA *lbl_1_bss_1194[36];
HUSPR_GROUPID lbl_1_bss_1190;
ISHI_CUBE_RECT lbl_1_bss_1070[36];
s32 lbl_1_bss_106C;
HU3D_MODELID lbl_1_bss_1024[36];
HuVecF lbl_1_bss_E74[36]; /* unused */
HU3D_MODELID lbl_1_bss_E70;
HuVecF lbl_1_bss_E64;
HU3D_MODELID lbl_1_bss_E62;
HU3D_MODELID lbl_1_bss_E60;
ANIMDATA *lbl_1_bss_E5C;
s32 lbl_1_bss_E58; /* the answer */
s32 lbl_1_bss_E40[6];
float lbl_1_bss_E3C;
HUPROCESS *lbl_1_bss_E38;

u32 lbl_1_data_1188[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
s16 lbl_1_data_11A4[6][2] = {
    { 958, 960 },
    { 980, 981 },
    { 985, 986 },
    { 985, 992 },
    { 938, 939 },
    { 933, 999 },
};
s32 lbl_1_data_11BC[6][2] = {
    { 30, 60 },
    { 20, 40 },
    { 30, 30 },
    { 10, 40 },
    { 0, 0 },
    { 6, 25 },
};
s32 lbl_1_data_11EC[5] = { 2, 3, 4, 5, 6 };
float lbl_1_data_1200[5] = { 10.0f, 10.0f, 10.0f, 10.0f, 10.0f };
float lbl_1_data_1214[6][2] = {
    { 60.0f, 1469.0f },
    { 45.0f, 1181.5f },
    { 70.0f, 1632.5f },
    { 50.0f, 1334.5f },
    { 100.0f, 2662.0f },
    { 50.0f, 1330.0f },
};
u32 lbl_1_data_1244[6][5] = {
    { 0xA40001, 0xA40002, 0xA40003, 0xA40004, 0xA40001 },
    { 0xA40006, 0xA40007, 0xA40008, 0xA40009, 0xA40006 },
    { 0xA4000B, 0xA4000C, 0xA4000D, 0xA4000E, 0xA4000B },
    { 0xA40015, 0xA40016, 0xA40017, 0xA40018, 0xA40015 },
    { 0xA4001B, 0xA4001C, 0xA4001D, 0xA4001E, 0xA4001B },
    { 0xA40010, 0xA40011, 0xA40012, 0xA40013, 0xA40010 },
};
u32 lbl_1_data_12BC[6] = { 0xA40000, 0xA40005, 0xA4000A, 0xA40014, 0xA4001A, 0xA4000F };
float lbl_1_data_12D4[6] = { 1.8f, 2.2f, 1.7f, 2.2f, 0.8f, 2.0f };
OM_CAMERA_VIEW lbl_1_data_12EC = { { 0.0f, 200.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 5840.0f };
OM_CAMERA_VIEW lbl_1_data_1308 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 800.0f };
HuVecF lbl_1_data_1324 = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_1330 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_133C = { 0.0f, 0.0f, -400.0f };
float lbl_1_data_1348[5] = { 1.2f, 0.8f, 0.6f, 0.48f, 0.4f };
s32 lbl_1_data_135C[5] = { 128, 84, 64, 52, 44 };
char *lbl_1_data_13A8[6] = { "v77_men1", "v77_men2", "v77_men3", "v77_men4", "v77_men5", "v77_men6" };

void fn_1_1C210(void)
{
    s32 i;
    s32 j;
    s32 temp;
    s16 temp2;
    s32 temp3;
    s32 temp4;
    float value;
    float value2;
    float value3;
    float value4;
    float value5;
    float value6;
    float value7;

    lbl_1_bss_104 = 0.0f;
    lbl_1_bss_100 = mqFn_90D4();
    lbl_1_bss_1230 = lbl_1_data_11EC[lbl_1_bss_100];
    lbl_1_bss_106C = lbl_1_data_135C[lbl_1_bss_100];
    temp = frandmod(6);
    for (i = 0; i < 6; i++) {
        lbl_1_bss_E40[i] = temp;
        temp++;
        if (temp >= 6) {
            temp = 0;
        }
    }
    mqFn_10FD0();
    lbl_1_bss_FC = 0;
    lbl_1_bss_8C = 11.111111f;
    lbl_1_bss_E58 = frandmod(6);
    lbl_1_bss_1594 = 0;
    mqFn_12B68(mqFn_9134());
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(2, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(2, &lbl_1_data_12EC);
    omCameraViewSetMulti(1, &lbl_1_data_1308);
    CenterM[0].y = lbl_1_data_1214[lbl_1_bss_E58][0];
    CZoomM[0] = lbl_1_data_1214[lbl_1_bss_E58][1];
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, OM_GRP_NONE, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 2;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_1324, &lbl_1_data_1330, &lbl_1_data_133C);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_A4 = Hu3DModelCreateData(0xA40034);
    lbl_1_bss_A2 = Hu3DModelCreateData(0xA40035);
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    Hu3DModelCameraSet(lbl_1_bss_A4, 2);
    Hu3DModelCameraSet(lbl_1_bss_A2, 2);
    lbl_1_bss_E60 = Hu3DModelCreateData(0xA40044);
    Hu3DModelPosSet(lbl_1_bss_E60, 0.0f, -100.0f, -50.0f);
    Hu3DModelCameraSet(lbl_1_bss_E60, 1);
    lbl_1_bss_1224 = Hu3DModelCreateData(0xA40042);
    Hu3DModelAttrSet(lbl_1_bss_1224, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_1224, 2);
    lbl_1_bss_A0 = Hu3DModelCreateData(0xA4002B);
    lbl_1_bss_9C[0] = Hu3DModelCreateData(0xA4002C);
    lbl_1_bss_9C[1] = Hu3DModelCreateData(0xA4002D);
    Hu3DModelCameraSet(lbl_1_bss_A0, 2);
    Hu3DModelCameraSet(lbl_1_bss_9C[0], 2);
    Hu3DModelCameraSet(lbl_1_bss_9C[1], 2);
    lbl_1_bss_E3C = 100.0f * lbl_1_data_1348[lbl_1_bss_100];
    for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
        lbl_1_bss_1194[i] = HuSprAnimMake(lbl_1_bss_106C, lbl_1_bss_106C, 0);
        HuMemMemoryNumSet(HuSprAnimMake(lbl_1_bss_106C, lbl_1_bss_106C, 0), HU_MEMNUM_OVL);
        lbl_1_bss_1194[i]->bmp->palData = 0;
        lbl_1_bss_1194[i]->bmp->palNum = 0;
        temp4 = GXGetTexBufferSize(lbl_1_bss_106C, lbl_1_bss_106C, 6, 0, 0);
        lbl_1_bss_1194[i]->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, temp4, HU_MEMNUM_OVL);
    }
    lbl_1_bss_122C = omAddObjEx(lbl_1_bss_114, 100, 1, 5, OM_GRP_NONE, fn_1_1D6BC);
    lbl_1_bss_122C->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CUBE_WORK), HU_MEMNUM_OVL);
    lbl_1_bss_122C->work[0] = lbl_1_bss_E58;
    lbl_1_bss_1228 = omAddObjEx(lbl_1_bss_114, 100, 1, 5, OM_GRP_NONE, fn_1_1D82C);
    lbl_1_bss_1228->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CUBE_WORK), HU_MEMNUM_OVL);
    lbl_1_bss_1228->work[0] = lbl_1_bss_E58;
    mqFn_122C(lbl_1_bss_E58);
    lbl_1_bss_1190 = HuSprGrpCreate(lbl_1_bss_1230 * lbl_1_bss_1230);
    for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
        HuSprGrpMemberSet(lbl_1_bss_1190, i, HuSprCreate(lbl_1_bss_1194[i], 50, 0));
        HuSprAttrSet(lbl_1_bss_1190, i, HUSPR_ATTR_DISPOFF);
    }
    fn_1_1D578();
    lbl_1_bss_E5C = HuSprAnimRead(HuDataSelHeapReadNum(0xA40043, HU_MEMNUM_OVL, HEAP_MODEL));
    temp2 = Hu3DAnimCreate(lbl_1_bss_E5C, lbl_1_bss_E60, "v77_BG");
    Hu3DAnimBankSet(temp2, lbl_1_bss_E40[0]);
    for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
        lbl_1_bss_1024[i] = Hu3DModelCreateData(0xA40041);
        Hu3DModelCameraSet(lbl_1_bss_1024[i], 2);
        Hu3DAnimCreate(lbl_1_bss_1194[i], lbl_1_bss_1024[i], "v77_men1");
        for (j = 1; j < 6; j++) {
            temp2 = Hu3DAnimCreate(lbl_1_bss_E5C, lbl_1_bss_1024[i], lbl_1_data_13A8[j]);
            Hu3DAnimBankSet(temp2, lbl_1_bss_E40[j]);
        }
    }
    value = 60.0f * lbl_1_data_1348[lbl_1_bss_100];
    for (i = 0; i < lbl_1_bss_1230; i++) {
        for (j = 0; j < lbl_1_bss_1230; j++) {
            value5 = lbl_1_bss_E3C * 0.5f + ((float)j * (lbl_1_bss_E3C + value) - (lbl_1_bss_E3C * (float)lbl_1_bss_1230 + value * (float)(lbl_1_bss_1230 - 1)) * 0.5f);
            value6 = (float)(lbl_1_bss_1230 - i) * (lbl_1_bss_E3C + value);
            value7 = -200.0f - lbl_1_bss_E3C;
            temp3 = frandmod(2);
            Hu3DModelPosSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], value5, value6, value7);
            Hu3DModelScaleSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], lbl_1_data_1348[lbl_1_bss_100], lbl_1_data_1348[lbl_1_bss_100], lbl_1_data_1348[lbl_1_bss_100]);
            if (temp3 != 0) {
                value2 = (float)frandmod(360);
                value3 = 0.0f;
                value4 = 0.0f;
                if (frandmod(2)) {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x = lbl_1_data_1200[lbl_1_bss_100] + (float)frandmod(5);
                } else {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x = -(lbl_1_data_1200[lbl_1_bss_100] + (float)frandmod(5));
                }
            } else {
                value2 = 0.0f;
                value3 = (float)frandmod(360);
                value4 = 0.0f;
                if (frandmod(2)) {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y = lbl_1_data_1200[lbl_1_bss_100] + (float)frandmod(5);
                } else {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y = -(lbl_1_data_1200[lbl_1_bss_100] + (float)frandmod(5));
                }
            }
            Hu3DModelRotSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], value2, value3, value4);
            lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x = value2;
            lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y = value3;
            lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.z = value4;
            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.z = 0.0f;
        }
    }
    lbl_1_bss_E70 = Hu3DModelCreateData(0xA40032);
    Hu3DModelPosSet(lbl_1_bss_E70, 0.0f, lbl_1_data_1214[lbl_1_bss_E58][0], 120.0f);
    Hu3DModelScaleSet(lbl_1_bss_E70, 3.0f, 3.0f, 0.0f);
    Hu3DModelCameraSet(lbl_1_bss_E70, 1);
    Hu3DModelTPLvlSet(lbl_1_bss_E70, 0.0f);
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(4);
    Hu3DCameraLayerHookSet(2, 0, fn_1_1E524);
    HuPrcChildCreate(fn_1_1E6B8, 100, 0x1800, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_1DB98, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(104);
}

void fn_1_1D578(void)
{
    s32 i;
    s32 j;
    s32 temp;
    s32 sp8;
    s32 spC;

    spC = lbl_1_bss_1230 * lbl_1_bss_1230;
    temp = lbl_1_bss_1230;
    sp8 = temp;
    for (i = 0; i < lbl_1_bss_1230; i++) {
        for (j = 0; j < lbl_1_bss_1230; j++) {
            lbl_1_bss_1070[j + i * temp].x = j * lbl_1_bss_106C - 128;
            lbl_1_bss_1070[j + i * temp].y = i * lbl_1_bss_106C - 128;
            lbl_1_bss_1070[j + i * temp].h = lbl_1_bss_106C;
            lbl_1_bss_1070[j + i * temp].w = lbl_1_bss_106C;
        }
    }
}

void fn_1_1D6BC(OMOBJ *obj)
{
    ISHI_CUBE_WORK *work;
    s32 i;
    void *temp;

    work = obj->data;
    temp = HuDataSelHeapReadNum(lbl_1_data_12BC[obj->work[0]], HU_MEMNUM_OVL, HEAP_MODEL);
    work->mdlId = Hu3DModelCreate(temp);
    for (i = 0; i < 5; i++) {
        temp = HuDataSelHeapReadNum(lbl_1_data_1244[obj->work[0]][i], HU_MEMNUM_OVL, HEAP_MODEL);
        work->motId[i] = Hu3DJointMotion(work->mdlId, temp);
    }
    work->motNo = 0;
    work->kind = obj->work[0];
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DMotionSet(work->mdlId, work->motId[0]);
    Hu3DModelPosSet(work->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(work->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(work->mdlId, 1);
    obj->objFunc = fn_1_1DA74;
}

void fn_1_1D82C(OMOBJ *obj)
{
    ISHI_CUBE_WORK *work;
    s32 i;
    void *temp;
    float value;

    work = obj->data;
    temp = HuDataSelHeapReadNum(lbl_1_data_12BC[obj->work[0]], HU_MEMNUM_OVL, HEAP_MODEL);
    lbl_1_bss_E62 = Hu3DModelCreate(temp);
    for (i = 0; i < 5; i++) {
        temp = HuDataSelHeapReadNum(lbl_1_data_1244[obj->work[0]][i], HU_MEMNUM_OVL, HEAP_MODEL);
        work->motId[i] = Hu3DJointMotion(lbl_1_bss_E62, temp);
    }
    work->motNo = 0;
    work->kind = obj->work[0];
    Hu3DModelAttrSet(lbl_1_bss_E62, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_E62, HU3D_ATTR_DISPOFF);
    Hu3DMotionSet(lbl_1_bss_E62, work->motId[0]);
    lbl_1_bss_E64.x = 0.0f;
    lbl_1_bss_E64.y = 0.0f;
    lbl_1_bss_E64.z = -300.0f;
    value = lbl_1_data_12D4[obj->work[0]];
    Hu3DModelScaleSet(lbl_1_bss_E62, value, value, value);
    Hu3DModelPosSet(lbl_1_bss_E62, lbl_1_bss_E64.x, lbl_1_bss_E64.y, lbl_1_bss_E64.z);
    Hu3DModelRotSet(lbl_1_bss_E62, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(lbl_1_bss_E62, 2);
    obj->objFunc = fn_1_1DB00;
}

void fn_1_1DA74(OMOBJ *obj)
{
    ISHI_CUBE_WORK *work;

    work = obj->data;
    Hu3DModelPosSet(work->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(work->mdlId, 0.0f, 0.0f, 0.0f);
}

void fn_1_1DB00(OMOBJ *obj)
{
    ISHI_CUBE_WORK *work;

    work = obj->data;
    Hu3DModelPosSet(lbl_1_bss_E62, lbl_1_bss_E64.x, lbl_1_bss_E64.y, lbl_1_bss_E64.z);
    Hu3DModelRotSet(lbl_1_bss_E62, 0.0f, 0.0f, 0.0f);
}

void fn_1_1DB98(void)
{
    mqFn_B664(4);
}

void fn_1_1DBBC(void)
{
    ISHI_CUBE_WORK *work;
    s32 i;
    float value;

    work = lbl_1_bss_1228->data;
    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 2;
                lbl_1_bss_104 = 0.0f;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                fn_1_192C();
                mqFn_123C();
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
                fn_1_1E460();
            }
            break;
        case 4:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 8;
                lbl_1_bss_1594 = 3;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 6;
            }
            break;
        case 6:
            if (lbl_1_bss_104 >= 120.0f) {
                OSReport("                           CUBE HINT:%f\n", lbl_1_bss_104);
                lbl_1_bss_FC = 4;
                lbl_1_bss_104 = 0.0f;
                mqFn_1250();
                lbl_1_bss_1594 = 0;
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
                lbl_1_bss_1594 = 2;
            }
            break;
        case 8:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 10;
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 10:
            lbl_1_bss_FC = 11;
            lbl_1_bss_104 = 0.0f;
            break;
        case 11:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 12;
                Hu3DModelTPLvlSet(lbl_1_bss_E70, 1.0f);
            } else {
                value = HuSin(0.75f * lbl_1_bss_104);
                Hu3DModelTPLvlSet(lbl_1_bss_E70, value);
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 12:
            Hu3DModelAttrReset(lbl_1_bss_E62, HU3D_ATTR_DISPOFF);
            lbl_1_bss_FC = 13;
            Hu3DMotionShiftSet(lbl_1_bss_E62, work->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_E38 = HuPrcChildCreate(fn_1_1E364, 100, 0x1800, 0, lbl_1_bss_114);
            lbl_1_bss_104 = 0.0f;
            break;
        case 13:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 14;
                Hu3DMotionShiftSet(lbl_1_bss_E62, work->motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                HuPrcKill(lbl_1_bss_E38);
                HuAudFXPlay(lbl_1_data_11A4[lbl_1_bss_E58][1]);
            } else {
                lbl_1_bss_E64.z += 2.0f;
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
                Hu3DModelPosSet(lbl_1_bss_E62, lbl_1_bss_E64.x, lbl_1_bss_E64.y, lbl_1_bss_E64.z);
            }
            break;
        case 14:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 14;
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
        case 15:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 16;
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 16:
            if (!WipeCheck()) {
                Hu3DCameraLayerHookReset(2, 0);
                for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
                    HuSprAnimKill(lbl_1_bss_1194[i]);
                }
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" CUBE END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_1E364(void)
{
    s16 temp;
    float value;

    temp = lbl_1_bss_E62;
    HuPrcSleep(8);
    while (1) {
        HuPrcVSleep();
        value = Hu3DMotionTimeGet(temp);
        if (value == (float)lbl_1_data_11BC[lbl_1_bss_E58][0] || value == (float)lbl_1_data_11BC[lbl_1_bss_E58][0]) {
            HuAudFXPlay(lbl_1_data_11A4[lbl_1_bss_E58][0]);
        }
    }
}

void fn_1_1E460(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_9C[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_8C;
    pos[1].x += lbl_1_bss_8C;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
}

void fn_1_1E524(s16 layerNo)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
        fn_1_1E600(lbl_1_bss_1070[i].x + 320, lbl_1_bss_1070[i].y + 240, lbl_1_bss_1070[i].w, lbl_1_bss_1070[i].h, 6, lbl_1_bss_1194[i]->bmp->data);
    }
    Hu3DZClear();
}

void fn_1_1E600(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf)
{
    GXSetTexCopySrc(x, y, w, h);
    GXSetTexCopyDst(w, h, format, 0);
    GXCopyTex(buf, 1);
}

s32 fn_1_1E680(float value)
{
    if (value < 0.0001 && value > -0.0001) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_1E6B8(void)
{
    s32 i;
    s32 j;
    s32 k;
    float value;
    float value2;
    float value3;
    float value4;
    float value5;

    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_1594 == 1) {
            for (i = 0; i < lbl_1_bss_1230; i++) {
                for (j = 0; j < lbl_1_bss_1230; j++) {
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x > 0.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x -= 0.0075f;
                        if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x <= 0.0f) {
                            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x = 0.0f;
                        }
                    } else {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x += 0.0075f;
                        if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x >= 0.0f) {
                            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x = 0.0f;
                        }
                    }
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y > 0.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y -= 0.0075f;
                        if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y <= 0.0f) {
                            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y = 0.0f;
                        }
                    } else {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y += 0.0075f;
                        if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y >= 0.0f) {
                            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y = 0.0f;
                        }
                    }
                }
            }
        } else if (lbl_1_bss_1594 == 3) {
            for (k = 0; k < 120; k++) {
                HuPrcVSleep();
                for (i = 0; i < lbl_1_bss_1230; i++) {
                    for (j = 0; j < lbl_1_bss_1230; j++) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x = fn_1_2AD8(lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x, 0.0f, 0.05f);
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y = fn_1_2AD8(lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y, 0.0f, 0.05f);
                        Hu3DModelRotSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x, lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y, lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.z);
                    }
                }
            }
            for (i = 0; i < lbl_1_bss_1230; i++) {
                for (j = 0; j < lbl_1_bss_1230; j++) {
                    Hu3DModelRotSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], 0.0f, 0.0f, 0.0f);
                }
            }
            lbl_1_bss_1594 = 4;
        } else if (lbl_1_bss_1594 == 4) {
            value = 60.0f * lbl_1_data_1348[lbl_1_bss_100];
            value2 = value * (float)(lbl_1_bss_1230 - 1) / 60.0f;
            for (k = 0; k < 60; k++) {
                HuPrcVSleep();
                for (i = 0; i < lbl_1_bss_1230; i++) {
                    for (j = 0; j < lbl_1_bss_1230; j++) {
                        value3 = lbl_1_bss_E3C * 0.5f + ((float)j * (lbl_1_bss_E3C + value) - (lbl_1_bss_E3C * (float)lbl_1_bss_1230 + value * (float)(lbl_1_bss_1230 - 1)) * 0.5f);
                        value4 = value2 * (float)k + (float)(lbl_1_bss_1230 - i) * (lbl_1_bss_E3C + value) - 2.3333333f * (float)k;
                        value5 = -200.0f - lbl_1_bss_E3C + value2 * (float)k;
                        Hu3DModelPosSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], value3, value4, value5);
                    }
                }
                value -= 60.0f * lbl_1_data_1348[lbl_1_bss_100] / 60.0f;
            }
            value = 0.0f;
            for (i = 0; i < lbl_1_bss_1230; i++) {
                for (j = 0; j < lbl_1_bss_1230; j++) {
                    value3 = lbl_1_bss_E3C * 0.5f + ((float)j * (lbl_1_bss_E3C + value) - (lbl_1_bss_E3C * (float)lbl_1_bss_1230 + value * (float)(lbl_1_bss_1230 - 1)) * 0.5f);
                    value4 = value2 * (float)k + (float)(lbl_1_bss_1230 - i) * (lbl_1_bss_E3C + value) - 140.0f;
                    value5 = -200.0f - lbl_1_bss_E3C + value2 * (float)k;
                    Hu3DModelPosSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], value3, value4, value5);
                }
            }
            HuPrcEnd();
            while (1) {
                HuPrcVSleep();
            }
        }
        if (lbl_1_bss_1594 != 3 && lbl_1_bss_1594 != 2 && lbl_1_bss_1594 != 4) {
            for (i = 0; i < lbl_1_bss_1230; i++) {
                for (j = 0; j < lbl_1_bss_1230; j++) {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x += lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x;
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x >= 360.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x = 0.0f;
                    }
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x <= -360.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x = 0.0f;
                    }
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y += lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y;
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y >= 360.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y = 0.0f;
                    }
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y <= -360.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y = 0.0f;
                    }
                    Hu3DModelRotSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x, lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y, lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.z);
                }
            }
        }
    }
}

float fn_1_1F644(s32 time, float value)
{
    float value2;

    value2 = -value / (float)time;
    return value;
}

void fn_1_1F690(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[1] += (float)(HuPadTrigL[1] / 5);
    CZoomM[1] -= (float)(HuPadTrigR[1] / 5);
    if (HuPadBtn[1] & PAD_BUTTON_DOWN) {
        CenterM[1].y -= 5.0f;
    }
    if (HuPadBtn[1] & PAD_BUTTON_UP) {
        CenterM[1].y += 5.0f;
    }
    if (HuPadBtn[1] & PAD_BUTTON_LEFT) {
        CenterM[1].x -= 5.0f;
    }
    if (HuPadBtn[1] & PAD_BUTTON_RIGHT) {
        CenterM[1].x += 5.0f;
    }
    CRotM[1].x += 5.0f * ((float)HuPadSubStkY[1] / 44.0f);
    CRotM[1].y -= 5.0f * ((float)HuPadSubStkX[1] / 44.0f);
    if (HuPadBtnDown[1] & PAD_BUTTON_Y) {
        omCameraViewSetMulti(2, &lbl_1_data_12EC);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = FONT_COLOR_YELLOW;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
    print8(16, 88, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[1].x, CenterM[1].y, CenterM[1].z);
    print8(16, 100, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[1].x, CRotM[1].y, CRotM[1].z);
    print8(16, 112, 1.0f, "CZoom:%.02f", CZoomM[1]);
}
