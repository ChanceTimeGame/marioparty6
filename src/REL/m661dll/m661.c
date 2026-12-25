#include "REL/m661dll/m661.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_31C0;
M661_CAMERAWORK lbl_1_bss_3078;
M661_LIGHT lbl_1_bss_303C;
M661_SHADOW lbl_1_bss_2FEC;
M661_PARTICLE lbl_1_bss_2FE4;
M661_MODEL lbl_1_bss_1E3C[M661_MODEL_MAX];
M661_MOTION lbl_1_bss_1D7C[2];
M661_PLAYER lbl_1_bss_1C04[2];
M661_GAME lbl_1_bss_196C;
M661_ACTOR lbl_1_bss_1960;
M661_POINTLIGHT lbl_1_bss_1870[3];
M661_OBJ lbl_1_bss_10[M661_OBJ_MAX];
M661_SCORE lbl_1_bss_0[2];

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
    lbl_1_bss_31C0 = MgActorObjectSetup();
    omAddObjEx(lbl_1_bss_31C0, 0x7FDA, 0, 0, -1, omOutView);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(2, 1000);
    MgSeqModeDelaySet(7, 1000);
}

void fn_1_118(s16 mode, s16 frameNo)
{
    memset(&lbl_1_bss_3078, 0, sizeof(lbl_1_bss_3078));
    memset(&lbl_1_bss_303C, 0, sizeof(lbl_1_bss_303C));
    memset(&lbl_1_bss_2FEC, 0, sizeof(lbl_1_bss_2FEC));
    memset(&lbl_1_bss_2FE4, 0, sizeof(lbl_1_bss_2FE4));
    memset(&lbl_1_bss_1E3C, 0, sizeof(lbl_1_bss_1E3C));
    memset(&lbl_1_bss_1D7C, 0, sizeof(lbl_1_bss_1D7C));
    memset(&lbl_1_bss_1C04, 0, sizeof(lbl_1_bss_1C04));
    memset(&lbl_1_bss_196C, 0, sizeof(lbl_1_bss_196C));
    memset(&lbl_1_bss_1960, 0, sizeof(lbl_1_bss_1960));
    memset(&lbl_1_bss_1870, 0, sizeof(lbl_1_bss_1870));
    memset(&lbl_1_bss_10, 0, sizeof(lbl_1_bss_10));
    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_196C.time = GWMgTimeGet();
    fn_1_1790(0);
    fn_1_20B4();
    Hu3DBGColorSet(0, 0, 0);
    fn_1_88B8();
    fn_1_4D1C();
    MgSeqModeNext();
}

void fn_1_26C(s16 mode, s16 frameNo)
{
    if (fn_1_8DD4()) {
        MgSeqModeNext();
    }
}

void fn_1_298(s16 mode, s16 frameNo)
{
    if (fn_1_8E14()) {
        MgSeqModeNext();
    }
}

void fn_1_2C4(s16 mode, s16 frameNo)
{
    if (fn_1_57A4()) {
        MgSeqModeNext();
    }
}

void fn_1_2F0(s16 mode, s16 frameNo)
{
    if (fn_1_BA38()) {
        MgSeqModeNext();
    }
}

void fn_1_31C(s16 mode, s16 frameNo)
{
    if (fn_1_BAA0()) {
        MgSeqModeNext();
    }
}

void fn_1_348(s16 mode, s16 frameNo)
{
    if (fn_1_BAE0()) {
        MgSeqModeNext();
    }
}

void fn_1_374(s16 mode, s16 frameNo)
{
    if (fn_1_BD20()) {
        MgSeqModeNext();
    }
}

void fn_1_3A0(s16 mode, s16 frameNo)
{
    if (fn_1_BD48()) {
        MgSeqModeNext();
    }
}

void fn_1_3CC(OMOBJ *obj)
{
}

void fn_1_3D0(void)
{
    s16 order[2] = { -1, -1 };
    HuVecF pos[2] = { { -721.5f, 10.0f, 0.0f }, { 721.5f, 10.0f, 0.0f } };
    HuVecF rot[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, -90.0f, 0.0f } };
    s16 i;
    s16 grpNo;

    for (i = 0, grpNo = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if ((grpNo == 0 || grpNo == 1) && order[grpNo] == -1) {
            order[grpNo] = i;
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1C04[i].playerNo = order[i];
        lbl_1_bss_1C04[i].no = i;
        lbl_1_bss_1C04[i].charNo = GwPlayerConf[order[i]].charNo;
        lbl_1_bss_1C04[i].padNo = GwPlayerConf[order[i]].padNo;
        lbl_1_bss_1C04[i].grpNo = GwPlayerConf[order[i]].grpNo;
        lbl_1_bss_1C04[i].comF = GwPlayerConf[order[i]].type;
        lbl_1_bss_1C04[i].comDif = GwPlayerConf[order[i]].comDif;
        lbl_1_bss_1C04[i].pos = pos[i];
        lbl_1_bss_1C04[i].rot = rot[i];
        lbl_1_bss_1C04[i].unk1C = -1;
    }
}

