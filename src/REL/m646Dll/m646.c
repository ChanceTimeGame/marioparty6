#include "REL/m646Dll/m646.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

M646WORK lbl_1_bss_0;

M646WORK *lbl_1_data_0 = &lbl_1_bss_0;
s32 lbl_1_data_4[2] = { DATANUM(DATA_m646, 0x00), DATANUM(DATA_m646, 0x01) };
MGSEQ_PARAM lbl_1_data_C = { 30, 0, fn_1_858, fn_1_878, fn_1_8A4, fn_1_908, fn_1_934, fn_1_9A0, fn_1_AB4, fn_1_AF4, fn_1_AF8 };

void fn_1_0(void)
{
    memset(&lbl_1_bss_0, 0, sizeof(M646WORK));
    lbl_1_data_0->streamNo = -1;
    lbl_1_data_0->time = GWMgTimeGet();
    lbl_1_data_0->unk14 = 0;
    lbl_1_data_0->unk20 = 0;
}

void fn_1_90(void) { }

void fn_1_94(void)
{
    lbl_1_data_0->objman = omInitObjMan(160, 1000);
    omGameSysInit(lbl_1_data_0->objman);
}

void fn_1_E0(OMOBJMAN *objman)
{
    s32 i = 0;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 90.0f, 20.0f, 10000.0f, 1.2f);
    lbl_1_data_0->camObj = omAddObjEx(objman, 0x7FDA, 0, 0, -1, fn_1_310);
    for (i = 0; i < 2; i++) {
        lbl_1_data_0->camMotId[i] = Hu3DMotionCreate(HuDataSelHeapReadNum(lbl_1_data_4[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    lbl_1_data_0->camMdlId = -1;
}

void fn_1_1E0(void) { }

void fn_1_1E4(s32 no)
{
    if (lbl_1_data_0->camMdlId != -1) {
        Hu3DModelKill(lbl_1_data_0->camMdlId);
    }
    lbl_1_data_0->camMdlId = Hu3DModelCameraCreate(lbl_1_data_0->camMotId[no], HU3D_CAM0);
    Hu3DCameraMotionStart(lbl_1_data_0->camMdlId, HU3D_CAM0);
    if (no == 0) {
        Hu3DMotionSpeedSet(lbl_1_data_0->camMdlId, 1.5f);
    }
    else {
        Hu3DMotionSpeedSet(lbl_1_data_0->camMdlId, 1.0f);
    }
}

BOOL fn_1_2CC(void)
{
    if (Hu3DMotionEndCheck(lbl_1_data_0->camMdlId)) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_310(OMOBJ *obj) { }

void fn_1_314(void) { }

void fn_1_318(void)
{
    GXColor color = { 255, 255, 255, 255 };
    HuVecF pos = { 0.0f, 1010.0f, -100.0f };
    HuVecF dir = { 0.3f, -0.8f, 0.3f };
    HuVecF target = { 20.0f, 45.0f, 1000.0f };
    HU3D_LIGHTID lightId;

    lightId = lbl_1_data_0->lightId = Hu3DGLightCreateV(&pos, &dir, (GXColor *)&target);
    Hu3DGLightPointSet(lightId, 1000.0f, 1.0f, GX_DA_MEDIUM);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightColorSet(lightId, color.r, color.g, color.b, color.a);
}

void fn_1_430(void) { }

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
    fn_1_0();
    fn_1_94();
    fn_1_E0(lbl_1_data_0->objman);
    fn_1_318();
    fn_1_543C(lbl_1_data_0->objman);
    fn_1_2B50(lbl_1_data_0->objman);
    fn_1_4E28(lbl_1_data_0->objman);
    fn_1_AFC(lbl_1_data_0->objman, 0);
    fn_1_AFC(lbl_1_data_0->objman, 1);
    fn_1_AFC(lbl_1_data_0->objman, 2);
    fn_1_AFC(lbl_1_data_0->objman, 3);
    fn_1_8E78(lbl_1_data_0->objman);
    fn_1_98E0(lbl_1_data_0->objman);
    MgSeqCreate(&lbl_1_data_C);
}

void fn_1_858(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

void fn_1_878(s16 mode, s16 frameNo)
{
    if (fn_1_A0D4()) {
        MgSeqModeNext();
    }
}

void fn_1_8A4(s16 mode, s16 frameNo)
{
    if (lbl_1_data_0->streamNo == -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & GAMEMES_STAT_FXPLAY)) {
        lbl_1_data_0->streamNo = HuAudSStreamPlay(84);
    }
}

void fn_1_908(s16 mode, s16 frameNo)
{
    if ((u32)MgSeqTimerValueGet() == 0) {
        MgSeqModeNext();
    }
}

void fn_1_934(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0 && lbl_1_data_0->streamNo != -1) {
        HuAudSStreamFadeOut(lbl_1_data_0->streamNo, 100);
        lbl_1_data_0->streamNo = -1;
    }
}

void fn_1_9A0(s16 mode, s16 frameNo)
{
    s16 i;
    s16 num = 0;
    s16 charNo[4];
    s16 winBit;

    if (MgSeqFrameNoGet() == 0) {
        fn_1_9024();
        for (i = 0; i < 4; i++) {
            charNo[i] = -1;
            fn_1_5564(i, 0);
            fn_1_5964(i, 0);
        }
        winBit = fn_1_8FD4();
        for (i = 0; i < 4; i++) {
            if (winBit & (1 << i)) {
                charNo[num] = GwPlayerConf[i].charNo;
                fn_1_5564(i, 1);
                num++;
            }
        }
        fn_1_9118();
    }
    if (fn_1_A0FC()) {
        MgSeqModeNext();
    }
}

void fn_1_AB4(s16 mode, s16 frameNo)
{
    if (_CheckFlag(0x30002) && MgSeqFrameNoGet() == 90) {
        MgSeqModeNext();
    }
}

void fn_1_AF4(s16 mode, s16 frameNo) { }

void fn_1_AF8(s16 mode, s16 frameNo) { }
