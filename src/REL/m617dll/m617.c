#include "REL/m617dll/m617.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_38E4;
M617_CAMERAWORK lbl_1_bss_379C;
M617_LIGHT lbl_1_bss_3760;
M617_SHADOW lbl_1_bss_3710;
M617_PARTICLE lbl_1_bss_3708;
M617_MODEL lbl_1_bss_E88[M617_MODEL_MAX];
M617_MOTION lbl_1_bss_DC0[2];
M617_PLAYER lbl_1_bss_AB0[2];
M617_GAME lbl_1_bss_9C8;
M617_ACTOR lbl_1_bss_9BC;
M617_PIECE lbl_1_bss_458[M617_PIECE_MAX];
M617_WALL lbl_1_bss_398[M617_WALL_MAX];
M617_UNK370 lbl_1_bss_370;
M617_UNK0 lbl_1_bss_0[22];

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_118,
    fn_1_280,
    fn_1_2AC,
    fn_1_2D8,
    fn_1_304,
    fn_1_330,
    fn_1_35C,
    fn_1_388,
    fn_1_3B4,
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
    lbl_1_bss_38E4 = MgActorObjectSetup();
    omAddObjEx(lbl_1_bss_38E4, 0x7FDA, 0, 0, -1, omOutView);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(2, 1000);
    MgSeqModeDelaySet(7, 1000);
}

void fn_1_118(s16 mode, s16 frameNo)
{
    memset(&lbl_1_bss_379C, 0, sizeof(lbl_1_bss_379C));
    memset(&lbl_1_bss_3760, 0, sizeof(lbl_1_bss_3760));
    memset(&lbl_1_bss_3710, 0, sizeof(lbl_1_bss_3710));
    memset(&lbl_1_bss_3708, 0, sizeof(lbl_1_bss_3708));
    memset(&lbl_1_bss_E88, 0, sizeof(lbl_1_bss_E88));
    memset(&lbl_1_bss_DC0, 0, sizeof(lbl_1_bss_DC0));
    memset(&lbl_1_bss_AB0, 0, sizeof(lbl_1_bss_AB0));
    memset(&lbl_1_bss_9C8, 0, sizeof(lbl_1_bss_9C8));
    memset(&lbl_1_bss_9BC, 0, sizeof(lbl_1_bss_9BC));
    memset(&lbl_1_bss_458, 0, sizeof(lbl_1_bss_458));
    memset(&lbl_1_bss_398, 0, sizeof(lbl_1_bss_398));
    memset(&lbl_1_bss_370, 0, sizeof(lbl_1_bss_370));
    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_9C8.time = GwMgTime;
    fn_1_1780(0);
    fn_1_20A4();
    Hu3DBGColorSet(0, 0, 0);
    fn_1_93D0();
    fn_1_51B4();
    MgSeqModeNext();
}

void fn_1_280(s16 mode, s16 frameNo)
{
    if (fn_1_A3BC()) {
        MgSeqModeNext();
    }
}

void fn_1_2AC(s16 mode, s16 frameNo)
{
    if (fn_1_A3FC()) {
        MgSeqModeNext();
    }
}

void fn_1_2D8(s16 mode, s16 frameNo)
{
    if (fn_1_5C3C()) {
        MgSeqModeNext();
    }
}

void fn_1_304(s16 mode, s16 frameNo)
{
    if (fn_1_D3CC()) {
        MgSeqModeNext();
    }
}

void fn_1_330(s16 mode, s16 frameNo)
{
    if (fn_1_D424()) {
        MgSeqModeNext();
    }
}

void fn_1_35C(s16 mode, s16 frameNo)
{
    if (fn_1_D474()) {
        MgSeqModeNext();
    }
}

void fn_1_388(s16 mode, s16 frameNo)
{
    if (fn_1_D6B0()) {
        MgSeqModeNext();
    }
}

void fn_1_3B4(s16 mode, s16 frameNo)
{
    if (fn_1_D6D4()) {
        MgSeqModeNext();
    }
}

void fn_1_3E0(OMOBJ *obj)
{
}

void fn_1_3E4(void)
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
        lbl_1_bss_AB0[i].playerNo = order[i];
        lbl_1_bss_AB0[i].no = i;
        lbl_1_bss_AB0[i].charNo = GwPlayerConf[order[i]].charNo;
        lbl_1_bss_AB0[i].padNo = GwPlayerConf[order[i]].padNo;
        lbl_1_bss_AB0[i].grpNo = GwPlayerConf[order[i]].grpNo;
        lbl_1_bss_AB0[i].comF = GwPlayerConf[order[i]].type;
        lbl_1_bss_AB0[i].comDif = GwPlayerConf[order[i]].comDif;
        lbl_1_bss_AB0[i].pos = pos[i];
        lbl_1_bss_AB0[i].rot = rot[i];
        lbl_1_bss_AB0[i].unk1C = -1;
    }
}