void fn_1_71C(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1C04[i].comF != 0 || lbl_1_bss_1C04[i].unk1B != 0) {
            memset(&lbl_1_bss_1C04[i], 0, sizeof(M661_PAD));
        } else {
            lbl_1_bss_1C04[i].pad.btn = HuPadBtn[lbl_1_bss_1C04[i].padNo];
            lbl_1_bss_1C04[i].pad.btnDown = HuPadBtnDown[lbl_1_bss_1C04[i].padNo];
            lbl_1_bss_1C04[i].pad.btnRep = HuPadBtnRep[lbl_1_bss_1C04[i].padNo];
            lbl_1_bss_1C04[i].pad.stkX = (HuPadStkX[lbl_1_bss_1C04[i].padNo] > 0) ? HuPadStkX[lbl_1_bss_1C04[i].padNo]
                : ((HuPadStkX[lbl_1_bss_1C04[i].padNo] * -1 < 10) ? 0 : HuPadStkX[lbl_1_bss_1C04[i].padNo]);
            lbl_1_bss_1C04[i].pad.stkY = (s8)HuPadStkY[lbl_1_bss_1C04[i].padNo];
            lbl_1_bss_1C04[i].pad.subStkX = (s8)HuPadSubStkX[lbl_1_bss_1C04[i].padNo];
            lbl_1_bss_1C04[i].pad.subStkY = (s8)HuPadSubStkY[lbl_1_bss_1C04[i].padNo];
            lbl_1_bss_1C04[i].pad.trigL = HuPadTrigL[lbl_1_bss_1C04[i].padNo];
            lbl_1_bss_1C04[i].pad.trigR = HuPadTrigR[lbl_1_bss_1C04[i].padNo];
            lbl_1_bss_1C04[i].pad.dStk = HuPadDStk[lbl_1_bss_1C04[i].padNo];
            lbl_1_bss_1C04[i].pad.dStkRep = HuPadDStkRep[lbl_1_bss_1C04[i].padNo];
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_196C.pad[i].btn = HuPadBtn[i];
        lbl_1_bss_196C.pad[i].btnDown = HuPadBtnDown[i];
        lbl_1_bss_196C.pad[i].btnRep = HuPadBtnRep[i];
        lbl_1_bss_196C.pad[i].stkX = (s8)HuPadStkX[i];
        lbl_1_bss_196C.pad[i].stkY = (s8)HuPadStkY[i];
        lbl_1_bss_196C.pad[i].subStkX = (s8)HuPadSubStkX[i];
        lbl_1_bss_196C.pad[i].subStkY = (s8)HuPadSubStkY[i];
        lbl_1_bss_196C.pad[i].trigL = HuPadTrigL[i];
        lbl_1_bss_196C.pad[i].trigR = HuPadTrigR[i];
        lbl_1_bss_196C.pad[i].dStk = HuPadDStk[i];
        lbl_1_bss_196C.pad[i].dStkRep = HuPadDStkRep[i];
    }
}

void fn_1_CDC(void)
{
    s32 i;

    for (i = 2; i < M661_MODEL_MAX; i++) {
        Hu3DModelPosSet(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1E3C[i].pos.x, lbl_1_bss_1E3C[i].pos.y, lbl_1_bss_1E3C[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1E3C[i].rot.x, lbl_1_bss_1E3C[i].rot.y, lbl_1_bss_1E3C[i].rot.z);
    }
    for (i = 0; i <= 1; i++) {
        if (lbl_1_bss_1C04[i].unk58 == 0 || lbl_1_bss_1C04[i].unk58 == 2) {
            Hu3DModelPosSet(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1C04[i].pos.x, lbl_1_bss_1C04[i].pos.y, lbl_1_bss_1C04[i].pos.z);
            Hu3DModelRotSet(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1C04[i].rot.x, lbl_1_bss_1C04[i].rot.y, lbl_1_bss_1C04[i].rot.z);
        }
    }
}

void fn_1_EB8(void)
{
    u32 motFile[5] = { DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x02), DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x07),
        DATANUM(DATA_mariomot, 0x18) };
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            lbl_1_bss_1D7C[i].motId[j] = CharMotionCreate(lbl_1_bss_1C04[i].charNo, motFile[j]);
        }
    }
}

