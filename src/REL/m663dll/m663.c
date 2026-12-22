#include "REL/m663dll/m663.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_15A0;
M663_CAMERAWORK lbl_1_bss_1428;
M663_LIGHT lbl_1_bss_13EC;
M663_SHADOW lbl_1_bss_139C;
M663_PROJECTION lbl_1_bss_1378;
M663_PARTICLE lbl_1_bss_1368;
M663_MODEL lbl_1_bss_750[M663_MODEL_MAX];
M663_MOTION lbl_1_bss_688[2];
M663_PLAYER lbl_1_bss_4F0[2];
M663_GAME lbl_1_bss_424;
M663_ACTOR lbl_1_bss_418;
M663_UNK378 lbl_1_bss_378[5];
M663_UNK350 lbl_1_bss_350[2];
M663_UNK120 lbl_1_bss_120[14];
M663_UNK0 lbl_1_bss_0[6];

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_124,
    fn_1_2A4,
    fn_1_2D0,
    fn_1_2FC,
    fn_1_328,
    fn_1_354,
    fn_1_380,
    fn_1_3AC,
    fn_1_3D8,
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
    lbl_1_bss_15A0 = MgActorObjectSetup();
    omAddObjEx(lbl_1_bss_15A0, 0x7FDA, 0, 0, -1, omOutView);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(2, 1000);
    MgSeqModeDelaySet(7, 1000);
    MgSeqModeDelaySet(2, -5536);
}

void fn_1_124(s16 mode, s16 frameNo)
{
    memset(&lbl_1_bss_1428, 0, sizeof(lbl_1_bss_1428));
    memset(&lbl_1_bss_13EC, 0, sizeof(lbl_1_bss_13EC));
    memset(&lbl_1_bss_139C, 0, sizeof(lbl_1_bss_139C));
    memset(&lbl_1_bss_1378, 0, sizeof(lbl_1_bss_1378));
    memset(&lbl_1_bss_1368, 0, sizeof(lbl_1_bss_1368));
    memset(&lbl_1_bss_750, 0, sizeof(lbl_1_bss_750));
    memset(&lbl_1_bss_688, 0, sizeof(lbl_1_bss_688));
    memset(&lbl_1_bss_4F0, 0, sizeof(lbl_1_bss_4F0));
    memset(&lbl_1_bss_424, 0, sizeof(lbl_1_bss_424));
    memset(&lbl_1_bss_418, 0, sizeof(lbl_1_bss_418));
    memset(&lbl_1_bss_378, 0, sizeof(lbl_1_bss_378));
    memset(&lbl_1_bss_350, 0, sizeof(lbl_1_bss_350));
    memset(&lbl_1_bss_120, 0, sizeof(lbl_1_bss_120));
    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_424.time = GWMgTimeGet();
    fn_1_17E0(0);
    fn_1_1CC4();
    fn_1_2104();
    Hu3DBGColorSet(0, 0, 0);
    fn_1_9EC8();
    fn_1_5D14();
    MgSeqModeNext();
}

void fn_1_2A4(s16 mode, s16 frameNo)
{
    if (fn_1_A464()) {
        MgSeqModeNext();
    }
}

void fn_1_2D0(s16 mode, s16 frameNo)
{
    if (fn_1_A4A8()) {
        MgSeqModeNext();
    }
}

void fn_1_2FC(s16 mode, s16 frameNo)
{
    if (fn_1_6804()) {
        MgSeqModeNext();
    }
}

void fn_1_328(s16 mode, s16 frameNo)
{
    if (fn_1_BCC8()) {
        MgSeqModeNext();
    }
}

void fn_1_354(s16 mode, s16 frameNo)
{
    if (fn_1_BD14()) {
        MgSeqModeNext();
    }
}

void fn_1_380(s16 mode, s16 frameNo)
{
    if (fn_1_BD58()) {
        MgSeqModeNext();
    }
}

void fn_1_3AC(s16 mode, s16 frameNo)
{
    if (fn_1_BFC0()) {
        MgSeqModeNext();
    }
}

void fn_1_3D8(s16 mode, s16 frameNo)
{
    if (fn_1_BFE8()) {
        MgSeqModeNext();
    }
}

void fn_1_404(OMOBJ *obj)
{
}

void fn_1_408(void)
{
    s16 order[2] = { -1, -1 };
    HuVecF pos[2] = { { -150.0f, 10.0f, -100.0f }, { 150.0f, 10.0f, -100.0f } };
    HuVecF rot[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
    s16 i;
    s16 grpNo;

    for (i = 0, grpNo = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if ((grpNo == 0 || grpNo == 1) && order[grpNo] == -1) {
            order[grpNo] = i;
        }
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_4F0[i].playerNo = order[i];
        lbl_1_bss_4F0[i].no = i;
        lbl_1_bss_4F0[i].charNo = GwPlayerConf[order[i]].charNo;
        lbl_1_bss_4F0[i].padNo = GwPlayerConf[order[i]].padNo;
        lbl_1_bss_4F0[i].grpNo = GwPlayerConf[order[i]].grpNo;
        lbl_1_bss_4F0[i].comF = GwPlayerConf[order[i]].type;
        lbl_1_bss_4F0[i].comDif = GwPlayerConf[order[i]].comDif;
        lbl_1_bss_4F0[i].pos = pos[i];
        lbl_1_bss_4F0[i].rot = rot[i];
        lbl_1_bss_4F0[i].unk1C = -1;
    }
}

void fn_1_EF0(void)
{
    u32 motFile[8] = { DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x02), DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x07),
        DATANUM(DATA_mariomot, 0x24), DATANUM(DATA_mariomot, 0x25), DATANUM(DATA_mariomot, 0x20), DATANUM(DATA_mariomot, 0x36) };
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            lbl_1_bss_688[i].motId[j] = CharMotionCreate(lbl_1_bss_4F0[i].charNo, motFile[j]);
        }
    }
}

