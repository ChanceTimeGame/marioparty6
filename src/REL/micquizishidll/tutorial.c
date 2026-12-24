/* The tutorial */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
#include "REL/micquizishidll/ishi.h"

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);

/* .bss comes out in reverse definition order */
ANIMDATA *lbl_1_bss_1BF8;
HUSPR_GROUPID lbl_1_bss_1BF4;
HuVec2f lbl_1_bss_1BEC;
s32 lbl_1_bss_1BE8;

u32 lbl_1_data_22E0[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
HuVec2f lbl_1_data_22FC[6] = {
    { 279.0f, 116.0f },
    { 90.0f, 113.0f },
    { 393.0f, 110.0f },
    { 514.0f, 145.0f },
    { 509.0f, 306.0f },
    { 478.0f, 315.0f },
}; /* positions of the pointer */
HuVecF lbl_1_data_232C = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_2338 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_2344 = { 0.0f, 0.0f, -400.0f };
OM_CAMERA_VIEW lbl_1_data_2350 = { { 0.0f, 245.0f, 0.0f }, { -6.3f, 0.0f, 0.0f }, 6195.0f };

void fn_1_2EDB4(void)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_2350);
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
    Hu3DShadowPosSet(&lbl_1_data_232C, &lbl_1_data_2338, &lbl_1_data_2344);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40022, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A2 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40081, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    lbl_1_bss_A0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002B, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002C, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(lbl_1_bss_9C[0], -500.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_9C[1], 500.0f, 0.0f, 0.0f);
    lbl_1_bss_1BF8 = HuSprAnimRead(HuDataSelHeapReadNum(0xA20032, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1BF4 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_1BF4, 0, HuSprCreate(lbl_1_bss_1BF8, 48, 2));
    HuSprAttrSet(lbl_1_bss_1BF4, 0, HUSPR_ATTR_DISPOFF);
    HuPrcChildCreate(fn_1_2F3E4, 100, 0x1000, 0, lbl_1_bss_114);
    lbl_1_bss_1BEC.x = 0.0f;
    lbl_1_bss_1BEC.y = 0.0f;
    lbl_1_bss_1BE8 = 2;
    mqFn_10FD0();
    mqFn_12B68(mqFn_9134());
    mqFn_12D78();
    mqFn_E8A4(0);
    lbl_1_bss_FC = 0;
    HuPrcChildCreate(fn_1_2F3E4, 100, 0x1000, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_2F83C, 100, 0x1000, 0, lbl_1_bss_114);
    mqFn_B60C();
}

void fn_1_2F2B8(OMOBJ *obj)
{
    OMOVLHIS *his;

    his = omOvlHisGet(-1);
    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            HuPrcChildCreate(fn_1_2F368, 100, 0x1000, 0, lbl_1_bss_114);
            lbl_1_bss_FC = 1;
            break;
        case 2:
            if (!WipeCheck()) {
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_2F368(void)
{
    mqFn_F820(0);
    if (HuMCSelWinCheck() != 0) {
        mqFn_1FC0(8);
    } else {
        mqFn_1FC0(7);
    }
    fn_1_2F57C();
    HuSprAttrSet(lbl_1_bss_1BF4, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_FC = 2;
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_2F3E4(void)
{
    float height;
    float angle;

    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        height = 5.0 * sin(M_PI * angle / 180.0);
        if (lbl_1_bss_1BE8 == 0) {
            HuSprBankSet(lbl_1_bss_1BF4, 0, 0);
            HuSprPosSet(lbl_1_bss_1BF4, 0, lbl_1_bss_1BEC.x, lbl_1_bss_1BEC.y - height);
        } else if (lbl_1_bss_1BE8 == 1) {
            HuSprBankSet(lbl_1_bss_1BF4, 0, 1);
            HuSprPosSet(lbl_1_bss_1BF4, 0, lbl_1_bss_1BEC.x, lbl_1_bss_1BEC.y + height);
        } else if (lbl_1_bss_1BE8 == 2) {
            HuSprBankSet(lbl_1_bss_1BF4, 0, 2);
            HuSprPosSet(lbl_1_bss_1BF4, 0, lbl_1_bss_1BEC.x + height, lbl_1_bss_1BEC.y - height);
        }
        angle += 18.0f;
    }
}

void fn_1_2F57C(void)
{
    mqFn_1CD0(0);
    mqFn_1BAC(0x1F001E, 1, 0);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 0;
    fn_1_2F7F8(0);
    HuSprAttrReset(lbl_1_bss_1BF4, 0, HUSPR_ATTR_DISPOFF);
    mqFn_1CD0(1);
    mqFn_1BAC(0x1F001F, 1, 1);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 0;
    fn_1_2F7F8(1);
    mqFn_1CD0(0);
    mqFn_1BAC(0x1F0020, 1, 0);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 0;
    fn_1_2F7F8(2);
    mqFn_1CD0(1);
    mqFn_1BAC(0x1F0021, 1, 1);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 0;
    fn_1_2F7F8(3);
    mqFn_1CD0(0);
    mqFn_1BAC(0x1F0023, 1, 0);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 1;
    fn_1_2F7F8(4);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1F0028, 1, 2);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 1;
    fn_1_2F7F8(4);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1F0029, 1, 2);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 1;
    mqFn_E8A4(1);
    fn_1_2F7F8(4);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1F002A, 1, 2);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 1;
    fn_1_2F7F8(5);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1F002B, 1, 2);
    mqFn_1DF0();
    mqFn_E8A4(0);
    HuPrcVSleep();
    mqFn_12C7C();
    mqFn_E8A4(2);
    mqFn_12A80(0);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1F002C, 1, 2);
    mqFn_1DF0();
    mqFn_1CD0(2);
    mqFn_1BAC(0x1F002D, 1, 2);
    mqFn_1DF0();
}

void fn_1_2F7F8(s32 no)
{
    lbl_1_bss_1BEC.x = lbl_1_data_22FC[no].x;
    lbl_1_bss_1BEC.y = lbl_1_data_22FC[no].y;
}

void fn_1_2F83C(void)
{
    do {
        HuPrcVSleep();
    } while ((HuPadBtnDown[0] & 0x1000) == 0);
    lbl_1_bss_FC = 2;
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}