void fn_1_F98(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1D7C[i].no != lbl_1_bss_1D7C[i].curNo) {
            Hu3DMotionSet(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1D7C[i].motId[lbl_1_bss_1D7C[i].no]);
            lbl_1_bss_1D7C[i].curNo = lbl_1_bss_1D7C[i].no;
            lbl_1_bss_1D7C[i].maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_1E3C[i].mdlId);
        }
        if (lbl_1_bss_1D7C[i].speed != lbl_1_bss_1D7C[i].curSpeed) {
            Hu3DMotionSpeedSet(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1D7C[i].speed);
            lbl_1_bss_1D7C[i].curSpeed = lbl_1_bss_1D7C[i].speed;
        }
        if (lbl_1_bss_1D7C[i].attr != lbl_1_bss_1D7C[i].curAttr) {
            Hu3DModelAttrSet(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1D7C[i].attr);
            lbl_1_bss_1D7C[i].curAttr = lbl_1_bss_1D7C[i].attr;
        }
        if (lbl_1_bss_1D7C[i].attrReset != 0) {
            Hu3DModelAttrReset(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1D7C[i].attrReset);
            lbl_1_bss_1D7C[i].attrReset = ~lbl_1_bss_1D7C[i].attrReset;
            lbl_1_bss_1D7C[i].curAttr = lbl_1_bss_1D7C[i].attr = lbl_1_bss_1D7C[i].attr & lbl_1_bss_1D7C[i].attrReset;
            lbl_1_bss_1D7C[i].attrReset = 0;
        }
        if (lbl_1_bss_1D7C[i].time != lbl_1_bss_1D7C[i].curTime) {
            Hu3DMotionTimeSet(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1D7C[i].time);
        }
        switch (lbl_1_bss_1D7C[i].shiftMode) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_1E3C[i].mdlId, lbl_1_bss_1D7C[i].motId[lbl_1_bss_1D7C[i].shiftNo], lbl_1_bss_1D7C[i].shiftStart,
                    lbl_1_bss_1D7C[i].shiftEnd, lbl_1_bss_1D7C[i].shiftAttr);
                lbl_1_bss_1D7C[i].shiftMaxTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_1E3C[i].mdlId);
                lbl_1_bss_1D7C[i].shiftMode = 2;
                break;
            case 2:
                lbl_1_bss_1D7C[i].shiftTime = Hu3DMotionShiftTimeGet(lbl_1_bss_1E3C[i].mdlId);
                if (lbl_1_bss_1D7C[i].shiftTime >= lbl_1_bss_1D7C[i].shiftEnd - 1.1f) {
                    lbl_1_bss_1D7C[i].shiftMode = 3;
                }
                break;
            case 3:
                lbl_1_bss_1D7C[i].shiftMode = 0;
                break;
        }
        if (lbl_1_bss_1D7C[i].shiftMode == 0) {
            lbl_1_bss_1D7C[i].time = Hu3DMotionTimeGet(lbl_1_bss_1E3C[i].mdlId);
            lbl_1_bss_1D7C[i].curTime = lbl_1_bss_1D7C[i].time;
        } else {
            lbl_1_bss_1D7C[i].curTime = lbl_1_bss_1D7C[i].time = -1.0f;
        }
        lbl_1_bss_1D7C[i].endF = Hu3DMotionEndCheck(lbl_1_bss_1E3C[i].mdlId);
        if (lbl_1_bss_1D7C[i].endF != 0 && lbl_1_bss_1D7C[i].nextF != 0) {
            lbl_1_bss_1D7C[i].endF = 0;
            lbl_1_bss_1D7C[i].nextF = 0;
            lbl_1_bss_1D7C[i].no = lbl_1_bss_1D7C[i].nextNo;
            lbl_1_bss_1D7C[i].time = lbl_1_bss_1D7C[i].nextTime;
            lbl_1_bss_1D7C[i].attr = lbl_1_bss_1D7C[i].nextAttr;
            lbl_1_bss_1D7C[i].attrReset = lbl_1_bss_1D7C[i].nextAttrReset;
        }
    }
}

