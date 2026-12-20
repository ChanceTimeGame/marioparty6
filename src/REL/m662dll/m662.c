/* @@HEAD@@ */
#include "REL/m662dll/m662.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
s16 lbl_1_bss_C60;
s16 lbl_1_bss_C58;
M662_WORK lbl_1_bss_C50;
M662_CAMERAWORK lbl_1_bss_B08;
M662_LIGHT lbl_1_bss_ACC;
M662_SHADOW lbl_1_bss_A7C;
M662_PARTICLE lbl_1_bss_A74;
M662_MODEL lbl_1_bss_4B4[M662_MODEL_MAX];
M662_MOTION lbl_1_bss_3F4[2];
M662_PLAYER lbl_1_bss_2F4[2];
M662_GAME lbl_1_bss_210;
u8 lbl_1_bss_D0[4][0x50];
u8 lbl_1_bss_0[13][0x10];

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_130,
    fn_1_260,
    fn_1_28C,
    fn_1_2B8,
    fn_1_2E4,
    fn_1_310,
    fn_1_33C,
    fn_1_368,
    fn_1_394,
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
    lbl_1_bss_C50.objman = omInitObjMan(256, 1000);
    omGameSysInit(lbl_1_bss_C50.objman);
    omAddObjEx(lbl_1_bss_C50.objman, 0x7FDA, 0, 0, -1, omOutView);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(2, 1000);
    MgSeqModeDelaySet(7, 1000);
}

void fn_1_130(s16 mode, s16 frameNo)
{
    memset(&lbl_1_bss_B08, 0, sizeof(lbl_1_bss_B08));
    memset(&lbl_1_bss_ACC, 0, sizeof(lbl_1_bss_ACC));
    memset(&lbl_1_bss_A7C, 0, sizeof(lbl_1_bss_A7C));
    memset(&lbl_1_bss_A74, 0, sizeof(lbl_1_bss_A74));
    memset(&lbl_1_bss_4B4, 0, sizeof(lbl_1_bss_4B4));
    memset(&lbl_1_bss_3F4, 0, sizeof(lbl_1_bss_3F4));
    memset(&lbl_1_bss_2F4, 0, sizeof(lbl_1_bss_2F4));
    memset(&lbl_1_bss_210, 0, sizeof(lbl_1_bss_210));
    memset(&lbl_1_bss_D0, 0, sizeof(lbl_1_bss_D0));
    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_210.time = GWMgTimeGet();
    fn_1_1918(0);
    fn_1_1DFC();
    fn_1_223C();
    Hu3DBGColorSet(0, 0, 0);
    fn_1_8B34();
    fn_1_4D04();
    MgSeqModeNext();
}

void fn_1_260(s16 mode, s16 frameNo)
{
    if (fn_1_8B8C()) {
        MgSeqModeNext();
    }
}

void fn_1_28C(s16 mode, s16 frameNo)
{
    if (fn_1_8BCC()) {
        MgSeqModeNext();
    }
}

void fn_1_2B8(s16 mode, s16 frameNo)
{
    if (fn_1_57C8()) {
        MgSeqModeNext();
    }
}

void fn_1_2E4(s16 mode, s16 frameNo)
{
    if (fn_1_A430()) {
        MgSeqModeNext();
    }
}

void fn_1_310(s16 mode, s16 frameNo)
{
    if (fn_1_A474()) {
        MgSeqModeNext();
    }
}

void fn_1_33C(s16 mode, s16 frameNo)
{
    if (fn_1_A4B0()) {
        MgSeqModeNext();
    }
}

void fn_1_368(s16 mode, s16 frameNo)
{
    if (fn_1_A758()) {
        MgSeqModeNext();
    }
}

void fn_1_394(s16 mode, s16 frameNo)
{
    if (fn_1_A780()) {
        MgSeqModeNext();
    }
}

void fn_1_3C0(OMOBJ *obj)
{
}

void fn_1_3C4(void)
{
    s16 order[2] = { -1, -1 };
    HuVecF pos[2] = { { -700.0f, 0.0f, 550.0f }, { 700.0f, 0.0f, 550.0f } };
    HuVecF rot[2] = { { 0.0f, 135.0f, 0.0f }, { 0.0f, -135.0f, 0.0f } };
    s16 i;
    s16 grpNo;

    for (i = 0, grpNo = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if ((grpNo == 0 || grpNo == 1) && order[grpNo] == -1) {
            order[grpNo] = i;
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_2F4[i].playerNo = order[i];
        lbl_1_bss_2F4[i].no = i;
        lbl_1_bss_2F4[i].charNo = GwPlayerConf[order[i]].charNo;
        lbl_1_bss_2F4[i].padNo = GwPlayerConf[order[i]].padNo;
        lbl_1_bss_2F4[i].grpNo = GwPlayerConf[order[i]].grpNo;
        lbl_1_bss_2F4[i].comF = GwPlayerConf[order[i]].type;
        lbl_1_bss_2F4[i].comDif = GwPlayerConf[order[i]].comDif;
        lbl_1_bss_2F4[i].pos = pos[i];
        lbl_1_bss_2F4[i].rot = rot[i];
        lbl_1_bss_2F4[i].unk1C = -1;
        lbl_1_bss_4B4[i].mdlId = CharModelCreate(lbl_1_bss_2F4[i].charNo, 1);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowSet(lbl_1_bss_4B4[i].mdlId);
        CharModelVoiceFlagSet(lbl_1_bss_2F4[i].charNo, 1);
        CharModelStepSet(lbl_1_bss_2F4[i].charNo, 0);
    }
    CharEffectLayerSet(1);
}

void fn_1_808(void)
{
    u32 motFile[6] = { DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x02), DATANUM(DATA_mariomot, 0x03), DATANUM(DATA_mariomot, 0x04),
        DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x28) };
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            lbl_1_bss_3F4[i].motId[j] = CharMotionCreate(lbl_1_bss_2F4[i].charNo, motFile[j]);
        }
        Hu3DMotionSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_3F4[i].motId[0]);
        lbl_1_bss_3F4[i].no = 0;
        lbl_1_bss_3F4[i].speed = 1.0f;
        lbl_1_bss_3F4[i].attr = HU3D_MOTATTR_LOOP;
    }
}