void fn_1_754(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4F0[i].comF != 0 || lbl_1_bss_4F0[i].unk1B != 0) {
            memset(&lbl_1_bss_4F0[i], 0, sizeof(M663_PAD));
        } else {
            lbl_1_bss_4F0[i].pad.btn = HuPadBtn[lbl_1_bss_4F0[i].padNo];
            lbl_1_bss_4F0[i].pad.btnDown = HuPadBtnDown[lbl_1_bss_4F0[i].padNo];
            lbl_1_bss_4F0[i].pad.btnRep = HuPadBtnRep[lbl_1_bss_4F0[i].padNo];
            lbl_1_bss_4F0[i].pad.stkX = (HuPadStkX[lbl_1_bss_4F0[i].padNo] > 0) ? HuPadStkX[lbl_1_bss_4F0[i].padNo]
                : ((HuPadStkX[lbl_1_bss_4F0[i].padNo] * -1 < 10) ? 0 : HuPadStkX[lbl_1_bss_4F0[i].padNo]);
            lbl_1_bss_4F0[i].pad.stkY = (s8)HuPadStkY[lbl_1_bss_4F0[i].padNo];
            lbl_1_bss_4F0[i].pad.subStkX = (s8)HuPadSubStkX[lbl_1_bss_4F0[i].padNo];
            lbl_1_bss_4F0[i].pad.subStkY = (s8)HuPadSubStkY[lbl_1_bss_4F0[i].padNo];
            lbl_1_bss_4F0[i].pad.trigL = HuPadTrigL[lbl_1_bss_4F0[i].padNo];
            lbl_1_bss_4F0[i].pad.trigR = HuPadTrigR[lbl_1_bss_4F0[i].padNo];
            lbl_1_bss_4F0[i].pad.dStk = HuPadDStk[lbl_1_bss_4F0[i].padNo];
            lbl_1_bss_4F0[i].pad.dStkRep = HuPadDStkRep[lbl_1_bss_4F0[i].padNo];
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_424.pad[i].btn = HuPadBtn[i];
        lbl_1_bss_424.pad[i].btnDown = HuPadBtnDown[i];
        lbl_1_bss_424.pad[i].btnRep = HuPadBtnRep[i];
        lbl_1_bss_424.pad[i].stkX = (s8)HuPadStkX[i];
        lbl_1_bss_424.pad[i].stkY = (s8)HuPadStkY[i];
        lbl_1_bss_424.pad[i].subStkX = (s8)HuPadSubStkX[i];
        lbl_1_bss_424.pad[i].subStkY = (s8)HuPadSubStkY[i];
        lbl_1_bss_424.pad[i].trigL = HuPadTrigL[i];
        lbl_1_bss_424.pad[i].trigR = HuPadTrigR[i];
        lbl_1_bss_424.pad[i].dStk = HuPadDStk[i];
        lbl_1_bss_424.pad[i].dStkRep = HuPadDStkRep[i];
    }
}

void fn_1_D14(void)
{
    s32 i;

    for (i = 2; i < M663_MODEL_MAX; i++) {
        Hu3DModelPosSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_750[i].pos.x, lbl_1_bss_750[i].pos.y, lbl_1_bss_750[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_750[i].rot.x, lbl_1_bss_750[i].rot.y, lbl_1_bss_750[i].rot.z);
    }
    for (i = 0; i <= 1; i++) {
        if (lbl_1_bss_4F0[i].unk58 == 0 || lbl_1_bss_4F0[i].unk58 == 2) {
            Hu3DModelPosSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_4F0[i].pos.x, lbl_1_bss_4F0[i].pos.y, lbl_1_bss_4F0[i].pos.z);
            Hu3DModelRotSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_4F0[i].rot.x, lbl_1_bss_4F0[i].rot.y, lbl_1_bss_4F0[i].rot.z);
        }
    }
}