void fn_1_730(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_AB0[i].comF != 0 || lbl_1_bss_AB0[i].unk1B != 0) {
            memset(&lbl_1_bss_AB0[i], 0, sizeof(M617_PAD));
        } else {
            lbl_1_bss_AB0[i].pad.btn = HuPadBtn[lbl_1_bss_AB0[i].padNo];
            lbl_1_bss_AB0[i].pad.btnDown = HuPadBtnDown[lbl_1_bss_AB0[i].padNo];
            lbl_1_bss_AB0[i].pad.btnRep = HuPadBtnRep[lbl_1_bss_AB0[i].padNo];
            lbl_1_bss_AB0[i].pad.stkX = (HuPadStkX[lbl_1_bss_AB0[i].padNo] > 0) ? HuPadStkX[lbl_1_bss_AB0[i].padNo]
                : ((HuPadStkX[lbl_1_bss_AB0[i].padNo] * -1 < 10) ? 0 : HuPadStkX[lbl_1_bss_AB0[i].padNo]);
            lbl_1_bss_AB0[i].pad.stkY = (s8)HuPadStkY[lbl_1_bss_AB0[i].padNo];
            lbl_1_bss_AB0[i].pad.subStkX = (s8)HuPadSubStkX[lbl_1_bss_AB0[i].padNo];
            lbl_1_bss_AB0[i].pad.subStkY = (s8)HuPadSubStkY[lbl_1_bss_AB0[i].padNo];
            lbl_1_bss_AB0[i].pad.trigL = HuPadTrigL[lbl_1_bss_AB0[i].padNo];
            lbl_1_bss_AB0[i].pad.trigR = HuPadTrigR[lbl_1_bss_AB0[i].padNo];
            lbl_1_bss_AB0[i].pad.dStk = HuPadDStk[lbl_1_bss_AB0[i].padNo];
            lbl_1_bss_AB0[i].pad.dStkRep = HuPadDStkRep[lbl_1_bss_AB0[i].padNo];
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_9C8.pad[i].btn = HuPadBtn[i];
        lbl_1_bss_9C8.pad[i].btnDown = HuPadBtnDown[i];
        lbl_1_bss_9C8.pad[i].btnRep = HuPadBtnRep[i];
        lbl_1_bss_9C8.pad[i].stkX = (s8)HuPadStkX[i];
        lbl_1_bss_9C8.pad[i].stkY = (s8)HuPadStkY[i];
        lbl_1_bss_9C8.pad[i].subStkX = (s8)HuPadSubStkX[i];
        lbl_1_bss_9C8.pad[i].subStkY = (s8)HuPadSubStkY[i];
        lbl_1_bss_9C8.pad[i].trigL = HuPadTrigL[i];
        lbl_1_bss_9C8.pad[i].trigR = HuPadTrigR[i];
        lbl_1_bss_9C8.pad[i].dStk = HuPadDStk[i];
        lbl_1_bss_9C8.pad[i].dStkRep = HuPadDStkRep[i];
    }
}

void fn_1_CF0(void)
{
    s32 i;

    for (i = 2; i < M617_MODEL_MAX; i++) {
        Hu3DModelPosSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_E88[i].pos.x, lbl_1_bss_E88[i].pos.y, lbl_1_bss_E88[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_E88[i].rot.x, lbl_1_bss_E88[i].rot.y, lbl_1_bss_E88[i].rot.z);
    }
    for (i = 0; i <= 1; i++) {
        if (lbl_1_bss_AB0[i].unk58 == 0 || lbl_1_bss_AB0[i].unk58 == 2) {
            Hu3DModelPosSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_AB0[i].pos.x, lbl_1_bss_AB0[i].pos.y, lbl_1_bss_AB0[i].pos.z);
            Hu3DModelRotSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_AB0[i].rot.x, lbl_1_bss_AB0[i].rot.y, lbl_1_bss_AB0[i].rot.z);
        }
    }
}

void fn_1_ECC(void)
{
    u32 motFile[7] = { DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x02), DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x07),
        DATANUM(DATA_mariomot, 0x17), DATANUM(DATA_mariomot, 0x18), DATANUM(DATA_mariomot, 0x22) };
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            lbl_1_bss_DC0[i].motId[j] = CharMotionCreate(lbl_1_bss_AB0[i].charNo, motFile[j]);
        }
    }
}

