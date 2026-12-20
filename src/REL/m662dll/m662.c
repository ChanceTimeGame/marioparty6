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
M662_EYE lbl_1_bss_D0[4];
M662_BALL lbl_1_bss_0[13];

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
s16 fn_1_9C1C(void);
s16 fn_1_A7A4(void);

#define M662_MOTSET(no, mot, start, shift, attr, attrReset_) \
    lbl_1_bss_3F4[no].shiftMode = 1;                         \
    lbl_1_bss_3F4[no].shiftNo = mot;                         \
    lbl_1_bss_3F4[no].shiftStart = start;                    \
    lbl_1_bss_3F4[no].shiftEnd = shift;                    \
    lbl_1_bss_3F4[no].shiftAttr = attr;                      \
    lbl_1_bss_3F4[no].attrReset = attrReset_

void fn_1_5A5C(void)
{
    s16 done = 0;
    HuVecF posA[4] = { { -400.0f, 0.0f, -250.0f }, { -135.0f, 0.0f, -250.0f }, { 135.0f, 0.0f, -250.0f }, { 400.0f, 0.0f, -250.0f } };
    HuVecF posB[4] = { { -400.0f, 0.0f, -450.0f }, { -135.0f, 0.0f, -450.0f }, { 135.0f, 0.0f, -450.0f }, { 400.0f, 0.0f, -450.0f } };
    HuVecF posC[2] = { { -150.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, 0.0f } };
    HuVecF diff;
    float ofs[2] = { -120.0f, 120.0f };
    float jumpH;
    float speed;
    float target;
    float dist;
    M662_PLAYER *player;
    M662_MODEL *mdl;
    s16 i;
    s16 dir;

    jumpH = 300.0f;
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2F4[i];
        fn_1_48E8(player, 6);
        switch (player->unk20) {
            case 1:
                player->unk54 = (lbl_1_bss_2F4[i ^ 1].unk54 == 3) ? 2 : 3;
                diff.x = player->pos.x - posA[player->unk54].x;
                diff.z = player->pos.z - posA[player->unk54].z;
                player->rotYEnd = 180.0 + 180.0 * (atan2(diff.x, diff.z) / M_PI);
                M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                player->unk20++;
                break;
            case 2:
                speed = 10.0f;
                fn_1_2DA0(&player->rot.y, speed, 0.0f, player->rotYEnd);
                speed = 80.0f;
                done = fn_1_2DA0(&player->pos.x, speed, posC[i].x, posA[player->unk54].x);
                done += fn_1_2DA0(&player->pos.z, speed, posC[i].z, posA[player->unk54].z);
                if (done == 0) {
                    player->unk20++;
                }
                break;
            case 3:
                speed = 10.0f;
                done = fn_1_2DA0(&player->rot.y, speed, player->rotYEnd, 180.0f);
                if (done == 0) {
                    lbl_1_bss_210.timer = fn_1_2EC0(0, 10, 0, 288.0f, 64.0f);
                    fn_1_2F34(lbl_1_bss_210.timer);
                    M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    omVibrate(player->playerNo, 24, 7, 3);
                    player->unk20++;
                }
                break;
            case 4:
                if (player->timer++ > 30) {
                    if (fn_1_2F60(lbl_1_bss_210.timer)) {
                        if (player->unk28 != 0) {
                            player->pad.btnDown |= PAD_BUTTON_A;
                            player->pad.stkX = 0;
                        } else {
                            player->unk28++;
                        }
                    }
                    if (player->unk6C == 0 && (player->pad.btnDown & PAD_BUTTON_A)) {
                        fn_1_2F88(lbl_1_bss_210.timer);
                        player->unk20 = 7;
                        M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                        if (i == 0) {
                            lbl_1_bss_2F4[i ^ 1].unk20 = 1;
                        }
                        break;
                    } else {
                        if (player->pad.stkX > 40) {
                            dir = 1;
                        }
                        if (player->pad.stkX < -40) {
                            dir = -1;
                        }
                        if (player->unk6C != 0 && player->dir != dir) {
                            dir = 0;
                        }
                        player->dir = dir;
                        if (player->unk54 + dir == lbl_1_bss_2F4[i ^ 1].unk54) {
                            dir += dir;
                        }
                        if (player->unk54 + dir > 3) {
                            dir = 0;
                        }
                        if (player->unk54 + dir < 0) {
                            dir = 0;
                        }
                        player->unk54 += dir;
                        if (dir != 0) {
                            player->unk60 = player->pos.x;
                            player->laneMove = (dir > 0) ? dir : dir * -1;
                            if (player->laneMove >= 2) {
                                dir -= dir / 2;
                            }
                            player->rotYEnd = 90.0f * dir;
                            if (player->unk6C == 0) {
                                M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                                player->rot.y = (player->rotYEnd < 0.0f) ? -180.0f : 180.0f;
                            }
                            player->unk20++;
                        } else {
                            if (player->unk6C != 0) {
                                player->unk6C = 0;
                                player->unk20 = 6;
                            }
                            break;
                        }
                    }
                } else {
                    break;
                }
            case 5:
                speed = 15.0f;
                target = (player->rotYEnd < 0.0f) ? -180.0f : 180.0f;
                fn_1_2DA0(&player->rot.y, speed, target, player->rotYEnd);
                speed = 30.0f;
                if (player->laneMove == 2) {
                    speed = 59.0f;
                }
                done = fn_1_2DA0(&player->pos.x, speed, player->unk60, posA[player->unk54].x);
                if (done == 0) {
                    player->pos.x = posA[player->unk54].x;
                    player->unk6C = 1;
                    player->unk20 = 4;
                }
                break;
            case 6:
                speed = 15.0f;
                target = (player->rotYEnd < 0.0f) ? -180.0f : 180.0f;
                done = fn_1_2DA0(&player->rot.y, speed, player->rotYEnd, target);
                if (done == 0) {
                    M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->timer = 15;
                    player->unk20 = 4;
                }
                break;
            case 7:
                diff.x = player->pos.x - posB[player->unk54].x;
                diff.z = player->pos.z - posB[player->unk54].z;
                dist = sqrt(diff.x * diff.x + diff.z * diff.z);
                if (dist < 125.0f) {
                    CharModelStepSet(player->charNo, 1);
                    player->pos.y = 15.0f;
                }
                speed = 40.0f;
                done = fn_1_2DA0(&player->pos.z, speed, posA[player->unk54].z, posB[player->unk54].z);
                if (done == 0) {
                    player->rotYEnd = player->rot.y;
                    player->unk20++;
                }
                break;
            case 8:
                M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                player->unk28 = 0;
                player->unk20++;
                break;
            case 9:
                if (i == 1) {
                    lbl_1_bss_2F4[0].unk20 = 10;
                    lbl_1_bss_2F4[1].unk20 = 10;
                }
                break;
            case 10:
                if (player->unk28++ > 30) {
                    M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk28 = 0;
                    player->unk20++;
                }
                break;
            case 11:
                diff.x = player->pos.x - posB[player->unk54].x;
                diff.z = player->pos.z - posB[player->unk54].z;
                dist = sqrt(diff.x * diff.x + diff.z * diff.z);
                if (dist > 125.0f) {
                    player->pos.y = 0.0f;
                }
                speed = 15.0f;
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.unk80[player->unk54] + 36];
                speed = 30.0f;
                done = 0;
                done += fn_1_2DA0(&player->pos.z, speed, posB[player->unk54].z, -600.0f);
                if (done == 0) {
                    M662_MOTSET(i, 2, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk64 = player->pos.y;
                    player->unk68 = player->pos.z;
                    player->rot.y = -180.0f;
                    player->gravity = -1.0f;
                    player->velY = 24.0f;
                    player->unk20++;
                }
                break;
            case 12:
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.unk80[player->unk54] + 36];
                speed = 25.0f;
                done = fn_1_2DA0(&player->pos.x, speed, posB[player->unk54].x, mdl->pos.x + ofs[player->unk6E]);
                done += fn_1_2DA0(&player->pos.z, speed, player->unk68, -850.0f);
                player->pos.y += player->velY;
                player->velY += player->gravity;
                if (player->pos.y >= player->unk64 + jumpH) {
                    player->pos.y = 10.0f + (player->unk64 + jumpH);
                    player->velY = 0.0f;
                    player->gravity = 0.0f;
                } else {
                    done++;
                }
                if (done == 0) {
                    M662_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk6E++;
                    player->unk20++;
                }
                break;
            case 13:
                if (lbl_1_bss_3F4[i].time >= 0.0f && lbl_1_bss_3F4[i].endF != 0) {
                    M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk28 = 12;
                    player->unk20++;
                }
                break;
            case 14:
                speed = 15.0f;
                done = fn_1_2DA0(&player->rot.y, speed, -180.0f, 0.0f);
                if (done == 0) {
                    if (player->unk28++ >= 10) {
                        M662_MOTSET(i, 0, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                        player->unk20++;
                    }
                }
                break;
            case 15:
                if (lbl_1_bss_3F4[i].time > 10.0f) {
                    M662_MOTSET(i, 2, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk60 = player->pos.x;
                    player->unk64 = player->pos.y;
                    player->gravity = -1.0f;
                    player->velY = 24.0f;
                    if (lbl_1_bss_210.unk88[player->unk54] > lbl_1_bss_210.unk88[lbl_1_bss_2F4[i ^ 1].unk54]) {
                        lbl_1_bss_210.unk90 = Center.y;
                    }
                    if (player->unk6E >= lbl_1_bss_210.unk88[player->unk54] - 1) {
                        player->unk20 = 17;
                    } else {
                        player->unk20++;
                    }
                }
                break;
            case 16:
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.unk80[player->unk54] + 36];
                speed = 25.0f;
                done = fn_1_2DA0(&player->pos.x, speed, player->unk60, mdl->pos.x + ofs[player->unk6E % 2]);
                player->pos.y += player->velY;
                player->velY += player->gravity;
                if (player->pos.y >= player->unk64 + jumpH) {
                    player->pos.y = player->unk64 + jumpH;
                    player->velY = 0.0f;
                    player->gravity = 0.0f;
                } else {
                    done++;
                }
                if (lbl_1_bss_210.unk88[player->unk54] > lbl_1_bss_210.unk88[lbl_1_bss_2F4[i ^ 1].unk54]) {
                    done += fn_1_2DA0(&Center.y, speed, lbl_1_bss_210.unk90, player->unk64 + jumpH);
                }
                if (done == 0) {
                    M662_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk28 = 0;
                    player->unk6E++;
                    player->unk20 = 14;
                }
                break;
            case 17:
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.unk80[player->unk54] + 36];
                speed = 25.0f;
                done = fn_1_2DA0(&player->pos.x, speed, player->unk60, mdl->pos.x);
                player->pos.y += player->velY;
                player->velY += player->gravity;
                if (player->pos.y >= player->unk64 + jumpH) {
                    player->pos.y = player->unk64 + jumpH;
                    player->velY = 0.0f;
                    player->gravity = 0.0f;
                } else {
                    done++;
                }
                if (lbl_1_bss_210.unk88[player->unk54] > lbl_1_bss_210.unk88[lbl_1_bss_2F4[i ^ 1].unk54]) {
                    done += fn_1_2DA0(&Center.y, speed, lbl_1_bss_210.unk90, player->unk64 + jumpH);
                }
                if (done == 0) {
                    M662_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk20++;
                }
                break;
            case 18:
                if (lbl_1_bss_3F4[i].time >= 0.0f && lbl_1_bss_3F4[i].endF != 0) {
                    M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk20++;
                }
                break;
            case 19:
                break;
        }
    }
}