void fn_1_FE8(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_688[i].no != lbl_1_bss_688[i].curNo) {
            Hu3DMotionSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_688[i].motId[lbl_1_bss_688[i].no]);
            lbl_1_bss_688[i].curNo = lbl_1_bss_688[i].no;
            lbl_1_bss_688[i].maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_750[i].mdlId);
        }
        if (lbl_1_bss_688[i].speed != lbl_1_bss_688[i].curSpeed) {
            Hu3DMotionSpeedSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_688[i].speed);
            lbl_1_bss_688[i].curSpeed = lbl_1_bss_688[i].speed;
        }
        if (lbl_1_bss_688[i].attr != lbl_1_bss_688[i].curAttr) {
            Hu3DModelAttrSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_688[i].attr);
            lbl_1_bss_688[i].curAttr = lbl_1_bss_688[i].attr;
        }
        if (lbl_1_bss_688[i].attrReset != 0) {
            Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, lbl_1_bss_688[i].attrReset);
            lbl_1_bss_688[i].attrReset = ~lbl_1_bss_688[i].attrReset;
            lbl_1_bss_688[i].curAttr = lbl_1_bss_688[i].attr = lbl_1_bss_688[i].attr & lbl_1_bss_688[i].attrReset;
            lbl_1_bss_688[i].attrReset = 0;
        }
        if (lbl_1_bss_688[i].time != lbl_1_bss_688[i].curTime) {
            Hu3DMotionTimeSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_688[i].time);
        }
        switch (lbl_1_bss_688[i].shiftMode) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_688[i].motId[lbl_1_bss_688[i].shiftNo], lbl_1_bss_688[i].shiftStart,
                    lbl_1_bss_688[i].shiftEnd, lbl_1_bss_688[i].shiftAttr);
                lbl_1_bss_688[i].shiftMaxTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_750[i].mdlId);
                lbl_1_bss_688[i].shiftMode = 2;
                break;
            case 2:
                lbl_1_bss_688[i].shiftTime = Hu3DMotionShiftTimeGet(lbl_1_bss_750[i].mdlId);
                if (lbl_1_bss_688[i].shiftTime >= lbl_1_bss_688[i].shiftEnd - 1.0f) {
                    lbl_1_bss_688[i].shiftMode = 3;
                }
                break;
            case 3:
                lbl_1_bss_688[i].shiftMode = 0;
                break;
        }
        if (lbl_1_bss_688[i].shiftMode == 0) {
            lbl_1_bss_688[i].time = Hu3DMotionTimeGet(lbl_1_bss_750[i].mdlId);
            lbl_1_bss_688[i].curTime = lbl_1_bss_688[i].time;
        } else {
            lbl_1_bss_688[i].curTime = lbl_1_bss_688[i].time = -1.0f;
        }
        lbl_1_bss_688[i].endF = Hu3DMotionEndCheck(lbl_1_bss_750[i].mdlId);
        if (lbl_1_bss_688[i].endF != 0 && lbl_1_bss_688[i].nextF != 0) {
            lbl_1_bss_688[i].endF = 0;
            lbl_1_bss_688[i].nextF = 0;
            lbl_1_bss_688[i].no = lbl_1_bss_688[i].nextNo;
            lbl_1_bss_688[i].time = lbl_1_bss_688[i].nextTime;
            lbl_1_bss_688[i].attr = lbl_1_bss_688[i].nextAttr;
            lbl_1_bss_688[i].attrReset = lbl_1_bss_688[i].nextAttrReset;
        }
    }
}

void fn_1_17E0(s16 no)
{
    M663_CAMERAINIT camInit[4] = {
        { { 0.0f, 260.0f, 25.0f }, { -37.7f, 0.0f, 0.0f }, 3026.3f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 25.5f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    };
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

    lbl_1_bss_1428.cam[no].no = no;
    lbl_1_bss_1428.cam[no].center.x = camInit[no].center.x;
    lbl_1_bss_1428.cam[no].center.y = camInit[no].center.y;
    lbl_1_bss_1428.cam[no].center.z = camInit[no].center.z;
    lbl_1_bss_1428.cam[no].rot.x = camInit[no].rot.x;
    lbl_1_bss_1428.cam[no].rot.y = camInit[no].rot.y;
    lbl_1_bss_1428.cam[no].rot.z = camInit[no].rot.z;
    lbl_1_bss_1428.cam[no].zoom = camInit[no].zoom;
    lbl_1_bss_1428.cam[no].aspect = camInit[no].aspect;
    lbl_1_bss_1428.cam[no].vpX = camInit[no].vpX;
    lbl_1_bss_1428.cam[no].vpY = camInit[no].vpY;
    lbl_1_bss_1428.cam[no].vpW = camInit[no].vpW;
    lbl_1_bss_1428.cam[no].vpH = camInit[no].vpH;
    lbl_1_bss_1428.cam[no].fov = camInit[no].fov;
    Hu3DCameraCreate(camBit[no]);
    Hu3DCameraViewportSet(camBit[no], lbl_1_bss_1428.cam[no].vpX, lbl_1_bss_1428.cam[no].vpY, lbl_1_bss_1428.cam[no].vpW, lbl_1_bss_1428.cam[no].vpH, 0.0f,
        1.0f);
    Hu3DCameraPerspectiveSet(camBit[no], lbl_1_bss_1428.cam[no].fov, 20.0f, 30000.0f, lbl_1_bss_1428.cam[no].aspect);
    Center.x = camInit[no].center.x;
    Center.y = camInit[no].center.y;
    Center.z = camInit[no].center.z;
    CRot.x = camInit[no].rot.x;
    CRot.y = camInit[no].rot.y;
    CRot.z = camInit[no].rot.z;
    CZoom = camInit[no].zoom;
    fn_1_1C90(no);
}

void fn_1_1C90(s16 no)
{
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };
}

void fn_1_1CC4(void)
{
    Hu3DLighInit();
    lbl_1_bss_13EC.pos.x = 0.0f;
    lbl_1_bss_13EC.pos.y = 0.0f;
    lbl_1_bss_13EC.pos.z = 0.0f;
    lbl_1_bss_13EC.target.x = 0.0f;
    lbl_1_bss_13EC.target.y = 0.0f;
    lbl_1_bss_13EC.target.z = 0.0f;
    lbl_1_bss_13EC.rot.x = -70.0f;
    lbl_1_bss_13EC.rot.y = 0.0f;
    lbl_1_bss_13EC.rot.z = 0.0f;
    lbl_1_bss_13EC.dist = 1000.0f;
    lbl_1_bss_13EC.color.r = 255;
    lbl_1_bss_13EC.color.g = 255;
    lbl_1_bss_13EC.color.b = 255;
    lbl_1_bss_13EC.color.a = 255;
    PSVECSubtract(&lbl_1_bss_13EC.target, &lbl_1_bss_13EC.pos, &lbl_1_bss_13EC.dir);
    lbl_1_bss_13EC.id = Hu3DGLightCreateV(&lbl_1_bss_13EC.pos, &lbl_1_bss_13EC.dir, &lbl_1_bss_13EC.color);
    fn_1_1E98();
    Hu3DGLightStaticSet(lbl_1_bss_13EC.id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_13EC.id);
}

