/* The introduction: the list of the characters */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
#include "REL/micquizishidll/ishi.h"

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);

/* .bss comes out in reverse definition order */
s32 lbl_1_bss_1CC4; /* the page of the character select, 0 to 5 */
HU3D_MODELID lbl_1_bss_1CB0[ISHI_CHAR_MAX];
HU3D_MOTIONID lbl_1_bss_1C60[ISHI_CHAR_MAX][4];
HU3D_MODELID lbl_1_bss_1C54[ISHI_NPC_MAX];
HU3D_MOTIONID lbl_1_bss_1C24[ISHI_NPC_MAX][4];
s32 lbl_1_bss_1C18[3]; /* the characters on the page */
HUMC_CONTEXTID lbl_1_bss_1C16;
HUWINID lbl_1_bss_1C12[2]; /* the names on a page of two */
HUWINID lbl_1_bss_1C0C[3]; /* the names on a page of three */
s32 lbl_1_bss_1C08;
s32 lbl_1_bss_1C04;
HUMC_RESPONSE *lbl_1_bss_1C00;

u32 lbl_1_data_2370[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
u32 lbl_1_data_238C[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 0x21000C, 0x21000D, 0x21000E, 0x21000F, 0x210010, 0x210011 };
u32 lbl_1_data_23CC[10] = { 0x920000, 0x3A0000, 0xC40000, 0xF70000, 0xF00000, 0x180000, 0xEA0000, 0x340000, 0xBB0000, 0x2E0000 };
u32 lbl_1_data_23F4[10] = { 0x930000, 0x3B0000, 0xC50000, 0xF80000, 0xF10000, 0x190000, 0xEB0000, 0x350000, 0xBC0000, 0x2F0000 };
u32 lbl_1_data_241C[10] = { 0x920000, 0x3A0000, 0xC40000, 0xF70000, 0xF00000, 0x180000, 0xEA0000, 0x340000, 0xBB0000, 0x2E0000 };
u32 lbl_1_data_2444[10][4] = {
    { 0x930000, 0x930001, 0x930002, 0x930024 },
    { 0x3B0000, 0x3B0001, 0x3B0002, 0x3B0024 },
    { 0xC50000, 0xC50001, 0xC50002, 0xC50024 },
    { 0xF80000, 0xF80001, 0xF80002, 0xF80024 },
    { 0xF10000, 0xF10001, 0xF10002, 0xF10024 },
    { 0x190000, 0x190001, 0x190002, 0x190024 },
    { 0xEB0000, 0xEB0001, 0xEB0002, 0xEB0024 },
    { 0x350000, 0x350001, 0x350002, 0x350024 },
    { 0xBC0000, 0xBC0001, 0xBC0002, 0xBC0024 },
    { 0x2F0000, 0x2F0001, 0x2F0002, 0x2F0024 },
};
u32 lbl_1_data_24E4[6][4] = {
    { 0xA40001, 0xA40002, 0xA40003, 0xA40004 },
    { 0xA40006, 0xA40007, 0xA40008, 0xA40009 },
    { 0xA4000B, 0xA4000C, 0xA4000D, 0xA4000E },
    { 0xA40015, 0xA40016, 0xA40017, 0xA40019 },
    { 0xA4001B, 0xA40020, 0xA40021, 0xA4001F },
    { 0xA40010, 0xA40011, 0xA40012, 0xA40013 },
};
u32 lbl_1_data_2544[6] = { 0xA40000, 0xA40005, 0xA4000A, 0xA40014, 0xA4001A, 0xA4000F };
s16 lbl_1_data_255C[16] = { 579, 555, 699, 795, 747, 483, 771, 507, 651, 531, 960, 981, 986, 992, 939, 999 }; /* the voices */
HuVecF lbl_1_data_257C = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_2588 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_2594 = { 0.0f, 0.0f, -400.0f };
OM_CAMERA_VIEW lbl_1_data_25A0 = { { 0.0f, 195.0f, 0.0f }, { -6.3f, 0.0f, 0.0f }, 6195.0f };
HuVecF lbl_1_data_25BC[6][3] = {
    { { -75.0f, 0.0f, -150.0f }, { 75.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -150.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -150.0f }, { 150.0f, 0.0f, -150.0f } },
    { { -150.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -150.0f }, { 150.0f, 0.0f, -150.0f } },
    { { -75.0f, 0.0f, -150.0f }, { 75.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -150.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -150.0f }, { 150.0f, 0.0f, -150.0f } },
    { { -150.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -150.0f }, { 150.0f, 0.0f, -150.0f } },
}; /* positions on each page */
s32 lbl_1_data_2694[6][3] = {
    { 0, 1, -1 },
    { 2, 3, 4 },
    { 2, 3, 4 },
    { 9, 10, -1 },
    { 0, 0, 0 },
    { 0, 0, 0 },
}; /* unused */


void fn_1_2F890(void)
{
    s32 i;
    HUWIN *winP;

    lbl_1_bss_104 += 1.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_25A0);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_257C, &lbl_1_data_2588, &lbl_1_data_2594);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40022, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A2 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40081, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    lbl_1_bss_A0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002B, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002C, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002D, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1CC4 = 0;
    for (i = 0; i < 10; i++) {
        lbl_1_bss_1CB0[i] = -1;
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_1C54[i] = -1;
    }
    fn_1_31548(0);
    mqFn_B638();
    HuMCInit(0);
    HuMCSelWinCreate(-10000.0f, 88.0f);
    lbl_1_bss_1C16 = HuMCContextCreate("/mic/ctx/micquiz_mix");
    HuMCSelWinItemSet(0x21004E, 3, 0);
    lbl_1_bss_FC = 0;
    lbl_1_bss_1C12[0] = HuWinCreate(148.0f, 150.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C12[0]];
    winP->mesRectY += 4;
    lbl_1_bss_1C12[1] = HuWinCreate(300.0f, 150.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C12[1]];
    winP->mesRectY += 4;
    for (i = 0; i < 2; i++) {
        HuWinMesSpeedSet(lbl_1_bss_1C12[i], 0);
        HuWinAttrSet(lbl_1_bss_1C12[i], 2048);
        HuWinExOpen(lbl_1_bss_1C12[i]);
        HuWinDispOff(lbl_1_bss_1C12[i]);
    }
    lbl_1_bss_1C0C[0] = HuWinCreate(148.0f, 170.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C0C[0]];
    winP->mesRectY += 4;
    lbl_1_bss_1C0C[1] = HuWinCreate(228.0f, 120.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C0C[1]];
    winP->mesRectY += 4;
    lbl_1_bss_1C0C[2] = HuWinCreate(300.0f, 170.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C0C[2]];
    winP->mesRectY += 4;
    for (i = 0; i < 3; i++) {
        HuWinMesSpeedSet(lbl_1_bss_1C0C[i], 0);
        HuWinAttrSet(lbl_1_bss_1C0C[i], 2048);
        HuWinExOpen(lbl_1_bss_1C0C[i]);
        HuWinDispOff(lbl_1_bss_1C0C[i]);
    }
}