void fn_1_984(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2F4[i].comF != 0 || lbl_1_bss_2F4[i].unk1B != 0) {
            memset(&lbl_1_bss_2F4[i], 0, sizeof(M662_PAD));
        } else {
            lbl_1_bss_2F4[i].pad.btn = HuPadBtn[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.btnDown = HuPadBtnDown[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.btnRep = HuPadBtnRep[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.stkX = (HuPadStkX[lbl_1_bss_2F4[i].padNo] > 0) ? HuPadStkX[lbl_1_bss_2F4[i].padNo]
                : ((HuPadStkX[lbl_1_bss_2F4[i].padNo] * -1 < 10) ? 0 : HuPadStkX[lbl_1_bss_2F4[i].padNo]);
            lbl_1_bss_2F4[i].pad.stkY = (s8)HuPadStkY[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.subStkX = (s8)HuPadSubStkX[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.subStkY = (s8)HuPadSubStkY[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.trigL = HuPadTrigL[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.trigR = HuPadTrigR[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.dStk = HuPadDStk[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.dStkRep = HuPadDStkRep[lbl_1_bss_2F4[i].padNo];
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_210.pad[i].btn = HuPadBtn[i];
        lbl_1_bss_210.pad[i].btnDown = HuPadBtnDown[i];
        lbl_1_bss_210.pad[i].btnRep = HuPadBtnRep[i];
        lbl_1_bss_210.pad[i].stkX = (s8)HuPadStkX[i];
        lbl_1_bss_210.pad[i].stkY = (s8)HuPadStkY[i];
        lbl_1_bss_210.pad[i].subStkX = (s8)HuPadSubStkX[i];
        lbl_1_bss_210.pad[i].subStkY = (s8)HuPadSubStkY[i];
        lbl_1_bss_210.pad[i].trigL = HuPadTrigL[i];
        lbl_1_bss_210.pad[i].trigR = HuPadTrigR[i];
        lbl_1_bss_210.pad[i].dStk = HuPadDStk[i];
        lbl_1_bss_210.pad[i].dStkRep = HuPadDStkRep[i];
    }
}

void fn_1_F44(void)
{
    s32 i;

    for (i = 2; i < M662_MODEL_MAX; i++) {
        if (i < 36 || i > 39) {
            Hu3DModelPosSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_4B4[i].pos.x, lbl_1_bss_4B4[i].pos.y, lbl_1_bss_4B4[i].pos.z);
            Hu3DModelRotSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_4B4[i].rot.x, lbl_1_bss_4B4[i].rot.y, lbl_1_bss_4B4[i].rot.z);
        }
    }
    for (i = 0; i <= 1; i++) {
        Hu3DModelPosSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_2F4[i].pos.x, lbl_1_bss_2F4[i].pos.y, lbl_1_bss_2F4[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_2F4[i].rot.x, lbl_1_bss_2F4[i].rot.y, lbl_1_bss_2F4[i].rot.z);
    }
}

void fn_1_10F0(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_3F4[i].no != lbl_1_bss_3F4[i].curNo) {
            Hu3DMotionSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_3F4[i].motId[lbl_1_bss_3F4[i].no]);
            lbl_1_bss_3F4[i].curNo = lbl_1_bss_3F4[i].no;
            lbl_1_bss_3F4[i].maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_4B4[i].mdlId);
        }
        if (lbl_1_bss_3F4[i].speed != lbl_1_bss_3F4[i].curSpeed) {
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_3F4[i].speed);
            lbl_1_bss_3F4[i].curSpeed = lbl_1_bss_3F4[i].speed;
        }
        if (lbl_1_bss_3F4[i].attr != lbl_1_bss_3F4[i].curAttr) {
            Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_3F4[i].attr);
            lbl_1_bss_3F4[i].curAttr = lbl_1_bss_3F4[i].attr;
        }
        if (lbl_1_bss_3F4[i].attrReset != 0) {
            Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_3F4[i].attrReset);
            lbl_1_bss_3F4[i].attrReset = ~lbl_1_bss_3F4[i].attrReset;
            lbl_1_bss_3F4[i].curAttr = lbl_1_bss_3F4[i].attr = lbl_1_bss_3F4[i].attr & lbl_1_bss_3F4[i].attrReset;
            lbl_1_bss_3F4[i].attrReset = 0;
        }
        if (lbl_1_bss_3F4[i].time != lbl_1_bss_3F4[i].curTime) {
            Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_3F4[i].time);
        }
        switch (lbl_1_bss_3F4[i].shiftMode) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_4B4[i].mdlId, lbl_1_bss_3F4[i].motId[lbl_1_bss_3F4[i].shiftNo], lbl_1_bss_3F4[i].shiftStart,
                    lbl_1_bss_3F4[i].shiftEnd, lbl_1_bss_3F4[i].shiftAttr);
                lbl_1_bss_3F4[i].shiftMaxTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_4B4[i].mdlId);
                lbl_1_bss_3F4[i].shiftMode = 2;
                break;
            case 2:
                lbl_1_bss_3F4[i].shiftTime = Hu3DMotionShiftTimeGet(lbl_1_bss_4B4[i].mdlId);
                if (!(lbl_1_bss_3F4[i].shiftAttr & HU3D_MOTATTR_LOOP) && lbl_1_bss_3F4[i].shiftTime >= lbl_1_bss_3F4[i].shiftEnd - 1.0f) {
                    lbl_1_bss_3F4[i].shiftMode = 3;
                }
                break;
            case 3:
                lbl_1_bss_3F4[i].shiftMode = 0;
                break;
        }
        if (lbl_1_bss_3F4[i].shiftMode == 0) {
            lbl_1_bss_3F4[i].time = Hu3DMotionTimeGet(lbl_1_bss_4B4[i].mdlId);
            lbl_1_bss_3F4[i].curTime = lbl_1_bss_3F4[i].time;
        } else {
            lbl_1_bss_3F4[i].curTime = lbl_1_bss_3F4[i].time = -1.0f;
        }
        lbl_1_bss_3F4[i].endF = Hu3DMotionEndCheck(lbl_1_bss_4B4[i].mdlId);
        if (lbl_1_bss_3F4[i].endF != 0 && lbl_1_bss_3F4[i].nextF != 0) {
            lbl_1_bss_3F4[i].endF = 0;
            lbl_1_bss_3F4[i].nextF = 0;
            lbl_1_bss_3F4[i].no = lbl_1_bss_3F4[i].nextNo;
            lbl_1_bss_3F4[i].time = lbl_1_bss_3F4[i].nextTime;
            lbl_1_bss_3F4[i].attr = lbl_1_bss_3F4[i].nextAttr;
            lbl_1_bss_3F4[i].attrReset = lbl_1_bss_3F4[i].nextAttrReset;
        }
    }
}