M662_ARC lbl_1_data_150[17] = {
    { 30.0f, { -300.0f, 0.0f, -900.0f }, -90.0f, 90.0f, 150.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 150.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 150.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, -90.0f, 90.0f, 150.0f },
    { 30.0f, { -300.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 150.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, -90.0f, 90.0f, 150.0f },
    { 30.0f, { -300.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 150.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 150.0f },
    { 30.0f, { -150.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 300.0f },
    { 30.0f, { -150.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 300.0f },
    { 30.0f, { 150.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 300.0f },
    { 30.0f, { 150.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 300.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 450.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 450.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 450.0f },
    { 30.0f, { 150.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 300.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 150.0f },
};

M662_LINE lbl_1_data_32C[10] = {
    { 30.0f, { -450.0f, 0.0f, 0.0f }, { -500.0f, 0.0f, -900.0f } },
    { 30.0f, { -150.0f, 0.0f, 0.0f }, { -500.0f, 0.0f, -900.0f } },
    { 30.0f, { 150.0f, 0.0f, 0.0f }, { 500.0f, 0.0f, -900.0f } },
    { 30.0f, { 450.0f, 0.0f, 0.0f }, { 500.0f, 0.0f, -900.0f } },
    { 30.0f, { -500.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -900.0f } },
    { 30.0f, { 500.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { -450.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { -150.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { 450.0f, 0.0f, -900.0f } },
};

s16 fn_1_795C(M662_EYE *eye)
{
    M662_ARC *arc;
    M662_LINE *line;
    M662_MODEL *mdl;
    s16 done;
    s16 result;

    result = 0;
    done = 0;
    mdl = &lbl_1_bss_4B4[eye->mdlB];
    if (eye->path != -1) {
        switch (eye->type) {
            case 0:
                arc = &lbl_1_data_150[eye->path];
                mdl->pos.x = arc->center.x + arc->radius * sin(M_PI * eye->angle / 180.0);
                mdl->pos.z = arc->center.z + 100.0 * cos(M_PI * eye->angle / 180.0);
                done = fn_1_2DA0(&eye->angle, arc->speed, arc->angleStart, arc->angleEnd);
                if (done == 0) {
                    result = 1;
                }
                break;
            case 1:
                line = &lbl_1_data_32C[eye->path];
                done = fn_1_2DA0(&mdl->pos.x, line->speed, line->start.x, line->end.x);
                done += fn_1_2DA0(&mdl->pos.z, line->speed, line->start.z, line->end.z);
                if (done == 0) {
                    result = 1;
                }
                break;
        }
    } else {
        result = 1;
    }
    return result;
}

s16 fn_1_7AF8(void)
{
    s16 result;
    s16 count;
    s16 seF;
    s16 i;
    M662_EYE *eye;

    result = 0;
    count = 0;
    seF = 0;
    for (i = 0; i < 4; i++) {
        eye = &lbl_1_bss_D0[i];
        switch (eye->mode) {
            case 0:
                eye->path = eye->route[lbl_1_bss_210.unk7E].path;
                eye->type = eye->route[lbl_1_bss_210.unk7E].type;
                if (eye->type == 0) {
                    eye->angle = lbl_1_data_150[eye->path].angleStart;
                }
                if (eye->path != -1) {
                    seF = 1;
                }
                eye->mode++;
            case 1:
                count += fn_1_795C(eye);
                break;
        }
    }
    if (seF) {
        fn_1_5008(1, 5, NULL);
    }
    if (count >= 4) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_D0[i].mode = 0;
        }
        if (++lbl_1_bss_210.unk7E >= 12) {
            result = 1;
        }
    }
    return result;
}

s16 fn_1_8754(void);

void fn_1_7DE8(void)
{
    s16 order[4];
    float ofsZ;
    M662_EYE *eye;
    s16 i;
    s16 j;
    s16 tmp;
    s16 done;

    done = 0;
    switch (lbl_1_bss_210.unk76) {
        case 0:
            break;
        case 1:
            done = fn_1_7AF8();
            if (done) {
                for (i = 0; i < 4; i++) {
                    eye = &lbl_1_bss_D0[i];
                    Hu3DModelAttrReset(lbl_1_bss_4B4[eye->mdlB].mdlId, HU3D_MOTATTR_LOOP);
                }
                for (i = 32; i <= 35; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_210.unk80[i] = i;
                }
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 4; j++) {
                        if (lbl_1_bss_4B4[lbl_1_bss_210.unk80[i] + 36].pos.x < lbl_1_bss_4B4[lbl_1_bss_210.unk80[j] + 36].pos.x) {
                            tmp = lbl_1_bss_210.unk80[i];
                            lbl_1_bss_210.unk80[i] = lbl_1_bss_210.unk80[j];
                            lbl_1_bss_210.unk80[j] = tmp;
                        }
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_210.unk80[i] == 0) {
                        lbl_1_bss_210.unk88[i] = 6;
                    }
                    if (lbl_1_bss_210.unk80[i] == 1) {
                        lbl_1_bss_210.unk88[i] = 5;
                    }
                    if (lbl_1_bss_210.unk80[i] == 2) {
                        lbl_1_bss_210.unk88[i] = 4;
                    }
                    if (lbl_1_bss_210.unk80[i] == 3) {
                        lbl_1_bss_210.unk88[i] = 3;
                    }
                }
                lbl_1_bss_2F4[0].unk20 = 1;
                lbl_1_bss_210.unk76++;
            }
            break;
        case 2:
            fn_1_8754();
            break;
    }
    for (i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_4B4[order[i] + 36].pos.z > lbl_1_bss_4B4[order[j] + 36].pos.z) {
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
    for (i = 0, ofsZ = 0.0f; i < 4; i++, ofsZ -= 5.0f) {
        eye = &lbl_1_bss_D0[order[i]];
        eye->ofsZ = ofsZ;
    }
    for (i = 0; i < 4; i++) {
        eye = &lbl_1_bss_D0[i];
        if (lbl_1_bss_210.unk76 == 2) {
            if (eye->timer-- < 0) {
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[eye->mdlA].mdlId, 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_4B4[eye->mdlA].mdlId, 0.0f);
                fn_1_5008(2, 6, &lbl_1_bss_4B4[eye->mdlB].pos);
                eye->timer = frandmod(250) + 50;
            }
        }
        Hu3DModelPosSet(lbl_1_bss_4B4[eye->mdlB].mdlId, lbl_1_bss_4B4[eye->mdlB].pos.x, lbl_1_bss_4B4[eye->mdlB].pos.y, eye->ofsZ + lbl_1_bss_4B4[eye->mdlB].pos.z);
        Hu3DModelRotSet(lbl_1_bss_4B4[eye->mdlB].mdlId, lbl_1_bss_4B4[eye->mdlB].rot.x, lbl_1_bss_4B4[eye->mdlB].rot.y, lbl_1_bss_4B4[eye->mdlB].rot.z);
        Hu3DModelObjPosGet(lbl_1_bss_4B4[eye->mdlB].mdlId, eye->objName, &lbl_1_bss_4B4[eye->mdlA].pos);
    }
}

s16 fn_1_8754(void)
{
    s16 result;
    s16 i;
    M662_MODEL *mdl;

    result = 1;
    for (i = 40; i <= 45; i++) {
        mdl = &lbl_1_bss_4B4[i];
        switch (mdl->unk02) {
            case 0:
                if (mdl->unk04-- < 0) {
                    Hu3DModelAttrReset(mdl->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(mdl->mdlId, 1.0f);
                    mdl->unk02++;
                }
                result = 0;
                break;
            case 1:
                if ((mdl->pos.y -= 2.0f) < -300.0f) {
                    Hu3DMotionSpeedSet(mdl->mdlId, 0.0f);
                    mdl->unk02++;
                }
                result = 0;
                break;
            case 2:
                break;
        }
    }
    return result;
}

void fn_1_887C(void)
{
    M662_PLAYER *player;
    M662_BALL *ball;
    M662_MODEL *mdl;
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2F4[i];
    }
    for (i = 0; i < 13; i++) {
        if (Hu3DMotionEndCheck(lbl_1_bss_4B4[i + 19].mdlId)) {
            ball = &lbl_1_bss_0[i];
            for (j = 0; j < 4; j++) {
                mdl = &lbl_1_bss_4B4[j + 36];
                if (!Hu3DMotionEndCheck(mdl->mdlId)) {
                    if ((ball->pos.x + ball->radius >= 50.0f + mdl->pos.x && ball->pos.x - ball->radius <= 50.0f + mdl->pos.x)
                        || (ball->pos.x + ball->radius >= mdl->pos.x - 50.0f && ball->pos.x - ball->radius <= mdl->pos.x - 50.0f)
                        || (ball->pos.x + ball->radius <= 50.0f + mdl->pos.x && ball->pos.x + ball->radius >= mdl->pos.x - 50.0f)
                        || (ball->pos.x - ball->radius <= 50.0f + mdl->pos.x && ball->pos.x - ball->radius >= mdl->pos.x - 50.0f)) {
                        Hu3DMotionTimeSet(lbl_1_bss_4B4[i + 19].mdlId, 0.0f);
                        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i + 19].mdlId, 1.0f);
                    }
                }
            }
        }
    }
}

void fn_1_8C08(void);
void fn_1_90AC(void);
void fn_1_9910(void);
void fn_1_AC88(void);

s32 fn_1_8B34(void)
{
    lbl_1_bss_2F4[0].unk54 = -1;
    lbl_1_bss_2F4[1].unk54 = -1;
    fn_1_3C4();
    fn_1_808();
    fn_1_8C08();
    fn_1_90AC();
    fn_1_9910();
    fn_1_AC88();
    return 0;
}

s16 fn_1_8B8C(void)
{
    s16 result;

    result = 0;
    result = fn_1_9C1C();
    fn_1_984();
    fn_1_5884();
    fn_1_2670();
    return result;
}

s16 fn_1_8BCC(void)
{
    s16 result;

    result = 0;
    fn_1_9C1C();
    fn_1_984();
    fn_1_5884();
    fn_1_2670();
    return result;
}

s32 lbl_1_data_448[40] = {
    0x790000, 0x790001, 0x790002, 0x790003, 0x790004, 0x790005, 0x790006, 0x790007, 0x790008, 0x790009,
    0x79000A, 0x79000B, 0x79000C, 0x79000D, 0x79000E, 0x79000F, 0x790010, 0x790011, 0x790012, 0x790013,
    0x790014, 0x790015, 0x790016, 0x790017, 0x790018, 0x790019, 0x79001A, 0x79001B, 0x79001C, 0x79001D,
    0x79001E, 0x79001E, 0x79001E, 0x79001E, 0x79001F, 0x790020, 0x790021, 0x790022, 0x790023, 0x790024,
};

char lbl_1_data_4E8[4][0x20] = { "eye_A_dodai", "eye_B_dodai", "eye_C_dodai", "eye_D_dodai" };

void fn_1_8C08(void)
{
    M662_BALL balls[13] = {
        { { -491.0f, 0.0f, -783.0f }, 50.0f },
        { { -402.0f, 0.0f, -789.0f }, 15.0f },
        { { -327.0f, 0.0f, -726.0f }, 60.0f },
        { { -240.0f, 0.0f, -783.0f }, 40.0f },
        { { -193.0f, 0.0f, -850.0f }, 10.0f },
        { { -113.0f, 0.0f, -728.0f }, 60.0f },
        { { -20.0f, 0.0f, -789.0f }, 35.0f },
        { { 65.0f, 0.0f, -783.0f }, 35.0f },
        { { 143.0f, 0.0f, -741.0f }, 60.0f },
        { { 239.0f, 0.0f, -789.0f }, 15.0f },
        { { 285.0f, 0.0f, -783.0f }, 45.0f },
        { { 362.0f, 0.0f, -758.0f }, 50.0f },
        { { 478.0f, 0.0f, -771.0f }, 50.0f },
    };
    s16 i;
    s16 j;

    for (i = 2, j = 0; i < 32; i++, j++) {
        lbl_1_bss_4B4[i].mdlId = Hu3DModelCreateData(lbl_1_data_448[j]);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        if (i != 16) {
            Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelCameraSet(lbl_1_bss_4B4[i].mdlId, 1);
        if (i == 2 || i == 12) {
            Hu3DModelShadowMapSet(lbl_1_bss_4B4[i].mdlId);
        }
        Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 0);
        if (i == 14 || i == 15 || i == 17) {
            Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 1);
        }
        if (i == 13 || i == 11 || i == 16) {
            Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 2);
        }
        Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        if (i == 16) {
            Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        }
        if (i >= 19 && i <= 31) {
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 1.0f);
            Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 24.9f);
        }
        if (i == 11 || i == 18) {
            Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 1.0f);
        }
        lbl_1_bss_4B4[i].pos.x = 0.0f;
        lbl_1_bss_4B4[i].pos.y = 0.0f;
        lbl_1_bss_4B4[i].pos.z = 0.0f;
        lbl_1_bss_4B4[i].rot.x = 0.0f;
        lbl_1_bss_4B4[i].rot.y = 0.0f;
        lbl_1_bss_4B4[i].rot.z = 0.0f;
    }
    for (i = 0; i < 13; i++) {
        lbl_1_bss_0[i] = balls[i];
    }
}