void fn_1_1E98(void)
{
    lbl_1_bss_13EC.pos.x = lbl_1_bss_13EC.target.x
        + (lbl_1_bss_13EC.dist * (cos((M_PI * lbl_1_bss_13EC.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_13EC.rot.y) / 180.0)));
    lbl_1_bss_13EC.pos.y = lbl_1_bss_13EC.target.y + (lbl_1_bss_13EC.dist * -sin((M_PI * lbl_1_bss_13EC.rot.x) / 180.0));
    lbl_1_bss_13EC.pos.z = lbl_1_bss_13EC.target.z
        + (lbl_1_bss_13EC.dist * (cos((M_PI * lbl_1_bss_13EC.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_13EC.rot.y) / 180.0)));
    PSVECSubtract(&lbl_1_bss_13EC.target, &lbl_1_bss_13EC.pos, &lbl_1_bss_13EC.dir);
    PSVECNormalize(&lbl_1_bss_13EC.dir, &lbl_1_bss_13EC.dir);
    Hu3DGLightPosSetV(lbl_1_bss_13EC.id, &lbl_1_bss_13EC.pos, &lbl_1_bss_13EC.dir);
    Hu3DGLightColorSet(lbl_1_bss_13EC.id, lbl_1_bss_13EC.color.r, lbl_1_bss_13EC.color.g, lbl_1_bss_13EC.color.b, lbl_1_bss_13EC.color.a);
}

void fn_1_2104(void)
{
    Hu3DShadowCreate(5.0f, 16000.0f, 21000.0f);
    Hu3DShadowSizeSet(480);
    lbl_1_bss_139C.rot.x = -90.0f;
    lbl_1_bss_139C.rot.y = 0.0f;
    lbl_1_bss_139C.rot.z = 0.0f;
    lbl_1_bss_139C.target.x = 0.0f;
    lbl_1_bss_139C.target.y = -100.0f;
    lbl_1_bss_139C.target.z = 0.0f;
    lbl_1_bss_139C.tpLvl = 0.4f;
    lbl_1_bss_139C.dist = 21000.0f;
    fn_1_2214();
}

void fn_1_2214(void)
{
    lbl_1_bss_139C.pos.x = lbl_1_bss_139C.target.x
        + (lbl_1_bss_139C.dist * (cos((M_PI * lbl_1_bss_139C.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_139C.rot.y) / 180.0)));
    lbl_1_bss_139C.pos.y = lbl_1_bss_139C.target.y + (lbl_1_bss_139C.dist * -sin((M_PI * lbl_1_bss_139C.rot.x) / 180.0));
    lbl_1_bss_139C.pos.z = lbl_1_bss_139C.target.z
        + (lbl_1_bss_139C.dist * (cos((M_PI * lbl_1_bss_139C.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_139C.rot.y) / 180.0)));
    lbl_1_bss_139C.up.x = sin((M_PI * lbl_1_bss_139C.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_139C.rot.y) / 180.0);
    lbl_1_bss_139C.up.y = cos((M_PI * lbl_1_bss_139C.rot.x) / 180.0);
    lbl_1_bss_139C.up.z = sin((M_PI * lbl_1_bss_139C.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_139C.rot.y) / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_139C.tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_139C.pos, &lbl_1_bss_139C.up, &lbl_1_bss_139C.target);
}

void fn_1_2538(void)
{
    s16 i;

    lbl_1_bss_1378.id = Hu3DProjectionCreate(HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m663, 0x23), HU_MEMNUM_OVL, HEAP_MODEL)), 1.0f, 20.0f, 30000.0f);
    lbl_1_bss_1378.target.x = 0.0f;
    lbl_1_bss_1378.target.y = 50.0f;
    lbl_1_bss_1378.target.z = 0.0f;
    lbl_1_bss_1378.rot.x = 0.0f;
    lbl_1_bss_1378.rot.y = 0.0f;
    lbl_1_bss_1378.rot.z = 0.0f;
    lbl_1_bss_1378.dist = 5000.0f;
    lbl_1_bss_1378.tpLvl = 1.0f;
    for (i = 0; i < M663_MODEL_MAX; i++) {
        if (i != 2 && (i < 26 || i > 78) && i != 80 && i != 81 && i != 82 && i != 83) {
            Hu3DModelProjectionSet(lbl_1_bss_750[i].mdlId, lbl_1_bss_1378.id);
        }
    }
    fn_1_2700();
}

void fn_1_2700(void)
{
    HuVecF pos;
    HuVecF up;

    pos.x = lbl_1_bss_1378.target.x + (lbl_1_bss_1378.dist * (cos((M_PI * lbl_1_bss_1378.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_1378.rot.y) / 180.0)));
    pos.y = lbl_1_bss_1378.target.y + (lbl_1_bss_1378.dist * -sin((M_PI * lbl_1_bss_1378.rot.x) / 180.0));
    pos.z = lbl_1_bss_1378.target.z + (lbl_1_bss_1378.dist * (cos((M_PI * lbl_1_bss_1378.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_1378.rot.y) / 180.0)));
    up.x = sin((M_PI * lbl_1_bss_1378.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_1378.rot.y) / 180.0);
    up.y = cos((M_PI * lbl_1_bss_1378.rot.x) / 180.0);
    up.z = sin((M_PI * lbl_1_bss_1378.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_1378.rot.y) / 180.0);
    Hu3DProjectionPosSet(lbl_1_bss_1378.id, &pos, &up, &lbl_1_bss_1378.target);
    Hu3DProjectionTPLvlSet(lbl_1_bss_1378.id, lbl_1_bss_1378.tpLvl);
}