void fn_1_1918(s16 no)
{
    M662_CAMERAINIT camInit[4] = {
        { { 0.0f, 1573.0f, -446.0f }, { -15.2f, 0.0f, 0.0f }, 3317.7f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 17.55f },
        { { 0.0f, 293.0f, -326.0f }, { -15.2f, 0.0f, 0.0f }, 3409.7f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 17.5f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    };
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

    lbl_1_bss_B08.cam[no].no = no;
    lbl_1_bss_B08.cam[no].center.x = camInit[no].center.x;
    lbl_1_bss_B08.cam[no].center.y = camInit[no].center.y;
    lbl_1_bss_B08.cam[no].center.z = camInit[no].center.z;
    lbl_1_bss_B08.cam[no].rot.x = camInit[no].rot.x;
    lbl_1_bss_B08.cam[no].rot.y = camInit[no].rot.y;
    lbl_1_bss_B08.cam[no].rot.z = camInit[no].rot.z;
    lbl_1_bss_B08.cam[no].zoom = camInit[no].zoom;
    lbl_1_bss_B08.cam[no].aspect = camInit[no].aspect;
    lbl_1_bss_B08.cam[no].vpX = camInit[no].vpX;
    lbl_1_bss_B08.cam[no].vpY = camInit[no].vpY;
    lbl_1_bss_B08.cam[no].vpW = camInit[no].vpW;
    lbl_1_bss_B08.cam[no].vpH = camInit[no].vpH;
    lbl_1_bss_B08.cam[no].fov = camInit[no].fov;
    Hu3DCameraCreate(camBit[no]);
    Hu3DCameraViewportSet(camBit[no], lbl_1_bss_B08.cam[no].vpX, lbl_1_bss_B08.cam[no].vpY, lbl_1_bss_B08.cam[no].vpW, lbl_1_bss_B08.cam[no].vpH, 0.0f,
        1.0f);
    Hu3DCameraPerspectiveSet(camBit[no], lbl_1_bss_B08.cam[no].fov, 20.0f, 40000.0f, lbl_1_bss_B08.cam[no].aspect);
    Center.x = camInit[no].center.x;
    Center.y = camInit[no].center.y;
    Center.z = camInit[no].center.z;
    CRot.x = camInit[no].rot.x;
    CRot.y = camInit[no].rot.y;
    CRot.z = camInit[no].rot.z;
    CZoom = camInit[no].zoom;
    fn_1_1DC8(no);
}

void fn_1_1DC8(s16 no)
{
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };
}