void fn_1_FBC(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_DC0[i].no != lbl_1_bss_DC0[i].curNo) {
            Hu3DMotionSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_DC0[i].motId[lbl_1_bss_DC0[i].no]);
            lbl_1_bss_DC0[i].curNo = lbl_1_bss_DC0[i].no;
            lbl_1_bss_DC0[i].maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_E88[i].mdlId);
        }
        if (lbl_1_bss_DC0[i].speed != lbl_1_bss_DC0[i].curSpeed) {
            Hu3DMotionSpeedSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_DC0[i].speed);
            lbl_1_bss_DC0[i].curSpeed = lbl_1_bss_DC0[i].speed;
        }
        if (lbl_1_bss_DC0[i].attr != lbl_1_bss_DC0[i].curAttr) {
            Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_DC0[i].attr);
            lbl_1_bss_DC0[i].curAttr = lbl_1_bss_DC0[i].attr;
        }
        if (lbl_1_bss_DC0[i].attrReset != 0) {
            Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, lbl_1_bss_DC0[i].attrReset);
            lbl_1_bss_DC0[i].attrReset = ~lbl_1_bss_DC0[i].attrReset;
            lbl_1_bss_DC0[i].curAttr = lbl_1_bss_DC0[i].attr = lbl_1_bss_DC0[i].attr & lbl_1_bss_DC0[i].attrReset;
            lbl_1_bss_DC0[i].attrReset = 0;
        }
        if (lbl_1_bss_DC0[i].time != lbl_1_bss_DC0[i].curTime) {
            Hu3DMotionTimeSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_DC0[i].time);
        }
        switch (lbl_1_bss_DC0[i].shiftMode) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_DC0[i].motId[lbl_1_bss_DC0[i].shiftNo], lbl_1_bss_DC0[i].shiftStart,
                    lbl_1_bss_DC0[i].shiftEnd, lbl_1_bss_DC0[i].shiftAttr);
                lbl_1_bss_DC0[i].shiftMaxTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_E88[i].mdlId);
                lbl_1_bss_DC0[i].shiftMode = 2;
                break;
            case 2:
                lbl_1_bss_DC0[i].shiftTime = Hu3DMotionShiftTimeGet(lbl_1_bss_E88[i].mdlId);
                if (!(lbl_1_bss_DC0[i].shiftAttr & HU3D_MOTATTR_LOOP) && lbl_1_bss_DC0[i].shiftTime >= lbl_1_bss_DC0[i].shiftEnd - 1.0f) {
                    lbl_1_bss_DC0[i].shiftMode = 3;
                }
                break;
            case 3:
                lbl_1_bss_DC0[i].shiftMode = 0;
                break;
        }
        lbl_1_bss_DC0[i].time = Hu3DMotionTimeGet(lbl_1_bss_E88[i].mdlId);
        lbl_1_bss_DC0[i].curTime = lbl_1_bss_DC0[i].time;
        lbl_1_bss_DC0[i].endF = Hu3DMotionEndCheck(lbl_1_bss_E88[i].mdlId);
        if (lbl_1_bss_DC0[i].endF != 0 && lbl_1_bss_DC0[i].nextF != 0) {
            lbl_1_bss_DC0[i].endF = 0;
            lbl_1_bss_DC0[i].nextF = 0;
            lbl_1_bss_DC0[i].no = lbl_1_bss_DC0[i].nextNo;
            lbl_1_bss_DC0[i].time = lbl_1_bss_DC0[i].nextTime;
            lbl_1_bss_DC0[i].attr = lbl_1_bss_DC0[i].nextAttr;
            lbl_1_bss_DC0[i].attrReset = lbl_1_bss_DC0[i].nextAttrReset;
        }
    }
}

void fn_1_1780(s16 no)
{
    M617_CAMERAINIT camInit[4] = {
        { { 0.0f, 1573.0f, -446.0f }, { -15.2f, 0.0f, 0.0f }, 3317.7f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 17.55f },
        { { 0.0f, 293.0f, -326.0f }, { -15.2f, 0.0f, 0.0f }, 3409.7f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 17.5f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    };
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

    lbl_1_bss_379C.cam[no].no = no;
    lbl_1_bss_379C.cam[no].center.x = camInit[no].center.x;
    lbl_1_bss_379C.cam[no].center.y = camInit[no].center.y;
    lbl_1_bss_379C.cam[no].center.z = camInit[no].center.z;
    lbl_1_bss_379C.cam[no].rot.x = camInit[no].rot.x;
    lbl_1_bss_379C.cam[no].rot.y = camInit[no].rot.y;
    lbl_1_bss_379C.cam[no].rot.z = camInit[no].rot.z;
    lbl_1_bss_379C.cam[no].zoom = camInit[no].zoom;
    lbl_1_bss_379C.cam[no].aspect = camInit[no].aspect;
    lbl_1_bss_379C.cam[no].vpX = camInit[no].vpX;
    lbl_1_bss_379C.cam[no].vpY = camInit[no].vpY;
    lbl_1_bss_379C.cam[no].vpW = camInit[no].vpW;
    lbl_1_bss_379C.cam[no].vpH = camInit[no].vpH;
    lbl_1_bss_379C.cam[no].fov = camInit[no].fov;
    Hu3DCameraCreate(camBit[no]);
    Hu3DCameraViewportSet(camBit[no], lbl_1_bss_379C.cam[no].vpX, lbl_1_bss_379C.cam[no].vpY, lbl_1_bss_379C.cam[no].vpW, lbl_1_bss_379C.cam[no].vpH, 0.0f,
        1.0f);
    Hu3DCameraPerspectiveSet(camBit[no], lbl_1_bss_379C.cam[no].fov, 20.0f, 40000.0f, lbl_1_bss_379C.cam[no].aspect);
    Center.x = camInit[no].center.x;
    Center.y = camInit[no].center.y;
    Center.z = camInit[no].center.z;
    CRot.x = camInit[no].rot.x;
    CRot.y = camInit[no].rot.y;
    CRot.z = camInit[no].rot.z;
    CZoom = camInit[no].zoom;
    fn_1_1C30(no);
}

void fn_1_1C30(s16 no)
{
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };
}

