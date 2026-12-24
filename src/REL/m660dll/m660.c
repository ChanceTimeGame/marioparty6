#include "REL/m660dll/m660.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_2678;
M660_CAMERAWORK lbl_1_bss_2530;
M660_LIGHT lbl_1_bss_24F4;
M660_SHADOW lbl_1_bss_24A4;
M660_PARTICLE lbl_1_bss_2484;
M660_MODEL lbl_1_bss_60C[M660_MODEL_MAX];
M660_MOTION lbl_1_bss_544[2];
M660_PLAYER lbl_1_bss_2DC[2];
M660_GAME lbl_1_bss_1F4;
M660_ACTOR lbl_1_bss_1E8;
M660_BOMB lbl_1_bss_80[9];
M660_POINTLIGHT lbl_1_bss_38;
M660_WALL lbl_1_bss_0[M660_WALL_MAX];

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_118,
    fn_1_26C,
    fn_1_298,
    fn_1_2C4,
    fn_1_2F0,
    fn_1_31C,
    fn_1_348,
    fn_1_374,
    fn_1_3A0,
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
    lbl_1_bss_2678 = MgActorObjectSetup();
    omAddObjEx(lbl_1_bss_2678, 0x7FDA, 0, 0, -1, omOutView);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(2, 1000);
    MgSeqModeDelaySet(7, 1000);
}

void fn_1_118(s16 mode, s16 frameNo)
{
    memset(&lbl_1_bss_2530, 0, sizeof(lbl_1_bss_2530));
    memset(&lbl_1_bss_24F4, 0, sizeof(lbl_1_bss_24F4));
    memset(&lbl_1_bss_24A4, 0, sizeof(lbl_1_bss_24A4));
    memset(&lbl_1_bss_2484, 0, sizeof(lbl_1_bss_2484));
    memset(&lbl_1_bss_60C, 0, sizeof(lbl_1_bss_60C));
    memset(&lbl_1_bss_544, 0, sizeof(lbl_1_bss_544));
    memset(&lbl_1_bss_2DC, 0, sizeof(lbl_1_bss_2DC));
    memset(&lbl_1_bss_1F4, 0, sizeof(lbl_1_bss_1F4));
    memset(&lbl_1_bss_1E8, 0, sizeof(lbl_1_bss_1E8));
    memset(&lbl_1_bss_80, 0, sizeof(lbl_1_bss_80));
    memset(&lbl_1_bss_38, 0, sizeof(lbl_1_bss_38));
    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_1F4.time = GWMgTimeGet();
    fn_1_176C(0);
    fn_1_2090();
    Hu3DBGColorSet(0, 0, 0);
    fn_1_A3E4();
    fn_1_64D0();
    MgSeqModeNext();
}

void fn_1_26C(s16 mode, s16 frameNo)
{
    if (fn_1_A9B0()) {
        MgSeqModeNext();
    }
}

void fn_1_298(s16 mode, s16 frameNo)
{
    if (fn_1_A9F0()) {
        MgSeqModeNext();
    }
}

void fn_1_2C4(s16 mode, s16 frameNo)
{
    if (fn_1_6F58()) {
        MgSeqModeNext();
    }
}

void fn_1_2F0(s16 mode, s16 frameNo)
{
    if (fn_1_D29C()) {
        MgSeqModeNext();
    }
}

void fn_1_31C(s16 mode, s16 frameNo)
{
    if (fn_1_D2E8()) {
        MgSeqModeNext();
    }
}

void fn_1_348(s16 mode, s16 frameNo)
{
    if (fn_1_D328()) {
        MgSeqModeNext();
    }
}

void fn_1_374(s16 mode, s16 frameNo)
{
    if (fn_1_D57C()) {
        MgSeqModeNext();
    }
}

void fn_1_3A0(s16 mode, s16 frameNo)
{
    if (fn_1_D5A4()) {
        MgSeqModeNext();
    }
}

void fn_1_3CC(OMOBJ *obj)
{
}

void fn_1_3D0(void)
{
    s16 order[2] = { -1, -1 };
    HuVecF pos[2] = { { -150.0f, 10.0f, 0.0f }, { 150.0f, 10.0f, 0.0f } };
    HuVecF rot[2] = { { 0.0f, 180.0f, 0.0f }, { 0.0f, 180.0f, 0.0f } };
    s16 i;
    s16 grpNo;

    for (i = 0, grpNo = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if ((grpNo == 0 || grpNo == 1) && order[grpNo] == -1) {
            order[grpNo] = i;
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_2DC[i].playerNo = order[i];
        lbl_1_bss_2DC[i].no = i;
        lbl_1_bss_2DC[i].charNo = GwPlayerConf[order[i]].charNo;
        lbl_1_bss_2DC[i].padNo = GwPlayerConf[order[i]].padNo;
        lbl_1_bss_2DC[i].grpNo = GwPlayerConf[order[i]].grpNo;
        lbl_1_bss_2DC[i].comF = GwPlayerConf[order[i]].type;
        lbl_1_bss_2DC[i].comDif = GwPlayerConf[order[i]].comDif;
        lbl_1_bss_2DC[i].pos = pos[i];
        lbl_1_bss_2DC[i].rot = rot[i];
        lbl_1_bss_2DC[i].unk1C = -1;
    }
}

void fn_1_71C(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2DC[i].comF != 0 || lbl_1_bss_2DC[i].unk1B != 0) {
            memset(&lbl_1_bss_2DC[i], 0, sizeof(M660_PAD));
        } else {
            lbl_1_bss_2DC[i].pad.btn = HuPadBtn[lbl_1_bss_2DC[i].padNo];
            lbl_1_bss_2DC[i].pad.btnDown = HuPadBtnDown[lbl_1_bss_2DC[i].padNo];
            lbl_1_bss_2DC[i].pad.btnRep = HuPadBtnRep[lbl_1_bss_2DC[i].padNo];
            lbl_1_bss_2DC[i].pad.stkX = (HuPadStkX[lbl_1_bss_2DC[i].padNo] > 0) ? HuPadStkX[lbl_1_bss_2DC[i].padNo]
                : ((HuPadStkX[lbl_1_bss_2DC[i].padNo] * -1 < 10) ? 0 : HuPadStkX[lbl_1_bss_2DC[i].padNo]);
            lbl_1_bss_2DC[i].pad.stkY = (s8)HuPadStkY[lbl_1_bss_2DC[i].padNo];
            lbl_1_bss_2DC[i].pad.subStkX = (s8)HuPadSubStkX[lbl_1_bss_2DC[i].padNo];
            lbl_1_bss_2DC[i].pad.subStkY = (s8)HuPadSubStkY[lbl_1_bss_2DC[i].padNo];
            lbl_1_bss_2DC[i].pad.trigL = HuPadTrigL[lbl_1_bss_2DC[i].padNo];
            lbl_1_bss_2DC[i].pad.trigR = HuPadTrigR[lbl_1_bss_2DC[i].padNo];
            lbl_1_bss_2DC[i].pad.dStk = HuPadDStk[lbl_1_bss_2DC[i].padNo];
            lbl_1_bss_2DC[i].pad.dStkRep = HuPadDStkRep[lbl_1_bss_2DC[i].padNo];
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1F4.pad[i].btn = HuPadBtn[i];
        lbl_1_bss_1F4.pad[i].btnDown = HuPadBtnDown[i];
        lbl_1_bss_1F4.pad[i].btnRep = HuPadBtnRep[i];
        lbl_1_bss_1F4.pad[i].stkX = (s8)HuPadStkX[i];
        lbl_1_bss_1F4.pad[i].stkY = (s8)HuPadStkY[i];
        lbl_1_bss_1F4.pad[i].subStkX = (s8)HuPadSubStkX[i];
        lbl_1_bss_1F4.pad[i].subStkY = (s8)HuPadSubStkY[i];
        lbl_1_bss_1F4.pad[i].trigL = HuPadTrigL[i];
        lbl_1_bss_1F4.pad[i].trigR = HuPadTrigR[i];
        lbl_1_bss_1F4.pad[i].dStk = HuPadDStk[i];
        lbl_1_bss_1F4.pad[i].dStkRep = HuPadDStkRep[i];
    }
}