void fn_1_1DFC(void)
{
    Hu3DLighInit();
    lbl_1_bss_ACC.pos.x = 0.0f;
    lbl_1_bss_ACC.pos.y = 0.0f;
    lbl_1_bss_ACC.pos.z = 0.0f;
    lbl_1_bss_ACC.target.x = 0.0f;
    lbl_1_bss_ACC.target.y = 0.0f;
    lbl_1_bss_ACC.target.z = 0.0f;
    lbl_1_bss_ACC.rot.x = -70.0f;
    lbl_1_bss_ACC.rot.y = 0.0f;
    lbl_1_bss_ACC.rot.z = 0.0f;
    lbl_1_bss_ACC.dist = 1000.0f;
    lbl_1_bss_ACC.color.r = 255;
    lbl_1_bss_ACC.color.g = 255;
    lbl_1_bss_ACC.color.b = 255;
    lbl_1_bss_ACC.color.a = 255;
    PSVECSubtract(&lbl_1_bss_ACC.target, &lbl_1_bss_ACC.pos, &lbl_1_bss_ACC.dir);
    lbl_1_bss_ACC.id = Hu3DGLightCreateV(&lbl_1_bss_ACC.pos, &lbl_1_bss_ACC.dir, &lbl_1_bss_ACC.color);
    fn_1_1FD0();
    Hu3DGLightStaticSet(lbl_1_bss_ACC.id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_ACC.id);
}

void fn_1_1FD0(void)
{
    lbl_1_bss_ACC.pos.x = lbl_1_bss_ACC.target.x
        + (lbl_1_bss_ACC.dist * (cos((M_PI * lbl_1_bss_ACC.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_ACC.rot.y) / 180.0)));
    lbl_1_bss_ACC.pos.y = lbl_1_bss_ACC.target.y + (lbl_1_bss_ACC.dist * -sin((M_PI * lbl_1_bss_ACC.rot.x) / 180.0));
    lbl_1_bss_ACC.pos.z = lbl_1_bss_ACC.target.z
        + (lbl_1_bss_ACC.dist * (cos((M_PI * lbl_1_bss_ACC.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_ACC.rot.y) / 180.0)));
    PSVECSubtract(&lbl_1_bss_ACC.target, &lbl_1_bss_ACC.pos, &lbl_1_bss_ACC.dir);
    PSVECNormalize(&lbl_1_bss_ACC.dir, &lbl_1_bss_ACC.dir);
    Hu3DGLightPosSetV(lbl_1_bss_ACC.id, &lbl_1_bss_ACC.pos, &lbl_1_bss_ACC.dir);
    Hu3DGLightColorSet(lbl_1_bss_ACC.id, lbl_1_bss_ACC.color.r, lbl_1_bss_ACC.color.g, lbl_1_bss_ACC.color.b, lbl_1_bss_ACC.color.a);
}

void fn_1_223C(void)
{
    Hu3DShadowCreate(5.0f, 16000.0f, 21000.0f);
    Hu3DShadowSizeSet(480);
    lbl_1_bss_A7C.rot.x = -90.0f;
    lbl_1_bss_A7C.rot.y = 0.0f;
    lbl_1_bss_A7C.rot.z = 0.0f;
    lbl_1_bss_A7C.target.x = 0.0f;
    lbl_1_bss_A7C.target.y = -100.0f;
    lbl_1_bss_A7C.target.z = 0.0f;
    lbl_1_bss_A7C.tpLvl = 0.2f;
    lbl_1_bss_A7C.dist = 21000.0f;
    fn_1_234C();
}

void fn_1_234C(void)
{
    lbl_1_bss_A7C.pos.x = lbl_1_bss_A7C.target.x
        + (lbl_1_bss_A7C.dist * (cos((M_PI * lbl_1_bss_A7C.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_A7C.rot.y) / 180.0)));
    lbl_1_bss_A7C.pos.y = lbl_1_bss_A7C.target.y + (lbl_1_bss_A7C.dist * -sin((M_PI * lbl_1_bss_A7C.rot.x) / 180.0));
    lbl_1_bss_A7C.pos.z = lbl_1_bss_A7C.target.z
        + (lbl_1_bss_A7C.dist * (cos((M_PI * lbl_1_bss_A7C.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_A7C.rot.y) / 180.0)));
    lbl_1_bss_A7C.up.x = sin((M_PI * lbl_1_bss_A7C.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_A7C.rot.y) / 180.0);
    lbl_1_bss_A7C.up.y = cos((M_PI * lbl_1_bss_A7C.rot.x) / 180.0);
    lbl_1_bss_A7C.up.z = sin((M_PI * lbl_1_bss_A7C.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_A7C.rot.y) / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_A7C.tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_A7C.pos, &lbl_1_bss_A7C.up, &lbl_1_bss_A7C.target);
}

void fn_1_2670(void)
{
    fontcolor = 15;
    fn_1_F44();
    fn_1_10F0();
    fn_1_1DC8(0);
    fn_1_1FD0();
    fn_1_234C();
}

/* A distance that never goes negative the way retail computes it (m541's M541_DIST). */
#define M662_DIST(a, b) ((((a) - (b)) > 0.0f) ? ((a) - (b)) : ((a) - (-1.0f * (b))))

s16 fn_1_2DA0(float *value, float div, float start, float end)
{
    float step;
    s16 count;

    count = 0;
    step = (end - start) / div;
    *value += step;
    if (step) {
        count = (end - *value) / step;
    }
    count++;
    step = M662_DIST(start, end);
    start = M662_DIST(start, *value);
    if (step <= start) {
        *value = end;
        count = 0;
    }
    return count;
}

