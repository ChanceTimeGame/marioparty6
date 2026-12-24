/* Picture quiz: the picture behind the moving gap */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
#include "REL/micquizishidll/ishi.h"

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);


/* .bss comes out in reverse definition order */
OMOBJ *lbl_1_bss_1B8C;
HU3D_MODELID lbl_1_bss_1B8A;
HU3D_MODELID lbl_1_bss_1B88;
HU3D_MODELID lbl_1_bss_1B86;
HU3D_MODELID lbl_1_bss_1B84;
HU3D_MODELID lbl_1_bss_1B80[2];
HU3D_MODELID lbl_1_bss_1B7E;
HU3D_MODELID lbl_1_bss_1B7C;
HUSPR_GROUPID lbl_1_bss_1B7A;
HU3D_MODELID lbl_1_bss_1B76[2];
HU3D_MODELID lbl_1_bss_1B74;
s32 lbl_1_bss_1B70; /* unused */
ANIMDATA *lbl_1_bss_1B6C;
HU3D_ANIMID lbl_1_bss_1B68;
float lbl_1_bss_1B64;
HU3D_ANIMID lbl_1_bss_1B60;
s32 lbl_1_bss_1B5C;
float lbl_1_bss_1B58;
float lbl_1_bss_1B54;
float lbl_1_bss_1B50;
float lbl_1_bss_1B4C;
float lbl_1_bss_1B48;
HuVecF lbl_1_bss_1B30[2];
HUPROCESS *lbl_1_bss_1B2C;
ANIMDATA *lbl_1_bss_1B28;