void fn_1_90AC(void)
{
    s16 order[4] = { 0, 1, 2, 3 };
    HuVecF pos[4] = { { -450.0f, 0.0f, -900.0f }, { -150.0f, 0.0f, -900.0f }, { 150.0f, 0.0f, -900.0f }, { 450.0f, 0.0f, -900.0f } };
    s16 routeTbl[5][4][4] = {
        { { 12, 10, 7, -1 }, { 14, 15, 16, -1 }, { -1, -1, -1, -1 }, { -1, -1, -1, -1 } },
        { { 0, 1, 2, 3 }, { 4, 4, 5, 5 }, { 6, 7, 8, 9 }, { -1, -1, -1, -1 } },
        { { 0, -1, -1, 1 }, { 3, 3, 2, 2 }, { 5, -1, -1, 4 }, { -1, -1, -1, -1 } },
        { { 8, 10, 9, 11 }, { 7, -1, -1, 6 }, { -1, 1, 0, -1 }, { -1, -1, -1, -1 } },
        { { 8, -1, 9, -1 }, { 2, 3, -1, -1 }, { 10, -1, -1, 11 }, { 13, 2, 12, 3 } },
    };
    s16 i;
    s16 j;
    s16 k;
    s16 n;
    s16 swapF;
    s16 a;
    s16 b;
    s16 tmp;

    for (i = 32, j = 30; i <= 39; i++, j++) {
        lbl_1_bss_4B4[i].mdlId = Hu3DModelCreateData(lbl_1_data_448[j]);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_4B4[i].mdlId, 1);
        Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 1);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        if (i >= 32 && i <= 35) {
            Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        }
        lbl_1_bss_4B4[i].pos.x = 0.0f;
        lbl_1_bss_4B4[i].pos.y = 0.0f;
        lbl_1_bss_4B4[i].pos.z = 0.0f;
        lbl_1_bss_4B4[i].rot.x = 0.0f;
        lbl_1_bss_4B4[i].rot.y = 0.0f;
        lbl_1_bss_4B4[i].rot.z = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_D0[i].mdlA = i + 32;
        lbl_1_bss_D0[i].mdlB = i + 36;
        lbl_1_bss_D0[i].objName = lbl_1_data_4E8[i];
        lbl_1_bss_D0[i].timer = 0;
        lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlA].pos = pos[i];
        lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlB].pos = pos[i];
        &lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlA];
        &lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlB];
    }
    i = frandmod(2);
    lbl_1_bss_210.unk78[i] = frandmod(2);
    lbl_1_bss_210.unk78[i ^ 1] = frandmod(3) + 2;
    do {
        i = 0;
        j = frandmod(5);
        if (lbl_1_bss_210.unk78[0] == j) {
            i = 1;
        }
        if (lbl_1_bss_210.unk78[1] == j) {
            i = 1;
        }
    } while (i != 0);
    lbl_1_bss_210.unk7C = j;
    for (n = 0, k = 0; n < 3; n++) {
        for (j = 0; j < 4; j++, k++) {
            for (i = 0; i < 4; i++) {
                lbl_1_bss_D0[order[i]].route[k].path = routeTbl[lbl_1_bss_210.unk78[n]][j][i];
                if (lbl_1_bss_210.unk78[n] == 1) {
                    lbl_1_bss_D0[order[i]].route[k].type = 1;
                } else {
                    lbl_1_bss_D0[order[i]].route[k].type = 0;
                }
            }
            if ((lbl_1_bss_210.unk78[n] == 0 && j == 0) || (lbl_1_bss_210.unk78[n] == 1 && j == 1)) {
                for (swapF = 0; swapF < 1000; swapF++) {
                    tmp = frandmod(4);
                    a = frandmod(4);
                    b = order[tmp];
                    order[tmp] = order[a];
                    order[a] = b;
                }
            } else if ((lbl_1_bss_210.unk78[n] == 2 || lbl_1_bss_210.unk78[n] == 3) && j == 2) {
                tmp = order[0];
                order[0] = order[3];
                order[3] = tmp;
                tmp = order[1];
                order[1] = order[2];
                order[2] = tmp;
            } else if (lbl_1_bss_210.unk78[n] == 4 && j == 3) {
                tmp = order[2];
                order[2] = order[3];
                order[3] = tmp;
            }
        }
    }
}