MGTIMER *fn_1_2EC0(int type, int maxTime, int endTime, float x, float y)
{
    MGTIMER *timer;

    timer = MgTimerCreate(type);
    MgTimerParamSet(timer, maxTime * 60, endTime * 60, 0);
    MgTimerPosSet(timer, x, y);
    return timer;
}

void fn_1_2F34(MGTIMER *timer)
{
    MgTimerModeOnSet(timer, 1);
}

BOOL fn_1_2F60(MGTIMER *timer)
{
    return MgTimerDoneCheck(timer);
}

void fn_1_2F88(MGTIMER *timer)
{
    MgTimerDispOff(timer);
    MgTimerKill(timer);
}

void fn_1_2FC0(s16 padNo, s16 min, s16 max)
{
    s16 i;

    if (HuPadTrigL[padNo] > 50) {
        if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            lbl_1_bss_210.unk72++;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_Y) {
            lbl_1_bss_210.unk72--;
        }
    }
    if (lbl_1_bss_210.unk72 < min) {
        lbl_1_bss_210.unk72 = max;
    }
    if (lbl_1_bss_210.unk72 > max) {
        lbl_1_bss_210.unk72 = min;
    }
    fn_1_3258(padNo, lbl_1_bss_210.unk72);
    if ((HuPadBtnDown[padNo] & PAD_BUTTON_X) && (HuPadBtnDown[padNo] & PAD_BUTTON_Y)) {
        for (i = min; i <= max; i++) {
            if (i >= 0 && i <= 1) {
                printf("OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f\n", i, lbl_1_bss_2F4[i].pos.x, lbl_1_bss_2F4[i].pos.y, lbl_1_bss_2F4[i].pos.z,
                    lbl_1_bss_2F4[i].rot.y);
            } else {
                printf("{{%.1ff,%.1ff,%.1ff},{0.0f,%.1ff,0.0f}},\n", i, lbl_1_bss_4B4[i].pos.x, lbl_1_bss_4B4[i].pos.y, lbl_1_bss_4B4[i].pos.z,
                    lbl_1_bss_4B4[i].rot.y);
            }
        }
    }
}