u32 lbl_1_data_1D18[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
OM_CAMERA_VIEW lbl_1_data_1D34 = { { 0.0f, 268.0f, -79.0f }, { -12.5f, 0.0f, 0.0f }, 2489.45f };
OM_CAMERA_VIEW lbl_1_data_1D50 = { { 76.0f, -50.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 477.0f };
u32 lbl_1_data_1D6C[11] = { 0xA40036, 0xA40037, 0xA40038, 0xA40039, 0xA4003A, 0xA4003B, 0xA4003C, 0xA4003D, 0xA4003E, 0xA4003F, 0xA40040 };
float lbl_1_data_1D98[5][2] = {
    { 2.0f, 600.0f },
    { 1.5f, 900.0f },
    { 1.0f, 1200.0f },
    { 0.5f, 1500.0f },
    { 0.5f, 1800.0f },
}; /* the width of the gap and its time, by difficulty */

void fn_1_2A164(void)
{
    s32 colorNo;
    s32 charNo;
    s32 texSize;
    GXColor color[4] = { { 255, 0, 0, 0 }, { 0, 255, 0, 0 }, { 0, 255, 0, 0 }, { 0, 255, 255, 0 } };

    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(1, 25.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(2, 25.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_1D50);
    omCameraViewSetMulti(2, &lbl_1_data_1D34);
    lbl_1_bss_1B8C = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_1B8C->work[0] = 2;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    lbl_1_bss_1B7E = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40032, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1B7E, HU3D_ATTR_DISPOFF);
    lbl_1_bss_1B8A = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40034, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1B88 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40035, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_1B8A, 0);
    Hu3DModelLayerSet(lbl_1_bss_1B88, 0);
    Hu3DModelCameraSet(lbl_1_bss_1B8A, 2);
    Hu3DModelCameraSet(lbl_1_bss_1B88, 2);
    lbl_1_bss_1B84 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002B, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1B80[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002C, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1B80[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_1B84, 2);
    Hu3DModelCameraSet(lbl_1_bss_1B80[0], 2);
    Hu3DModelCameraSet(lbl_1_bss_1B80[1], 2);
    Hu3DModelLayerSet(lbl_1_bss_1B84, 1);
    Hu3DModelLayerSet(lbl_1_bss_1B80[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_1B80[1], 1);
    lbl_1_bss_1B86 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40033, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1B86, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_1B86, 0.0f, 0.0f, -20.0f);
    Hu3DModelCameraSet(lbl_1_bss_1B86, 2);
    Hu3DModelLayerSet(lbl_1_bss_1B86, 0);
    lbl_1_bss_1B7C = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40031, HU_MEMNUM_OVL, HEAP_MODEL));
    do {
        charNo = frandmod(11);
    } while (charNo == 8);
    lbl_1_bss_1B6C = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_1D6C[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
    mqFn_122C(charNo);
    Hu3DModelCameraSet(lbl_1_bss_1B7C, 1);
    Hu3DModelLayerSet(lbl_1_bss_1B7C, 1);
    lbl_1_bss_1B7A = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_1B7A, 0, HuSprCreate(lbl_1_bss_1B6C, 10, 0));
    HuSprAttrSet(lbl_1_bss_1B7A, 0, HUSPR_ATTR_DISPOFF);
    Hu3DModelPosSet(lbl_1_bss_1B7C, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_1B7C, HU3D_ATTR_DISPOFF);
    Hu3DModelTPLvlSet(lbl_1_bss_1B7C, 1.0f);
    lbl_1_bss_1B68 = Hu3DAnimCreate(lbl_1_bss_1B6C, lbl_1_bss_1B7C, "mari02");
    Hu3DAnimBankSet(lbl_1_bss_1B68, 0);
    colorNo = frandmod(4);
    fn_1_2BDE0(lbl_1_bss_1B7C, (float)color[colorNo].r, (float)color[colorNo].g, (float)color[colorNo].b);
    lbl_1_bss_1B64 = 0.0f;
    lbl_1_bss_1B74 = Hu3DModelLink(lbl_1_bss_1B7E);
    Hu3DModelCameraSet(lbl_1_bss_1B74, 1);
    Hu3DModelLayerSet(lbl_1_bss_1B74, 1);
    Hu3DModelPosSet(lbl_1_bss_1B74, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_1B74, HU3D_ATTR_DISPOFF);
    Hu3DModelTPLvlSet(lbl_1_bss_1B74, 0.0f);
    lbl_1_bss_1B76[0] = Hu3DModelLink(lbl_1_bss_1B7E);
    lbl_1_bss_1B76[1] = Hu3DModelLink(lbl_1_bss_1B7E);
    fn_1_2BD60(lbl_1_bss_1B76[0]);
    fn_1_2BD60(lbl_1_bss_1B76[1]);
    Hu3DModelAttrReset(lbl_1_bss_1B76[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1B76[1], HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_1B76[0], 1);
    Hu3DModelCameraSet(lbl_1_bss_1B76[1], 1);
    Hu3DModelLayerSet(lbl_1_bss_1B76[0], 2);
    Hu3DModelLayerSet(lbl_1_bss_1B76[1], 2);
    lbl_1_bss_FC = 0;
    lbl_1_bss_18C = -1;
    lbl_1_bss_104 = 0.0f;
    HuMemMemoryNumSet(lbl_1_bss_1B28 = HuSprAnimMake(256, 256, 0), HU_MEMNUM_OVL);
    lbl_1_bss_1B28->bmp->palData = 0;
    lbl_1_bss_1B28->bmp->palNum = 0;
    texSize = GXGetTexBufferSize(256, 256, 6, 0, 0);
    lbl_1_bss_1B28->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, texSize, HU_MEMNUM_OVL);
    lbl_1_bss_1B60 = Hu3DAnimCreate(lbl_1_bss_1B28, lbl_1_bss_1B86, "mari02");
    Hu3DCameraLayerHookSet(2, 0, fn_1_2AEBC);
    lbl_1_bss_100 = mqFn_90D4();
    mqFn_10FD0();
    lbl_1_bss_8C = 11.111111f;
    lbl_1_bss_1B58 = lbl_1_data_1D98[lbl_1_bss_100][0];
    lbl_1_bss_1B4C = 3.5f / lbl_1_data_1D98[lbl_1_bss_100][1];
    lbl_1_bss_1B5C = 1;
    Hu3DModelPosSet(lbl_1_bss_1B76[0], -(50.0f + lbl_1_bss_1B58), 0.0f, 5.0f);
    Hu3DModelPosSet(lbl_1_bss_1B76[1], 50.0f + lbl_1_bss_1B58, 0.0f, 5.0f);
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(3);
    lbl_1_bss_1B2C = HuPrcChildCreate(fn_1_2AF88, 100, 0x1800, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_2B26C, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(104);
}

void fn_1_2ADF8(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_1B80[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_8C;
    pos[1].x += lbl_1_bss_8C;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_1B80[i], &pos[i]);
    }
}

void fn_1_2AEBC(s16 layerNo)
{
    fn_1_2AF08(0, 0, 256, 256, 6, lbl_1_bss_1B28->bmp->data);
    Hu3DZClear();
}

void fn_1_2AF08(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf)
{
    GXSetTexCopySrc(x, y, w, h);
    GXSetTexCopyDst(w, h, format, 0);
    GXCopyTex(buf, 1);
}