void fn_1_2FFA4(OMOBJ *obj)
{
    switch (lbl_1_bss_FC) {
        case 0:
            if (!WipeCheck()) {
                lbl_1_bss_FC = 1;
                HuPrcChildCreate(fn_1_326F0, 100, 0x1800, 0, lbl_1_bss_114);
                HuPrcChildCreate(fn_1_31F4C, 100, 0x1800, 0, lbl_1_bss_114);
            }
            break;
        case 1:
            if (lbl_1_bss_1C04 != 0) {
                lbl_1_bss_FC = 2;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 3;
                fn_1_30FD8(0);
                fn_1_3066C(1, 0);
            } else {
                lbl_1_bss_104 += 1.0f;
                fn_1_301DC();
            }
            break;
        case 3:
            if (lbl_1_bss_1C08 != 0) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                OSReport("                           START2\n");
                HuPrcChildCreate(fn_1_31DF0, 100, 0x1800, 0, lbl_1_bss_114);
                if (HuMCSelWinCheck() != 0) {
                    mqFn_1FC0(10);
                } else {
                    mqFn_1FC0(9);
                }
            }
            break;
        case 5:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_301DC(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_9C[i], &pos[i]);
    }
    pos[0].x -= 8.888889f;
    pos[1].x += 8.888889f;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
}