void fn_1_CDC(void)
{
    s32 i;

    for (i = 2; i < M660_MODEL_MAX; i++) {
        Hu3DModelPosSet(lbl_1_bss_60C[i].mdlId, lbl_1_bss_60C[i].pos.x, lbl_1_bss_60C[i].pos.y, lbl_1_bss_60C[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_60C[i].mdlId, lbl_1_bss_60C[i].rot.x, lbl_1_bss_60C[i].rot.y, lbl_1_bss_60C[i].rot.z);
    }
    for (i = 0; i <= 1; i++) {
        if (lbl_1_bss_2DC[i].unk58 == 0 || lbl_1_bss_2DC[i].unk58 == 2) {
            Hu3DModelPosSet(lbl_1_bss_60C[i].mdlId, lbl_1_bss_2DC[i].pos.x, lbl_1_bss_2DC[i].pos.y, lbl_1_bss_2DC[i].pos.z);
            Hu3DModelRotSet(lbl_1_bss_60C[i].mdlId, lbl_1_bss_2DC[i].rot.x, lbl_1_bss_2DC[i].rot.y, lbl_1_bss_2DC[i].rot.z);
        }
    }
}

void fn_1_EB8(void)
{
    u32 motFile[7] = { DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x02), DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x07),
        DATANUM(DATA_mariomot, 0x17), DATANUM(DATA_mariomot, 0x18), DATANUM(DATA_mariomot, 0x22) };
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            lbl_1_bss_544[i].motId[j] = CharMotionCreate(lbl_1_bss_2DC[i].charNo, motFile[j]);
        }
    }
}

void fn_1_FA8(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_544[i].no != lbl_1_bss_544[i].curNo) {
            Hu3DMotionSet(lbl_1_bss_60C[i].mdlId, lbl_1_bss_544[i].motId[lbl_1_bss_544[i].no]);
            lbl_1_bss_544[i].curNo = lbl_1_bss_544[i].no;
            lbl_1_bss_544[i].maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_60C[i].mdlId);
        }
        if (lbl_1_bss_544[i].speed != lbl_1_bss_544[i].curSpeed) {
            Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, lbl_1_bss_544[i].speed);
            lbl_1_bss_544[i].curSpeed = lbl_1_bss_544[i].speed;
        }
        if (lbl_1_bss_544[i].attr != lbl_1_bss_544[i].curAttr) {
            Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, lbl_1_bss_544[i].attr);
            lbl_1_bss_544[i].curAttr = lbl_1_bss_544[i].attr;
        }
        if (lbl_1_bss_544[i].attrReset != 0) {
            Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, lbl_1_bss_544[i].attrReset);
            lbl_1_bss_544[i].attrReset = ~lbl_1_bss_544[i].attrReset;
            lbl_1_bss_544[i].curAttr = lbl_1_bss_544[i].attr = lbl_1_bss_544[i].attr & lbl_1_bss_544[i].attrReset;
            lbl_1_bss_544[i].attrReset = 0;
        }
        if (lbl_1_bss_544[i].time != lbl_1_bss_544[i].curTime) {
            Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, lbl_1_bss_544[i].time);
        }
        switch (lbl_1_bss_544[i].shiftMode) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_60C[i].mdlId, lbl_1_bss_544[i].motId[lbl_1_bss_544[i].shiftNo], lbl_1_bss_544[i].shiftStart,
                    lbl_1_bss_544[i].shiftEnd, lbl_1_bss_544[i].shiftAttr);
                lbl_1_bss_544[i].shiftMaxTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_60C[i].mdlId);
                lbl_1_bss_544[i].shiftMode = 2;
                break;
            case 2:
                lbl_1_bss_544[i].shiftTime = Hu3DMotionShiftTimeGet(lbl_1_bss_60C[i].mdlId);
                if (!(lbl_1_bss_544[i].shiftAttr & HU3D_MOTATTR_LOOP) && lbl_1_bss_544[i].shiftTime >= lbl_1_bss_544[i].shiftEnd - 1.0f) {
                    lbl_1_bss_544[i].shiftMode = 3;
                }
                break;
            case 3:
                lbl_1_bss_544[i].shiftMode = 0;
                break;
        }
        lbl_1_bss_544[i].time = Hu3DMotionTimeGet(lbl_1_bss_60C[i].mdlId);
        lbl_1_bss_544[i].curTime = lbl_1_bss_544[i].time;
        lbl_1_bss_544[i].endF = Hu3DMotionEndCheck(lbl_1_bss_60C[i].mdlId);
        if (lbl_1_bss_544[i].endF != 0 && lbl_1_bss_544[i].nextF != 0) {
            lbl_1_bss_544[i].endF = 0;
            lbl_1_bss_544[i].nextF = 0;
            lbl_1_bss_544[i].no = lbl_1_bss_544[i].nextNo;
            lbl_1_bss_544[i].time = lbl_1_bss_544[i].nextTime;
            lbl_1_bss_544[i].attr = lbl_1_bss_544[i].nextAttr;
            lbl_1_bss_544[i].attrReset = lbl_1_bss_544[i].nextAttrReset;
        }
    }
}