void fn_1_2AF88(void)
{
    s32 i;
    s32 waitF;
    float dist;
    HuVecF pos[2];

    waitF = 1;
    dist = 0.0f;
    lbl_1_bss_1B50 = 0.0f;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_1B76[i], &pos[i]);
    }
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_1B5C != 1) {
            dist += lbl_1_bss_1B50;
            if (waitF != 0) {
                if (dist >= 50.0f) {
                    HuAudFXPlay(1326);
                    waitF = 0;
                    dist = 50.0f;
                    lbl_1_bss_1B50 = -lbl_1_bss_1B54;
                } else {
                    lbl_1_bss_1B50 = lbl_1_bss_1B54;
                }
            } else if (dist <= -50.0f) {
                HuAudFXPlay(1326);
                waitF = 1;
                dist = -50.0f;
                lbl_1_bss_1B50 = lbl_1_bss_1B54;
            } else {
                lbl_1_bss_1B50 = -lbl_1_bss_1B54;
            }
            pos[0].x = dist - (50.0f + lbl_1_bss_1B58);
            pos[1].x = dist + (50.0f + lbl_1_bss_1B58);
            if (lbl_1_bss_1B5C == 2) {
                lbl_1_bss_1B50 = 0.0f;
            }
        }
        if (lbl_1_bss_1B58 >= 100.0f) {
            lbl_1_bss_1B58 = 100.0f;
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelPosSetV(lbl_1_bss_1B76[i], &pos[i]);
        }
        if (lbl_1_bss_1B5C == 0) {
            lbl_1_bss_1B54 += lbl_1_bss_1B4C;
            if (lbl_1_bss_1B54 >= 3.5f) {
                lbl_1_bss_1B54 = 3.5f;
            }
        }
    }
}

void fn_1_2B26C(void)
{
    mqFn_B664(2);
}

