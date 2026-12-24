/* Picture quiz: the strips of the picture change places */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
#include "REL/micquizishidll/ishi.h"

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);

/* .bss comes out in reverse definition order */
OMOBJ *lbl_1_bss_1B20;
OMOBJ *lbl_1_bss_1B1C;
OMOBJ *lbl_1_bss_1B18;
HU3D_MODELID lbl_1_bss_1B16;
HU3D_MODELID lbl_1_bss_1B14;
ANIMDATA *lbl_1_bss_1A74[ISHI_PANEL_MAX][2];
HU3D_ANIMID lbl_1_bss_1A4C[ISHI_PANEL_MAX];
s32 lbl_1_bss_1A48;
s32 lbl_1_bss_1A44; /* unused */
ISHI_PANEL lbl_1_bss_1954[ISHI_PANEL_MAX];
s32 lbl_1_bss_1950; /* unused */
HU3D_MODELID lbl_1_bss_1928[ISHI_PANEL_MAX];
HU3D_MODELID lbl_1_bss_1900[ISHI_PANEL_MAX];
HU3D_MODELID lbl_1_bss_18FC[2];
HU3D_MODELID lbl_1_bss_18F8[2];
s32 lbl_1_bss_18E4[5]; /* unused */
s32 lbl_1_bss_18E0;
HUPROCESS *lbl_1_bss_18DC;
s32 lbl_1_bss_18D8;
s32 lbl_1_bss_18D4;
s32 lbl_1_bss_18D0;