void fn_1_3258(s16 padNo, s16 no)
{
    float step = 5.0f;
    s16 x = 25;
    s16 y = 430;

    if (no >= 0 && no <= 1) {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_2F4[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_2F4[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_2F4[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_2F4[no].pos.z += step;
            }
            if (HuPadSubStkY[padNo] < 10) {
                lbl_1_bss_2F4[no].pos.y -= step;
            }
            if (HuPadSubStkY[padNo] > -10) {
                lbl_1_bss_2F4[no].pos.y += step;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_2F4[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_2F4[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_2F4[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_2F4[no].pos.z += step;
            }
            if (HuPadSubStkY[padNo] < 10) {
                lbl_1_bss_2F4[no].pos.y -= step;
            }
            if (HuPadSubStkY[padNo] > -10) {
                lbl_1_bss_2F4[no].pos.y += step;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_2F4[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_2F4[no].rot.y -= 90.0f;
        }
        print8(x, y, 1.5f, "OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_2F4[no].pos.x, lbl_1_bss_2F4[no].pos.y, lbl_1_bss_2F4[no].pos.z,
            lbl_1_bss_2F4[no].rot.y);
    } else {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_4B4[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_4B4[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_4B4[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_4B4[no].pos.z += step;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_4B4[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_4B4[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_4B4[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_4B4[no].pos.z += step;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_4B4[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_4B4[no].rot.y -= 90.0f;
        }
        print8(x, y, 1.5f, "    OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_4B4[no].pos.x, lbl_1_bss_4B4[no].pos.y, lbl_1_bss_4B4[no].pos.z,
            lbl_1_bss_4B4[no].rot.y);
    }
}

s16 fn_1_3AC4(s16 mdlId, s16 lightId)
{
    s16 i;
    HU3D_MODEL *model;
    s16 result;

    result = 0;
    model = &Hu3DData[mdlId];
    for (i = 0; i < HU3D_MODEL_LLIGHT_MAX; i++) {
        if (model->LLightId[i] == lightId) {
            result = -1;
            break;
        }
    }
    if (result != -1) {
        for (i = 0; i < HU3D_MODEL_LLIGHT_MAX; i++) {
            if (model->LLightId[i] == -1) {
                model->LLightId[i] = lightId;
                model->attr |= HU3D_ATTR_LLIGHT;
                result = 1;
                break;
            }
        }
    }
    if (result == 0) {
        printf("ModelIntoLLight False model:%d light:%d\n", mdlId, lightId);
        result = -1;
    }
    return result;
}

s16 fn_1_3BDC(s16 mdlId, s16 lightId)
{
    s16 i;
    HU3D_MODEL *model;
    s16 result;

    result = -1;
    model = &Hu3DData[mdlId];
    for (i = 0; i < HU3D_MODEL_LLIGHT_MAX; i++) {
        if (model->LLightId[i] == lightId) {
            model->LLightId[i] = -1;
            result = 1;
            break;
        }
    }
    return result;
}

float fn_1_3C74(float max)
{
    s32 value = max;
    value = frandmod(value);
    max = value;
    return max;
}

void fn_1_3CEC(void)
{
    u32 file[1] = { DATANUM(DATA_m662, 0x25) };
    s16 num[1] = { 100 };
    s16 layer[1] = { 0 };
    s16 cam[1] = { HU3D_CAM0 };
    s16 blend[1] = { 1 };
    HU3D_PARTICLE_HOOK hook[1] = { fn_1_4470 };
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 j;
    ANIMDATA *anim;

    for (i = 0; i < 1; i++) {
        lbl_1_bss_A74.num[i] = num[i];
        anim = HuSprAnimRead(HuDataSelHeapReadNum(file[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_A74.work[i] = HuMemDirectMallocNum(HEAP_HEAP, num[i] * sizeof(M662_PARTWORK), HU_MEMNUM_OVL);
        lbl_1_bss_A74.id[i] = Hu3DParticleCreate(anim, num[i]);
        Hu3DModelLayerSet(lbl_1_bss_A74.id[i], layer[i]);
        Hu3DParticleHookSet(lbl_1_bss_A74.id[i], hook[i]);
        Hu3DModelCameraSet(lbl_1_bss_A74.id[i], cam[i]);
        Hu3DParticleBlendModeSet(lbl_1_bss_A74.id[i], blend[i]);
        particle = Hu3DData[lbl_1_bss_A74.id[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_A74.work[i];
        particle->count = 0;
        for (j = 0, data = particle->data; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
            data->time = 0;
        }
    }
}

void fn_1_3F94(HuVecF *pos)
{
    M662_PARTWORK work;
    HuVecF vel;
    HuVecF p;
    float scale;

    work.unk00 = 0;
    work.color.r = 255;
    work.color.g = 255;
    work.color.b = 255;
    work.color.a = 255;
    work.colorEnd.r = 0;
    work.colorEnd.g = 0;
    work.colorEnd.b = 0;
    work.colorEnd.a = 0;
    work.rotSpeed = 0.0f;
    work.alphaSpeed = 0.01f;
    work.colorSpeed = 0.01f;
    work.gravity = 0.0f;
    p.x = pos->x;
    p.y = pos->y;
    p.z = pos->z;
    scale = 30.0f;
    work.scaleSpeed = -0.1f;
    work.scaleMul = 1.2f;
    work.velMul.x = 1.05f;
    work.velMul.y = 0.95f;
    work.velMul.z = 1.0f;
    vel.x = 0.4f * (fn_1_3C74(3.0f) - 1.0f);
    vel.y = 3.0f + fn_1_3C74(4.0f);
    vel.z = 0.0f;
    fn_1_4270(0, -1, p, vel, scale, 20, &work);
}

s16 fn_1_4270(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M662_PARTWORK *work)
{
    HU3D_PARTICLE_DATA *data;
    M662_PARTWORK *partWork;
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_MODEL *model;
    s16 result;

    result = -1;
    model = &Hu3DData[lbl_1_bss_A74.id[no]];
    particle = model->hookData;
    partWork = particle->work;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time <= 0) {
            partWork[i] = *work;
            partWork[i].unk04.z = partWork[i].unk04.y = partWork[i].unk04.x = 0.0f;
            data->pos = pos;
            data->vel = vel;
            data->accel = pos;
            data->scaleBase = data->colorIdx = data->speedDecay = 0.0f;
            data->color = partWork[i].color;
            data->scale = scale;
            data->time = time;
            data->parManId = parManId;
            particle->emitCnt = i;
            result = i;
            break;
        }
    }
    return result;
}

void fn_1_4470(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    M662_PARTWORK *work;
    s16 color;
    s16 i;

    work = particle->work;
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time-- > 0) {
            data->vel.x *= work[i].velMul.x;
            data->vel.y *= work[i].velMul.y;
            data->vel.z *= work[i].velMul.z;
            PSVECAdd(&data->vel, &data->pos, &data->pos);
            data->vel.y += work[i].gravity;
            data->zRot += work[i].rotSpeed;
            color = data->color.r + work[i].colorSpeed * (work[i].colorEnd.r - work[i].color.r);
            if (color < 0) {
                color = 0;
            } else if (color > 255) {
                color = 255;
            }
            data->color.r = color;
            color = data->color.g + work[i].colorSpeed * (work[i].colorEnd.g - work[i].color.g);
            if (color < 0) {
                color = 0;
            } else if (color > 255) {
                color = 255;
            }
            data->color.g = color;
            color = data->color.b + work[i].colorSpeed * (work[i].colorEnd.b - work[i].color.b);
            if (color < 0) {
                color = 0;
            } else if (color > 255) {
                color = 255;
            }
            data->color.b = color;
            color = data->color.a + work[i].alphaSpeed;
            if (color < 0) {
                color = 0;
            } else if (color > 255) {
                color = 255;
            }
            data->color.a = color;
            if (color <= 0) {
                data->time = 0;
                data->scale = 0.0f;
            }
            work[i].scaleSpeed *= work[i].scaleMul;
            data->scale += work[i].scaleSpeed;
            if (data->scale <= 0.0f) {
                data->scale = 0.0f;
                data->time = 0;
            }
            DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
        } else {
            data->scale = 0.0f;
            data->time = -1;
        }
    }
}

void fn_1_48E8(M662_PLAYER *player, s16 type)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type == 0 || type == 1 || type == 6) {
        if (lbl_1_bss_210.sound[0].posMax >= player->pos.x && lbl_1_bss_210.sound[0].posMin <= player->pos.x) {
            panRate = (lbl_1_bss_210.sound[0].max - lbl_1_bss_210.sound[0].min) / (lbl_1_bss_210.sound[0].posMax - lbl_1_bss_210.sound[0].posMin);
            ofs = player->pos.x - lbl_1_bss_210.sound[0].posMin;
            ofs *= panRate;
            pan = ofs;
            pan += lbl_1_bss_210.sound[0].min;
        } else if (lbl_1_bss_210.sound[0].posMax < player->pos.x) {
            pan = lbl_1_bss_210.sound[0].max;
        } else if (lbl_1_bss_210.sound[0].posMin > player->pos.x) {
            pan = lbl_1_bss_210.sound[0].min;
        }
    }
    if (type == 0 || type == 2) {
        if (lbl_1_bss_210.sound[1].posMax >= player->pos.z && lbl_1_bss_210.sound[1].posMin <= player->pos.z) {
            volRate = (lbl_1_bss_210.sound[1].max - lbl_1_bss_210.sound[1].min) / (lbl_1_bss_210.sound[1].posMax - lbl_1_bss_210.sound[1].posMin);
            ofs = player->pos.z - lbl_1_bss_210.sound[1].posMin;
            ofs *= volRate;
            vol = ofs;
            vol += lbl_1_bss_210.sound[1].min;
        } else if (lbl_1_bss_210.sound[1].posMax < player->pos.z) {
            vol = lbl_1_bss_210.sound[1].max;
        } else if (lbl_1_bss_210.sound[1].posMin > player->pos.z) {
            vol = lbl_1_bss_210.sound[1].min;
        }
    }
    if (type == 2 || type == 3 || type == 4 || type == 5) {
        pan = lbl_1_bss_210.sound[0].min + (lbl_1_bss_210.sound[0].max - lbl_1_bss_210.sound[0].min) / 2;
    }
    if (type == 1 || type == 3) {
        vol = lbl_1_bss_210.sound[1].min + (lbl_1_bss_210.sound[1].max - lbl_1_bss_210.sound[1].min) / 2;
    }
    if (type == 4) {
        vol = lbl_1_bss_210.sound[1].min;
    }
    if (type == 5 || type == 6) {
        vol = lbl_1_bss_210.sound[1].max;
    }
    CharModelVoicePanSet(player->charNo, pan);
    if (type != 5 && type != 6) {
        CharModelVoiceVolSet(player->charNo, vol);
    }
}

void fn_1_4D04(void)
{
    s16 i;

    lbl_1_bss_210.bgmNo = -1;
    lbl_1_bss_210.jingleNo = -1;
    lbl_1_bss_210.bgmId = 85;
    lbl_1_bss_210.jingleId = -1;
    lbl_1_bss_210.sound[0].min = 48;
    lbl_1_bss_210.sound[0].max = 80;
    lbl_1_bss_210.sound[0].posMin = -500.0f;
    lbl_1_bss_210.sound[0].posMax = 500.0f;
    lbl_1_bss_210.sound[1].min = 32;
    lbl_1_bss_210.sound[1].max = 96;
    lbl_1_bss_210.sound[1].posMin = -800.0f;
    lbl_1_bss_210.sound[1].posMax = 300.0f;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_210.seF[i] = -1;
        lbl_1_bss_210.seNo[i] = -1;
    }
}

void fn_1_4E48(void)
{
    if (lbl_1_bss_210.jingleId != -1 && lbl_1_bss_210.jingleNo == -1) {
        lbl_1_bss_210.jingleNo = HuAudJinglePlay(lbl_1_bss_210.jingleId);
    }
}

void fn_1_4EAC(void)
{
    if (lbl_1_bss_210.bgmNo == -1) {
        lbl_1_bss_210.bgmNo = HuAudBGMPlay(lbl_1_bss_210.bgmId);
    }
}

void fn_1_4EFC(s16 bgmF, s16 speed)
{
    s16 no = bgmF ? lbl_1_bss_210.bgmNo : lbl_1_bss_210.jingleNo;

    if (no != -1) {
        HuAudSStreamFadeOut(no, speed);
        if (bgmF) {
            lbl_1_bss_210.bgmNo = -1;
        } else {
            lbl_1_bss_210.jingleNo = -1;
        }
    }
}

void fn_1_4FA8(s16 bgmF)
{
    s16 no;

    if (bgmF) {
        no = lbl_1_bss_210.bgmNo;
    } else {
        no = lbl_1_bss_210.jingleNo;
    }
    HuAudSStreamStop(no);
}

s16 lbl_1_data_F6[4] = { 0x846, 0x847, 0x848, 0x849 };

void fn_1_5008(s16 no, s16 type, HuVecF *pos)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type <= 7) {
        if (type == 0 || type == 1 || type == 6) {
            if (lbl_1_bss_210.sound[0].posMax >= pos->x && lbl_1_bss_210.sound[0].posMin <= pos->x) {
                panRate = (lbl_1_bss_210.sound[0].max - lbl_1_bss_210.sound[0].min) / (lbl_1_bss_210.sound[0].posMax - lbl_1_bss_210.sound[0].posMin);
                ofs = pos->x - lbl_1_bss_210.sound[0].posMin;
                ofs *= panRate;
                pan = ofs;
                pan += lbl_1_bss_210.sound[0].min;
            } else if (lbl_1_bss_210.sound[0].posMax < pos->x) {
                pan = lbl_1_bss_210.sound[0].max;
            } else if (lbl_1_bss_210.sound[0].posMin > pos->x) {
                pan = lbl_1_bss_210.sound[0].min;
            }
        }
        if (type == 0 || type == 2) {
            if (lbl_1_bss_210.sound[1].posMax >= pos->z && lbl_1_bss_210.sound[1].posMin <= pos->z) {
                volRate = (lbl_1_bss_210.sound[1].max - lbl_1_bss_210.sound[1].min) / (lbl_1_bss_210.sound[1].posMax - lbl_1_bss_210.sound[1].posMin);
                ofs = pos->z - lbl_1_bss_210.sound[1].posMin;
                ofs *= volRate;
                vol = ofs;
                vol += lbl_1_bss_210.sound[1].min;
            } else if (lbl_1_bss_210.sound[1].posMax < pos->z) {
                vol = lbl_1_bss_210.sound[1].max;
            } else if (lbl_1_bss_210.sound[1].posMin > pos->z) {
                vol = lbl_1_bss_210.sound[1].min;
            }
        }
        if (type == 2 || type == 3 || type == 4 || type == 5) {
            pan = lbl_1_bss_210.sound[0].min + (lbl_1_bss_210.sound[0].max - lbl_1_bss_210.sound[0].min) / 2;
        }
        if (type == 1 || type == 3) {
            vol = lbl_1_bss_210.sound[1].min + (lbl_1_bss_210.sound[1].max - lbl_1_bss_210.sound[1].min) / 2;
        }
        if (type == 4) {
            vol = lbl_1_bss_210.sound[1].min;
        }
        if (type == 5 || type == 6 || type == 7) {
            vol = lbl_1_bss_210.sound[1].max;
        }
        if (type == 7) {
            pan = lbl_1_bss_210.sound[0].mid;
        }
        lbl_1_bss_210.seF[no] = 1;
        lbl_1_bss_210.seNo[no] = HuAudFXPlayVolPan(lbl_1_data_F6[no], vol, pan);
    }
}

void fn_1_5468(s16 no, s16 pan)
{
    if (lbl_1_bss_210.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_210.seNo[no]) == 2) {
        HuAudFXPanning(lbl_1_bss_210.seNo[no], pan);
    }
}

void fn_1_54F8(s16 no, s16 pitch)
{
    if (lbl_1_bss_210.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_210.seNo[no]) == 2) {
        HuAudFXPitchSet(lbl_1_bss_210.seNo[no], pitch);
    }
}

void fn_1_5588(s16 no, s16 vol)
{
    if (lbl_1_bss_210.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_210.seNo[no]) == 2) {
        HuAudFXVolSet(lbl_1_bss_210.seNo[no], vol);
    }
}

void fn_1_5618(s16 no)
{
    if (lbl_1_bss_210.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_210.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_210.seNo[no]) == 3)) {
        lbl_1_bss_210.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_210.seNo[no]);
    }
}

void fn_1_56E0(s16 no)
{
    if (lbl_1_bss_210.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_210.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_210.seNo[no]) == 3)) {
        lbl_1_bss_210.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_210.seNo[no]);
    }
}