void fn_1_1790(s16 no)
{
    M661_CAMERAINIT camInit[4] = {
        { { 0.0f, 357.0f, 38.0f }, { -20.0f, 0.0f, 0.0f }, 325.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 24.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    };
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

    lbl_1_bss_3078.cam[no].no = no;
    lbl_1_bss_3078.cam[no].center.x = camInit[no].center.x;
    lbl_1_bss_3078.cam[no].center.y = camInit[no].center.y;
    lbl_1_bss_3078.cam[no].center.z = camInit[no].center.z;
    lbl_1_bss_3078.cam[no].rot.x = camInit[no].rot.x;
    lbl_1_bss_3078.cam[no].rot.y = camInit[no].rot.y;
    lbl_1_bss_3078.cam[no].rot.z = camInit[no].rot.z;
    lbl_1_bss_3078.cam[no].zoom = camInit[no].zoom;
    lbl_1_bss_3078.cam[no].aspect = camInit[no].aspect;
    lbl_1_bss_3078.cam[no].vpX = camInit[no].vpX;
    lbl_1_bss_3078.cam[no].vpY = camInit[no].vpY;
    lbl_1_bss_3078.cam[no].vpW = camInit[no].vpW;
    lbl_1_bss_3078.cam[no].vpH = camInit[no].vpH;
    lbl_1_bss_3078.cam[no].fov = camInit[no].fov;
    Hu3DCameraCreate(camBit[no]);
    Hu3DCameraViewportSet(camBit[no], lbl_1_bss_3078.cam[no].vpX, lbl_1_bss_3078.cam[no].vpY, lbl_1_bss_3078.cam[no].vpW, lbl_1_bss_3078.cam[no].vpH, 0.0f,
        1.0f);
    Hu3DCameraPerspectiveSet(camBit[no], lbl_1_bss_3078.cam[no].fov, 20.0f, 40000.0f, lbl_1_bss_3078.cam[no].aspect);
    Center.x = camInit[no].center.x;
    Center.y = camInit[no].center.y;
    Center.z = camInit[no].center.z;
    CRot.x = camInit[no].rot.x;
    CRot.y = camInit[no].rot.y;
    CRot.z = camInit[no].rot.z;
    CZoom = camInit[no].zoom;
    fn_1_1C40(no);
}

void fn_1_1C40(s16 no)
{
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };
}

void fn_1_1C74(void)
{
    Hu3DLighInit();
    lbl_1_bss_303C.pos.x = 0.0f;
    lbl_1_bss_303C.pos.y = 0.0f;
    lbl_1_bss_303C.pos.z = 0.0f;
    lbl_1_bss_303C.target.x = 0.0f;
    lbl_1_bss_303C.target.y = 0.0f;
    lbl_1_bss_303C.target.z = 0.0f;
    lbl_1_bss_303C.rot.x = -70.0f;
    lbl_1_bss_303C.rot.y = 0.0f;
    lbl_1_bss_303C.rot.z = 0.0f;
    lbl_1_bss_303C.dist = 1000.0f;
    lbl_1_bss_303C.color.r = 255;
    lbl_1_bss_303C.color.g = 255;
    lbl_1_bss_303C.color.b = 255;
    lbl_1_bss_303C.color.a = 255;
    PSVECSubtract(&lbl_1_bss_303C.target, &lbl_1_bss_303C.pos, &lbl_1_bss_303C.dir);
    lbl_1_bss_303C.id = Hu3DGLightCreateV(&lbl_1_bss_303C.pos, &lbl_1_bss_303C.dir, &lbl_1_bss_303C.color);
    fn_1_1E48();
    Hu3DGLightStaticSet(lbl_1_bss_303C.id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_303C.id);
}

void fn_1_1E48(void)
{
    lbl_1_bss_303C.pos.x = lbl_1_bss_303C.target.x
        + (lbl_1_bss_303C.dist * (cos((M_PI * lbl_1_bss_303C.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_303C.rot.y) / 180.0)));
    lbl_1_bss_303C.pos.y = lbl_1_bss_303C.target.y + (lbl_1_bss_303C.dist * -sin((M_PI * lbl_1_bss_303C.rot.x) / 180.0));
    lbl_1_bss_303C.pos.z = lbl_1_bss_303C.target.z
        + (lbl_1_bss_303C.dist * (cos((M_PI * lbl_1_bss_303C.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_303C.rot.y) / 180.0)));
    PSVECSubtract(&lbl_1_bss_303C.target, &lbl_1_bss_303C.pos, &lbl_1_bss_303C.dir);
    PSVECNormalize(&lbl_1_bss_303C.dir, &lbl_1_bss_303C.dir);
    Hu3DGLightPosSetV(lbl_1_bss_303C.id, &lbl_1_bss_303C.pos, &lbl_1_bss_303C.dir);
    Hu3DGLightColorSet(lbl_1_bss_303C.id, lbl_1_bss_303C.color.r, lbl_1_bss_303C.color.g, lbl_1_bss_303C.color.b, lbl_1_bss_303C.color.a);
}

void fn_1_20B4(void)
{
    Hu3DShadowCreate(5.0f, 24800.0f, 25200.0f);
    Hu3DShadowSizeSet(480);
    lbl_1_bss_2FEC.rot.x = -90.0f;
    lbl_1_bss_2FEC.rot.y = 0.0f;
    lbl_1_bss_2FEC.rot.z = 0.0f;
    lbl_1_bss_2FEC.target.x = 0.0f;
    lbl_1_bss_2FEC.target.y = -100.0f;
    lbl_1_bss_2FEC.target.z = 0.0f;
    lbl_1_bss_2FEC.tpLvl = 0.2f;
    lbl_1_bss_2FEC.dist = 25200.0f;
    fn_1_21C4();
}