void fn_1_302A0(void)
{
    GXColor color;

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
        omCameraViewSetMulti(1, &lbl_1_data_25A0);
    }
    printWin(16, 40, 384, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
}

void fn_1_3066C(s32 dispF, s32 dir)
{
    s32 k;
    s16 charNo;
    s32 i;
    s32 charNum;
    s32 j;
    s32 ofs;
    float posX;
    float speed;
    float speed2;
    HuVecF pos;

    lbl_1_bss_1C08 = 0;
    if (lbl_1_bss_1CC4 == 0) {
        charNum = 2;
        ofs = 0;
    } else if (lbl_1_bss_1CC4 == 3) {
        charNum = 2;
        ofs = 1;
    } else {
        charNum = 3;
        ofs = 1;
    }
    if (dispF != 0) {
        for (i = 0; i < 3; i++) {
            HuWinDispOff(lbl_1_bss_1C0C[i]);
        }
        for (i = 0; i < 2; i++) {
            HuWinDispOff(lbl_1_bss_1C12[i]);
        }
    }
    posX = 0.0f;
    speed = 9.0f;
    for (j = 0; (float)j < 10.0f; j++) {
        HuPrcVSleep();
        if (dir != 0) {
            posX += speed;
        } else {
            posX -= speed;
        }
        if (lbl_1_bss_1CC4 <= 3) {
            for (k = 0; k < charNum; k++) {
                charNo = k + lbl_1_bss_1CC4 * 3 - ofs;
                fn_1_31C50(charNo, 1, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelRotSet(lbl_1_bss_1CB0[charNo], 0.0f, posX, 0.0f);
            }
        } else {
            for (k = 0; k < charNum; k++) {
                charNo = k + (lbl_1_bss_1CC4 - 4) * 3;
                fn_1_31D20(charNo, 1, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelRotSet(lbl_1_bss_1C54[charNo], 0.0f, posX, 0.0f);
            }
        }
    }
    speed2 = 9.285714f;
    for (j = 0; (float)j < 70.0f; j++) {
        HuPrcVSleep();
        if (lbl_1_bss_1CC4 <= 3) {
            for (k = 0; k < charNum; k++) {
                charNo = k + lbl_1_bss_1CC4 * 3 - ofs;
                fn_1_31C50(charNo, 2, 16.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelPosGet(lbl_1_bss_1CB0[charNo], &pos);
                if (dir != 0) {
                    pos.x += speed2;
                } else {
                    pos.x -= speed2;
                }
                Hu3DModelPosSet(lbl_1_bss_1CB0[charNo], pos.x, pos.y, pos.z);
                if (dir != 0) {
                    Hu3DModelRotSet(lbl_1_bss_1CB0[charNo], 0.0f, 90.0f, 0.0f);
                } else {
                    Hu3DModelRotSet(lbl_1_bss_1CB0[charNo], 0.0f, -90.0f, 0.0f);
                }
            }
        } else {
            for (k = 0; k < charNum; k++) {
                charNo = k + (lbl_1_bss_1CC4 - 4) * 3;
                fn_1_31D20(charNo, 2, 16.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelPosGet(lbl_1_bss_1C54[charNo], &pos);
                if (dir != 0) {
                    pos.x += speed2;
                } else {
                    pos.x -= speed2;
                }
                Hu3DModelPosSet(lbl_1_bss_1C54[charNo], pos.x, pos.y, pos.z);
                if (dir != 0) {
                    Hu3DModelRotSet(lbl_1_bss_1C54[charNo], 0.0f, 90.0f, 0.0f);
                } else {
                    Hu3DModelRotSet(lbl_1_bss_1C54[charNo], 0.0f, -90.0f, 0.0f);
                }
            }
        }
    }
    speed = 9.0f;
    for (j = 0; (float)j < 10.0f; j++) {
        HuPrcVSleep();
        if (dir != 0) {
            posX -= speed;
        } else {
            posX += speed;
        }
        if (lbl_1_bss_1CC4 <= 3) {
            for (k = 0; k < charNum; k++) {
                charNo = k + lbl_1_bss_1CC4 * 3 - ofs;
                fn_1_31C50(charNo, 1, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelRotSet(lbl_1_bss_1CB0[charNo], 0.0f, posX, 0.0f);
            }
        } else {
            for (k = 0; k < charNum; k++) {
                charNo = k + (lbl_1_bss_1CC4 - 4) * 3;
                fn_1_31D20(charNo, 1, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelRotSet(lbl_1_bss_1C54[charNo], 0.0f, posX, 0.0f);
            }
        }
    }
    if (lbl_1_bss_1CC4 <= 3) {
        for (k = 0; k < charNum; k++) {
            charNo = k + lbl_1_bss_1CC4 * 3 - ofs;
            fn_1_31C50(charNo, 0, 8.0f, HU3D_MOTATTR_LOOP);
        }
    } else {
        for (k = 0; k < charNum; k++) {
            charNo = k + (lbl_1_bss_1CC4 - 4) * 3;
            fn_1_31D20(charNo, 0, 8.0f, HU3D_MOTATTR_LOOP);
        }
    }
    if (dispF != 0) {
        for (i = 0; i < 3; i++) {
            HuWinDispOff(lbl_1_bss_1C0C[i]);
        }
        for (i = 0; i < 2; i++) {
            HuWinDispOff(lbl_1_bss_1C12[i]);
        }
        for (k = 0; k < charNum; k++) {
            if (lbl_1_bss_1CC4 == 0 || lbl_1_bss_1CC4 == 3) {
                HuWinDispOn(lbl_1_bss_1C12[k]);
                HuWinMesSet(lbl_1_bss_1C12[k], lbl_1_data_238C[lbl_1_bss_1C18[k]]);
            } else {
                HuWinDispOn(lbl_1_bss_1C0C[k]);
                HuWinMesSet(lbl_1_bss_1C0C[k], lbl_1_data_238C[lbl_1_bss_1C18[k]]);
            }
        }
    }
    OSReport("                           START1\n");
    lbl_1_bss_1C08 = 1;
}

void fn_1_30FD8(s32 dir)
{
    s32 i;
    s16 charNo;
    s32 charNum;
    s32 ofs;
    float posX;

    if (dir != 0) {
        posX = -650.0f;
    } else {
        posX = 650.0f;
    }
    if (lbl_1_bss_1CC4 == 0) {
        charNum = 2;
        ofs = 0;
    } else if (lbl_1_bss_1CC4 == 3) {
        charNum = 2;
        ofs = 1;
    } else {
        charNum = 3;
        ofs = 1;
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_1C18[i] = -1;
    }
    if (lbl_1_bss_1CC4 <= 3) {
        for (i = 0; i < charNum; i++) {
            if (lbl_1_bss_1CC4 == 0) {
                lbl_1_bss_1C18[i] = i + lbl_1_bss_1CC4 * 3;
            } else {
                lbl_1_bss_1C18[i] = i + lbl_1_bss_1CC4 * 3 - 1;
            }
            charNo = i + lbl_1_bss_1CC4 * 3 - ofs;
            Hu3DModelAttrReset(lbl_1_bss_1CB0[charNo], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_1CB0[charNo], posX + lbl_1_data_25BC[lbl_1_bss_1CC4][i].x, lbl_1_data_25BC[lbl_1_bss_1CC4][i].y, lbl_1_data_25BC[lbl_1_bss_1CC4][i].z);
            fn_1_31C50(i + lbl_1_bss_1CC4 * 3 - ofs, 2, 16.0f, HU3D_MOTATTR_LOOP);
        }
    } else {
        for (i = 0; i < charNum; i++) {
            if (lbl_1_bss_1CC4 == 0 || lbl_1_bss_1CC4 == 3) {
                lbl_1_bss_1C18[i] = i + lbl_1_bss_1CC4 * 3;
            } else {
                lbl_1_bss_1C18[i] = i + lbl_1_bss_1CC4 * 3 - 2;
            }
            charNo = i + (lbl_1_bss_1CC4 - 4) * 3;
            Hu3DModelAttrReset(lbl_1_bss_1C54[charNo], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_1C54[charNo], posX + lbl_1_data_25BC[lbl_1_bss_1CC4][i].x, lbl_1_data_25BC[lbl_1_bss_1CC4][i].y, lbl_1_data_25BC[lbl_1_bss_1CC4][i].z);
            fn_1_31D20(i + (lbl_1_bss_1CC4 - 4) * 3, 2, 16.0f, HU3D_MOTATTR_LOOP);
        }
    }
    for (i = 0; i < 3; i++) {
        OSReport("NOW CAST:%d\n", lbl_1_bss_1C18[i]);
    }
}

void fn_1_31430(void)
{
    s32 i;
    s32 charNum;
    s32 ofs;

    if (lbl_1_bss_1CC4 == 0 || lbl_1_bss_1CC4 == 3) {
        charNum = 2;
        ofs = 0;
    } else {
        charNum = 3;
        ofs = 1;
    }
    if (lbl_1_bss_1CC4 <= 3) {
        for (i = 0; i < charNum; i++) {
            Hu3DModelAttrSet(lbl_1_bss_1CB0[i + lbl_1_bss_1CC4 * 3 - ofs], HU3D_ATTR_DISPOFF);
        }
    } else {
        for (i = 0; i < charNum; i++) {
            Hu3DModelAttrSet(lbl_1_bss_1C54[i + (lbl_1_bss_1CC4 - 4) * 3], HU3D_ATTR_DISPOFF);
        }
    }
}

/* declared with a result, but returns none */
s32 fn_1_31548(s32 no)
{
    s32 charNo;
    s32 j;
    s32 i;
    s32 charNum;
    s32 ofs;

    if (no == 0) {
        charNum = 2;
        ofs = 0;
    } else if (no == 3) {
        charNum = 2;
        ofs = 1;
    } else {
        charNum = 3;
        ofs = 1;
    }
    if (lbl_1_bss_1CC4 <= 3) {
        for (i = 0; i < charNum; i++) {
            charNo = i + no * 3 - ofs;
            if (lbl_1_bss_1CB0[charNo] == -1) {
                lbl_1_bss_1CB0[charNo] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_241C[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
                HuDataDirClose(lbl_1_data_23CC[charNo]);
                for (j = 0; j < 4; j++) {
                    lbl_1_bss_1C60[charNo][j] = Hu3DJointMotion(lbl_1_bss_1CB0[charNo], HuDataSelHeapReadNum(lbl_1_data_2444[charNo][j], HU_MEMNUM_OVL, HEAP_MODEL));
                }
                HuDataDirClose(lbl_1_data_23F4[charNo]);
                Hu3DModelAttrSet(lbl_1_bss_1CB0[charNo], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(lbl_1_bss_1CB0[charNo], HU3D_ATTR_DISPOFF);
                Hu3DMotionSet(lbl_1_bss_1CB0[charNo], lbl_1_bss_1C60[charNo][0]);
                Hu3DModelShadowSet(lbl_1_bss_1CB0[charNo]);
            }
        }
    } else {
        for (i = 0; i < charNum; i++) {
            charNo = i + (no - 4) * 3;
            if (lbl_1_bss_1C54[charNo] == -1) {
                lbl_1_bss_1C54[charNo] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2544[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
                if (charNo == 4) {
                    Hu3DModelScaleSet(lbl_1_bss_1C54[charNo], 0.5f, 0.5f, 0.5f);
                }
                for (j = 0; j < 4; j++) {
                    lbl_1_bss_1C24[charNo][j] = Hu3DJointMotion(lbl_1_bss_1C54[charNo], HuDataSelHeapReadNum(lbl_1_data_24E4[charNo][j], HU_MEMNUM_OVL, HEAP_MODEL));
                }
                Hu3DModelAttrSet(lbl_1_bss_1C54[charNo], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(lbl_1_bss_1C54[charNo], HU3D_ATTR_DISPOFF);
                Hu3DMotionSet(lbl_1_bss_1C54[charNo], lbl_1_bss_1C24[charNo][0]);
                Hu3DModelShadowSet(lbl_1_bss_1C54[charNo]);
            }
        }
    }
}

void fn_1_31904(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        lbl_1_bss_1CB0[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_241C[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuDataDirClose(lbl_1_data_23CC[i]);
        for (j = 0; j < 4; j++) {
            lbl_1_bss_1C60[i][j] = Hu3DJointMotion(lbl_1_bss_1CB0[i], HuDataSelHeapReadNum(lbl_1_data_2444[i][j], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        HuDataDirClose(lbl_1_data_23F4[i]);
        Hu3DModelAttrSet(lbl_1_bss_1CB0[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_1CB0[i], HU3D_ATTR_DISPOFF);
        Hu3DMotionSet(lbl_1_bss_1CB0[i], lbl_1_bss_1C60[i][0]);
        Hu3DModelShadowSet(lbl_1_bss_1CB0[i]);
    }
}

void fn_1_31AA0(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        lbl_1_bss_1C54[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2544[i], HU_MEMNUM_OVL, HEAP_MODEL));
        if (i == 4) {
            Hu3DModelScaleSet(lbl_1_bss_1C54[i], 0.5f, 0.5f, 0.5f);
        }
        for (j = 0; j < 4; j++) {
            lbl_1_bss_1C24[i][j] = Hu3DJointMotion(lbl_1_bss_1C54[i], HuDataSelHeapReadNum(lbl_1_data_24E4[i][j], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        Hu3DModelAttrSet(lbl_1_bss_1C54[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_1C54[i], HU3D_ATTR_DISPOFF);
        Hu3DMotionSet(lbl_1_bss_1C54[i], lbl_1_bss_1C24[i][0]);
        Hu3DModelShadowSet(lbl_1_bss_1C54[i]);
    }
}

void fn_1_31C50(s32 no, s32 motNo, float time, u32 attr)
{
    s16 motId;

    motId = Hu3DMotionIDGet(lbl_1_bss_1CB0[no]);
    if (motId != lbl_1_bss_1C60[no][motNo]) {
        Hu3DMotionShiftSet(lbl_1_bss_1CB0[no], lbl_1_bss_1C60[no][motNo], 0.0f, time, attr);
    }
}

void fn_1_31D20(s32 no, s32 motNo, float time, u32 attr)
{
    s16 motId;

    motId = Hu3DMotionIDGet(lbl_1_bss_1C54[no]);
    if (motId != lbl_1_bss_1C24[no][motNo]) {
        Hu3DMotionShiftSet(lbl_1_bss_1C54[no], lbl_1_bss_1C24[no][motNo], 0.0f, time, attr);
    }
}

void fn_1_31DF0(void)
{
    s32 result;

    while (1) {
        HuPrcVSleep();
        result = fn_1_3232C();
        if (HuMCSelWinCheck() != 0) {
            if (result == 1) {
                mqFn_E8A4(0);
                fn_1_325D8();
                continue;
            }
            if (result == 2) {
                mqFn_E8A4(0);
                fn_1_32664();
                continue;
            }
            if (result != 3) {
                continue;
            }
            mqFn_E8A4(0);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
            lbl_1_bss_FC = 5;
            break;
        }
        if (result == -2) {
            mqFn_E8A4(0);
            HuPrcSleep(60);
        } else if (result == -3) {
            mqFn_E8A4(0);
            HuPrcSleep(60);
        } else if (result == -4) {
            mqFn_E8A4(0);
            HuPrcSleep(60);
        } else if (result == 0) {
            mqFn_E8A4(0);
            fn_1_325D8();
        } else if (result == 1) {
            mqFn_E8A4(0);
            fn_1_32664();
        } else {
            if (result == 2) {
                mqFn_E8A4(0);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                lbl_1_bss_FC = 5;
                break;
            }
            fn_1_31FA0(result - 3);
        }
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_31F4C(void)
{
    do {
        HuPrcVSleep();
    } while ((HuPadBtnDown[0] & 0x1000) == 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
    lbl_1_bss_FC = 5;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_31FA0(s32 no)
{
    s32 npcNo;
    s32 i;
    s32 npcF;

    npcF = 0;
    OSReport("plnum:%d\n", no);
    for (i = 0; i < 3; i++) {
        if (no == lbl_1_bss_1C18[i]) {
            if (no >= 10) {
                npcF = 1;
            }
            mqFn_E8A4(0);
            if (npcF != 0) {
                npcNo = no - 10;
                OSReport("ActNpc:%d\n", npcNo);
                HuAudFXPlay(lbl_1_data_255C[no]);
                fn_1_31D20(npcNo, 3, 8.0f, 0);
            } else {
                npcNo = no;
                OSReport("ActPl:%d\n", npcNo);
                HuAudFXPlay(lbl_1_data_255C[no]);
                fn_1_31C50(no, 3, 0.0f, 0);
            }
            HuPrcSleep(8);
                while (1) {
                HuPrcVSleep();
                if (npcF != 0) {
                    if (Hu3DMotionEndCheck(lbl_1_bss_1C54[npcNo]) != 0) {
                        fn_1_31D20(npcNo, 0, 8.0f, HU3D_MOTATTR_LOOP);
                        return;
                    }
                } else if (Hu3DMotionEndCheck(lbl_1_bss_1CB0[npcNo]) != 0) {
                    fn_1_31C50(no, 0, 0.0f, HU3D_MOTATTR_LOOP);
                    return;
                }
            }
        }
    }
    OSReport("Nothing \n");
    mqFn_E8A4(0);
    HuPrcSleep(60);
}

s32 fn_1_3232C(void)
{
    HUPROCESS *proc;
    s32 result;
    s32 sp8;

    proc = 0;
    sp8 = 0x490056;
    proc = HuPrcChildCreate(fn_1_32470, 100, 0x1800, 0, lbl_1_bss_114);
    mqFn_E8A4(1);
    HuMCListenerMQCreate(lbl_1_bss_1C16, 0, 0);
    HuMCListenerMQWait();
    HuPrcKill(proc);
    lbl_1_bss_1C00 = HuMCCurResponseGet();
    if (lbl_1_bss_1C00->result == 0) {
        result = lbl_1_bss_1C00->val;
    } else {
        if (lbl_1_bss_1C00->result == -1) {
            return -2;
        }
        if (lbl_1_bss_1C00->result == -2) {
            return -2;
        }
        if (lbl_1_bss_1C00->result == -4) {
            return -3;
        }
    }
    OSReport("MIC RET:%d \n", result);
    return result;
}

void fn_1_32470(void)
{
    s32 doneF;

    doneF = 0;
    while (1) {
        HuPrcVSleep();
        if (HuMCSelWinCheck() != 0) {
            if (HuMCSelModeGet() == 1) {
                if (doneF == 0) {
                    mqFn_EB68();
                    mqFn_E8A4(3);
                    doneF = 1;
                }
            } else {
                doneF = 0;
            }
        } else {
            if (HuMCButtonGet() != 0) {
                mqFn_EB68();
                mqFn_E8A4(3);
            } else {
                mqFn_EBC8();
            }
            if (HuMCButtonDownGet() != 0) {
                mqFn_EB68();
                mqFn_E8A4(3);
            } else {
                doneF = 0;
            }
        }
    }
}

void fn_1_3250C(void)
{
    s32 winId;
    HuVec2f size;

    HuWinMesMaxSizeGet(1, &size, 0x1C003A);
    winId = HuWinExCreateFrame(-10000.0f, 200.0f, size.x, size.y, -1, 0);
    HuWinExOpen(winId);
    HuWinMesSpeedSet(winId, 0);
    HuWinAttrSet(winId, 2048);
    HuWinMesSet(winId, 0x1C003A);
    HuPrcSleep(60);
    HuWinExClose(winId);
    HuWinKill(winId);
}

void fn_1_325D8(void)
{
    fn_1_3066C(1, 0);
    lbl_1_bss_1CC4++;
    if (lbl_1_bss_1CC4 > 5) {
        lbl_1_bss_1CC4 = 0;
    }
    fn_1_31548(lbl_1_bss_1CC4);
    fn_1_30FD8(0);
    fn_1_3066C(1, 0);
}

void fn_1_32664(void)
{
    fn_1_3066C(1, 1);
    lbl_1_bss_1CC4 -= 1;
    if (lbl_1_bss_1CC4 < 0) {
        lbl_1_bss_1CC4 = 5;
    }
    fn_1_31548(lbl_1_bss_1CC4);
    fn_1_30FD8(1);
    fn_1_3066C(1, 1);
}

void fn_1_326F0(void)
{
    fn_1_32724();
    mqFn_92D4();
    fn_1_3275C();
    lbl_1_bss_1C04 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_32724(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x220000, 1, 2);
    mqFn_1DF0();
}

void fn_1_3275C(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x220001, 1, 2);
    mqFn_1DF0();
}

void fn_1_32798(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x1C0030, 1, 2);
    mqFn_1DF0();
}

void fn_1_327D4(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x1C0037, 1, 2);
    mqFn_1DF0();
}