void fn_1_57A8(void)
{
    HuAudAllStop();
}

s32 fn_1_57C8(void)
{
    s16 i;
    s16 result;

    result = 0;
    if (lbl_1_bss_C58 == 0) {
        lbl_1_bss_210.unk76 = 1;
        for (i = 36; i <= 39; i++) {
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 1.0f);
        }
        lbl_1_bss_C58 = 1;
    }
    fn_1_5884();
    fn_1_887C();
    fn_1_2670();
    result = fn_1_58B0();
    return result;
}

void fn_1_5884(void)
{
    fn_1_984();
    fn_1_AD68();
    fn_1_5A5C();
    fn_1_7DE8();
}

s16 fn_1_58B0(void)
{
    s16 result;

    result = 0;
    if (lbl_1_bss_2F4[0].unk20 == 19 && lbl_1_bss_2F4[1].unk20 == 19) {
        lbl_1_bss_210.unk16 = 1;
    }
    if (lbl_1_bss_210.unk16) {
        if (lbl_1_bss_2F4[0].unk6E < lbl_1_bss_2F4[1].unk6E) {
            lbl_1_bss_2F4[1].unk1C = 1;
            lbl_1_bss_210.unk74 = 1;
            GWMgCoinBonusSet(lbl_1_bss_2F4[1].playerNo, 10);
            MgSeqWinnerSet(lbl_1_bss_2F4[1].charNo, -1, -1, -1);
        } else {
            lbl_1_bss_2F4[0].unk1C = 1;
            lbl_1_bss_210.unk74 = 0;
            GWMgCoinBonusSet(lbl_1_bss_2F4[0].playerNo, 10);
            MgSeqWinnerSet(lbl_1_bss_2F4[0].charNo, -1, -1, -1);
        }
        result = 1;
    }
    return result;
}

/* @@PART2@@ */
/* @@END@@ */