void fn_1_21C4(void)
{
    lbl_1_bss_2FEC.pos.x = lbl_1_bss_2FEC.target.x
        + (lbl_1_bss_2FEC.dist * (cos((M_PI * lbl_1_bss_2FEC.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_2FEC.rot.y) / 180.0)));
    lbl_1_bss_2FEC.pos.y = lbl_1_bss_2FEC.target.y + (lbl_1_bss_2FEC.dist * -sin((M_PI * lbl_1_bss_2FEC.rot.x) / 180.0));
    lbl_1_bss_2FEC.pos.z = lbl_1_bss_2FEC.target.z
        + (lbl_1_bss_2FEC.dist * (cos((M_PI * lbl_1_bss_2FEC.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_2FEC.rot.y) / 180.0)));
    lbl_1_bss_2FEC.up.x = sin((M_PI * lbl_1_bss_2FEC.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_2FEC.rot.y) / 180.0);
    lbl_1_bss_2FEC.up.y = cos((M_PI * lbl_1_bss_2FEC.rot.x) / 180.0);
    lbl_1_bss_2FEC.up.z = sin((M_PI * lbl_1_bss_2FEC.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_2FEC.rot.y) / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_2FEC.tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_2FEC.pos, &lbl_1_bss_2FEC.up, &lbl_1_bss_2FEC.target);
}

void fn_1_24E8(void)
{
    s16 i;
    HuVecF pos;

    fontcolor = 15;
    for (i = 0; i < 2; i++) {
        pos.x = lbl_1_bss_1C04[i].pos.x;
        pos.y = lbl_1_bss_1C04[i].pos.y;
        pos.z = lbl_1_bss_1C04[i].pos.z;
        MgActorPosSetRaw(lbl_1_bss_1960.player[i]->actor, &pos);
        lbl_1_bss_1960.player[i]->actor->rotY = lbl_1_bss_1C04[i].rot.y;
        lbl_1_bss_1E3C[i].pos = lbl_1_bss_1C04[i].pos;
        lbl_1_bss_1E3C[i].rot = lbl_1_bss_1C04[i].rot;
    }
    fn_1_CDC();
    fn_1_F98();
    fn_1_1C40(0);
    fn_1_21C4();
}

void fn_1_2B58(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1C04[i].unk58 != 0) {
            if (lbl_1_bss_1C04[i].unk1B != 0) {
                MgPlayerPadSet(lbl_1_bss_1960.player[i], 0, 0, 0, 0);
            } else if (lbl_1_bss_1C04[i].comF != 0) {
                MgPlayerPadSet(lbl_1_bss_1960.player[i], lbl_1_bss_1C04[i].comStkX, lbl_1_bss_1C04[i].comStkY, lbl_1_bss_1C04[i].comBtnDown,
                    lbl_1_bss_1C04[i].comBtn);
            }
            MgActorPosGet(lbl_1_bss_1960.player[i]->actor, &pos);
            lbl_1_bss_1C04[i].unk40.x = pos.x;
            lbl_1_bss_1C04[i].unk40.y = pos.y;
            lbl_1_bss_1C04[i].unk40.z = pos.z;
            lbl_1_bss_1C04[i].unk5C = lbl_1_bss_1C04[i].unk5A;
            lbl_1_bss_1C04[i].unk5A = -1;
            if (lbl_1_bss_1C04[i].unk60 != lbl_1_bss_1C04[i].unk5E || lbl_1_bss_1C04[i].unk5E == -1) {
                lbl_1_bss_1C04[i].unk62 = 0;
            }
            lbl_1_bss_1C04[i].unk60 = lbl_1_bss_1C04[i].unk5E;
            lbl_1_bss_1C04[i].unk5E = -1;
        }
    }
    MgActorExec();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1C04[i].unk58 != 0) {
            MgActorPosGet(lbl_1_bss_1960.player[i]->actor, &pos);
            lbl_1_bss_1C04[i].pos.x = pos.x;
            lbl_1_bss_1C04[i].pos.y = pos.y;
            lbl_1_bss_1C04[i].pos.z = pos.z;
            lbl_1_bss_1C04[i].rot.y = lbl_1_bss_1960.player[i]->actor->rotY;
        }
    }
}

#define M661_DIST(a, b) ((((a) - (b)) > 0.0f) ? ((a) - (b)) : ((a) - (-1.0f * (b))))

s16 fn_1_2EA4(float *value, float div, float start, float end)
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
    step = M661_DIST(start, end);
    start = M661_DIST(start, *value);
    if (step <= start) {
        *value = end;
        count = 0;
    }
    return count;
}

MGTIMER *fn_1_2FC4(int type, int maxTime, int endTime, float x, float y)
{
    MGTIMER *timer;

    timer = MgTimerCreate(type);
    MgTimerParamSet(timer, maxTime * 60, endTime * 60, 0);
    MgTimerPosSet(timer, x, y);
    return timer;
}

void fn_1_3038(MGTIMER *timer)
{
    MgTimerModeOnSet(timer, 1);
}