u32 lbl_1_data_19A0[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
s16 lbl_1_data_19BC[ISHI_PANEL_MAX][4] = {
    { -90, 0, 180, 10 },
    { -90, 10, 180, 10 },
    { -90, 20, 180, 10 },
    { -90, 30, 180, 10 },
    { -90, 40, 180, 10 },
    { -90, 50, 180, 10 },
    { -90, 60, 180, 10 },
    { -90, 70, 180, 10 },
    { -90, 80, 180, 10 },
    { -90, 90, 180, 10 },
    { -90, 100, 180, 10 },
    { -90, 110, 180, 10 },
    { -90, 120, 180, 10 },
    { -90, 130, 180, 10 },
    { -90, 140, 180, 10 },
    { -90, 150, 180, 10 },
    { -90, 160, 180, 10 },
    { -90, 170, 180, 10 },
    { -90, 180, 180, 10 },
    { -90, 190, 180, 10 },
}; /* x, y, w, h of the strips */
u32 lbl_1_data_1A5C[14][3] = {
    { 0x930000, 0x930026, 0x930028 },
    { 0x3B0000, 0x3B0026, 0x3B0028 },
    { 0xC50000, 0xC50026, 0xC50028 },
    { 0xF80000, 0xF80026, 0xF80028 },
    { 0xF10000, 0xF10026, 0xF10028 },
    { 0x190000, 0x190026, 0x190028 },
    { 0xEB0000, 0xEB0026, 0xEB0028 },
    { 0x350000, 0x350026, 0x350028 },
    { 0xD40000, 0xD40026, 0xD40028 },
    { 0xBC0000, 0xBC0026, 0xBC0028 },
    { 0x2F0000, 0x2F0026, 0x2F0028 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};
u32 lbl_1_data_1B04[14][3] = {
    { 0x930000, 0x930006, 0x930028 },
    { 0x3B0000, 0x3B0006, 0x3B0028 },
    { 0xC50000, 0xC50006, 0xC50028 },
    { 0xF80000, 0xF80006, 0xF80028 },
    { 0xF10000, 0xF10006, 0xF10028 },
    { 0x190000, 0x190006, 0x190028 },
    { 0xEB0000, 0xEB0006, 0xEB0028 },
    { 0x350000, 0x350006, 0x350028 },
    { 0xD40000, 0xD40006, 0xD40028 },
    { 0xBC0000, 0xBC0006, 0xBC0028 },
    { 0x2F0000, 0x2F0006, 0x2F0028 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};
u32 lbl_1_data_1BAC[14] = { 0x920000, 0x3A0000, 0xC40000, 0xF70000, 0xF00000, 0x180000, 0xEA0000, 0x340000, 0xD30000, 0xBB0000, 0x2E0000, 0, 0, 0 };
s32 lbl_1_data_1BE4[5] = { 4, 5, 7, 8, 10 }; /* number of changes, by difficulty */
unsigned int lbl_1_data_1BF8[4] = { 0x930000, 0x930006, 0x930028, 0 };
OM_CAMERA_VIEW lbl_1_data_1C08 = { { 0.0f, 200.0f, 0.0f }, { -2.04f, 0.0f, 0.0f }, 5890.0f };
OM_CAMERA_VIEW lbl_1_data_1C24 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 800.0f };
HuVecF lbl_1_data_1C40 = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_1C4C = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_1C58 = { 0.0f, 0.0f, -400.0f };

void fn_1_26810(void)
{
    s32 j;
    s32 i;
    s32 temp;
    s32 temp2;

    lbl_1_bss_104 = 0.0f;
    lbl_1_bss_100 = mqFn_90D4();
    mqFn_10FD0();
    lbl_1_bss_FC = 2;
    lbl_1_bss_8C = 11.111111f;
    do {
        temp = frandmod(11);
    } while (temp == 8);
    mqFn_122C(temp);
    mqFn_12B68(mqFn_9134());
    Hu3DCameraCreate(7);
    Hu3DCameraPerspectiveSet(4, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(4, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(4, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(2, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    omCameraViewSetMulti(4, &lbl_1_data_1C08);
    omCameraViewSetMulti(1, &lbl_1_data_1C24);
    omCameraViewSetMulti(2, &lbl_1_data_1C24);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7fda, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 3;
    CenterM[0].y = 375.0f;
    CZoomM[0] = 5172.0f;
    CenterM[1].y = 375.0f;
    CZoomM[1] = 5172.0f;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_1C40, &lbl_1_data_1C4C, &lbl_1_data_1C58);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40034, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A2 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40035, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    Hu3DModelCameraSet(lbl_1_bss_A4, 4);
    Hu3DModelCameraSet(lbl_1_bss_A2, 4);
    lbl_1_bss_1B16 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40042, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1B16, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_1B16, 4);
    lbl_1_bss_1B14 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40049, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(lbl_1_bss_1B14, 1.5f, 1.5f, 1.5f);
    Hu3DModelPosSet(lbl_1_bss_1B14, 0.0f, 0.0f, -200.0f);
    Hu3DModelCameraSet(lbl_1_bss_1B14, 4);
    lbl_1_bss_A0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002b, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002c, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002d, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_A0, 4);
    Hu3DModelCameraSet(lbl_1_bss_9C[0], 4);
    Hu3DModelCameraSet(lbl_1_bss_9C[1], 4);
    lbl_1_bss_18FC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40047, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18FC[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40047, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(lbl_1_bss_18FC[0], 0.0f, 0.0f, -300.0f);
    Hu3DModelCameraSet(lbl_1_bss_18FC[0], 1);
    Hu3DModelRotSet(lbl_1_bss_18FC[0], 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_18FC[1], 0.0f, 0.0f, -300.0f);
    Hu3DModelCameraSet(lbl_1_bss_18FC[1], 2);
    lbl_1_bss_18F8[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40048, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_18F8[0], 1);
    Hu3DModelScaleSet(lbl_1_bss_18F8[0], 1.5f, 1.5f, 1.5f);
    lbl_1_bss_18F8[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40048, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_18F8[1], 2);
    Hu3DModelScaleSet(lbl_1_bss_18F8[1], 1.5f, 1.5f, 1.5f);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 20; j++) {
            HuMemMemoryNumSet(lbl_1_bss_1A74[j][i] = HuSprAnimMake(180, 10, 0), HU_MEMNUM_OVL);
            lbl_1_bss_1A74[j][i]->bmp->palData = 0;
            lbl_1_bss_1A74[j][i]->bmp->palNum = 0;
            temp2 = GXGetTexBufferSize(180, 10, 6, 0, 0);
            lbl_1_bss_1A74[j][i]->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, temp2, HU_MEMNUM_OVL);
        }
    }
    lbl_1_bss_1B20 = omAddObjEx(lbl_1_bss_114, 100, 1, 3, -1, fn_1_27740);
    lbl_1_bss_1B20->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CHAR), HU_MEMNUM_OVL);
    lbl_1_bss_1B20->work[0] = temp;
    lbl_1_bss_1B1C = omAddObjEx(lbl_1_bss_114, 100, 1, 3, -1, fn_1_278F4);
    lbl_1_bss_1B1C->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CHAR), HU_MEMNUM_OVL);
    lbl_1_bss_1B1C->work[0] = temp;
    lbl_1_bss_1B18 = omAddObjEx(lbl_1_bss_114, 100, 1, 3, -1, fn_1_27AA8);
    lbl_1_bss_1B18->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CHAR), HU_MEMNUM_OVL);
    lbl_1_bss_1B18->work[0] = temp;
    for (j = 0; j < 20; j++) {
        lbl_1_bss_1928[j] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40045, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_1928[j], 4);
        lbl_1_bss_1A4C[j] = Hu3DAnimCreate(lbl_1_bss_1A74[j][0], lbl_1_bss_1928[j], "v77_front");
        Hu3DModelPosSet(lbl_1_bss_1928[j], 0.0f, 75.0f + (375.0f - 18.75f * (float)j - 9.375f), -200.0f);
        Hu3DModelScaleSet(lbl_1_bss_1928[j], 1.5f, 1.5f, 1.5f);
        lbl_1_bss_1900[j] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40046, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_1900[j], 4);
        Hu3DModelPosSet(lbl_1_bss_1900[j], 0.0f, 75.0f + (375.0f - 18.75f * (float)j - 9.375f), -200.0f);
        Hu3DModelScaleSet(lbl_1_bss_1900[j], 1.5f, 1.5f, 1.5f);
        Hu3DModelAttrSet(lbl_1_bss_1900[j], HU3D_ATTR_DISPOFF);
        lbl_1_bss_1954[j].no = j;
        lbl_1_bss_1954[j].pairNo = -1;
        lbl_1_bss_1954[j].usedF = 0;
    }
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(3);
    Hu3DCameraLayerHookSet(4, 0, fn_1_281AC);
    Hu3DCameraLayerHookSet(2, 0, fn_1_28288);
    lbl_1_bss_18D8 = 1;
    HuPrcChildCreate(fn_1_27C7C, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(104);
}