void fn_1_2A00(void)
{
    s16 i;
    HuVecF pos;

    fontcolor = 15;
    for (i = 0; i < 2; i++) {
        pos.x = lbl_1_bss_4F0[i].pos.x;
        pos.y = lbl_1_bss_4F0[i].pos.y;
        pos.z = lbl_1_bss_4F0[i].pos.z;
        MgActorPosSetRaw(lbl_1_bss_418.player[i]->actor, &pos);
        lbl_1_bss_418.player[i]->actor->rotY = lbl_1_bss_4F0[i].rot.y;
        lbl_1_bss_750[i].pos = lbl_1_bss_4F0[i].pos;
        lbl_1_bss_750[i].rot = lbl_1_bss_4F0[i].rot;
    }
    fn_1_D14();
    fn_1_FE8();
    fn_1_1C90(0);
    fn_1_1E98();
    fn_1_2214();
    fn_1_2700();
}

void fn_1_3588(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4F0[i].unk58 != 0) {
            if (lbl_1_bss_4F0[i].unk1B != 0) {
                MgPlayerPadSet(lbl_1_bss_418.player[i], 0, 0, 0, 0);
            } else if (lbl_1_bss_4F0[i].comF != 0) {
                MgPlayerPadSet(lbl_1_bss_418.player[i], lbl_1_bss_4F0[i].comStkX, lbl_1_bss_4F0[i].comStkY, lbl_1_bss_4F0[i].comBtnDown,
                    lbl_1_bss_4F0[i].comBtn);
            }
            MgActorPosGet(lbl_1_bss_418.player[i]->actor, &pos);
            lbl_1_bss_4F0[i].unk40.x = pos.x;
            lbl_1_bss_4F0[i].unk40.y = pos.y;
            lbl_1_bss_4F0[i].unk40.z = pos.z;
            lbl_1_bss_4F0[i].unk5C = lbl_1_bss_4F0[i].unk5A;
            lbl_1_bss_4F0[i].unk5A = -1;
            if (lbl_1_bss_4F0[i].unk60 != lbl_1_bss_4F0[i].unk5E || lbl_1_bss_4F0[i].unk5E == -1) {
                lbl_1_bss_4F0[i].unk62 = 0;
            }
            lbl_1_bss_4F0[i].unk60 = lbl_1_bss_4F0[i].unk5E;
            lbl_1_bss_4F0[i].unk5E = -1;
        }
    }
    MgActorExec();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4F0[i].unk58 != 0) {
            MgActorPosGet(lbl_1_bss_418.player[i]->actor, &pos);
            lbl_1_bss_4F0[i].pos.x = pos.x;
            lbl_1_bss_4F0[i].pos.y = pos.y;
            lbl_1_bss_4F0[i].pos.z = pos.z;
            lbl_1_bss_4F0[i].rot.y = lbl_1_bss_418.player[i]->actor->rotY;
        }
    }
}

/* A distance that never goes negative the way retail computes it (m541's M541_DIST). */
#define M663_DIST(a, b) ((((a) - (b)) > 0.0f) ? ((a) - (b)) : ((a) - (-1.0f * (b))))

s16 fn_1_38D4(float *value, float div, float start, float end)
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
    step = M663_DIST(start, end);
    start = M663_DIST(start, *value);
    if (step <= start) {
        *value = end;
        count = 0;
    }
    return count;
}

MGTIMER *fn_1_39F4(int type, int maxTime, int endTime, float x, float y)
{
    MGTIMER *timer;

    timer = MgTimerCreate(type);
    MgTimerParamSet(timer, maxTime * 60, endTime * 60, 0);
    MgTimerPosSet(timer, x, y);
    return timer;
}

void fn_1_3A68(MGTIMER *timer)
{
    MgTimerModeOnSet(timer, 1);
}

BOOL fn_1_3A94(MGTIMER *timer)
{
    return MgTimerDoneCheck(timer);
}

void fn_1_3ABC(MGTIMER *timer)
{
    MgTimerDispOff(timer);
    MgTimerKill(timer);
}

void fn_1_3AF4(s16 padNo, s16 min, s16 max)
{
    s16 i;

    if (HuPadTrigL[padNo] > 50) {
        if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            lbl_1_bss_424.unk72++;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_Y) {
            lbl_1_bss_424.unk72--;
        }
    }
    if (lbl_1_bss_424.unk72 < min) {
        lbl_1_bss_424.unk72 = max;
    }
    if (lbl_1_bss_424.unk72 > max) {
        lbl_1_bss_424.unk72 = min;
    }
    fn_1_3D8C(padNo, lbl_1_bss_424.unk72);
    if ((HuPadBtnDown[padNo] & PAD_BUTTON_X) && (HuPadBtnDown[padNo] & PAD_BUTTON_Y)) {
        for (i = min; i <= max; i++) {
            if (i >= 0 && i <= 1) {
                printf("OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f\n", i, lbl_1_bss_4F0[i].pos.x, lbl_1_bss_4F0[i].pos.y, lbl_1_bss_4F0[i].pos.z,
                    lbl_1_bss_4F0[i].rot.y);
            } else {
                printf("{{%.1ff,%.1ff,%.1ff},{0.0f,%.1ff,0.0f}},\n", i, lbl_1_bss_750[i].pos.x, lbl_1_bss_750[i].pos.y, lbl_1_bss_750[i].pos.z,
                    lbl_1_bss_750[i].rot.y);
            }
        }
    }
}

