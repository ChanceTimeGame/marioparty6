/* @@HEAD@@ */
#include "REL/m637dll/m637.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    1,
    fn_1_F0,
    fn_1_334,
    fn_1_3B8,
    fn_1_3DC,
    fn_1_418,
    fn_1_488,
    fn_1_50C,
    fn_1_510,
    fn_1_514,
};

/* @@PART1@@ */
int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    lbl_1_bss_4 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_4);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F0(s16 mode, s16 frameNo)
{
    HuVecF shadowPos = { 0.0f, 3000.0f, 500.0f };
    HuVecF shadowUp = { 0.0f, 1.0f, 0.0f };
    HuVecF shadowTarget = { 0.0f, 0.0f, 0.0f };
    HuVecF lightPos = { 0.0f, 1000.0f, 5000.0f };
    HuVecF lightDir = { 0.0f, -1.0f, -1.0f };
    GXColor lightColor = { 255, 255, 255, 255 };
    HU3D_LIGHTID lightId;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_4, 0x7FDA, 0, 0, -1, omOutView);
    fn_1_1110(0);
    lightId = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(30.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    fn_1_548();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_334(s16 mode, s16 frameNo)
{
    fn_1_A54();
    lbl_1_bss_0++;
    if (lbl_1_bss_0 == 240 - fn_1_1814()) {
        fn_1_1110(1);
    }
    if (lbl_1_bss_0 >= 240 - fn_1_1814()) {
        fn_1_1464(1);
    }
}

void fn_1_3B8(s16 mode, s16 frameNo)
{
    fn_1_1464(2);
}

void fn_1_3DC(s16 mode, s16 frameNo)
{
    if (fn_1_65C()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_418(s16 mode, s16 frameNo)
{
    fn_1_B94();
    lbl_1_bss_0++;
    if (lbl_1_bss_0 <= fn_1_1814()) {
        fn_1_1464(-1);
    } else {
        lbl_1_bss_0 = fn_1_1814();
    }
}

void fn_1_488(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_0 == fn_1_1814()) {
        lbl_1_bss_0 = fn_1_1110(2);
    }
    if (--lbl_1_bss_0 <= 0) {
        lbl_1_bss_0 = 0;
        fn_1_E4C();
        MgSeqModeNext();
    }
}

void fn_1_50C(s16 mode, s16 frameNo)
{
}

void fn_1_510(s16 mode, s16 frameNo)
{
}

void fn_1_514(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_548(void)
{
    fn_1_181C();
    lbl_1_bss_1D0[0].unk18[0] = lbl_1_bss_1D0[1].unk18[0] = lbl_1_bss_118[0].unk48 = frandmod(8);
    lbl_1_bss_1D0[0].unk18[1] = lbl_1_bss_1D0[1].unk18[1] = lbl_1_bss_118[1].unk48 = frandmod(8);
    fn_1_1CF0();
    fn_1_2D7C();
    fn_1_3460();
    lbl_1_bss_374 = 0;
    lbl_1_bss_370 = 0;
    lbl_1_bss_36C = -1;
    lbl_1_bss_364 = 0;
    lbl_1_bss_360 = 0;
    lbl_1_bss_35C = 0;
    lbl_1_bss_358 = 0;
    lbl_1_bss_354 = 0;
    lbl_1_bss_350 = -1;
}