void fn_1_27740(OMOBJ *obj)
{
    ISHI_CHAR *charP;
    s32 i;

    charP = obj->data;
    charP->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1BAC[obj->work[0]], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_29300(charP->modelId);
    for (i = 0; i < 3; i++) {
        charP->motId[i] = Hu3DJointMotion(charP->modelId, HuDataSelHeapReadNum(lbl_1_data_1A5C[obj->work[0]][i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    charP->unk8 = 0;
    charP->charNo = obj->work[0];
    charP->pos.x = 0.0f;
    charP->pos.y = 0.0f;
    charP->pos.z = 0.0f;
    Hu3DModelAttrSet(charP->modelId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(charP->modelId, charP->motId[0]);
    Hu3DModelPosSet(charP->modelId, charP->pos.x, charP->pos.y, charP->pos.z);
    Hu3DModelRotSet(charP->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(charP->modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(charP->modelId, 1);
    Hu3DModelScaleSet(charP->modelId, 1.5f, 1.5f, 1.5f);
    obj->objFunc = fn_1_27C08;
}

void fn_1_278F4(OMOBJ *obj)
{
    ISHI_CHAR *charP;
    s32 i;

    charP = obj->data;
    charP->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1BAC[obj->work[0]], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_29300(charP->modelId);
    for (i = 0; i < 3; i++) {
        charP->motId[i] = Hu3DJointMotion(charP->modelId, HuDataSelHeapReadNum(lbl_1_data_1A5C[obj->work[0]][i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    charP->unk8 = 0;
    charP->charNo = obj->work[0];
    charP->pos.x = 0.0f;
    charP->pos.y = 0.0f;
    charP->pos.z = 0.0f;
    Hu3DModelAttrSet(charP->modelId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(charP->modelId, charP->motId[0]);
    Hu3DModelPosSet(charP->modelId, charP->pos.x, charP->pos.y, charP->pos.z);
    Hu3DModelRotSet(charP->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(charP->modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(charP->modelId, 2);
    Hu3DModelScaleSet(charP->modelId, 1.5f, 1.5f, 1.5f);
    obj->objFunc = fn_1_27C08;
}

void fn_1_27AA8(OMOBJ *obj)
{
    ISHI_CHAR *charP;

    charP = obj->data;
    charP->modelId = CharModelMotListCreate(obj->work[0], 4, lbl_1_data_1BF8, &charP->motId[0]);
    CharMotionVoiceOnSet(obj->work[0], lbl_1_data_1B04[obj->work[0]][1], 0);
    charP->unk8 = 0;
    charP->charNo = obj->work[0];
    charP->pos.x = 0.0f;
    charP->pos.y = 75.0f;
    charP->pos.z = -200.0f;
    Hu3DModelAttrSet(charP->modelId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(charP->modelId, charP->motId[0]);
    Hu3DModelPosSet(charP->modelId, charP->pos.x, charP->pos.y, charP->pos.z);
    Hu3DModelRotSet(charP->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(charP->modelId, 4);
    Hu3DModelScaleSet(charP->modelId, 1.5f, 1.5f, 1.5f);
    obj->objFunc = fn_1_27C08;
}

void fn_1_27C08(OMOBJ *obj)
{
    ISHI_CHAR *charP;

    charP = obj->data;
    Hu3DModelPosSet(charP->modelId, charP->pos.x, charP->pos.y, charP->pos.z);
    Hu3DModelRotSet(charP->modelId, 0.0f, 0.0f, 0.0f);
}

void fn_1_27C7C(void)
{
    mqFn_B664(3);
}

void fn_1_27CA0(OMOBJ *obj)
{
    HUPROCESS *proc;
    s32 temp;

    proc = 0;
    temp = mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                fn_1_1B28();
            } else {
                lbl_1_bss_104 += 1.0f;
                fn_1_280E8();
            }
            break;
        case 4:
            proc = HuPrcChildCreate(fn_1_284F0, 100, 0x1800, 0, lbl_1_bss_114);
            proc->property = (void *)lbl_1_data_1BE4[lbl_1_bss_100];
            lbl_1_bss_1A48 = 0;
            lbl_1_bss_FC = 5;
            break;
        case 5:
            if (lbl_1_bss_1A48 != 0) {
                lbl_1_bss_FC = 0;
            }
            break;
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 6;
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_18DC = HuPrcChildCreate(fn_1_28C98, 100, 0x1800, 0, lbl_1_bss_114);
                lbl_1_bss_18E0 = 1;
                mqFn_123C();
            }
            break;
        case 6:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 10;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 8;
            }
            if (temp == 1) {
                lbl_1_bss_18E0 = 0;
            } else if (temp == 0) {
                lbl_1_bss_18E0 = 1;
            }
            break;
        case 8:
            HuPrcChildCreate(fn_1_29380, 100, 0x1800, 0, lbl_1_bss_114);
            lbl_1_bss_FC = 9;
            lbl_1_bss_18E0 = 0;
            break;
        case 9:
            if (lbl_1_bss_18D0 != 0) {
                mqFn_1250();
                lbl_1_bss_FC = 6;
                lbl_1_bss_18E0 = 1;
            }
            break;
        case 10:
            lbl_1_bss_18E0 = 2;
            lbl_1_bss_FC = 11;
            break;
        case 11:
            if (lbl_1_bss_1A48 != 0) {
                HuPrcChildCreate(fn_1_294F4, 100, 0x1800, 0, lbl_1_bss_114);
                lbl_1_bss_FC = 12;
            }
            break;
        case 12:
            if (lbl_1_bss_18D4 != 0) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
                lbl_1_bss_FC = 13;
            }
            break;
        case 13:
            if (!WipeCheck()) {
                Hu3DCameraLayerHookReset(4, 0);
                Hu3DCameraLayerHookReset(2, 0);
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" CUBE END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_280E8(void)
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

void fn_1_281AC(s16 layerNo)
{
    s32 i;

    if (lbl_1_bss_18D8 == 0) {
        Hu3DZClear();
    } else {
        for (i = 0; i < 20; i++) {
            fn_1_28364(lbl_1_data_19BC[i][0] + 320, lbl_1_data_19BC[i][1] + 240, lbl_1_data_19BC[i][2], lbl_1_data_19BC[i][3], 6, lbl_1_bss_1A74[i][0]->bmp->data);
        }
        Hu3DZClear();
    }
}

void fn_1_28288(s16 layerNo)
{
    s32 i;

    if (lbl_1_bss_18D8 == 0) {
        Hu3DZClear();
    } else {
        for (i = 0; i < 20; i++) {
            fn_1_28364(lbl_1_data_19BC[i][0] + 320, lbl_1_data_19BC[i][1] + 240, lbl_1_data_19BC[i][2], lbl_1_data_19BC[i][3], 6, lbl_1_bss_1A74[i][1]->bmp->data);
        }
        Hu3DZClear();
    }
}

void fn_1_28364(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf)
{
    GXSetTexCopySrc(x, y, w, h);
    GXSetTexCopyDst(w, h, format, 0);
    GXCopyTex(buf, 0);
}

void fn_1_283E4(s32 *no1, s32 *no2)
{
    s32 temp;
    s32 temp2;

    do {
        temp = frandmod(20);
        temp2 = frandmod(20);
    } while (temp == temp2 || lbl_1_bss_1954[temp].no == -1 || lbl_1_bss_1954[temp2].no == -1 || lbl_1_bss_1954[temp].usedF != 0 || lbl_1_bss_1954[temp2].usedF != 0);
    *no1 = temp;
    *no2 = temp2;
    lbl_1_bss_1954[temp].usedF = 1;
    lbl_1_bss_1954[temp2].usedF = 1;
}

void fn_1_284F0(void)
{
    s32 i;
    s32 temp;
    s32 temp2;
    s32 temp3;
    HUPROCESS *proc;
    ISHI_CHAR *charP;
    ISHI_CHAR *charP2;
    u32 temp6;
    float value;
    float angle;
    HuVecF pos;
    HuVecF pos2;

    proc = HuPrcCurrentGet();
    temp6 = (u32)proc->property;
    for (i = 0; i < temp6; i++) {
        fn_1_283E4(&temp, &temp2);
        Hu3DModelPosGet(lbl_1_bss_1928[temp], &pos);
        Hu3DModelPosGet(lbl_1_bss_1928[temp2], &pos2);
        angle = 0.0f;
        value = 0.0f;
        Hu3DModelAttrReset(lbl_1_bss_1900[temp], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1900[temp2], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[temp], value);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[temp2], value);
        HuAudFXPlay(1327);
        do {
            HuPrcVSleep();
            value = sin(M_PI * angle / 180.0);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[temp], value);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[temp2], value);
            angle += 10.0f;
        } while (!(angle >= 90.0f));
        Hu3DModelPosSetV(lbl_1_bss_1928[temp], &pos2);
        Hu3DModelPosSetV(lbl_1_bss_1928[temp2], &pos);
        Hu3DModelPosSetV(lbl_1_bss_1900[temp], &pos2);
        Hu3DModelPosSetV(lbl_1_bss_1900[temp2], &pos);
        lbl_1_bss_1954[temp].pairNo = lbl_1_bss_1954[temp2].no;
        lbl_1_bss_1954[temp2].pairNo = lbl_1_bss_1954[temp].no;
        temp3 = lbl_1_bss_1954[temp].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp3]);
        lbl_1_bss_1A4C[temp3] = Hu3DAnimCreate(lbl_1_bss_1A74[temp3][1], lbl_1_bss_1928[temp3], "v77_front");
        temp3 = lbl_1_bss_1954[temp2].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp3]);
        lbl_1_bss_1A4C[temp3] = Hu3DAnimCreate(lbl_1_bss_1A74[temp3][1], lbl_1_bss_1928[temp3], "v77_front");
        angle = 90.0f;
        value = 1.0f;
        Hu3DModelAttrReset(lbl_1_bss_1900[temp], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1900[temp2], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[temp], value);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[temp2], value);
        do {
            HuPrcVSleep();
            value = sin(M_PI * angle / 180.0);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[temp], value);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[temp2], value);
            angle -= 10.0f;
        } while (!(angle <= 0.0f));
    }
    angle = 0.0f;
    value = 0.0f;
    for (i = 0; i < 20; i++) {
        Hu3DModelAttrReset(lbl_1_bss_1900[i], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
    }
    HuAudFXPlay(1328);
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        for (i = 0; i < 20; i++) {
            Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
        }
        angle += 3.0f;
    } while (!(angle >= 90.0f));
    Hu3DModelAttrSet(lbl_1_bss_18F8[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_18F8[1], HU3D_ATTR_DISPOFF);
    charP = lbl_1_bss_1B20->data;
    charP2 = lbl_1_bss_1B1C->data;
    Hu3DModelAttrReset(charP->modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(charP2->modelId, HU3D_ATTR_DISPOFF);
    angle = 90.0f;
    value = 1.0f;
    for (i = 0; i < 20; i++) {
        Hu3DModelAttrReset(lbl_1_bss_1900[i], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
    }
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        for (i = 0; i < 20; i++) {
            Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
        }
        angle -= 3.0f;
    } while (!(angle <= 0.0f));
    for (i = 0; i < 20; i++) {
        Hu3DModelTPLvlSet(lbl_1_bss_1900[i], 0.0f);
    }
    lbl_1_bss_1A48 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_28C98(void)
{
    s32 temp;
    float value;
    float angle;
    s32 no;
    s32 no2;
    HuVecF pos;
    HuVecF pos2;

    while (1) {
        fn_1_291E4(&no, &no2);
        Hu3DModelPosGet(lbl_1_bss_1928[no], &pos);
        Hu3DModelPosGet(lbl_1_bss_1928[no2], &pos2);
        angle = 0.0f;
        value = 0.0f;
        Hu3DModelAttrReset(lbl_1_bss_1900[no], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1900[no2], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no], value);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], value);
        HuAudFXPlay(1329);
        do {
            HuPrcVSleep();
            value = sin(M_PI * angle / 180.0);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[no], value);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], value);
            angle += 0.75f;
        } while (!(angle >= 90.0f));
        Hu3DModelPosSetV(lbl_1_bss_1928[no], &pos2);
        Hu3DModelPosSetV(lbl_1_bss_1928[no2], &pos);
        Hu3DModelPosSetV(lbl_1_bss_1900[no], &pos2);
        Hu3DModelPosSetV(lbl_1_bss_1900[no2], &pos);
        lbl_1_bss_1954[no].pairNo = lbl_1_bss_1954[no].no;
        lbl_1_bss_1954[no2].pairNo = lbl_1_bss_1954[no2].no;
        temp = lbl_1_bss_1954[no].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp]);
        lbl_1_bss_1A4C[temp] = Hu3DAnimCreate(lbl_1_bss_1A74[temp][0], lbl_1_bss_1928[temp], "v77_front");
        temp = lbl_1_bss_1954[no2].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp]);
        lbl_1_bss_1A4C[temp] = Hu3DAnimCreate(lbl_1_bss_1A74[temp][0], lbl_1_bss_1928[temp], "v77_front");
        angle = 90.0f;
        value = 1.0f;
        Hu3DModelAttrReset(lbl_1_bss_1900[no], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1900[no2], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no], value);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], value);
        do {
            HuPrcVSleep();
            value = sin(M_PI * angle / 180.0);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[no], value);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], value);
            angle -= 0.75f;
        } while (!(angle <= 0.0f));
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no], 0.0f);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], 0.0f);
        do {
            HuPrcVSleep();
        } while (lbl_1_bss_18E0 == 0);
        if (lbl_1_bss_18E0 == 2 || fn_1_29294() != 0) {
            break;
        }
        HuPrcSleep(120);
    }
    lbl_1_bss_1A48 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_291E4(s32 *no1, s32 *no2)
{
    s32 temp;

    do {
        temp = frandmod(20);
    } while (lbl_1_bss_1954[temp].pairNo == -1 || lbl_1_bss_1954[temp].no == lbl_1_bss_1954[temp].pairNo);
    *no1 = temp;
    *no2 = lbl_1_bss_1954[temp].pairNo;
}

