/* Memory quiz: the fruit around the character */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
/* and fn_1_2670 is called unprototyped */
#define fn_1_2670 fn_1_2670_proto
#include "REL/micquizishidll/ishi.h"
#undef fn_1_2670

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);

double fmod(double x, double y);
double atan2(double y, double x);

extern HU3D_MODELID mqBss_82;
extern ISHI_ITEM mqBss_258[8];

/* .bss comes out in reverse definition order */
s32 lbl_1_bss_1BE0; /* number of items */
HU3D_MODELID lbl_1_bss_1BDC;
float lbl_1_bss_1BD8;
HU3D_MODELID lbl_1_bss_1BD4;
HU3D_MODELID lbl_1_bss_1BC4[8];
HU3D_MODELID lbl_1_bss_1BB4[8];
HU3D_MODELID lbl_1_bss_1BB2;
HU3D_MODELID lbl_1_bss_1BB0;
HU3D_MODELID lbl_1_bss_1BAC[2];
s32 lbl_1_bss_1BA8;
s32 lbl_1_bss_1BA4;
s32 lbl_1_bss_1BA0; /* the item asked for */
s32 lbl_1_bss_1B9C;
s32 lbl_1_bss_1B98;
float lbl_1_bss_1B94;
float lbl_1_bss_1B90;