void fn_1_9910(void)
{
    float pos[6][2] = { { 525.0f, 175.0f }, { 175.0f, -175.0f }, { -175.0f, -525.0f }, { 525.0f, 175.0f }, { 175.0f, -175.0f }, { -175.0f, -525.0f } };
    float x;
    s16 i;
    s16 j;
    s16 k;

    for (i = 40, j = 38, k = 0; i <= 45; i++, k++) {
        if (i >= 43) {
            j = 39;
        }
        lbl_1_bss_4B4[i].mdlId = Hu3DModelCreateData(lbl_1_data_448[j]);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_4B4[i].mdlId, 1);
        Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 0);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        x = pos[k][1] + fn_1_3C74(350.0f);
        lbl_1_bss_4B4[i].pos.x = x;
        lbl_1_bss_4B4[i].pos.y = 750.0f;
        lbl_1_bss_4B4[i].pos.z = -930.0f;
        lbl_1_bss_4B4[i].rot.x = 0.0f;
        lbl_1_bss_4B4[i].rot.y = 0.0f;
        lbl_1_bss_4B4[i].rot.z = 0.0f;
        lbl_1_bss_4B4[i].unk04 = frandmod(90);
    }
}

s16 fn_1_A170(void);

s16 fn_1_9C1C(void)
{
    s16 result;
    s16 done;
    float speed;

    result = 0;
    done = 0;
    switch (lbl_1_bss_210.unk08) {
        case 0:
            fn_1_4EAC();
            if (lbl_1_bss_210.unk0C == 60) {
                fn_1_5008(0, 5, NULL);
            }
            if (lbl_1_bss_210.unk0C++ > 120) {
                lbl_1_bss_210.unk0C = 0;
                lbl_1_bss_210.unk08++;
            }
            break;
        case 1:
            speed = 120.0f;
            done = fn_1_2DA0(&Center.y, speed, 1573.0f, 214.0f);
            if (done == 0) {
                lbl_1_bss_3F4[0].no = 1;
                lbl_1_bss_3F4[0].speed = 1.0f;
                lbl_1_bss_3F4[0].time = 0.0f;
                lbl_1_bss_3F4[0].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_3F4[0].attrReset = 0;
                lbl_1_bss_3F4[1].no = 1;
                lbl_1_bss_3F4[1].speed = 1.0f;
                lbl_1_bss_3F4[1].time = 0.0f;
                lbl_1_bss_3F4[1].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_3F4[1].attrReset = 0;
                lbl_1_bss_2F4[0].unk60 = lbl_1_bss_2F4[0].pos.x;
                lbl_1_bss_2F4[1].unk60 = lbl_1_bss_2F4[1].pos.x;
                lbl_1_bss_2F4[0].unk68 = lbl_1_bss_2F4[0].pos.z;
                lbl_1_bss_2F4[1].unk68 = lbl_1_bss_2F4[1].pos.z;
                lbl_1_bss_210.unk08++;
            }
            break;
        case 2:
            speed = 90.0f;
            done = fn_1_2DA0(&lbl_1_bss_2F4[0].pos.x, speed, lbl_1_bss_2F4[0].unk60, -150.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[1].pos.x, speed, lbl_1_bss_2F4[1].unk60, 150.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[0].pos.z, speed, lbl_1_bss_2F4[0].unk68, 0.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[1].pos.z, speed, lbl_1_bss_2F4[1].unk68, 0.0f);
            if (done == 0) {
                lbl_1_bss_210.unk08++;
            }
            break;
        case 3:
            speed = 20.0f;
            done = fn_1_2DA0(&lbl_1_bss_2F4[0].rot.y, speed, 135.0f, 0.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[1].rot.y, speed, -135.0f, 0.0f);
            if (done == 0) {
                M662_MOTSET(0, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                M662_MOTSET(1, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                lbl_1_bss_210.unk08++;
            }
            break;
        case 4:
            if (lbl_1_bss_210.unk0C++ > 1) {
                lbl_1_bss_210.unk0C = 0;
                lbl_1_bss_210.unk08++;
            }
            break;
        case 5:
            result = 1;
            break;
    }
    if (lbl_1_bss_210.unk08 >= 2) {
        result *= fn_1_A170();
    }
    return result;
}

s16 fn_1_A170(void)
{
    s16 result;
    s16 mdlNo;

    result = 0;
    if (lbl_1_bss_210.unk0A <= 3) {
        mdlNo = lbl_1_bss_210.unk0A + 32;
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[mdlNo].mdlId, 1.0f);
        if (lbl_1_bss_C60 == 0) {
            fn_1_5008(2, 6, &lbl_1_bss_4B4[lbl_1_bss_D0[lbl_1_bss_210.unk0A].mdlB].pos);
            lbl_1_bss_C60 = 1;
        }
        if (Hu3DMotionEndCheck(lbl_1_bss_4B4[mdlNo].mdlId)) {
            lbl_1_bss_C60 = 0;
            lbl_1_bss_210.unk0A++;
        }
    } else if (lbl_1_bss_210.unk0A <= 30) {
        if (lbl_1_bss_210.unk0A++ >= 30) {
            for (mdlNo = 32; mdlNo <= 35; mdlNo++) {
                Hu3DMotionTimeSet(lbl_1_bss_4B4[mdlNo].mdlId, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[mdlNo].mdlId, 1.0f);
            }
            lbl_1_bss_210.unk0A = 31;
        }
    } else if (lbl_1_bss_210.unk0A == 31) {
        if (Hu3DMotionTimeGet(lbl_1_bss_4B4[32].mdlId) >= 5.0f) {
            for (mdlNo = 32; mdlNo <= 35; mdlNo++) {
                Hu3DModelAttrSet(lbl_1_bss_4B4[mdlNo].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(lbl_1_bss_4B4[mdlNo].mdlId, 5.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[mdlNo].mdlId, 0.0f);
            }
            lbl_1_bss_210.unk0A++;
        }
    } else {
        result = 1;
    }
    return result;
}

s32 fn_1_A430(void)
{
    s32 result;

    result = 0;
    fn_1_4EFC(1, 100);
    fn_1_984();
    fn_1_A7A4();
    fn_1_2670();
    return (s16)result;
}

s16 fn_1_A474(void)
{
    s16 result;

    result = 0;
    fn_1_984();
    result = fn_1_A7A4();
    fn_1_2670();
    return result;
}

s32 fn_1_A4B0(void)
{
    s16 i;

    switch (lbl_1_bss_210.unk10) {
        case 0:
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_2F4[i].unk1C >= 0) {
                    M662_MOTSET(i, 4, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                } else {
                    M662_MOTSET(i, 5, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                }
                fn_1_48E8(&lbl_1_bss_2F4[i], 5);
            }
            lbl_1_bss_210.unk10++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(lbl_1_bss_4B4[16].mdlId)) {
                Hu3DMotionTimeSet(lbl_1_bss_4B4[16].mdlId, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[16].mdlId, 1.0f);
                lbl_1_bss_210.unk10++;
            }
            break;
    }
    fn_1_984();
    fn_1_A7A4();
    fn_1_2670();
    return 0;
}

s32 fn_1_A758(void)
{
    fn_1_A7A4();
    fn_1_2670();
    return 0;
}

s32 fn_1_A780(void)
{
    fn_1_57A8();
    return 0;
}

s16 fn_1_A7A4(void)
{
    float speed = 0.0f;
    s16 result = 0;
    s16 done = 0;
    s16 seqTbl[6][2] = { { 0, 64 }, { 10, 64 }, { 40, 80 }, { 50, 48 }, { 60, 64 }, { -1, -1 } };
    float time;

    switch (lbl_1_bss_210.unk0E) {
        case 0:
            if (lbl_1_bss_210.unk14++ > 120) {
                lbl_1_bss_210.unk14 = 0;
                lbl_1_bss_210.unk90 = Center.y;
                lbl_1_bss_210.unk0E++;
            }
            break;
        case 1:
            speed = 60.0f;
            done = fn_1_2DA0(&Center.x, speed, 0.0f, lbl_1_bss_2F4[lbl_1_bss_210.unk74].pos.x);
            done += fn_1_2DA0(&Center.y, speed, lbl_1_bss_210.unk90, 200.0f + lbl_1_bss_2F4[lbl_1_bss_210.unk74].pos.y);
            done += fn_1_2DA0(&Center.z, speed, -446.0f, -326.0f);
            done += fn_1_2DA0(&CRot.x, speed, -15.2f, -15.2f);
            done += fn_1_2DA0(&CRot.y, speed, 0.0f, 0.0f);
            done += fn_1_2DA0(&CRot.z, speed, 0.0f, 0.0f);
            done += fn_1_2DA0(&CZoom, speed, 3317.7f, 2200.0f);
            if (done == 0) {
                lbl_1_bss_210.unk0E++;
            }
            break;
        case 2:
            Hu3DModelAttrReset(lbl_1_bss_4B4[16].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DMotionTimeSet(lbl_1_bss_4B4[16].mdlId, 0.0f);
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[16].mdlId, 1.0f);
            lbl_1_bss_4B4[16].pos.x = lbl_1_bss_2F4[lbl_1_bss_210.unk74].pos.x;
            lbl_1_bss_4B4[16].pos.y = lbl_1_bss_2F4[lbl_1_bss_210.unk74].pos.y;
            lbl_1_bss_4B4[16].pos.z = -1650.0f;
            lbl_1_bss_210.unk14 = 0;
            lbl_1_bss_210.unk12 = 0;
            lbl_1_bss_210.unk0E++;
            break;
        case 3:
            time = Hu3DMotionTimeGet(lbl_1_bss_4B4[16].mdlId);
            if (lbl_1_bss_210.unk14 == seqTbl[lbl_1_bss_210.unk12][0]) {
                lbl_1_bss_210.sound[0].mid = seqTbl[lbl_1_bss_210.unk12][1];
                fn_1_5008(3, 7, NULL);
                lbl_1_bss_210.unk12++;
                if (seqTbl[lbl_1_bss_210.unk12][0] < 0) {
                    lbl_1_bss_210.unk12 = 0;
                }
            }
            if (lbl_1_bss_210.unk14++ > 104) {
                lbl_1_bss_210.unk14 = 0;
            }
            result = 1;
            break;
    }
    return result;
}

void fn_1_ADD8(M662_PLAYER *player);

void fn_1_AC88(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2F4[i].comF != 0) {
            lbl_1_bss_2F4[i].unk7C = frandmod(5);
        }
    }
    if (lbl_1_bss_2F4[0].unk7C == 0 && lbl_1_bss_2F4[1].unk7C == 0) {
        i = frandmod(2);
        lbl_1_bss_2F4[i].unk7C = frandmod(3) + 2;
    }
}