BOOL fn_1_3064(MGTIMER *timer)
{
    return MgTimerDoneCheck(timer);
}

void fn_1_308C(MGTIMER *timer)
{
    MgTimerDispOff(timer);
    MgTimerKill(timer);
}

void fn_1_30C4(s16 padNo, s16 min, s16 max)
{
    s16 i;

    if (HuPadTrigL[padNo] > 50) {
        if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            lbl_1_bss_196C.objNo++;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_Y) {
            lbl_1_bss_196C.objNo--;
        }
    }
    if (lbl_1_bss_196C.objNo < min) {
        lbl_1_bss_196C.objNo = max;
    }
    if (lbl_1_bss_196C.objNo > max) {
        lbl_1_bss_196C.objNo = min;
    }
    fn_1_335C(padNo, lbl_1_bss_196C.objNo);
    if ((HuPadBtnDown[padNo] & PAD_BUTTON_X) && (HuPadBtnDown[padNo] & PAD_BUTTON_Y)) {
        for (i = min; i <= max; i++) {
            if (i >= 0 && i <= 1) {
                printf("OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f\n", i, lbl_1_bss_1C04[i].pos.x, lbl_1_bss_1C04[i].pos.y, lbl_1_bss_1C04[i].pos.z,
                    lbl_1_bss_1C04[i].rot.y);
            } else {
                printf("{{%.1ff,%.1ff,%.1ff},{0.0f,%.1ff,0.0f}},\n", i, lbl_1_bss_1E3C[i].pos.x, lbl_1_bss_1E3C[i].pos.y, lbl_1_bss_1E3C[i].pos.z,
                    lbl_1_bss_1E3C[i].rot.y);
            }
        }
    }
}

void fn_1_335C(s16 padNo, s16 no)
{
    if (no >= 0 && no <= 1) {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_1C04[no].pos.x += 5.0f;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_1C04[no].pos.x -= 5.0f;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_1C04[no].pos.z -= 5.0f;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_1C04[no].pos.z += 5.0f;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_1C04[no].pos.x += 5.0f;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_1C04[no].pos.x -= 5.0f;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_1C04[no].pos.z -= 5.0f;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_1C04[no].pos.z += 5.0f;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_1C04[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_1C04[no].rot.y -= 90.0f;
        }
        print8(25, 156, 1.5f, "OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_1C04[no].pos.x, lbl_1_bss_1C04[no].pos.y, lbl_1_bss_1C04[no].pos.z,
            lbl_1_bss_1C04[no].rot.y);
    } else {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_1E3C[no].pos.x += 5.0f;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_1E3C[no].pos.x -= 5.0f;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_1E3C[no].pos.z -= 5.0f;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_1E3C[no].pos.z += 5.0f;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_1E3C[no].pos.x += 5.0f;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_1E3C[no].pos.x -= 5.0f;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_1E3C[no].pos.z -= 5.0f;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_1E3C[no].pos.z += 5.0f;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_1E3C[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_1E3C[no].rot.y -= 90.0f;
        }
        print8(25, 156, 1.5f, "    OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_1E3C[no].pos.x, lbl_1_bss_1E3C[no].pos.y, lbl_1_bss_1E3C[no].pos.z,
            lbl_1_bss_1E3C[no].rot.y);
    }
}

s16 fn_1_3B54(s16 mdlId, s16 lightId)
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

s16 fn_1_3C6C(s16 mdlId, s16 lightId)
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

float fn_1_3D04(float max)
{
    s32 value = max;
    value = frandmod(value);
    max = value;
    return max;
}