void fn_1_176C(s16 no)
{
    M660_CAMERAINIT camInit[4] = {
        { { 0.0f, 101.0f, 61.0f }, { -78.0f, 0.0f, 0.0f }, 1039.1f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 50.21f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    };
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

    lbl_1_bss_2530.cam[no].no = no;
    lbl_1_bss_2530.cam[no].center.x = camInit[no].center.x;
    lbl_1_bss_2530.cam[no].center.y = camInit[no].center.y;
    lbl_1_bss_2530.cam[no].center.z = camInit[no].center.z;
    lbl_1_bss_2530.cam[no].rot.x = camInit[no].rot.x;
    lbl_1_bss_2530.cam[no].rot.y = camInit[no].rot.y;
    lbl_1_bss_2530.cam[no].rot.z = camInit[no].rot.z;
    lbl_1_bss_2530.cam[no].zoom = camInit[no].zoom;
    lbl_1_bss_2530.cam[no].aspect = camInit[no].aspect;
    lbl_1_bss_2530.cam[no].vpX = camInit[no].vpX;
    lbl_1_bss_2530.cam[no].vpY = camInit[no].vpY;
    lbl_1_bss_2530.cam[no].vpW = camInit[no].vpW;
    lbl_1_bss_2530.cam[no].vpH = camInit[no].vpH;
    lbl_1_bss_2530.cam[no].fov = camInit[no].fov;
    Hu3DCameraCreate(camBit[no]);
    Hu3DCameraViewportSet(camBit[no], lbl_1_bss_2530.cam[no].vpX, lbl_1_bss_2530.cam[no].vpY, lbl_1_bss_2530.cam[no].vpW, lbl_1_bss_2530.cam[no].vpH, 0.0f,
        1.0f);
    Hu3DCameraPerspectiveSet(camBit[no], lbl_1_bss_2530.cam[no].fov, 20.0f, 40000.0f, lbl_1_bss_2530.cam[no].aspect);
    Center.x = camInit[no].center.x;
    Center.y = camInit[no].center.y;
    Center.z = camInit[no].center.z;
    CRot.x = camInit[no].rot.x;
    CRot.y = camInit[no].rot.y;
    CRot.z = camInit[no].rot.z;
    CZoom = camInit[no].zoom;
    fn_1_1C1C(no);
}

void fn_1_1C1C(s16 no)
{
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };
}

void fn_1_1C50(void)
{
    Hu3DLighInit();
    lbl_1_bss_24F4.pos.x = 0.0f;
    lbl_1_bss_24F4.pos.y = 0.0f;
    lbl_1_bss_24F4.pos.z = 0.0f;
    lbl_1_bss_24F4.target.x = 0.0f;
    lbl_1_bss_24F4.target.y = 0.0f;
    lbl_1_bss_24F4.target.z = 0.0f;
    lbl_1_bss_24F4.rot.x = -70.0f;
    lbl_1_bss_24F4.rot.y = 0.0f;
    lbl_1_bss_24F4.rot.z = 0.0f;
    lbl_1_bss_24F4.dist = 1000.0f;
    lbl_1_bss_24F4.color.r = 255;
    lbl_1_bss_24F4.color.g = 255;
    lbl_1_bss_24F4.color.b = 255;
    lbl_1_bss_24F4.color.a = 255;
    PSVECSubtract(&lbl_1_bss_24F4.target, &lbl_1_bss_24F4.pos, &lbl_1_bss_24F4.dir);
    lbl_1_bss_24F4.id = Hu3DGLightCreateV(&lbl_1_bss_24F4.pos, &lbl_1_bss_24F4.dir, &lbl_1_bss_24F4.color);
    fn_1_1E24();
    Hu3DGLightStaticSet(lbl_1_bss_24F4.id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_24F4.id);
}

void fn_1_1E24(void)
{
    lbl_1_bss_24F4.pos.x = lbl_1_bss_24F4.target.x
        + (lbl_1_bss_24F4.dist * (cos((M_PI * lbl_1_bss_24F4.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_24F4.rot.y) / 180.0)));
    lbl_1_bss_24F4.pos.y = lbl_1_bss_24F4.target.y + (lbl_1_bss_24F4.dist * -sin((M_PI * lbl_1_bss_24F4.rot.x) / 180.0));
    lbl_1_bss_24F4.pos.z = lbl_1_bss_24F4.target.z
        + (lbl_1_bss_24F4.dist * (cos((M_PI * lbl_1_bss_24F4.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_24F4.rot.y) / 180.0)));
    PSVECSubtract(&lbl_1_bss_24F4.target, &lbl_1_bss_24F4.pos, &lbl_1_bss_24F4.dir);
    PSVECNormalize(&lbl_1_bss_24F4.dir, &lbl_1_bss_24F4.dir);
    Hu3DGLightPosSetV(lbl_1_bss_24F4.id, &lbl_1_bss_24F4.pos, &lbl_1_bss_24F4.dir);
    Hu3DGLightColorSet(lbl_1_bss_24F4.id, lbl_1_bss_24F4.color.r, lbl_1_bss_24F4.color.g, lbl_1_bss_24F4.color.b, lbl_1_bss_24F4.color.a);
}