u32 lbl_1_data_1E88[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
OM_CAMERA_VIEW lbl_1_data_1EA4 = { { 0.0f, 187.0f, -86.0f }, { -22.14f, 0.0f, 0.0f }, 1911.5f };
HuVecF lbl_1_data_1EC0 = { 0.0f, 4000.0f, 0.0f };
HuVecF lbl_1_data_1ECC = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_1ED8 = { 0.0f, 0.0f, -200.0f };
u32 lbl_1_data_1EE4[8] = { 0xA4006A, 0xA4006B, 0xA4006C, 0xA4006D, 0xA4006E, 0xA4006F, 0xA40070, 0xA40071 };
s32 lbl_1_data_1F04[5] = { 4, 5, 6, 7, 8 }; /* number of items, by difficulty */
s32 lbl_1_data_1F18[5] = { 1, 2, 3, 3, 3 };
HuVecF lbl_1_data_1F2C[5][8] = {
    { { -190.0f, 100.0f, -230.0f }, { -70.0f, 100.0f, -170.0f }, { 70.0f, 100.0f, -170.0f }, { 190.0f, 100.0f, -230.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -250.0f, 100.0f, -370.0f }, { -160.0f, 100.0f, -210.0f }, { 0.0f, 100.0f, -150.0f }, { 160.0f, 100.0f, -210.0f }, { 250.0f, 100.0f, -370.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -260.0f, 100.0f, -390.0f }, { -180.0f, 100.0f, -220.0f }, { -70.0f, 100.0f, -170.0f }, { 70.0f, 100.0f, -170.0f }, { 180.0f, 100.0f, -220.0f }, { 260.0f, 100.0f, -390.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -260.0f, 100.0f, -410.0f }, { -200.0f, 100.0f, -260.0f }, { -110.0f, 100.0f, -180.0f }, { 0.0f, 100.0f, -150.0f }, { 110.0f, 100.0f, -180.0f }, { 200.0f, 100.0f, -260.0f }, { 260.0f, 100.0f, -410.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -220.0f, 100.0f, -520.0f }, { -250.0f, 100.0f, -360.0f }, { -170.0f, 100.0f, -210.0f }, { -60.0f, 100.0f, -160.0f }, { 60.0f, 100.0f, -160.0f }, { 170.0f, 100.0f, -210.0f }, { 250.0f, 100.0f, -360.0f }, { 220.0f, 100.0f, -520.0f } },
}; /* positions of the items */

void fn_1_2C624(void)
{
    s32 i;
    HuVecF pos;

    lbl_1_bss_100 = mqFn_90D4();
    lbl_1_bss_1BE0 = lbl_1_data_1F04[lbl_1_bss_100];
    fn_1_2E138();
    lbl_1_bss_1BA0 = frandmod(lbl_1_bss_1BE0);
    mqFn_122C(mqBss_258[lbl_1_bss_1BA0].no);
    switch (mqBss_258[lbl_1_bss_1BA0].no) {
        case 0:
            OSReport("    ANS:STRAWBERRY\n");
            break;
        case 1:
            OSReport("    ANS:MELON\n");
            break;
        case 2:
            OSReport("    ANS:APPLE\n");
            break;
        case 3:
            OSReport("    ANS:ORANGE\n");
            break;
        case 4:
            OSReport("    ANS:GRAPE\n");
            break;
        case 5:
            OSReport("    ANS:CHERRY\n");
            break;
        case 6:
            OSReport("    ANS:BANANA\n");
            break;
        case 7:
            OSReport("    ANS:PINE\n");
            break;
    }
    lbl_1_bss_FC = 0;
    lbl_1_bss_1BD8 = 7.7777777f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_1EA4);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(64, 64, 64);
    Hu3DShadowPosSet(&lbl_1_data_1EC0, &lbl_1_data_1ECC, &lbl_1_data_1ED8);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_1BDC = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40072, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1BDC, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowMapSet(lbl_1_bss_1BDC);
    Hu3DModelLayerSet(lbl_1_bss_1BDC, 0);
    lbl_1_bss_1BD4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40074, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1BD4, HU3D_ATTR_DISPOFF);
    for (i = 0; i < lbl_1_bss_1BE0; i++) {
        pos.x = lbl_1_data_1F2C[lbl_1_bss_100][i].x;
        pos.y = lbl_1_data_1F2C[lbl_1_bss_100][i].y;
        pos.z = lbl_1_data_1F2C[lbl_1_bss_100][i].z;
        lbl_1_bss_1BC4[i] = Hu3DModelLink(lbl_1_bss_1BD4);
        Hu3DModelAttrReset(lbl_1_bss_1BC4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(lbl_1_bss_1BC4[i], pos.x, pos.y, pos.z);
        Hu3DModelShadowMapSet(lbl_1_bss_1BC4[i]);
        lbl_1_bss_1BB4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40078, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_1BB4[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_1BB4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(lbl_1_bss_1BB4[i], pos.x, pos.y, 40.0f + pos.z);
        mqBss_258[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1EE4[mqBss_258[i].no], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSet(mqBss_258[i].mdlId, pos.x, pos.y, pos.z);
        Hu3DModelShadowSet(mqBss_258[i].mdlId);
    }
    mqFn_128BC();
    lbl_1_bss_1BB2 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40073, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1BB2, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1BB2, HU3D_ATTR_DISPOFF);
    lbl_1_bss_1BB0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40075, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1BAC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40076, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1BAC[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40077, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_1BB0, 3);
    Hu3DModelLayerSet(lbl_1_bss_1BAC[0], 2);
    Hu3DModelLayerSet(lbl_1_bss_1BAC[1], 2);
    HuDataDirClose(0xA40000);
    mqFn_10FD0();
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(6);
    HuPrcChildCreate(fn_1_2CE80, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(105);
}

void fn_1_2CE80(void)
{
    mqFn_CD50(6);
}

void fn_1_2CEA4(OMOBJ *obj)
{
    float rotY;
    float angle;
    HuVecF camPos;
    HuVecF itemPos;
    HuVecF dir;

    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            lbl_1_bss_104 = 0.0f;
            fn_1_2558();
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 2;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                mqFn_123C();
            } else {
                fn_1_2E074();
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 4:
            if (mqFn_1294() == 3) {
                lbl_1_bss_FC = 17;
            } else if (mqFn_1294() == 4) {
                lbl_1_bss_FC = 18;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 14;
            } else if (mqFn_1294() == 5) {
                lbl_1_bss_FC = 5;
                lbl_1_bss_1B9C = -1;
            }
            break;
        case 5:
            lbl_1_bss_1BA8 = mqFn_12238();
            lbl_1_bss_1BA4 = fn_1_2E29C(lbl_1_bss_1BA8);
        case 6:
            camPos.x = 0.0f;
            camPos.y = 0.0f;
            camPos.z = -410.0f;
            itemPos.x = lbl_1_data_1F2C[lbl_1_bss_100][lbl_1_bss_1BA4].x;
            itemPos.y = lbl_1_data_1F2C[lbl_1_bss_100][lbl_1_bss_1BA4].y;
            itemPos.z = lbl_1_data_1F2C[lbl_1_bss_100][lbl_1_bss_1BA4].z;
            dir.x = itemPos.x - camPos.x;
            dir.y = 0.0f;
            dir.z = itemPos.z - camPos.z;
            PSVECNormalize(&dir, &dir);
            angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
            rotY = fmod(angle, 360.0);
            if (0.0f > rotY) {
                rotY += 360.0f;
            }
            if (180.0f < rotY) {
                rotY -= 360.0f;
            }
            lbl_1_bss_1B90 = rotY / 90.0f;
            lbl_1_bss_1B94 = 0.0f;
            mqFn_129C8(2, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_FC = 7;
            lbl_1_bss_104 = 0.0f;
            break;
        case 7:
            if (lbl_1_bss_104 >= 90.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 8;
            } else {
                lbl_1_bss_104 += 1.0f;
                lbl_1_bss_1B94 += lbl_1_bss_1B90;
                Hu3DModelRotSet(mqBss_82, 0.0f, lbl_1_bss_1B94, 0.0f);
            }
            break;
        case 8:
            mqFn_129C8(4, 8.0f, 0);
            lbl_1_bss_104 = 0.0f;
            lbl_1_bss_FC = 9;
            break;
        case 9:
            if (lbl_1_bss_104 >= 50.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 10;
                Hu3DModelAttrSet(mqBss_82, HU3D_MOTATTR_PAUSE);
                HuPrcChildCreate(fn_1_2E2EC, 100, 0x2000, 0, lbl_1_bss_114);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 10:
            if (lbl_1_bss_104 >= 160.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 11;
                Hu3DModelAttrReset(mqBss_82, HU3D_MOTATTR_PAUSE);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 11:
            if (lbl_1_bss_104 >= 30.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 12;
                mqFn_129C8(0, 8.0f, HU3D_MOTATTR_LOOP);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 12:
            mqFn_129C8(2, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_FC = 13;
            break;
        case 13:
            if (lbl_1_bss_104 >= 90.0f) {
                lbl_1_bss_104 = 0.0f;
                if (lbl_1_bss_1B9C == -1) {
                    lbl_1_bss_FC = 4;
                } else {
                    lbl_1_bss_FC = lbl_1_bss_1B9C;
                }
                mqFn_935C();
                mqFn_129C8(0, 8.0f, HU3D_MOTATTR_LOOP);
            } else {
                lbl_1_bss_104 += 1.0f;
                lbl_1_bss_1B94 -= lbl_1_bss_1B90;
                Hu3DModelRotSet(mqBss_82, 0.0f, lbl_1_bss_1B94, 0.0f);
            }
            break;
        case 14:
            mqFn_129C8(5, 0.0f, 0);
            lbl_1_bss_FC = 15;
            break;
        case 15:
            if (lbl_1_bss_104 >= 47.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 16;
                fn_1_2E85C();
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 16:
            if (lbl_1_bss_104 >= 200.0f) {
                mqFn_129C8(0, 8.0f, HU3D_MOTATTR_LOOP);
                lbl_1_bss_FC = 4;
                mqFn_1250();
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 17:
            lbl_1_bss_FC = 20;
            break;
        case 18:
            fn_1_2670();
            lbl_1_bss_1BA4 = lbl_1_bss_1BA0;
            lbl_1_bss_FC = 6;
            lbl_1_bss_1B9C = 21;
            lbl_1_bss_1B98 = 1;
            break;
        case 21:
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 22;
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 22:
            HuAudFXPlay(971);
            mqFn_129C8(3, 16.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_FC = 20;
            break;
        case 20:
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 23;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 23:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" KOOPA END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_2DA80(void)
{
    float angle;
    float angle2;
    HuVecF camPos;
    HuVecF center;
    GXColor color;
    float rotZ;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[0] += (float)((HuPadTrigL[0]) / 5);
    CZoomM[0] -= (float)((HuPadTrigR[0]) / 5);
    if ((HuPadBtn[0] & 4) != 0) {
        CenterM[0].y -= 5.0f;
    }
    if ((HuPadBtn[0] & 8) != 0) {
        CenterM[0].y += 5.0f;
    }
    if ((HuPadBtn[0] & 1) != 0) {
        CenterM[0].z -= 5.0f;
    }
    if ((HuPadBtn[0] & 2) != 0) {
        CenterM[0].z += 5.0f;
    }
    CRotM[0].x += 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if ((HuPadBtnDown[0] & PAD_BUTTON_Y) != 0) {
        omCameraViewSetMulti(1, &lbl_1_data_1EA4);
    }
    printWin(16, 40, 384, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
    angle = CRotM[0].x;
    angle2 = CRotM[0].y;
    rotZ = CRotM[0].z;
    camPos.x = CenterM[0].x + CZoomM[0] * (sin(M_PI * angle2 / 180.0) * cos(M_PI * angle / 180.0));
    camPos.y = CenterM[0].y + CZoomM[0] * -sin(M_PI * angle / 180.0);
    camPos.z = CenterM[0].z + CZoomM[0] * (cos(M_PI * angle2 / 180.0) * cos(M_PI * angle / 180.0));
    center.x = CenterM[0].x;
    center.y = CenterM[0].y;
    center.z = CenterM[0].z;
    print8(16, 88, 1.0f, "CAMPOS X:%.02f Y:%.02f Z:%.02f\n", camPos.x, camPos.y, camPos.z);
    print8(16, 100, 1.0f, "CAMINT X:%.02f Y:%.02f Z:%.02f\n", center.x, center.y, center.z);
}

void fn_1_2E074(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_1BAC[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_1BD8;
    pos[1].x += lbl_1_bss_1BD8;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_1BAC[i], &pos[i]);
    }
}

void fn_1_2E138(void)
{
    s32 i;
    s32 fruit;

    for (i = 0; i < 8; i++) {
        mqBss_258[i].no = -1;
        mqBss_258[i].hintF = 0;
        mqBss_258[i].mdlId = 0;
        mqBss_258[i].usedF = 1;
    }
    for (i = 0; i < lbl_1_bss_1BE0; i++) {
        do {
            fruit = frandmod(8);
        } while (fn_1_2E240(fruit) == 0);
        mqBss_258[i].no = fruit;
        mqBss_258[i].usedF = 0;
    }
}

s32 fn_1_2E240(s32 itemNo)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_1BE0; i++) {
        if (itemNo == mqBss_258[i].no) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_2E29C(s32 itemNo)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (itemNo == mqBss_258[i].no) {
            return i;
        }
    }
    return -1;
}

void fn_1_2E2EC(void)
{
    s32 itemNo;
    s32 j;
    float angle;
    float scale;
    float rotY;
    float dirRot;
    HuVecF hookPos;
    HuVecF headPos;
    HuVecF dir;
    HuVecF itemPos;
    HuVecF dist;
    HuVecF vel;

    rotY = 0.0f;
    if (lbl_1_bss_1B98 != 0) {
        itemNo = lbl_1_bss_1BA4;
    } else {
        itemNo = fn_1_2E29C(lbl_1_bss_1BA8);
    }
    fn_1_2D18(mqBss_82, "g000m0-itemhook_M", &hookPos);
    fn_1_2D18(mqBss_82, "g000m0-ns_hed", &headPos);
    PSVECSubtract(&hookPos, &headPos, &dir);
    dirRot = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    Hu3DModelPosSet(lbl_1_bss_1BB2, hookPos.x, hookPos.y, hookPos.z);
    Hu3DModelRotSet(lbl_1_bss_1BB2, 15.0f, dirRot, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_1BB2, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_1BB2, HU3D_ATTR_DISPOFF);
    angle = 0.0f;
    HuAudFXPlay(1332);
    do {
        HuPrcVSleep();
        scale = sin(M_PI * angle / 180.0);
        Hu3DModelScaleSet(lbl_1_bss_1BB2, scale, scale, scale);
        angle += 3.0f;
    } while (!(angle >= 90.0f));
    Hu3DModelScaleSet(lbl_1_bss_1BB2, 1.0f, 1.0f, 1.0f);
    itemPos.x = lbl_1_data_1F2C[lbl_1_bss_100][itemNo].x;
    itemPos.y = lbl_1_data_1F2C[lbl_1_bss_100][itemNo].y;
    itemPos.z = lbl_1_data_1F2C[lbl_1_bss_100][itemNo].z;
    PSVECSubtract(&hookPos, &itemPos, &dist);
    vel.x = dist.x / 120.0f;
    vel.y = dist.y / 120.0f;
    vel.z = dist.z / 120.0f;
    angle = 90.0f;
    for (j = 0; j < 120; j++) {
        HuPrcVSleep();
        scale = sin(M_PI * angle / 180.0);
        itemPos.x += vel.x;
        itemPos.y += vel.y;
        itemPos.z += vel.z;
        angle += 0.75f;
        Hu3DModelPosSet(mqBss_258[itemNo].mdlId, itemPos.x, itemPos.y, itemPos.z);
        Hu3DModelScaleSet(mqBss_258[itemNo].mdlId, scale, scale, scale);
        Hu3DModelRotSet(mqBss_258[itemNo].mdlId, 0.0f, rotY, 0.0f);
        rotY += 10.0f;
    }
    HuAudFXPlay(1333);
    mqBss_258[itemNo].usedF = 1;
    Hu3DModelAttrSet(mqBss_258[itemNo].mdlId, HU3D_ATTR_DISPOFF);
    angle = 90.0f;
    do {
        HuPrcVSleep();
        scale = sin(M_PI * angle / 180.0);
        Hu3DModelScaleSet(lbl_1_bss_1BB2, scale, scale, scale);
        angle += 3.0f;
    } while (!(angle >= 180.0f));
    Hu3DModelScaleSet(lbl_1_bss_1BB2, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_1BB2, HU3D_ATTR_DISPOFF);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_2E85C(void)
{
    HuPrcChildCreate(fn_1_2E89C, 100, 0x1800, 0, lbl_1_bss_114);
}

void fn_1_2E89C(void)
{
    s32 i;
    s32 hintNum;
    s32 itemNo;
    s32 j;
    float angle;
    float scale;
    float scaleMax;
    s32 no[5];

    hintNum = lbl_1_data_1F18[lbl_1_bss_100];
    for (i = 0; i < hintNum; i++) {
        do {
            itemNo = frandmod(lbl_1_bss_1BE0);
        } while (itemNo == lbl_1_bss_1BA0 || mqBss_258[itemNo].hintF != 0);
        no[i] = itemNo;
        mqBss_258[itemNo].hintF = 1;
    }
    for (i = 0; i < hintNum; i++) {
        Hu3DModelAttrReset(lbl_1_bss_1BB4[no[i]], HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(lbl_1_bss_1BB4[no[i]], 0.0f, 0.0f, 0.0f);
    }
    angle = 0.0f;
    scale = 0.0f;
    do {
        HuPrcVSleep();
        scale = 2.0 * sin(M_PI * angle / 180.0);
        for (i = 0; i < hintNum; i++) {
            Hu3DModelScaleSet(lbl_1_bss_1BB4[no[i]], scale, scale, scale);
        }
        angle += 4.5f;
    } while (!(angle >= 90.0f));
    angle = 90.0f;
    scale = 2.0f;
    do {
        HuPrcVSleep();
        scale = 2.0 * sin(M_PI * angle / 180.0);
        for (i = 0; i < hintNum; i++) {
            Hu3DModelScaleSet(lbl_1_bss_1BB4[no[i]], scale, scale, scale);
        }
        angle += 2.0f;
    } while (!(angle >= 150.0f));
    HuPrcSleep(60);
    for (j = 0; j < 60; j++) {
        HuPrcVSleep();
        for (i = 0; i < hintNum; i++) {
            fn_1_2EC80(mqBss_258[no[i]].mdlId);
        }
    }
    scaleMax = scale;
    angle = 90.0f;
    do {
        HuPrcVSleep();
        scale = scaleMax * sin(M_PI * angle / 180.0);
        for (i = 0; i < hintNum; i++) {
            Hu3DModelScaleSet(lbl_1_bss_1BB4[no[i]], scale, scale, scale);
        }
        angle += 3.0f;
    } while (!(angle >= 180.0f));
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_2EC80(HU3D_MODELID modelId)
{
    HSF_MATERIAL *material;
    HSF_DATA *hsf;
    s32 i;
    HU3D_MODEL *modelP;

    modelP = &Hu3DData[(s16)modelId];
    hsf = modelP->hsf;
    material = hsf->material;
    for (i = 0; i < hsf->materialNum; i++, material++) {
        material->color[0] *= 0.9f;
        material->color[1] *= 0.9f;
        material->color[2] *= 0.9f;
    }
}
