#include "REL/m618dll/m618.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    300,
    1,
    fn_1_DC,
    fn_1_1EC,
    fn_1_294,
    fn_1_2B4,
    fn_1_2F0,
    fn_1_310,
    fn_1_33C,
    fn_1_340,
    fn_1_344,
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
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreatePrio(&lbl_1_data_0, 0x2000);
}

void fn_1_DC(s16 mode, s16 frameNo)
{
    HuVecF pos = { 0.0f, 1000.0f, 5000.0f };
    HuVecF dir = { 0.0f, -1.0f, -1.0f };
    GXColor color = { 255, 255, 255, 255 };
    OMOBJ *obj;
    HU3D_LIGHTID lightId;

    Hu3DCameraCreate(HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    obj = omAddOutViewMultiObj(lbl_1_bss_4);
    omOutViewMultiCntSet(obj, 4);
    lightId = Hu3DGLightCreateV(&pos, &dir, &color);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    fn_1_378();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_1EC(s16 mode, s16 frameNo)
{
    lbl_1_bss_0++;
    if (lbl_1_bss_0 >= 30.0f) {
        fn_1_644();
    }
    if (lbl_1_bss_0 >= 240 - fn_1_1CD8()) {
        fn_1_1B40(1);
    }
}

void fn_1_294(s16 mode, s16 frameNo)
{
    fn_1_84C();
}

void fn_1_2B4(s16 mode, s16 frameNo)
{
    if (fn_1_570()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_2F0(s16 mode, s16 frameNo)
{
    fn_1_910();
}

void fn_1_310(s16 mode, s16 frameNo)
{
    if (fn_1_DA8() == -1) {
        MgSeqModeNext();
    }
}

void fn_1_33C(s16 mode, s16 frameNo)
{
}

void fn_1_340(s16 mode, s16 frameNo)
{
}

void fn_1_344(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}