s32 fn_1_29294(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (lbl_1_bss_1954[i].pairNo != -1 && i != lbl_1_bss_1954[i].pairNo) {
            return 0;
        }
    }
    return 1;
}

void fn_1_29300(HU3D_MODELID modelId)
{
    HSF_MATERIAL *material;
    HSF_DATA *hsf;
    s32 temp;
    HU3D_MODEL *modelP;

    modelP = &Hu3DData[(s16)modelId];
    hsf = modelP->hsf;
    material = hsf->material;
    for (temp = 0; temp < hsf->materialNum; temp++, material++) {
        material->color[0] = 0;
        material->color[1] = 0;
        material->color[2] = 0;
    }
}

void fn_1_29380(void)
{
    ISHI_CHAR *charP;
    s16 temp;
    ISHI_CHAR *charP2;
    s32 temp2;

    charP = lbl_1_bss_1B20->data;
    charP2 = lbl_1_bss_1B1C->data;
    temp2 = frandmod(2);
    if (temp2 == 0) {
        temp = 1;
    } else {
        temp = 2;
    }
    Hu3DMotionShiftSet(charP->modelId, charP->motId[temp], 0.0f, 8.0f, 0);
    Hu3DMotionShiftSet(charP2->modelId, charP->motId[temp], 0.0f, 8.0f, 0);
    HuPrcSleep(8);
    HuPrcSleep(120);
    HuPrcSleep(120);
    temp = 0;
    Hu3DMotionShiftSet(charP->modelId, charP->motId[temp], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    Hu3DMotionShiftSet(charP2->modelId, charP->motId[temp], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    HuPrcSleep(18);
    lbl_1_bss_18D0 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_294F4(void)
{
    s32 i;
    ISHI_CHAR *charP;
    s32 temp;
    HUPROCESS *proc;
    float angle;
    float value;
    s32 modeF[20];

    proc = 0;
    charP = lbl_1_bss_1B18->data;
    for (i = 0; i < 20; i++) {
        modeF[i] = -1;
    }
    angle = 0.0f;
    value = 0.0f;
    HuAudFXPlay(1329);
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        for (i = 0; i < 20; i++) {
            if (lbl_1_bss_1954[i].pairNo != -1 && lbl_1_bss_1954[i].no != lbl_1_bss_1954[i].pairNo) {
                Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
                modeF[i] = 1;
            }
        }
        angle += 0.75f;
    } while (!(angle >= 90.0f));
    for (i = 0; i < 20; i++) {
        Hu3DModelPosSet(lbl_1_bss_1928[i], 0.0f, 75.0f + (375.0f - 18.75f * (float)i - 9.375f), -200.0f);
        Hu3DModelPosSet(lbl_1_bss_1900[i], 0.0f, 75.0f + (375.0f - 18.75f * (float)i - 9.375f), -200.0f);
        temp = lbl_1_bss_1954[i].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp]);
        lbl_1_bss_1A4C[i] = Hu3DAnimCreate(lbl_1_bss_1A74[temp][0], lbl_1_bss_1928[temp], "v77_front");
        lbl_1_bss_1954[i].pairNo = lbl_1_bss_1954[i].no;
    }
    angle = 90.0f;
    value = 1.0f;
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        for (i = 0; i < 20; i++) {
            if (modeF[i] == 1) {
                Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
            }
        }
        angle += 0.75f;
    } while (!(angle >= 180.0f));
    for (i = 0; i < 20; i++) {
        proc = HuPrcChildCreate(fn_1_29A0C, 100, 0x1800, 0, lbl_1_bss_114);
        proc->property = (void *)i;
        HuPrcSleep(5);
    }
    HuPrcSleep(60);
    lbl_1_bss_18D8 = 0;
    for (i = 0; i < 20; i++) {
        Hu3DModelKill(lbl_1_bss_1928[i]);
    }
    Hu3DCameraScissorSet(1, 0, 0, 0, 0);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    HuAudFXPlay(lbl_1_data_458[charP->charNo]);
    Hu3DMotionShiftSet(charP->modelId, charP->motId[1], 0.0f, 8.0f, 0);
    HuPrcSleep(120);
    HuPrcSleep(60);
    lbl_1_bss_18D4 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_29A0C(void)
{
    s32 temp;
    HUPROCESS *proc;
    float angle;
    float value;
    HuVecF pos;

    proc = HuPrcCurrentGet();
    temp = (s32)proc->property;
    Hu3DModelPosGet(lbl_1_bss_1928[temp], &pos);
    angle = 0.0f;
    HuAudFXPlay(1330);
    do {
        HuPrcVSleep();
        value = 1000.0 * sin(M_PI * angle / 180.0);
        Hu3DModelPosSet(lbl_1_bss_1928[temp], pos.x, pos.y + value, pos.z);
        angle += 3.0f;
    } while (!(angle >= 90.0f));
    Hu3DModelAttrSet(lbl_1_bss_1928[temp], HU3D_ATTR_DISPOFF);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_29B20(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[2] += (float)((HuPadTrigL[0]) / 5);
    CZoomM[2] -= (float)((HuPadTrigR[0]) / 5);
    if ((HuPadBtn[0] & 4) != 0) {
        CenterM[2].y -= 5.0f;
    }
    if ((HuPadBtn[0] & 8) != 0) {
        CenterM[2].y += 5.0f;
    }
    if ((HuPadBtn[0] & 1) != 0) {
        CenterM[2].x -= 5.0f;
    }
    if ((HuPadBtn[0] & 2) != 0) {
        CenterM[2].x += 5.0f;
    }
    CRotM[2].x += 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[2].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if ((HuPadBtnDown[0] & PAD_BUTTON_Y) != 0) {
        omCameraViewSetMulti(4, &lbl_1_data_1C08);
    }
    CZoomM[2] += (float)((HuPadTrigL[1]) / 5);
    CZoomM[2] -= (float)((HuPadTrigR[1]) / 5);
    if ((HuPadBtn[1] & 4) != 0) {
        CenterM[2].y -= 5.0f;
    }
    if ((HuPadBtn[1] & 8) != 0) {
        CenterM[2].y += 5.0f;
    }
    if ((HuPadBtn[1] & 1) != 0) {
        CenterM[2].x -= 5.0f;
    }
    if ((HuPadBtn[1] & 2) != 0) {
        CenterM[2].x += 5.0f;
    }
    CRotM[2].x += 5.0f * ((float)HuPadSubStkY[1] / 44.0f);
    CRotM[2].y -= 5.0f * ((float)HuPadSubStkX[1] / 44.0f);
    if ((HuPadBtnDown[1] & 2048) != 0) {
        omCameraViewSetMulti(1, &lbl_1_data_1C24);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[2].x, CenterM[2].y, CenterM[2].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[2].x, CRotM[2].y, CRotM[2].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[2]);
}