void fn_1_1C64(void)
{
    Hu3DLighInit();
    lbl_1_bss_3760.pos.x = 0.0f;
    lbl_1_bss_3760.pos.y = 0.0f;
    lbl_1_bss_3760.pos.z = 0.0f;
    lbl_1_bss_3760.target.x = 0.0f;
    lbl_1_bss_3760.target.y = 0.0f;
    lbl_1_bss_3760.target.z = 0.0f;
    lbl_1_bss_3760.rot.x = -70.0f;
    lbl_1_bss_3760.rot.y = 0.0f;
    lbl_1_bss_3760.rot.z = 0.0f;
    lbl_1_bss_3760.dist = 1000.0f;
    lbl_1_bss_3760.color.r = 255;
    lbl_1_bss_3760.color.g = 255;
    lbl_1_bss_3760.color.b = 255;
    lbl_1_bss_3760.color.a = 255;
    PSVECSubtract(&lbl_1_bss_3760.target, &lbl_1_bss_3760.pos, &lbl_1_bss_3760.dir);
    lbl_1_bss_3760.id = Hu3DGLightCreateV(&lbl_1_bss_3760.pos, &lbl_1_bss_3760.dir, &lbl_1_bss_3760.color);
    fn_1_1E38();
    Hu3DGLightStaticSet(lbl_1_bss_3760.id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_3760.id);
}

void fn_1_1E38(void)
{
    lbl_1_bss_3760.pos.x = lbl_1_bss_3760.target.x
        + (lbl_1_bss_3760.dist * (cos((M_PI * lbl_1_bss_3760.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_3760.rot.y) / 180.0)));
    lbl_1_bss_3760.pos.y = lbl_1_bss_3760.target.y + (lbl_1_bss_3760.dist * -sin((M_PI * lbl_1_bss_3760.rot.x) / 180.0));
    lbl_1_bss_3760.pos.z = lbl_1_bss_3760.target.z
        + (lbl_1_bss_3760.dist * (cos((M_PI * lbl_1_bss_3760.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_3760.rot.y) / 180.0)));
    PSVECSubtract(&lbl_1_bss_3760.target, &lbl_1_bss_3760.pos, &lbl_1_bss_3760.dir);
    PSVECNormalize(&lbl_1_bss_3760.dir, &lbl_1_bss_3760.dir);
    Hu3DGLightPosSetV(lbl_1_bss_3760.id, &lbl_1_bss_3760.pos, &lbl_1_bss_3760.dir);
    Hu3DGLightColorSet(lbl_1_bss_3760.id, lbl_1_bss_3760.color.r, lbl_1_bss_3760.color.g, lbl_1_bss_3760.color.b, lbl_1_bss_3760.color.a);
}

void fn_1_20A4(void)
{
    Hu3DShadowCreate(5.0f, 16000.0f, 21000.0f);
    Hu3DShadowSizeSet(480);
    lbl_1_bss_3710.rot.x = -90.0f;
    lbl_1_bss_3710.rot.y = 0.0f;
    lbl_1_bss_3710.rot.z = 0.0f;
    lbl_1_bss_3710.target.x = 0.0f;
    lbl_1_bss_3710.target.y = -100.0f;
    lbl_1_bss_3710.target.z = 0.0f;
    lbl_1_bss_3710.tpLvl = 0.2f;
    lbl_1_bss_3710.dist = 21000.0f;
    fn_1_21B4();
}

void fn_1_21B4(void)
{
    lbl_1_bss_3710.pos.x = lbl_1_bss_3710.target.x
        + (lbl_1_bss_3710.dist * (cos((M_PI * lbl_1_bss_3710.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_3710.rot.y) / 180.0)));
    lbl_1_bss_3710.pos.y = lbl_1_bss_3710.target.y + (lbl_1_bss_3710.dist * -sin((M_PI * lbl_1_bss_3710.rot.x) / 180.0));
    lbl_1_bss_3710.pos.z = lbl_1_bss_3710.target.z
        + (lbl_1_bss_3710.dist * (cos((M_PI * lbl_1_bss_3710.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_3710.rot.y) / 180.0)));
    lbl_1_bss_3710.up.x = sin((M_PI * lbl_1_bss_3710.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_3710.rot.y) / 180.0);
    lbl_1_bss_3710.up.y = cos((M_PI * lbl_1_bss_3710.rot.x) / 180.0);
    lbl_1_bss_3710.up.z = sin((M_PI * lbl_1_bss_3710.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_3710.rot.y) / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_3710.tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_3710.pos, &lbl_1_bss_3710.up, &lbl_1_bss_3710.target);
}