void fn_1_3D7C(void)
{
    u32 file[1] = { DATANUM(DATA_m661, 0x27) };
    s16 num[1] = { 50 };
    s16 layer[1] = { 5 };
    s16 cam[1] = { HU3D_CAM0 };
    s16 blend[1] = { 1 };
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 j;
    ANIMDATA *anim;

    for (i = 0; i < 1; i++) {
        lbl_1_bss_2FE4.num[i] = num[i];
        anim = HuSprAnimRead(HuDataSelHeapReadNum(file[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_2FE4.work[i] = HuMemDirectMallocNum(HEAP_HEAP, num[i] * sizeof(M661_PARTWORK), HU_MEMNUM_OVL);
        lbl_1_bss_2FE4.id[i] = Hu3DParticleCreate(anim, num[i]);
        Hu3DModelLayerSet(lbl_1_bss_2FE4.id[i], layer[i]);
        Hu3DParticleHookSet(lbl_1_bss_2FE4.id[i], fn_1_44F8);
        Hu3DModelCameraSet(lbl_1_bss_2FE4.id[i], cam[i]);
        Hu3DParticleBlendModeSet(lbl_1_bss_2FE4.id[i], blend[i]);
        particle = Hu3DData[lbl_1_bss_2FE4.id[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_2FE4.work[i];
        particle->count = 0;
        for (j = 0, data = particle->data; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
            data->time = 0;
        }
    }
}

void fn_1_400C(HuVecF *pos)
{
    M661_PARTWORK work;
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
    vel.x = 0.4f * (fn_1_3D04(3.0f) - 1.0f);
    vel.y = 5.0f + fn_1_3D04(3.0f);
    vel.z = 0.0f;
    fn_1_42E8(0, -1, p, vel, scale, 20, &work);
}

s16 fn_1_42E8(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M661_PARTWORK *work)
{
    HU3D_PARTICLE_DATA *data;
    M661_PARTWORK *partWork;
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_MODEL *model;
    s16 result;

    result = -1;
    model = &Hu3DData[lbl_1_bss_2FE4.id[no]];
    particle = model->hookData;
    partWork = particle->work;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->scale <= 0.0f) {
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

void fn_1_44F8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    M661_PARTWORK *work;
    s16 color;
    s16 i;

    work = particle->work;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time != 0) {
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
                data->scale = 0.0f;
            }
            data->color.a = color;
            work[i].scaleSpeed *= work[i].scaleMul;
            data->scale += work[i].scaleSpeed;
            if (--data->time < 1) {
                data->scale = 0.0f;
                data->time = 0;
            }
            DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
        }
    }
}

void fn_1_4918(M661_PLAYER *player, s16 type)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type == 0 || type == 1 || type == 6) {
        if (lbl_1_bss_196C.panPosMax >= player->pos.x && lbl_1_bss_196C.panPosMin <= player->pos.x) {
            panRate = (lbl_1_bss_196C.panMax - lbl_1_bss_196C.panMin) / (lbl_1_bss_196C.panPosMax - lbl_1_bss_196C.panPosMin);
            ofs = player->pos.x - lbl_1_bss_196C.panPosMin;
            ofs *= panRate;
            pan = ofs;
            pan += lbl_1_bss_196C.panMin;
        } else if (lbl_1_bss_196C.panPosMax < player->pos.x) {
            pan = lbl_1_bss_196C.panMax;
        } else if (lbl_1_bss_196C.panPosMin > player->pos.x) {
            pan = lbl_1_bss_196C.panMin;
        }
    }
    if (type == 0 || type == 2) {
        if (lbl_1_bss_196C.volPosMax >= player->pos.z && lbl_1_bss_196C.volPosMin <= player->pos.z) {
            volRate = (lbl_1_bss_196C.volMax - lbl_1_bss_196C.volMin) / (lbl_1_bss_196C.volPosMax - lbl_1_bss_196C.volPosMin);
            ofs = player->pos.z - lbl_1_bss_196C.volPosMin;
            ofs *= volRate;
            vol = ofs;
            vol += lbl_1_bss_196C.volMin;
        } else if (lbl_1_bss_196C.volPosMax < player->pos.z) {
            vol = lbl_1_bss_196C.volMax;
        } else if (lbl_1_bss_196C.volPosMin > player->pos.z) {
            vol = lbl_1_bss_196C.volMin;
        }
    }
    if (type == 2 || type == 3 || type == 4 || type == 5) {
        pan = lbl_1_bss_196C.panMin + (lbl_1_bss_196C.panMax - lbl_1_bss_196C.panMin) / 2;
    }
    if (type == 1 || type == 3) {
        vol = lbl_1_bss_196C.volMin + (lbl_1_bss_196C.volMax - lbl_1_bss_196C.volMin) / 2;
    }
    if (type == 4) {
        vol = lbl_1_bss_196C.volMin;
    }
    if (type == 5 || type == 6) {
        vol = lbl_1_bss_196C.volMax;
    }
    CharModelVoicePanSet(player->charNo, pan);
    CharModelVoiceVolSet(player->charNo, vol);
}

void fn_1_4D1C(void)
{
    s16 i;

    lbl_1_bss_196C.bgmNo = -1;
    lbl_1_bss_196C.jingleNo = -1;
    lbl_1_bss_196C.bgmId = 85;
    lbl_1_bss_196C.jingleId = -1;
    lbl_1_bss_196C.panMin = 32;
    lbl_1_bss_196C.panMax = 96;
    lbl_1_bss_196C.panPosMin = -800.0f;
    lbl_1_bss_196C.panPosMax = 800.0f;
    lbl_1_bss_196C.volMin = 32;
    lbl_1_bss_196C.volMax = 110;
    lbl_1_bss_196C.volPosMin = -800.0f;
    lbl_1_bss_196C.volPosMax = 800.0f;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_196C.seF[i] = -1;
        lbl_1_bss_196C.seNo[i] = -1;
    }
}

void fn_1_4E60(void)
{
    if (lbl_1_bss_196C.jingleId != -1 && lbl_1_bss_196C.jingleNo == -1) {
        lbl_1_bss_196C.jingleNo = HuAudJinglePlay(lbl_1_bss_196C.jingleId);
    }
}