void fn_1_AD68(void)
{
    s16 i;
    M662_PLAYER *player;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2F4[i];
        if (player->comF != 0) {
            fn_1_ADD8(player);
        }
    }
}

void fn_1_ADD8(M662_PLAYER *player)
{
    s16 stk;

    switch (player->comMode) {
        case 0:
            if (player->unk20 == 4 && player->timer > 35) {
                if (player->unk7C > 0) {
                    if (player->unk54 == 3 || (player->no == 1 && lbl_1_bss_2F4[0].unk54 == 3)) {
                        stk = -60;
                    } else if (player->unk54 == 0 || (player->no == 1 && lbl_1_bss_2F4[0].unk54 == 0)) {
                        stk = 60;
                    } else {
                        stk = frandmod(100);
                        stk = (stk < 50) ? 60 : -60;
                    }
                    player->pad.stkX = stk;
                    player->comTimer = frandmod(30) + 30;
                    player->comMode++;
                    player->unk7C--;
                } else {
                    player->comTimer = frandmod(30) + 30;
                    player->comMode = 2;
                }
            }
            break;
        case 1:
            if (player->unk20 == 4) {
                if (player->comTimer-- < 0) {
                    player->comMode = 0;
                }
            }
            break;
        case 2:
            if (player->unk20 == 4) {
                if (player->comTimer-- < 0) {
                    player->comMode = 0;
                    player->pad.btnDown = PAD_BUTTON_A;
                }
            }
            break;
    }
}
/* @@END@@ */