void fn_1_2B290(OMOBJ *obj)
{
    s32 i;
    s32 result;
    float tpLvl;
    HuVecF pos[2];

    result = mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 2;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 3;
                fn_1_1730();
                mqFn_123C();
                lbl_1_bss_1B5C = 0;
            } else {
                lbl_1_bss_104 += 1.0f;
                for (i = 0; i < 2; i++) {
                    Hu3DModelPosGet(lbl_1_bss_1B80[i], &pos[i]);
                }
                pos[0].x -= lbl_1_bss_8C;
                pos[1].x += lbl_1_bss_8C;
                for (i = 0; i < 2; i++) {
                    Hu3DModelPosSetV(lbl_1_bss_1B80[i], &pos[i]);
                }
            }
            break;
        case 3:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 9;
                lbl_1_bss_1B5C = 1;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 4;
            }
            if (result == 1) {
                lbl_1_bss_1B5C = 1;
            } else if (result == 0) {
                lbl_1_bss_1B5C = 0;
            }
            break;
        case 4:
            lbl_1_bss_1B5C = 0;
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_FC = 5;
                Hu3DModelTPLvlSet(lbl_1_bss_1B74, 0.0f);
                lbl_1_bss_104 = 0.0f;
                OSReport("LED_HINT_EFF\n");
            } else {
                tpLvl = sin(M_PI * (3.0f * lbl_1_bss_104) / 180.0);
                Hu3DModelTPLvlSet(lbl_1_bss_1B74, tpLvl);
            }
            break;
        case 5:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_FC = 6;
                lbl_1_bss_1B58 = 2.0f * lbl_1_data_1D98[lbl_1_bss_100][0];
                lbl_1_bss_104 = 0.0f;
                OSReport("LED_HINT_OPEN\n");
            } else {
                lbl_1_bss_1B58 += 2.0f * lbl_1_data_1D98[lbl_1_bss_100][0] / 120.0f;
            }
            break;
        case 6:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_FC = 7;
                lbl_1_bss_104 = 0.0f;
                OSReport("LED_HINT\n");
            }
            break;
        case 7:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_FC = 8;
                lbl_1_bss_1B58 = lbl_1_data_1D98[lbl_1_bss_100][0];
                lbl_1_bss_104 = 0.0f;
            } else {
                lbl_1_bss_1B58 -= lbl_1_data_1D98[lbl_1_bss_100][0] / 120.0f;
                OSReport("LED_HINT_CLOSE\n");
            }
            break;
        case 8:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_FC = 3;
                Hu3DModelTPLvlSet(lbl_1_bss_1B74, 0.0f);
                lbl_1_bss_104 = 0.0f;
                mqFn_1250();
                lbl_1_bss_1B5C = 0;
            } else {
                tpLvl = sin(M_PI * (3.0f * lbl_1_bss_104) / 180.0);
                Hu3DModelTPLvlSet(lbl_1_bss_1B74, tpLvl);
            }
            break;
        case 9:
            HuPrcKill(lbl_1_bss_1B2C);
            Hu3DModelPosGet(lbl_1_bss_1B76[0], &lbl_1_bss_1B30[0]);
            Hu3DModelPosGet(lbl_1_bss_1B76[1], &lbl_1_bss_1B30[1]);
            lbl_1_bss_1B48 = (-50.0f + lbl_1_bss_1B58 - lbl_1_bss_1B30[0].x) / 30.0f;
            lbl_1_bss_FC = 10;
            break;
        case 10:
            if (lbl_1_bss_104 >= 30.0f) {
                lbl_1_bss_FC = 11;
                HuAudFXPlay(1331);
                lbl_1_bss_104 = 0.0f;
            } else {
                lbl_1_bss_1B30[0].x += lbl_1_bss_1B48;
                lbl_1_bss_1B30[1].x += lbl_1_bss_1B48;
                Hu3DModelPosSetV(lbl_1_bss_1B76[0], &lbl_1_bss_1B30[0]);
                Hu3DModelPosSetV(lbl_1_bss_1B76[1], &lbl_1_bss_1B30[1]);
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 11:
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_FC = 12;
                lbl_1_bss_104 = 0.0f;
            } else {
                lbl_1_bss_1B30[0].x -= 2.5f;
                lbl_1_bss_1B30[1].x += 2.5f;
                Hu3DModelPosSetV(lbl_1_bss_1B76[0], &lbl_1_bss_1B30[0]);
                Hu3DModelPosSetV(lbl_1_bss_1B76[1], &lbl_1_bss_1B30[1]);
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 12:
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_FC = 13;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
                lbl_1_bss_104 = 0.0f;
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 13:
            if (!WipeCheck()) {
                Hu3DCameraLayerHookReset(2, 0);
                HuSprAnimKill(lbl_1_bss_1B28);
                HuMCListenerMQKill();
                HuMCClose();
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_2BD60(HU3D_MODELID modelId)
{
    HSF_MATERIAL *material;
    HSF_DATA *hsf;
    s32 i;
    HU3D_MODEL *modelP;

    modelP = &Hu3DData[(s16)modelId];
    hsf = modelP->hsf;
    material = hsf->material;
    for (i = 0; i < hsf->materialNum; i++, material++) {
        material->color[0] = 0;
        material->color[1] = 0;
        material->color[2] = 0;
    }
}

void fn_1_2BDE0(HU3D_MODELID modelId, float r, float g, float b)
{
    HSF_MATERIAL *material;
    HSF_DATA *hsf;
    s32 i;
    s32 matNo;
    HU3D_MODEL *modelP;
    HSF_ATTRIBUTE *attr;

    modelP = &Hu3DData[modelId];
    hsf = modelP->hsf;
    material = hsf->material;
    Hu3DModelAmbSet(modelId, r, g, b);
    for (matNo = 0; matNo < hsf->materialNum; matNo++, material++) {
        for (i = 0; i < material->attrNum; i++) {
            attr = &hsf->attribute[material->attr[i]];
            strcmp("vq_kao", attr->bitmap->name);
            material->color[0] = r;
            material->color[1] = g;
            material->color[2] = b;
        }
    }
}

void fn_1_2BEF8(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[0] += (float)((HuPadTrigL[1]) / 40);
    CZoomM[0] -= (float)((HuPadTrigR[1]) / 40);
    if ((HuPadBtn[1] & 4) != 0) {
        CenterM[0].y -= 0.5f;
    }
    if ((HuPadBtn[1] & 8) != 0) {
        CenterM[0].y += 0.5f;
    }
    if ((HuPadBtn[1] & 1) != 0) {
        CenterM[0].x -= 0.5f;
    }
    if ((HuPadBtn[1] & 2) != 0) {
        CenterM[0].x += 0.5f;
    }
    CRotM[0].x += 5.0f * ((float)HuPadSubStkY[1] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[1] / 44.0f);
    CZoomM[1] += (float)((HuPadTrigL[0]) / 5);
    CZoomM[1] -= (float)((HuPadTrigR[0]) / 5);
    if ((HuPadBtn[0] & 4) != 0) {
        CenterM[1].y -= 5.0f;
    }
    if ((HuPadBtn[0] & 8) != 0) {
        CenterM[1].y += 5.0f;
    }
    if ((HuPadBtn[0] & 1) != 0) {
        CenterM[1].x -= 5.0f;
    }
    if ((HuPadBtn[0] & 2) != 0) {
        CenterM[1].x += 5.0f;
    }
    CRotM[1].x += 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[1].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if ((HuPadBtnDown[0] & PAD_BUTTON_Y) != 0) {
        omCameraViewSetMulti(2, &lbl_1_data_1D34);
    }
    if ((HuPadBtnDown[1] & 2048) != 0) {
        omCameraViewSetMulti(1, &lbl_1_data_1D50);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
    print8(16, 88, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[1].x, CenterM[1].y, CenterM[1].z);
    print8(16, 100, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[1].x, CRotM[1].y, CRotM[1].z);
    print8(16, 112, 1.0f, "CZoom:%.02f", CZoomM[1]);
}