void fn_1_2090(void)
{
    Hu3DShadowCreate(5.0f, 16000.0f, 21000.0f);
    Hu3DShadowSizeSet(480);
    lbl_1_bss_24A4.rot.x = -90.0f;
    lbl_1_bss_24A4.rot.y = 0.0f;
    lbl_1_bss_24A4.rot.z = 0.0f;
    lbl_1_bss_24A4.target.x = 0.0f;
    lbl_1_bss_24A4.target.y = -100.0f;
    lbl_1_bss_24A4.target.z = 0.0f;
    lbl_1_bss_24A4.tpLvl = 0.2f;
    lbl_1_bss_24A4.dist = 21000.0f;
    fn_1_21A0();
}

void fn_1_21A0(void)
{
    lbl_1_bss_24A4.pos.x = lbl_1_bss_24A4.target.x
        + (lbl_1_bss_24A4.dist * (cos((M_PI * lbl_1_bss_24A4.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_24A4.rot.y) / 180.0)));
    lbl_1_bss_24A4.pos.y = lbl_1_bss_24A4.target.y + (lbl_1_bss_24A4.dist * -sin((M_PI * lbl_1_bss_24A4.rot.x) / 180.0));
    lbl_1_bss_24A4.pos.z = lbl_1_bss_24A4.target.z
        + (lbl_1_bss_24A4.dist * (cos((M_PI * lbl_1_bss_24A4.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_24A4.rot.y) / 180.0)));
    lbl_1_bss_24A4.up.x = sin((M_PI * lbl_1_bss_24A4.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_24A4.rot.y) / 180.0);
    lbl_1_bss_24A4.up.y = cos((M_PI * lbl_1_bss_24A4.rot.x) / 180.0);
    lbl_1_bss_24A4.up.z = sin((M_PI * lbl_1_bss_24A4.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_24A4.rot.y) / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_24A4.tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_24A4.pos, &lbl_1_bss_24A4.up, &lbl_1_bss_24A4.target);
}

void fn_1_24C4(void)
{
    s16 i;
    HuVecF pos;

    fontcolor = 15;
    for (i = 0; i < 2; i++) {
        pos.x = lbl_1_bss_2DC[i].pos.x;
        pos.y = lbl_1_bss_2DC[i].pos.y;
        pos.z = lbl_1_bss_2DC[i].pos.z;
        MgActorPosSetRaw(lbl_1_bss_1E8.player[i]->actor, &pos);
        lbl_1_bss_1E8.player[i]->actor->rotY = lbl_1_bss_2DC[i].rot.y;
        lbl_1_bss_60C[i].pos = lbl_1_bss_2DC[i].pos;
        lbl_1_bss_60C[i].rot = lbl_1_bss_2DC[i].rot;
    }
    fn_1_CDC();
    fn_1_FA8();
    fn_1_1C1C(0);
    fn_1_21A0();
}

void fn_1_2B34(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2DC[i].unk58 != 0) {
            if (lbl_1_bss_2DC[i].unk1B != 0) {
                MgPlayerPadSet(lbl_1_bss_1E8.player[i], 0, 0, 0, 0);
            } else if (lbl_1_bss_2DC[i].comF != 0) {
                MgPlayerPadSet(lbl_1_bss_1E8.player[i], lbl_1_bss_2DC[i].comStkX, lbl_1_bss_2DC[i].comStkY, lbl_1_bss_2DC[i].comBtnDown,
                    lbl_1_bss_2DC[i].comBtn);
            }
            MgActorPosGet(lbl_1_bss_1E8.player[i]->actor, &pos);
            lbl_1_bss_2DC[i].unk40.x = pos.x;
            lbl_1_bss_2DC[i].unk40.y = pos.y;
            lbl_1_bss_2DC[i].unk40.z = pos.z;
            lbl_1_bss_2DC[i].unk5C = lbl_1_bss_2DC[i].unk5A;
            lbl_1_bss_2DC[i].unk5A = -1;
            if (lbl_1_bss_2DC[i].unk60 != lbl_1_bss_2DC[i].unk5E || lbl_1_bss_2DC[i].unk5E == -1) {
                lbl_1_bss_2DC[i].unk62 = 0;
            }
            lbl_1_bss_2DC[i].unk60 = lbl_1_bss_2DC[i].unk5E;
            lbl_1_bss_2DC[i].unk5E = -1;
        }
    }
    MgActorExec();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2DC[i].unk58 != 0) {
            MgActorPosGet(lbl_1_bss_1E8.player[i]->actor, &pos);
            lbl_1_bss_2DC[i].pos.x = pos.x;
            lbl_1_bss_2DC[i].pos.y = pos.y;
            lbl_1_bss_2DC[i].pos.z = pos.z;
            lbl_1_bss_2DC[i].rot.y = lbl_1_bss_1E8.player[i]->actor->rotY;
        }
    }
}

#define M660_DIST(a, b) ((((a) - (b)) > 0.0f) ? ((a) - (b)) : ((a) - (-1.0f * (b))))

s16 fn_1_2E80(float *value, float div, float start, float end)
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
    step = M660_DIST(start, end);
    start = M660_DIST(start, *value);
    if (step <= start) {
        *value = end;
        count = 0;
    }
    return count;
}

MGTIMER *fn_1_2FA0(int type, int maxTime, int endTime, float x, float y)
{
    MGTIMER *timer;

    timer = MgTimerCreate(type);
    MgTimerParamSet(timer, maxTime * 60, endTime * 60, 0);
    MgTimerPosSet(timer, x, y);
    return timer;
}

void fn_1_3014(MGTIMER *timer)
{
    MgTimerModeOnSet(timer, 1);
}

BOOL fn_1_3040(MGTIMER *timer)
{
    return MgTimerDoneCheck(timer);
}

void fn_1_3068(MGTIMER *timer)
{
    MgTimerDispOff(timer);
    MgTimerKill(timer);
}