void fn_1_3D8C(s16 padNo, s16 no)
{
    float step = 5.0f;
    s16 x = 25;
    s16 y = 430;

    if (no >= 0 && no <= 1) {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_4F0[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_4F0[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_4F0[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_4F0[no].pos.z += step;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_4F0[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_4F0[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_4F0[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_4F0[no].pos.z += step;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_4F0[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_4F0[no].rot.y -= 90.0f;
        }
        print8(x, y, 1.5f, "OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_4F0[no].pos.x, lbl_1_bss_4F0[no].pos.y, lbl_1_bss_4F0[no].pos.z,
            lbl_1_bss_4F0[no].rot.y);
    } else {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_750[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_750[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_750[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_750[no].pos.z += step;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_750[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_750[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_750[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_750[no].pos.z += step;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_750[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_750[no].rot.y -= 90.0f;
        }
        print8(x, y, 1.5f, "    OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_750[no].pos.x, lbl_1_bss_750[no].pos.y, lbl_1_bss_750[no].pos.z,
            lbl_1_bss_750[no].rot.y);
    }
}

s16 fn_1_44F8(s16 mdlId, s16 lightId)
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

s16 fn_1_4610(s16 mdlId, s16 lightId)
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

float fn_1_46A8(float max)
{
    s32 value = max;
    value = frandmod(value);
    max = value;
    return max;
}

void fn_1_4720(void)
{
    u32 file[2] = { DATANUM(DATA_m663, 0x21), DATANUM(DATA_m663, 0x22) };
    s16 num[2] = { 500, 2 };
    s16 layer[2] = { 6, 7 };
    s16 cam[2] = { HU3D_CAM0, HU3D_CAM0 };
    s16 blend[2] = { 0, 0 };
    HU3D_PARTICLE_HOOK hook[2] = { fn_1_5294, fn_1_54C8 };
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 j;
    ANIMDATA *anim;

    for (i = 0; i < 2; i++) {
        lbl_1_bss_1368.num[i] = num[i];
        anim = HuSprAnimRead(HuDataSelHeapReadNum(file[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_1368.work[i] = HuMemDirectMallocNum(HEAP_HEAP, num[i] * sizeof(M663_PARTWORK), HU_MEMNUM_OVL);
        lbl_1_bss_1368.id[i] = Hu3DParticleCreate(anim, num[i]);
        Hu3DModelLayerSet(lbl_1_bss_1368.id[i], layer[i]);
        Hu3DParticleHookSet(lbl_1_bss_1368.id[i], hook[i]);
        Hu3DModelCameraSet(lbl_1_bss_1368.id[i], cam[i]);
        Hu3DParticleBlendModeSet(lbl_1_bss_1368.id[i], blend[i]);
        particle = Hu3DData[lbl_1_bss_1368.id[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_1368.work[i];
        particle->count = 0;
        for (j = 0, data = particle->data; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
            data->time = 0;
        }
    }
}

void fn_1_49F8(HuVecF *pos, float angle)
{
    M663_PARTWORK work;
    HuVecF vel;
    HuVecF p;
    float ang[4];
    float scale;
    float ofs;
    float speed;
    s16 time;
    s16 i;

    time = 1000;
    work.unk00 = 0;
    work.color.r = 255;
    work.color.g = 255;
    work.color.b = 255;
    work.color.a = 12;
    work.colorEnd.r = 255;
    work.colorEnd.g = 255;
    work.colorEnd.b = 255;
    work.colorEnd.a = 0;
    work.rotSpeed = 0.0f;
    work.alphaSpeed = -1.0f;
    work.colorSpeed = 0.0f;
    work.gravity = 0.0f;
    scale = 30.0f + fn_1_46A8(10.0f);
    work.scaleSpeed = 1.0f + (fn_1_46A8(20.0f) / 10.0f);
    work.scaleMul = 1.0f;
    ofs = fn_1_46A8(45.0f);
    ang[0] = angle + ofs;
    ang[1] = angle - ofs;
    ofs = 60.0f + fn_1_46A8(60.0f);
    ang[2] = angle + ofs;
    ang[3] = angle - ofs;
    for (i = 0; i < 2; i++) {
        p.x = pos->x + (60.0 * sin((M_PI * ang[i]) / 180.0));
        p.y = pos->y;
        p.z = pos->z + (60.0 * cos((M_PI * ang[i]) / 180.0));
        speed = fn_1_46A8(30.0f) / 10.0f;
        vel.x = speed * sin((M_PI * ang[i + 2]) / 180.0);
        vel.y = 0.0f;
        vel.z = speed * cos((M_PI * ang[i + 2]) / 180.0);
        work.velMul.x = 0.98f;
        work.velMul.y = 1.0f;
        work.velMul.z = 0.98f;
        fn_1_5094(0, -1, p, vel, scale, time, &work);
    }
}

void fn_1_4FA8(void)
{
    HuVecF vel = { 0.0f, 0.0f, 0.0f };
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    M663_PARTWORK work;
    s16 i;

    for (i = 0; i < 2; i++) {
        fn_1_5094(1, i, pos, vel, 0.0f, 1, &work);
    }
}

s16 fn_1_5094(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M663_PARTWORK *work)
{
    HU3D_PARTICLE_DATA *data;
    M663_PARTWORK *partWork;
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_MODEL *model;
    s16 result;

    result = -1;
    model = &Hu3DData[lbl_1_bss_1368.id[no]];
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

void fn_1_5294(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    M663_PARTWORK *work;
    s16 color;
    s16 i;

    work = particle->work;
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time-- > 0) {
            data->vel.x *= work[i].velMul.x;
            data->vel.y *= work[i].velMul.y;
            data->vel.z *= work[i].velMul.z;
            PSVECAdd(&data->vel, &data->pos, &data->pos);
            if ((data->time % 3) == 0) {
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

void fn_1_54C8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    M663_PARTWORK *work;
    s16 i;
    M663_PLAYER *player;

    work = particle->work;
    data = particle->data;
    if (lbl_1_bss_424.unk78 != 0) {
        return;
    }
    for (i = 0; i < particle->maxCnt; i++, data++) {
        player = &lbl_1_bss_4F0[data->parManId];
        if (player->unk68 != 0 && player->unk20 == 0 && lbl_1_bss_424.unk12 == 0 && lbl_1_bss_4F0[i ^ 1].unk6C == 0) {
            if (data->color.a + 16 >= 255) {
                data->color.a = 255;
            } else {
                data->color.a += 16;
            }
            if (data->time == 1) {
                data->time = 2;
            }
        } else {
            data->time = 1;
            if (data->color.a - 48 <= 0) {
                data->color.a = 0;
            } else {
                data->color.a -= 48;
            }
        }
        data->pos = player->pos;
        data->pos.y = 250.0f;
        data->scale += work[i].scaleSpeed;
        if (data->scale <= 70.0f) {
            data->scale = 70.0f;
            work[i].scaleSpeed = 3.0f;
        }
        if (data->scale >= 100.0f) {
            data->scale = 100.0f;
            work[i].scaleSpeed = -3.0f;
        }
        data->color.r = data->color.g = data->color.b = 255;
    }
}

void fn_1_56E8(HU3D_MODEL *model, Mtx *mtx)
{
    char objName[6][0x20] = { "kiri1", "kiri2", "kiri3", "kiri4", "kiri5", "kiri6" };
    s16 i;
    s16 j;
    HU3D_MODEL *modelP;
    M663_MODEL *mdl;
    Mtx trans;
    Mtx rot;

    Hu3DModelObjDrawInit();
    for (i = 80, j = 0; i <= 85; i++, j++) {
        mdl = &lbl_1_bss_750[i];
        modelP = &Hu3DData[mdl->mdlId];
        if (lbl_1_bss_0[j].unk02 < 2) {
            mtxRot(rot, modelP->rot.x, modelP->rot.y, modelP->rot.z);
            PSMTXTrans(trans, modelP->pos.x, modelP->pos.y, modelP->pos.z);
            PSMTXConcat(trans, rot, trans);
            mtxScaleCat(trans, mdl->scale, mdl->scale, mdl->scale);
            PSMTXConcat(trans, rot, trans);
            PSMTXConcat(*mtx, trans, trans);
            Hu3DModelObjDraw(mdl->mdlId, objName[j], trans);
        }
    }
}

void fn_1_584C(M663_PLAYER *player, s16 type)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type == 0 || type == 1 || type == 6) {
        if (lbl_1_bss_424.sound[0].posMax >= player->pos.x && lbl_1_bss_424.sound[0].posMin <= player->pos.x) {
            panRate = (lbl_1_bss_424.sound[0].max - lbl_1_bss_424.sound[0].min) / (lbl_1_bss_424.sound[0].posMax - lbl_1_bss_424.sound[0].posMin);
            ofs = player->pos.x - lbl_1_bss_424.sound[0].posMin;
            ofs *= panRate;
            pan = ofs;
            pan += lbl_1_bss_424.sound[0].min;
        } else if (lbl_1_bss_424.sound[0].posMax < player->pos.x) {
            pan = lbl_1_bss_424.sound[0].max;
        } else if (lbl_1_bss_424.sound[0].posMin > player->pos.x) {
            pan = lbl_1_bss_424.sound[0].min;
        }
    }
    if (type == 0 || type == 2) {
        if (lbl_1_bss_424.sound[1].posMax >= player->pos.z && lbl_1_bss_424.sound[1].posMin <= player->pos.z) {
            volRate = (lbl_1_bss_424.sound[1].max - lbl_1_bss_424.sound[1].min) / (lbl_1_bss_424.sound[1].posMax - lbl_1_bss_424.sound[1].posMin);
            ofs = player->pos.z - lbl_1_bss_424.sound[1].posMin;
            ofs *= volRate;
            vol = ofs;
            vol += lbl_1_bss_424.sound[1].min;
        } else if (lbl_1_bss_424.sound[1].posMax < player->pos.z) {
            vol = lbl_1_bss_424.sound[1].max;
        } else if (lbl_1_bss_424.sound[1].posMin > player->pos.z) {
            vol = lbl_1_bss_424.sound[1].min;
        }
    }
    if (type == 2 || type == 3 || type == 4 || type == 5) {
        pan = lbl_1_bss_424.sound[0].min + (lbl_1_bss_424.sound[0].max - lbl_1_bss_424.sound[0].min) / 2;
    }
    if (type == 1 || type == 3) {
        vol = lbl_1_bss_424.sound[1].min + (lbl_1_bss_424.sound[1].max - lbl_1_bss_424.sound[1].min) / 2;
    }
    if (type == 4) {
        vol = lbl_1_bss_424.sound[1].min;
    }
    if (type == 5 || type == 6) {
        vol = lbl_1_bss_424.sound[1].max;
    }
    CharModelVoicePanSet(player->charNo, pan);
    if (type != 5 && type != 6) {
        CharModelVoiceVolSet(player->charNo, vol);
    }
    if (player->unk30 == 1) {
        s32 seTbl[14] = { 0x243, 0x22B, 0x2BB, 0x31B, 0x2EB, 0x1E3, 0x303, 0x1FB, 0x2D3, 0x28B, 0x213, 0x2A3, 0x273, 0x25B };
        HuAudFXPlayVolPan(seTbl[player->charNo], vol, pan);
        player->unk30 = -1;
    }
}

void fn_1_5D14(void)
{
    s16 i;

    lbl_1_bss_424.bgmNo = -1;
    lbl_1_bss_424.jingleNo = -1;
    lbl_1_bss_424.bgmId = 0x55;
    lbl_1_bss_424.jingleId = -1;
    lbl_1_bss_424.sound[0].min = 48;
    lbl_1_bss_424.sound[0].max = 80;
    lbl_1_bss_424.sound[0].posMin = -550.0f;
    lbl_1_bss_424.sound[0].posMax = 550.0f;
    lbl_1_bss_424.sound[1].min = 80;
    lbl_1_bss_424.sound[1].max = 110;
    lbl_1_bss_424.sound[1].posMin = -550.0f;
    lbl_1_bss_424.sound[1].posMax = 550.0f;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_424.seF[i] = -1;
        lbl_1_bss_424.seNo[i] = -1;
    }
}

void fn_1_5E58(void)
{
    if (lbl_1_bss_424.jingleId != -1 && lbl_1_bss_424.jingleNo == -1) {
        lbl_1_bss_424.jingleNo = HuAudJinglePlay(lbl_1_bss_424.jingleId);
    }
}

void fn_1_5EBC(void)
{
    if (lbl_1_bss_424.bgmNo == -1) {
        lbl_1_bss_424.bgmNo = HuAudBGMPlay(lbl_1_bss_424.bgmId);
    }
}

void fn_1_5F0C(s16 bgmF, s16 speed)
{
    s16 no = bgmF ? lbl_1_bss_424.bgmNo : lbl_1_bss_424.jingleNo;

    if (no != -1) {
        HuAudSStreamFadeOut(no, speed);
        if (bgmF) {
            lbl_1_bss_424.bgmNo = -1;
        } else {
            lbl_1_bss_424.jingleNo = -1;
        }
    }
}

void fn_1_5FB8(s16 bgmF)
{
    s16 no;

    if (bgmF) {
        no = lbl_1_bss_424.bgmNo;
    } else {
        no = lbl_1_bss_424.jingleNo;
    }
    HuAudSStreamStop(no);
}

s16 lbl_1_data_F6[4] = { 0x84A, 0x84B, 0x84C, 0x84D };

void fn_1_6018(s16 no, s16 type, HuVecF *pos)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if ((no != 0 || lbl_1_bss_424.seF[no] == -1) && type <= 7) {
        if (type == 0 || type == 1 || type == 6) {
            if (lbl_1_bss_424.sound[0].posMax >= pos->x && lbl_1_bss_424.sound[0].posMin <= pos->x) {
                panRate = (lbl_1_bss_424.sound[0].max - lbl_1_bss_424.sound[0].min) / (lbl_1_bss_424.sound[0].posMax - lbl_1_bss_424.sound[0].posMin);
                ofs = pos->x - lbl_1_bss_424.sound[0].posMin;
                ofs *= panRate;
                pan = ofs;
                pan += lbl_1_bss_424.sound[0].min;
            } else if (lbl_1_bss_424.sound[0].posMax < pos->x) {
                pan = lbl_1_bss_424.sound[0].max;
            } else if (lbl_1_bss_424.sound[0].posMin > pos->x) {
                pan = lbl_1_bss_424.sound[0].min;
            }
        }
        if (type == 0 || type == 2) {
            if (lbl_1_bss_424.sound[1].posMax >= pos->z && lbl_1_bss_424.sound[1].posMin <= pos->z) {
                volRate = (lbl_1_bss_424.sound[1].max - lbl_1_bss_424.sound[1].min) / (lbl_1_bss_424.sound[1].posMax - lbl_1_bss_424.sound[1].posMin);
                ofs = pos->z - lbl_1_bss_424.sound[1].posMin;
                ofs *= volRate;
                vol = ofs;
                vol += lbl_1_bss_424.sound[1].min;
            } else if (lbl_1_bss_424.sound[1].posMax < pos->z) {
                vol = lbl_1_bss_424.sound[1].max;
            } else if (lbl_1_bss_424.sound[1].posMin > pos->z) {
                vol = lbl_1_bss_424.sound[1].min;
            }
        }
        if (type == 2 || type == 3 || type == 4 || type == 5) {
            pan = lbl_1_bss_424.sound[0].min + (lbl_1_bss_424.sound[0].max - lbl_1_bss_424.sound[0].min) / 2;
        }
        if (type == 1 || type == 3) {
            vol = lbl_1_bss_424.sound[1].min + (lbl_1_bss_424.sound[1].max - lbl_1_bss_424.sound[1].min) / 2;
        }
        if (type == 4) {
            vol = lbl_1_bss_424.sound[1].min;
        }
        if (type == 5 || type == 6 || type == 7) {
            vol = lbl_1_bss_424.sound[1].max;
        }
        if (type == 7) {
            pan = lbl_1_bss_424.sound[0].mid;
        }
        lbl_1_bss_424.seF[no] = 1;
        lbl_1_bss_424.seNo[no] = HuAudFXPlayVolPan(lbl_1_data_F6[no], vol, pan);
    }
}

void fn_1_64A4(s16 no, s16 pan)
{
    if (lbl_1_bss_424.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_424.seNo[no]) == 2) {
        HuAudFXPanning(lbl_1_bss_424.seNo[no], pan);
    }
}

void fn_1_6534(s16 no, s16 pitch)
{
    if (lbl_1_bss_424.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_424.seNo[no]) == 2) {
        HuAudFXPitchSet(lbl_1_bss_424.seNo[no], pitch);
    }
}

void fn_1_65C4(s16 no, s16 vol)
{
    if (lbl_1_bss_424.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_424.seNo[no]) == 2) {
        HuAudFXVolSet(lbl_1_bss_424.seNo[no], vol);
    }
}

void fn_1_6654(s16 no)
{
    if (lbl_1_bss_424.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_424.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_424.seNo[no]) == 3)) {
        lbl_1_bss_424.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_424.seNo[no]);
    }
}

void fn_1_671C(s16 no)
{
    if (lbl_1_bss_424.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_424.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_424.seNo[no]) == 3)) {
        lbl_1_bss_424.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_424.seNo[no]);
    }
}

void fn_1_67E4(void)
{
    HuAudAllStop();
}