void fn_1_4EC4(void)
{
    if (lbl_1_bss_196C.bgmNo == -1) {
        lbl_1_bss_196C.bgmNo = HuAudBGMPlay(lbl_1_bss_196C.bgmId);
    }
}

void fn_1_4F14(s16 bgmF, s16 speed)
{
    s16 no = bgmF ? lbl_1_bss_196C.bgmNo : lbl_1_bss_196C.jingleNo;

    if (no != -1) {
        HuAudSStreamFadeOut(no, speed);
        if (bgmF) {
            lbl_1_bss_196C.bgmNo = -1;
        } else {
            lbl_1_bss_196C.jingleNo = -1;
        }
    }
}

void fn_1_4FC0(s16 bgmF)
{
    s16 no;

    if (bgmF) {
        no = lbl_1_bss_196C.bgmNo;
    } else {
        no = lbl_1_bss_196C.jingleNo;
    }
    HuAudSStreamStop(no);
}

s16 lbl_1_data_F6[3] = { 0x843, 0x844, 0x845 };

void fn_1_5020(s16 no, s16 type, HuVecF *pos)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type <= 5) {
        if (type == 0 || type == 1) {
            if (lbl_1_bss_196C.panPosMax >= pos->x && lbl_1_bss_196C.panPosMin <= pos->x) {
                panRate = (lbl_1_bss_196C.panMax - lbl_1_bss_196C.panMin) / (lbl_1_bss_196C.panPosMax - lbl_1_bss_196C.panPosMin);
                ofs = pos->x - lbl_1_bss_196C.panPosMin;
                ofs *= panRate;
                pan = ofs;
                pan += lbl_1_bss_196C.panMin;
            } else if (lbl_1_bss_196C.panPosMax < pos->x) {
                pan = lbl_1_bss_196C.panMax;
            } else if (lbl_1_bss_196C.panPosMin > pos->x) {
                pan = lbl_1_bss_196C.panMin;
            }
        }
        if (type == 0 || type == 2) {
            if (lbl_1_bss_196C.volPosMax >= pos->z && lbl_1_bss_196C.volPosMin <= pos->z) {
                volRate = (lbl_1_bss_196C.volMax - lbl_1_bss_196C.volMin) / (lbl_1_bss_196C.volPosMax - lbl_1_bss_196C.volPosMin);
                ofs = pos->z - lbl_1_bss_196C.volPosMin;
                ofs *= volRate;
                vol = ofs;
                vol += lbl_1_bss_196C.volMin;
            } else if (lbl_1_bss_196C.volPosMax < pos->z) {
                vol = lbl_1_bss_196C.volMax;
            } else if (lbl_1_bss_196C.volPosMin > pos->z) {
                vol = lbl_1_bss_196C.volMin;
            }
        }
        if (type == 2 || type == 3 || type == 4 || type == 5) {
            pan = lbl_1_bss_196C.panMin + (lbl_1_bss_196C.panMax - lbl_1_bss_196C.panMin) / 2;
        }
        if (type == 1 || type == 3) {
            vol = lbl_1_bss_196C.volMin + (lbl_1_bss_196C.volMax - lbl_1_bss_196C.volMin) / 2;
        }
        if (type == 4) {
            vol = lbl_1_bss_196C.volMin;
        }
        if (type == 5) {
            vol = lbl_1_bss_196C.volMax;
        }
        lbl_1_bss_196C.seF[no] = 1;
        lbl_1_bss_196C.seNo[no] = HuAudFXPlayVolPan(lbl_1_data_F6[no], vol, pan);
    }
}

void fn_1_5444(s16 no, s16 pan)
{
    if (lbl_1_bss_196C.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_196C.seNo[no]) == 2) {
        HuAudFXPanning(lbl_1_bss_196C.seNo[no], pan);
    }
}

void fn_1_54D4(s16 no, s16 pitch)
{
    if (lbl_1_bss_196C.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_196C.seNo[no]) == 2) {
        HuAudFXPitchSet(lbl_1_bss_196C.seNo[no], pitch);
    }
}

void fn_1_5564(s16 no, s16 vol)
{
    if (lbl_1_bss_196C.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_196C.seNo[no]) == 2) {
        HuAudFXVolSet(lbl_1_bss_196C.seNo[no], vol);
    }
}

void fn_1_55F4(s16 no)
{
    if (lbl_1_bss_196C.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_196C.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_196C.seNo[no]) == 3)) {
        lbl_1_bss_196C.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_196C.seNo[no]);
    }
}

void fn_1_56BC(s16 no)
{
    if (lbl_1_bss_196C.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_196C.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_196C.seNo[no]) == 3)) {
        lbl_1_bss_196C.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_196C.seNo[no]);
    }
}

void fn_1_5784(void)
{
    HuAudAllStop();
}

