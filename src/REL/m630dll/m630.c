#include "REL/m630dll/m630.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    30,
    2,
    fn_1_F0,
    fn_1_3BC,
    fn_1_3DC,
    fn_1_3FC,
    fn_1_428,
    fn_1_448,
    fn_1_474,
    fn_1_494,
    fn_1_4B4,
};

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
    lbl_1_bss_0 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_0);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F0(s16 mode, s16 frameNo)
{
    HuVecF lightPos = { 0.0f, 1000.0f, 5000.0f };
    HuVecF lightDir = { 0.0f, -1.0f, -1.0f };
    GXColor lightColor = { 255, 255, 255, 255 };
    HuVecF shadowPos = { 0.0f, 5000.0f, -2500.0f };
    HuVecF shadowUp = { 0.0f, 1.0f, 0.0f };
    HuVecF shadowTarget = { 0.0f, 0.0f, -2800.0f };
    OM_CAMERA_VIEW view;
    HU3D_LIGHTID lightId;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 10.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_0, 0x7FDA, 0, 0, -1, omOutView);
    {
        HuVecF center = { 0.0f, 349.7182f, -451.86f };
        HuVecF *centerP = &center;
        view.center = *centerP;
    }
    {
        HuVecF rot = { -22.577f, 0.0f, 0.0f };
        HuVecF *rotP = &rot;
        view.rot = *rotP;
    }
    view.zoom = 8000.0f;
    omCameraViewSet(&view);
    lightId = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(-60.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    fn_1_4E8();
    MgSeqModeNext();
}

void fn_1_3BC(s16 mode, s16 frameNo)
{
    fn_1_5D0();
}

void fn_1_3DC(s16 mode, s16 frameNo)
{
    fn_1_AF0();
}

void fn_1_3FC(s16 mode, s16 frameNo)
{
    if (fn_1_594()) {
        MgSeqModeNext();
    }
}

void fn_1_428(s16 mode, s16 frameNo)
{
    fn_1_B50();
}

void fn_1_448(s16 mode, s16 frameNo)
{
    if (fn_1_1670()) {
        MgSeqModeNext();
    }
}

void fn_1_474(s16 mode, s16 frameNo)
{
    fn_1_1E70();
}

void fn_1_494(s16 mode, s16 frameNo)
{
    fn_1_1E90();
}

void fn_1_4B4(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_4E8(void)
{
    fn_1_1EB0();
    fn_1_25E0();
    lbl_1_bss_828.timer = 0;
    lbl_1_bss_828.count = -1;
    lbl_1_bss_828.endTime = 0;
    lbl_1_bss_170 = 0;
    lbl_1_bss_824 = 0;
    lbl_1_bss_C[0] = lbl_1_bss_C[1] = lbl_1_bss_C[2] = -1;
    lbl_1_bss_8 = -1;
}

s32 fn_1_594(void)
{
    lbl_1_bss_824 = fn_1_24F0();
    fn_1_75C8();
    return lbl_1_bss_824;
}