void fn_1_30A0(s16 padNo, s16 min, s16 max)
{
    s16 i;

    if (HuPadTrigL[padNo] > 50) {
        if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            lbl_1_bss_1F4.unk72++;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_Y) {
            lbl_1_bss_1F4.unk72--;
        }
    }
    if (lbl_1_bss_1F4.unk72 < min) {
        lbl_1_bss_1F4.unk72 = max;
    }
    if (lbl_1_bss_1F4.unk72 > max) {
        lbl_1_bss_1F4.unk72 = min;
    }
    fn_1_3338(padNo, lbl_1_bss_1F4.unk72);
    if ((HuPadBtnDown[padNo] & PAD_BUTTON_X) && (HuPadBtnDown[padNo] & PAD_BUTTON_Y)) {
        for (i = min; i <= max; i++) {
            if (i >= 0 && i <= 1) {
                printf("OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f\n", i, lbl_1_bss_2DC[i].pos.x, lbl_1_bss_2DC[i].pos.y, lbl_1_bss_2DC[i].pos.z,
                    lbl_1_bss_2DC[i].rot.y);
            } else {
                printf("{{%.1ff,%.1ff,%.1ff},{0.0f,%.1ff,0.0f}},\n", i, lbl_1_bss_60C[i].pos.x, lbl_1_bss_60C[i].pos.y, lbl_1_bss_60C[i].pos.z,
                    lbl_1_bss_60C[i].rot.y);
            }
        }
    }
}