void fn_1_24D8(void)
{
    s16 i;
    HuVecF pos;

    fontcolor = 15;
    for (i = 0; i < 2; i++) {
        pos.x = lbl_1_bss_AB0[i].pos.x;
        pos.y = lbl_1_bss_AB0[i].pos.y;
        pos.z = lbl_1_bss_AB0[i].pos.z;
        MgActorPosSetRaw(lbl_1_bss_9BC.player[i]->actor, &pos);
        lbl_1_bss_9BC.player[i]->actor->rotY = lbl_1_bss_AB0[i].rot.y;
        lbl_1_bss_E88[i].pos = lbl_1_bss_AB0[i].pos;
        lbl_1_bss_E88[i].rot = lbl_1_bss_AB0[i].rot;
    }
    fn_1_CF0();
    fn_1_FBC();
    fn_1_1C30(0);
    fn_1_21B4();
}

void fn_1_2B48(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_AB0[i].unk58 != 0) {
            if (lbl_1_bss_AB0[i].unk1B != 0) {
                MgPlayerPadSet(lbl_1_bss_9BC.player[i], 0, 0, 0, 0);
            } else if (lbl_1_bss_AB0[i].comF != 0) {
                MgPlayerPadSet(lbl_1_bss_9BC.player[i], lbl_1_bss_AB0[i].comStkX, lbl_1_bss_AB0[i].comStkY, lbl_1_bss_AB0[i].comBtnDown,
                    lbl_1_bss_AB0[i].comBtn);
            }
            MgActorPosGet(lbl_1_bss_9BC.player[i]->actor, &pos);
            lbl_1_bss_AB0[i].unk40.x = pos.x;
            lbl_1_bss_AB0[i].unk40.y = pos.y;
            lbl_1_bss_AB0[i].unk40.z = pos.z;
            lbl_1_bss_AB0[i].unk5C = lbl_1_bss_AB0[i].unk5A;
            lbl_1_bss_AB0[i].unk5A = -1;
            if (lbl_1_bss_AB0[i].unk60 != lbl_1_bss_AB0[i].unk5E || lbl_1_bss_AB0[i].unk5E == -1) {
                lbl_1_bss_AB0[i].unk62 = 0;
            }
            lbl_1_bss_AB0[i].unk60 = lbl_1_bss_AB0[i].unk5E;
            lbl_1_bss_AB0[i].unk5E = -1;
        }
    }
    MgActorExec();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_AB0[i].unk58 != 0) {
            MgActorPosGet(lbl_1_bss_9BC.player[i]->actor, &pos);
            lbl_1_bss_AB0[i].pos.x = pos.x;
            lbl_1_bss_AB0[i].pos.y = pos.y;
            lbl_1_bss_AB0[i].pos.z = pos.z;
            lbl_1_bss_AB0[i].rot.y = lbl_1_bss_9BC.player[i]->actor->rotY;
        }
    }
}

#define M617_DIST(a, b) ((((a) - (b)) > 0.0f) ? ((a) - (b)) : ((a) - (-1.0f * (b))))

s16 fn_1_2E94(float *value, float div, float start, float end)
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
    step = M617_DIST(start, end);
    start = M617_DIST(start, *value);
    if (step <= start) {
        *value = end;
        count = 0;
    }
    return count;
}

MGTIMER *fn_1_2FB4(int type, int maxTime, int endTime, float x, float y)
{
    MGTIMER *timer;

    timer = MgTimerCreate(type);
    MgTimerParamSet(timer, maxTime * 60, endTime * 60, 0);
    MgTimerPosSet(timer, x, y);
    return timer;
}

void fn_1_3028(MGTIMER *timer)
{
    MgTimerModeOnSet(timer, 1);
}

BOOL fn_1_3054(MGTIMER *timer)
{
    return MgTimerDoneCheck(timer);
}

void fn_1_307C(MGTIMER *timer)
{
    MgTimerDispOff(timer);
    MgTimerKill(timer);
}

void fn_1_30B4(s16 padNo, s16 min, s16 max)
{
    s16 i;

    if (HuPadTrigL[padNo] > 50) {
        if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            lbl_1_bss_9C8.unk70++;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_Y) {
            lbl_1_bss_9C8.unk70--;
        }
    }
    if (lbl_1_bss_9C8.unk70 < min) {
        lbl_1_bss_9C8.unk70 = max;
    }
    if (lbl_1_bss_9C8.unk70 > max) {
        lbl_1_bss_9C8.unk70 = min;
    }
    for (i = min; i <= max; i++) {
        Hu3DModelTPLvlSet(lbl_1_bss_E88[i].mdlId, 1.0f);
    }
    Hu3DModelTPLvlSet(lbl_1_bss_E88[lbl_1_bss_9C8.unk70].mdlId, 0.5f);
    fn_1_33C0(padNo, lbl_1_bss_9C8.unk70);
    if ((HuPadBtnDown[padNo] & PAD_BUTTON_X) && (HuPadBtnDown[padNo] & PAD_BUTTON_Y)) {
        for (i = min; i <= max; i++) {
            if (i >= 0 && i <= 1) {
                printf("OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f\n", i, lbl_1_bss_AB0[i].pos.x, lbl_1_bss_AB0[i].pos.y, lbl_1_bss_AB0[i].pos.z,
                    lbl_1_bss_AB0[i].rot.y);
            } else {
                printf("{{%.1ff,%.1ff,%.1ff},{0.0f,%.1ff,0.0f}},\n", i, lbl_1_bss_E88[i].pos.x, lbl_1_bss_E88[i].pos.y, lbl_1_bss_E88[i].pos.z,
                    lbl_1_bss_E88[i].rot.y);
            }
        }
    }
}

void fn_1_33C0(s16 padNo, s16 no)
{
    float step = 5.0f;
    s16 x = 25;
    s16 y = 156;

    if (no >= 0 && no <= 1) {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_AB0[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_AB0[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_AB0[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_AB0[no].pos.z += step;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_AB0[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_AB0[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_AB0[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_AB0[no].pos.z += step;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_AB0[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_AB0[no].rot.y -= 90.0f;
        }
        print8(x, y, 1.5f, "OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_AB0[no].pos.x, lbl_1_bss_AB0[no].pos.y, lbl_1_bss_AB0[no].pos.z,
            lbl_1_bss_AB0[no].rot.y);
    } else {
        if (HuPadBtnRep[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_E88[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_E88[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_E88[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_E88[no].pos.z += step;
            }
        } else if (HuPadBtnDown[padNo] & PAD_BUTTON_X) {
            if (HuPadStkX[padNo] > 10) {
                lbl_1_bss_E88[no].pos.x += step;
            }
            if (HuPadStkX[padNo] < -10) {
                lbl_1_bss_E88[no].pos.x -= step;
            }
            if (HuPadStkY[padNo] > 10) {
                lbl_1_bss_E88[no].pos.z -= step;
            }
            if (HuPadStkY[padNo] < -10) {
                lbl_1_bss_E88[no].pos.z += step;
            }
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            lbl_1_bss_E88[no].rot.y += 90.0f;
        }
        if (HuPadBtnDown[padNo] & PAD_BUTTON_B) {
            lbl_1_bss_E88[no].rot.y -= 90.0f;
        }
        print8(x, y, 1.5f, "    OBJ W%d X:%.1f Y:%.1f Z:%.1f ROTY:%.1f", no, lbl_1_bss_E88[no].pos.x, lbl_1_bss_E88[no].pos.y, lbl_1_bss_E88[no].pos.z,
            lbl_1_bss_E88[no].rot.y);
    }
}

s16 fn_1_3BB8(s16 mdlId, s16 lightId)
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

s16 fn_1_3CD0(s16 mdlId, s16 lightId)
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

float fn_1_3D68(float max)
{
    s32 value = max;
    value = frandmod(value);
    max = value;
    return max;
}

void fn_1_3DE0(void)
{
    u32 file[1] = { DATANUM(DATA_m617, 0x33) };
    s16 num[1] = { 500 };
    s16 layer[1] = { 5 };
    s16 cam[1] = { HU3D_CAM0 };
    s16 blend[1] = { 1 };
    HU3D_PARTICLE_HOOK hook[1] = { fn_1_484C };
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 j;
    ANIMDATA *anim;

    for (i = 0; i < 1; i++) {
        lbl_1_bss_3708.num[i] = num[i];
        anim = HuSprAnimRead(HuDataSelHeapReadNum(file[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_3708.work[i] = HuMemDirectMallocNum(HEAP_HEAP, num[i] * sizeof(M617_PARTWORK), HU_MEMNUM_OVL);
        lbl_1_bss_3708.id[i] = Hu3DParticleCreate(anim, num[i]);
        Hu3DModelLayerSet(lbl_1_bss_3708.id[i], layer[i]);
        Hu3DParticleHookSet(lbl_1_bss_3708.id[i], hook[i]);
        Hu3DModelCameraSet(lbl_1_bss_3708.id[i], cam[i]);
        Hu3DParticleBlendModeSet(lbl_1_bss_3708.id[i], blend[i]);
        particle = Hu3DData[lbl_1_bss_3708.id[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_3708.work[i];
        particle->count = 0;
        for (j = 0, data = particle->data; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
            data->time = 0;
        }
    }
}

void fn_1_4070(HuVecF *pos)
{
    M617_PARTWORK work;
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
    scale = 28.0f;
    work.scaleSpeed = -0.1f;
    work.scaleMul = 1.2f;
    work.velMul.x = 1.05f;
    work.velMul.y = 0.95f;
    work.velMul.z = 1.0f;
    vel.x = 0.4f * (fn_1_3D68(3.0f) - 1.0f);
    vel.y = 4.0f + fn_1_3D68(2.0f);
    vel.z = 0.0f;
    fn_1_463C(0, -1, p, vel, scale, 20, &work);
}

void fn_1_435C(s16 no, HuVecF *pos)
{
    M617_PARTWORK work;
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
    vel.x = 0.4f * (fn_1_3D68(3.0f) - 1.0f);
    vel.y = 5.0f + fn_1_3D68(3.0f);
    vel.z = 0.0f;
    fn_1_463C(0, no, p, vel, scale, 20, &work);
}

s16 fn_1_463C(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M617_PARTWORK *work)
{
    HU3D_PARTICLE_DATA *data;
    M617_PARTWORK *partWork;
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_MODEL *model;
    s16 result;

    result = -1;
    model = &Hu3DData[lbl_1_bss_3708.id[no]];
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

void fn_1_484C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    M617_PARTWORK *work;
    s16 color;
    s16 i;
    HuVecF vel;
    float rate;

    work = particle->work;
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time != 0) {
            data->vel.x *= work[i].velMul.x;
            data->vel.y *= work[i].velMul.y;
            data->vel.z *= work[i].velMul.z;
            if (data->parManId < 0) {
                PSVECAdd(&data->vel, &data->pos, &data->pos);
            } else {
                if (data->time != 20) {
                    rate = data->time / 20.0f;
                    vel.x = rate * lbl_1_bss_AB0[data->parManId].unk84.x;
                    vel.y = rate * lbl_1_bss_AB0[data->parManId].unk84.y;
                    vel.z = rate * lbl_1_bss_AB0[data->parManId].unk84.z;
                } else {
                    vel.x = vel.y = vel.z = 0.0f;
                }
                PSVECAdd(&work[i].unk04, &vel, &work[i].unk04);
                PSVECAdd(&work[i].unk04, &data->accel, &data->pos);
                PSVECAdd((HuVecF *)&data->speedDecay, &data->vel, (HuVecF *)&data->speedDecay);
                PSVECAdd((HuVecF *)&data->speedDecay, &data->pos, &data->pos);
            }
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

void fn_1_4DB0(M617_PLAYER *player, s16 type)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type == 0 || type == 1 || type == 6) {
        if (lbl_1_bss_9C8.panPosMax >= player->pos.x && lbl_1_bss_9C8.panPosMin <= player->pos.x) {
            panRate = (lbl_1_bss_9C8.panMax - lbl_1_bss_9C8.panMin) / (lbl_1_bss_9C8.panPosMax - lbl_1_bss_9C8.panPosMin);
            ofs = player->pos.x - lbl_1_bss_9C8.panPosMin;
            ofs *= panRate;
            pan = ofs;
            pan += lbl_1_bss_9C8.panMin;
        } else if (lbl_1_bss_9C8.panPosMax < player->pos.x) {
            pan = lbl_1_bss_9C8.panMax;
        } else if (lbl_1_bss_9C8.panPosMin > player->pos.x) {
            pan = lbl_1_bss_9C8.panMin;
        }
    }
    if (type == 0 || type == 2) {
        if (lbl_1_bss_9C8.volPosMax >= player->pos.z && lbl_1_bss_9C8.volPosMin <= player->pos.z) {
            volRate = (lbl_1_bss_9C8.volMax - lbl_1_bss_9C8.volMin) / (lbl_1_bss_9C8.volPosMax - lbl_1_bss_9C8.volPosMin);
            ofs = player->pos.z - lbl_1_bss_9C8.volPosMin;
            ofs *= volRate;
            vol = ofs;
            vol += lbl_1_bss_9C8.volMin;
        } else if (lbl_1_bss_9C8.volPosMax < player->pos.z) {
            vol = lbl_1_bss_9C8.volMax;
        } else if (lbl_1_bss_9C8.volPosMin > player->pos.z) {
            vol = lbl_1_bss_9C8.volMin;
        }
    }
    if (type == 2 || type == 3 || type == 4 || type == 5) {
        pan = lbl_1_bss_9C8.panMin + (lbl_1_bss_9C8.panMax - lbl_1_bss_9C8.panMin) / 2;
    }
    if (type == 1 || type == 3) {
        vol = lbl_1_bss_9C8.volMin + (lbl_1_bss_9C8.volMax - lbl_1_bss_9C8.volMin) / 2;
    }
    if (type == 4) {
        vol = lbl_1_bss_9C8.volMin;
    }
    if (type == 5 || type == 6) {
        vol = lbl_1_bss_9C8.volMax;
    }
    CharModelVoicePanSet(player->charNo, pan);
    CharModelVoiceVolSet(player->charNo, vol);
}

void fn_1_51B4(void)
{
    s16 i;

    lbl_1_bss_9C8.bgmNo = -1;
    lbl_1_bss_9C8.jingleNo = -1;
    lbl_1_bss_9C8.bgmId = 85;
    lbl_1_bss_9C8.jingleId = -1;
    lbl_1_bss_9C8.panMin = 48;
    lbl_1_bss_9C8.panMax = 80;
    lbl_1_bss_9C8.panPosMin = -500.0f;
    lbl_1_bss_9C8.panPosMax = 500.0f;
    lbl_1_bss_9C8.volMin = 32;
    lbl_1_bss_9C8.volMax = 96;
    lbl_1_bss_9C8.volPosMin = -800.0f;
    lbl_1_bss_9C8.volPosMax = 300.0f;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_9C8.seF[i] = -1;
        lbl_1_bss_9C8.seNo[i] = -1;
    }
}

void fn_1_52F8(void)
{
    if (lbl_1_bss_9C8.jingleId != -1 && lbl_1_bss_9C8.jingleNo == -1) {
        lbl_1_bss_9C8.jingleNo = HuAudJinglePlay(lbl_1_bss_9C8.jingleId);
    }
}

void fn_1_535C(void)
{
    if (lbl_1_bss_9C8.bgmNo == -1) {
        lbl_1_bss_9C8.bgmNo = HuAudBGMPlay(lbl_1_bss_9C8.bgmId);
    }
}

void fn_1_53AC(s16 bgmF, s16 speed)
{
    s16 no = bgmF ? lbl_1_bss_9C8.bgmNo : lbl_1_bss_9C8.jingleNo;

    if (no != -1) {
        HuAudSStreamFadeOut(no, speed);
        if (bgmF) {
            lbl_1_bss_9C8.bgmNo = -1;
        } else {
            lbl_1_bss_9C8.jingleNo = -1;
        }
    }
}

void fn_1_5458(s16 bgmF)
{
    s16 no;

    if (bgmF) {
        no = lbl_1_bss_9C8.bgmNo;
    } else {
        no = lbl_1_bss_9C8.jingleNo;
    }
    HuAudSStreamStop(no);
}

s16 lbl_1_data_F6[3] = { 0x6D2, 0x6D3, 0x6D4 };

void fn_1_54B8(s16 no, s16 type, HuVecF *pos)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type <= 5) {
        if (type == 0 || type == 1) {
            if (lbl_1_bss_9C8.panPosMax >= pos->x && lbl_1_bss_9C8.panPosMin <= pos->x) {
                panRate = (lbl_1_bss_9C8.panMax - lbl_1_bss_9C8.panMin) / (lbl_1_bss_9C8.panPosMax - lbl_1_bss_9C8.panPosMin);
                ofs = pos->x - lbl_1_bss_9C8.panPosMin;
                ofs *= panRate;
                pan = ofs;
                pan += lbl_1_bss_9C8.panMin;
            } else if (lbl_1_bss_9C8.panPosMax < pos->x) {
                pan = lbl_1_bss_9C8.panMax;
            } else if (lbl_1_bss_9C8.panPosMin > pos->x) {
                pan = lbl_1_bss_9C8.panMin;
            }
        }
        if (type == 0 || type == 2) {
            if (lbl_1_bss_9C8.volPosMax >= pos->z && lbl_1_bss_9C8.volPosMin <= pos->z) {
                volRate = (lbl_1_bss_9C8.volMax - lbl_1_bss_9C8.volMin) / (lbl_1_bss_9C8.volPosMax - lbl_1_bss_9C8.volPosMin);
                ofs = pos->z - lbl_1_bss_9C8.volPosMin;
                ofs *= volRate;
                vol = ofs;
                vol += lbl_1_bss_9C8.volMin;
            } else if (lbl_1_bss_9C8.volPosMax < pos->z) {
                vol = lbl_1_bss_9C8.volMax;
            } else if (lbl_1_bss_9C8.volPosMin > pos->z) {
                vol = lbl_1_bss_9C8.volMin;
            }
        }
        if (type == 2 || type == 3 || type == 4 || type == 5) {
            pan = lbl_1_bss_9C8.panMin + (lbl_1_bss_9C8.panMax - lbl_1_bss_9C8.panMin) / 2;
        }
        if (type == 1 || type == 3) {
            vol = lbl_1_bss_9C8.volMin + (lbl_1_bss_9C8.volMax - lbl_1_bss_9C8.volMin) / 2;
        }
        if (type == 4) {
            vol = lbl_1_bss_9C8.volMin;
        }
        if (type == 5) {
            vol = lbl_1_bss_9C8.volMax;
        }
        lbl_1_bss_9C8.seF[no] = 1;
        lbl_1_bss_9C8.seNo[no] = HuAudFXPlayVolPan(lbl_1_data_F6[no], vol, pan);
    }
}

void fn_1_58DC(s16 no, s16 pan)
{
    if (lbl_1_bss_9C8.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_9C8.seNo[no]) == 2) {
        HuAudFXPanning(lbl_1_bss_9C8.seNo[no], pan);
    }
}

void fn_1_596C(s16 no, s16 pan)
{
    if (lbl_1_bss_9C8.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_9C8.seNo[no]) == 2) {
        HuAudFXPanning(lbl_1_bss_9C8.seNo[no], pan);
    }
}

void fn_1_59FC(s16 no, s16 pan)
{
    if (lbl_1_bss_9C8.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_9C8.seNo[no]) == 2) {
        HuAudFXPanning(lbl_1_bss_9C8.seNo[no], pan);
    }
}

void fn_1_5A8C(s16 no)
{
    if (lbl_1_bss_9C8.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_9C8.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_9C8.seNo[no]) == 3)) {
        lbl_1_bss_9C8.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_9C8.seNo[no]);
    }
}

void fn_1_5B54(s16 no)
{
    if (lbl_1_bss_9C8.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_9C8.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_9C8.seNo[no]) == 3)) {
        lbl_1_bss_9C8.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_9C8.seNo[no]);
    }
}

void fn_1_5C1C(void)
{
    HuAudAllStop();
}