void fn_1_3338(s16 padNo, s16 no)
{
    float step = 5.0f;
    s16 x = 25;
    s16 y = 430;

    if (no >= 0 && no <= 1) {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_2DC[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_2DC[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_2DC[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_2DC[no].pos.z += step;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_2DC[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_2DC[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_2DC[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_2DC[no].pos.z += step;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_2DC[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_2DC[no].rot.y -= 90.0f;
        }
        print8(x, y, 1.5f, "OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_2DC[no].pos.x, lbl_1_bss_2DC[no].pos.y, lbl_1_bss_2DC[no].pos.z,
            lbl_1_bss_2DC[no].rot.y);
    } else {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_60C[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_60C[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_60C[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_60C[no].pos.z += step;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_60C[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_60C[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_60C[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_60C[no].pos.z += step;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_60C[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_60C[no].rot.y -= 90.0f;
        }
        print8(x, y, 1.5f, "    OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_60C[no].pos.x, lbl_1_bss_60C[no].pos.y, lbl_1_bss_60C[no].pos.z,
            lbl_1_bss_60C[no].rot.y);
    }
}

s16 fn_1_3AA4(s16 mdlId, s16 lightId)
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

s16 fn_1_3BBC(s16 mdlId, s16 lightId)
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

float fn_1_3C54(float max)
{
    s32 value = max;
    value = frandmod(value);
    max = value;
    return max;
}

void fn_1_3CCC(void)
{
    u32 file[M660_PARTICLE_MAX] = { DATANUM(DATA_m660, 0x24), DATANUM(DATA_m660, 0x25), DATANUM(DATA_m660, 0x25), DATANUM(DATA_m660, 0x25) };
    s16 num[M660_PARTICLE_MAX] = { 100, 500, 100, 1 };
    s16 layer[M660_PARTICLE_MAX] = { 0, 6, 1, 5 };
    s16 cam[M660_PARTICLE_MAX] = { HU3D_CAM0, HU3D_CAM0, HU3D_CAM0, HU3D_CAM0 };
    s16 blend[M660_PARTICLE_MAX] = { 1, 0, 0, 0 };
    HU3D_PARTICLE_HOOK hook[M660_PARTICLE_MAX] = { fn_1_59F8, fn_1_59F8, fn_1_59F8, fn_1_5E70 };
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 j;
    ANIMDATA *anim;

    for (i = 0; i < M660_PARTICLE_MAX; i++) {
        lbl_1_bss_2484.num[i] = num[i];
        anim = HuSprAnimRead(HuDataSelHeapReadNum(file[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_2484.work[i] = HuMemDirectMallocNum(HEAP_HEAP, num[i] * sizeof(M660_PARTWORK), HU_MEMNUM_OVL);
        lbl_1_bss_2484.id[i] = Hu3DParticleCreate(anim, num[i]);
        Hu3DModelLayerSet(lbl_1_bss_2484.id[i], layer[i]);
        Hu3DParticleHookSet(lbl_1_bss_2484.id[i], hook[i]);
        Hu3DModelCameraSet(lbl_1_bss_2484.id[i], cam[i]);
        Hu3DParticleBlendModeSet(lbl_1_bss_2484.id[i], blend[i]);
        particle = Hu3DData[lbl_1_bss_2484.id[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_2484.work[i];
        particle->count = 0;
        for (j = 0, data = particle->data; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
            data->time = 0;
        }
    }
}

void fn_1_4004(HuVecF *pos)
{
    M660_PARTWORK work;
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
    vel.x = 0.4f * (fn_1_3C54(3.0f) - 1.0f);
    vel.y = 3.0f + fn_1_3C54(4.0f);
    vel.z = 0.0f;
    fn_1_57F8(0, -1, p, vel, scale, 20, &work);
}

/* The trail of a hazard, by its type (0-2). */
void fn_1_42E0(M660_MODEL *model, s16 type)
{
    M660_TRAIL trail[3] = {
        { 3, 160, -8.0f, 0.0f, 80.0f, 450.0f, 190.0f, 128, 30.0f, 140.0f, 20.0f, 100.0f },
        { 3, 160, -5.0f, 20.0f, 120.0f, 450.0f, 400.0f, 128, 70.0f, 280.0f, 30.0f, 200.0f },
        { 5, 160, -4.0f, 40.0f, 220.0f, 600.0f, 600.0f, 128, 70.0f, 500.0f, 40.0f, 200.0f },
    };
    M660_PARTWORK work;
    HuVecF ofs[3];
    HuVecF vel;
    HuVecF pos;
    s16 i;
    s16 no;
    s16 time;
    float scale;
    float radius;
    float angle;
    float alpha;

    ofs[0].x = model->pos.x - trail[type].ofs * sin((M_PI * (model->rot.y - 90.0f)) / 180.0);
    ofs[0].z = model->pos.z - trail[type].ofs * cos((M_PI * (model->rot.y - 90.0f)) / 180.0);
    pos.x = model->pos.x - trail[type].ofs2 * sin((M_PI * (model->rot.y - 90.0f)) / 180.0);
    pos.z = model->pos.z - trail[type].ofs2 * cos((M_PI * (model->rot.y - 90.0f)) / 180.0);
    ofs[1].x = pos.x + trail[type].width * sin((M_PI * model->rot.y) / 180.0);
    ofs[1].z = pos.z + trail[type].width * cos((M_PI * model->rot.y) / 180.0);
    ofs[2].x = pos.x - trail[type].width * sin((M_PI * model->rot.y) / 180.0);
    ofs[2].z = pos.z - trail[type].width * cos((M_PI * model->rot.y) / 180.0);
    for (i = 0; i < trail[type].num; i++) {
        no = frandmod(100);
        no = 0;
        if (no == 0) {
            alpha = trail[type].alpha;
            radius = trail[type].radius;
            scale = trail[type].scale;
        } else {
            alpha = trail[type].alpha2;
            radius = trail[type].radius2;
            scale = trail[type].scale2;
        }
        time = 10000;
        work.unk00 = 0;
        work.color.r = 255;
        work.color.g = 159;
        work.color.b = 159;
        work.color.a = alpha;
        work.colorEnd.r = 255;
        work.colorEnd.g = 159;
        work.colorEnd.b = 159;
        work.colorEnd.a = 0;
        work.rotSpeed = 0.0f;
        work.alphaSpeed = trail[type].alphaSpeed;
        work.colorSpeed = 0.01f;
        work.gravity = 0.0f;
        angle = fn_1_3C54(360.0f);
        radius = fn_1_3C54(radius);
        pos.x = ofs[no].x + radius * sin((M_PI * angle) / 180.0);
        pos.y = trail[type].y;
        pos.z = ofs[no].z + radius * cos((M_PI * angle) / 180.0);
        scale += fn_1_3C54(50.0f);
        if (type == 0) {
            work.scaleSpeed = -8.0f;
        } else if (type == 1) {
            work.scaleSpeed = -14.0f;
        } else if (type == 2) {
            work.scaleSpeed = -14.0f;
        }
        work.scaleMul = 1.0f;
        work.velMul.x = 1.0f;
        work.velMul.y = 1.0f;
        work.velMul.z = 1.0f;
        vel.x = 0.0f;
        vel.y = 1.0f;
        vel.z = 0.0f;
        fn_1_57F8(1, -1, pos, vel, scale, time, &work);
    }
}

void fn_1_4B38(M660_MODEL *model)
{
    M660_PARTWORK work;
    HuVecF vel;
    HuVecF p;
    HuVecF pos;
    s16 i;
    s16 time;
    float scale;
    float angle;
    float radius;

    pos = model->unk14;
    pos.x += 10.0f;
    for (i = 0; i < 3; i++) {
        time = 10000;
        work.unk00 = 0;
        work.color.r = 255;
        work.color.g = 159;
        work.color.b = 159;
        work.color.a = 128;
        work.colorEnd.r = 255;
        work.colorEnd.g = 159;
        work.colorEnd.b = 159;
        work.colorEnd.a = 0;
        work.rotSpeed = 0.0f;
        work.alphaSpeed = -3.0f;
        work.colorSpeed = 0.01f;
        work.gravity = 0.0f;
        angle = fn_1_3C54(360.0f);
        radius = fn_1_3C54(80.0f);
        p.x = pos.x + radius * sin((M_PI * angle) / 180.0);
        p.y = pos.y + radius * cos((M_PI * angle) / 180.0);
        p.z = 40.0f + pos.z;
        scale = 150.0f + fn_1_3C54(50.0f);
        work.scaleSpeed = -2.0f;
        work.scaleMul = 1.0f;
        work.velMul.x = 1.0f;
        work.velMul.y = 1.0f;
        work.velMul.z = 1.0f;
        vel.x = 3.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
        fn_1_57F8(1, -1, p, vel, scale, time, &work);
    }
}

void fn_1_4F64(HuVecF pos, s16 type)
{
    M660_PARTWORK work;
    HuVecF vel;
    HuVecF p;
    float y[3] = { 200.0f, 200.0f, 200.0f };
    s32 layer[3] = { 1, 1, 1 };
    s16 i;
    s16 time;
    float scale;
    float radius;
    float angle;

    pos.y = y[type];
    Hu3DModelLayerSet(lbl_1_bss_2484.id[2], layer[type]);
    for (i = 0; i < 30; i++) {
        time = 10000;
        work.unk00 = 0;
        work.color.r = 255;
        work.color.g = 159;
        work.color.b = 159;
        work.color.a = 128;
        work.colorEnd.r = 255;
        work.colorEnd.g = 159;
        work.colorEnd.b = 159;
        work.colorEnd.a = 0;
        work.rotSpeed = 0.0f;
        work.alphaSpeed = -6.0f;
        work.colorSpeed = 0.01f;
        work.gravity = 0.0f;
        work.color.a = frandmod(48) + 96;
        work.alphaSpeed = -(4.0f + fn_1_3C54(3.0f));
        angle = fn_1_3C54(360.0f);
        radius = fn_1_3C54(50.0f);
        p = pos;
        scale = 10.0f + fn_1_3C54(10.0f);
        work.scaleSpeed = 4.0f;
        work.scaleMul = 1.0f;
        work.velMul.x = 0.94f;
        work.velMul.y = 0.94f;
        work.velMul.z = 0.94f;
        angle = fn_1_3C54(360.0f);
        vel.x = sin((M_PI * angle) / 180.0) * (fn_1_3C54(20.0f) - 10.0f);
        vel.y = fn_1_3C54(20.0f) - 10.0f;
        vel.z = cos((M_PI * angle) / 180.0) * (fn_1_3C54(20.0f) - 10.0f);
        fn_1_57F8(2, -1, p, vel, scale, time, &work);
    }
}

void fn_1_55DC(s16 mdlNo, s16 type)
{
    M660_PARTWORK work;
    HuVecF vel;
    HuVecF pos;
    float y[3] = { 350.0f, 550.0f, 750.0f };
    float scale[3] = { 300.0f, 400.0f, 500.0f };
    s16 time;

    time = 1;
    work.unk00 = 0;
    work.color.r = 255;
    work.color.g = 159;
    work.color.b = 159;
    work.color.a = 208;
        work.colorEnd.r = 255;
    work.colorEnd.g = 159;
    work.colorEnd.b = 159;
    work.colorEnd.a = 48;
    work.rotSpeed = 0.0f;
    work.alphaSpeed = 0.0f;
    work.colorSpeed = 0.0f;
    work.gravity = 0.0f;
    pos = lbl_1_bss_60C[mdlNo].pos;
    pos.y = y[type];
    work.scaleSpeed = 0.0f;
    work.scaleMul = 0.0f;
    work.velMul.x = 1.0f;
    work.velMul.y = 1.0f;
    work.velMul.z = 1.0f;
    vel.x = vel.z = 0.0f;
    vel.y = y[type];
    fn_1_57F8(3, mdlNo, pos, vel, scale[type], time, &work);
}

s16 fn_1_57F8(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M660_PARTWORK *work)
{
    HU3D_PARTICLE_DATA *data;
    M660_PARTWORK *partWork;
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_MODEL *model;
    s16 result;

    result = -1;
    model = &Hu3DData[lbl_1_bss_2484.id[no]];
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

void fn_1_59F8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    M660_PARTWORK *work;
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

void fn_1_5E70(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M660_PARTWORK *work;
    HU3D_PARTICLE_DATA *data;
    s16 i;

    work = particle->work;
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                break;
            case 1:
                data->pos = lbl_1_bss_60C[data->parManId].pos;
                data->pos.y = data->vel.y;
                if (lbl_1_bss_1F4.unk0C >= 2) {
                    data->parManId = 72;
                    data->scale = 250.0f;
                    data->vel.z = 80.0f;
                    data->time++;
                }
                break;
            case 2:
                if (lbl_1_bss_1F4.unk14 == 0) {
                    data->pos = lbl_1_bss_2DC[lbl_1_bss_1F4.unk16].pos;
                    data->pos.y += 30.0f;
                    data->pos.z += 100.0f;
                } else {
                    data->scale = 0.0f;
                    data->time = 0;
                }
                break;
        }
        DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    }
}

void fn_1_601C(M660_PLAYER *player, s16 type)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type == 0 || type == 1 || type == 6) {
        if (lbl_1_bss_1F4.sound[0].posMax >= player->pos.x && lbl_1_bss_1F4.sound[0].posMin <= player->pos.x) {
            panRate = (lbl_1_bss_1F4.sound[0].max - lbl_1_bss_1F4.sound[0].min) / (lbl_1_bss_1F4.sound[0].posMax - lbl_1_bss_1F4.sound[0].posMin);
            ofs = player->pos.x - lbl_1_bss_1F4.sound[0].posMin;
            ofs *= panRate;
            pan = ofs;
            pan += lbl_1_bss_1F4.sound[0].min;
        } else if (lbl_1_bss_1F4.sound[0].posMax < player->pos.x) {
            pan = lbl_1_bss_1F4.sound[0].max;
        } else if (lbl_1_bss_1F4.sound[0].posMin > player->pos.x) {
            pan = lbl_1_bss_1F4.sound[0].min;
        }
    }
    if (type == 0 || type == 2) {
        if (lbl_1_bss_1F4.sound[1].posMax >= player->pos.z && lbl_1_bss_1F4.sound[1].posMin <= player->pos.z) {
            volRate = (lbl_1_bss_1F4.sound[1].max - lbl_1_bss_1F4.sound[1].min) / (lbl_1_bss_1F4.sound[1].posMax - lbl_1_bss_1F4.sound[1].posMin);
            ofs = player->pos.z - lbl_1_bss_1F4.sound[1].posMin;
            ofs *= volRate;
            vol = ofs;
            vol += lbl_1_bss_1F4.sound[1].min;
        } else if (lbl_1_bss_1F4.sound[1].posMax < player->pos.z) {
            vol = lbl_1_bss_1F4.sound[1].max;
        } else if (lbl_1_bss_1F4.sound[1].posMin > player->pos.z) {
            vol = lbl_1_bss_1F4.sound[1].min;
        }
    }
    if (type == 2 || type == 3 || type == 4 || type == 5) {
        pan = lbl_1_bss_1F4.sound[0].min + (lbl_1_bss_1F4.sound[0].max - lbl_1_bss_1F4.sound[0].min) / 2;
    }
    if (type == 1 || type == 3) {
        vol = lbl_1_bss_1F4.sound[1].min + (lbl_1_bss_1F4.sound[1].max - lbl_1_bss_1F4.sound[1].min) / 2;
    }
    if (type == 4) {
        vol = lbl_1_bss_1F4.sound[1].min;
    }
    if (type == 5 || type == 6) {
        vol = lbl_1_bss_1F4.sound[1].max;
    }
    CharModelVoicePanSet(player->charNo, pan);
    CharModelVoiceVolSet(player->charNo, vol);
    if (player->unk30 == 1) {
        int seNo[14] = { 0x240, 0x228, 0x2B8, 0x318, 0x2E8, 0x1E0, 0x300, 0x1F8, 0x2D0, 0x288, 0x210, 0x2A0, 0x270, 0x258 };
        HuAudFXPlayVolPan(seNo[player->charNo], vol, pan);
        player->unk30 = -1;
    }
}

void fn_1_64D0(void)
{
    s16 i;

    lbl_1_bss_1F4.bgmNo = -1;
    lbl_1_bss_1F4.jingleNo = -1;
    lbl_1_bss_1F4.bgmId = 85;
    lbl_1_bss_1F4.jingleId = -1;
    lbl_1_bss_1F4.sound[0].min = 32;
    lbl_1_bss_1F4.sound[0].max = 96;
    lbl_1_bss_1F4.sound[0].posMin = -800.0f;
    lbl_1_bss_1F4.sound[0].posMax = 800.0f;
    lbl_1_bss_1F4.sound[1].min = 32;
    lbl_1_bss_1F4.sound[1].max = 110;
    lbl_1_bss_1F4.sound[1].posMin = -800.0f;
    lbl_1_bss_1F4.sound[1].posMax = 800.0f;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1F4.seF[i] = -1;
        lbl_1_bss_1F4.seNo[i] = -1;
    }
}

void fn_1_6614(void)
{
    if (lbl_1_bss_1F4.jingleId != -1 && lbl_1_bss_1F4.jingleNo == -1) {
        lbl_1_bss_1F4.jingleNo = HuAudJinglePlay(lbl_1_bss_1F4.jingleId);
    }
}

void fn_1_6678(void)
{
    if (lbl_1_bss_1F4.bgmNo == -1) {
        lbl_1_bss_1F4.bgmNo = HuAudBGMPlay(lbl_1_bss_1F4.bgmId);
    }
}

void fn_1_66C8(s16 bgmF, s16 speed)
{
    s16 no = bgmF ? lbl_1_bss_1F4.bgmNo : lbl_1_bss_1F4.jingleNo;

    if (no != -1) {
        HuAudSStreamFadeOut(no, speed);
        if (bgmF) {
            lbl_1_bss_1F4.bgmNo = -1;
        } else {
            lbl_1_bss_1F4.jingleNo = -1;
        }
    }
}

void fn_1_6774(s16 bgmF)
{
    s16 no;

    if (bgmF) {
        no = lbl_1_bss_1F4.bgmNo;
    } else {
        no = lbl_1_bss_1F4.jingleNo;
    }
    HuAudSStreamStop(no);
}

s16 lbl_1_data_F6[4] = { 0x83F, 0x840, 0x841, 0x842 };

void fn_1_67D4(s16 no, s16 type, HuVecF *pos)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type <= 5) {
        if (type == 0 || type == 1) {
            if (lbl_1_bss_1F4.sound[0].posMax >= pos->x && lbl_1_bss_1F4.sound[0].posMin <= pos->x) {
                panRate = (lbl_1_bss_1F4.sound[0].max - lbl_1_bss_1F4.sound[0].min) / (lbl_1_bss_1F4.sound[0].posMax - lbl_1_bss_1F4.sound[0].posMin);
                ofs = pos->x - lbl_1_bss_1F4.sound[0].posMin;
                ofs *= panRate;
                pan = ofs;
                pan += lbl_1_bss_1F4.sound[0].min;
            } else if (lbl_1_bss_1F4.sound[0].posMax < pos->x) {
                pan = lbl_1_bss_1F4.sound[0].max;
            } else if (lbl_1_bss_1F4.sound[0].posMin > pos->x) {
                pan = lbl_1_bss_1F4.sound[0].min;
            }
        }
        if (type == 0 || type == 2) {
            if (lbl_1_bss_1F4.sound[1].posMax >= pos->z && lbl_1_bss_1F4.sound[1].posMin <= pos->z) {
                volRate = (lbl_1_bss_1F4.sound[1].max - lbl_1_bss_1F4.sound[1].min) / (lbl_1_bss_1F4.sound[1].posMax - lbl_1_bss_1F4.sound[1].posMin);
                ofs = pos->z - lbl_1_bss_1F4.sound[1].posMin;
                ofs *= volRate;
                vol = ofs;
                vol += lbl_1_bss_1F4.sound[1].min;
            } else if (lbl_1_bss_1F4.sound[1].posMax < pos->z) {
                vol = lbl_1_bss_1F4.sound[1].max;
            } else if (lbl_1_bss_1F4.sound[1].posMin > pos->z) {
                vol = lbl_1_bss_1F4.sound[1].min;
            }
        }
        if (type == 2 || type == 3 || type == 4 || type == 5) {
            pan = lbl_1_bss_1F4.sound[0].min + (lbl_1_bss_1F4.sound[0].max - lbl_1_bss_1F4.sound[0].min) / 2;
        }
        if (type == 1 || type == 3) {
            vol = lbl_1_bss_1F4.sound[1].min + (lbl_1_bss_1F4.sound[1].max - lbl_1_bss_1F4.sound[1].min) / 2;
        }
        if (type == 4) {
            vol = lbl_1_bss_1F4.sound[1].min;
        }
        if (type == 5) {
            vol = lbl_1_bss_1F4.sound[1].max;
        }
        lbl_1_bss_1F4.seF[no] = 1;
        lbl_1_bss_1F4.seNo[no] = HuAudFXPlayVolPan(lbl_1_data_F6[no], vol, pan);
    }
}

void fn_1_6BF8(s16 no, s16 pan)
{
    if (lbl_1_bss_1F4.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_1F4.seNo[no]) == 2) {
        HuAudFXPanning(lbl_1_bss_1F4.seNo[no], pan);
    }
}

void fn_1_6C88(s16 no, s16 pitch)
{
    if (lbl_1_bss_1F4.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_1F4.seNo[no]) == 2) {
        HuAudFXPitchSet(lbl_1_bss_1F4.seNo[no], pitch);
    }
}

void fn_1_6D18(s16 no, s16 vol)
{
    if (lbl_1_bss_1F4.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_1F4.seNo[no]) == 2) {
        HuAudFXVolSet(lbl_1_bss_1F4.seNo[no], vol);
    }
}

void fn_1_6DA8(s16 no)
{
    if (lbl_1_bss_1F4.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_1F4.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_1F4.seNo[no]) == 3)) {
        lbl_1_bss_1F4.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_1F4.seNo[no]);
    }
}

void fn_1_6E70(s16 no)
{
    if (lbl_1_bss_1F4.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_1F4.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_1F4.seNo[no]) == 3)) {
        lbl_1_bss_1F4.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_1F4.seNo[no]);
    }
}

void fn_1_6F38(void)
{
    HuAudAllStop();
}
