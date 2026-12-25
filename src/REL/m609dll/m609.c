#include "REL/m609dll/m609.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_6D7C;
M609_CAMERAWORK lbl_1_bss_6C34;
M609_LIGHT lbl_1_bss_6BF8;
M609_LIGHT lbl_1_bss_6BBC;
M609_SHADOW lbl_1_bss_6B6C;
M609_PARTICLE lbl_1_bss_6B64;
M609_MODEL lbl_1_bss_8BC[M609_MODEL_MAX];
M609_MOTION lbl_1_bss_70C[4];
M609_PLAYER lbl_1_bss_24C[4];
M609_GAME lbl_1_bss_30;
M609_ACTOR lbl_1_bss_4;
M609_UNK0 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_118,
    fn_1_25C,
    fn_1_288,
    fn_1_2B4,
    fn_1_2E0,
    fn_1_30C,
    fn_1_338,
    fn_1_364,
    fn_1_390,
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
    lbl_1_bss_6D7C = MgActorObjectSetup();
    omAddObjEx(lbl_1_bss_6D7C, 0x7FDA, 0, 0, -1, omOutView);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(2, 6000);
    MgSeqModeDelaySet(7, 6000);
}

void fn_1_118(s16 mode, s16 frameNo)
{
    memset(&lbl_1_bss_6C34, 0, sizeof(lbl_1_bss_6C34));
    memset(&lbl_1_bss_6BF8, 0, sizeof(lbl_1_bss_6BF8));
    memset(&lbl_1_bss_6BBC, 0, sizeof(lbl_1_bss_6BBC));
    memset(&lbl_1_bss_6B6C, 0, sizeof(lbl_1_bss_6B6C));
    memset(&lbl_1_bss_6B64, 0, sizeof(lbl_1_bss_6B64));
    memset(&lbl_1_bss_8BC, 0, sizeof(lbl_1_bss_8BC));
    memset(&lbl_1_bss_70C, 0, sizeof(lbl_1_bss_70C));
    memset(&lbl_1_bss_24C, 0, sizeof(lbl_1_bss_24C));
    memset(&lbl_1_bss_30, 0, sizeof(lbl_1_bss_30));
    memset(&lbl_1_bss_4, 0, sizeof(lbl_1_bss_4));
    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_30.time = GWMgTimeGet();
    fn_1_19D0(0);
    fn_1_1EB4();
    fn_1_234C();
    Hu3DBGColorSet(0, 0, 0);
    fn_1_D1CC();
    fn_1_43F4();
    MgSeqModeNext();
}

void fn_1_25C(s16 mode, s16 frameNo)
{
    if (fn_1_E424()) {
        MgSeqModeNext();
    }
}

void fn_1_288(s16 mode, s16 frameNo)
{
    if (fn_1_E474()) {
        MgSeqModeNext();
    }
}

void fn_1_2B4(s16 mode, s16 frameNo)
{
    if (fn_1_4EB0()) {
        MgSeqModeNext();
    }
}

void fn_1_2E0(s16 mode, s16 frameNo)
{
    if (fn_1_1115C()) {
        MgSeqModeNext();
    }
}

void fn_1_30C(s16 mode, s16 frameNo)
{
    if (fn_1_111A8()) {
        MgSeqModeNext();
    }
}

void fn_1_338(s16 mode, s16 frameNo)
{
    if (fn_1_11658()) {
        MgSeqModeNext();
    }
}

void fn_1_364(s16 mode, s16 frameNo)
{
    if (fn_1_1183C()) {
        MgSeqModeNext();
    }
}

void fn_1_390(s16 mode, s16 frameNo)
{
    if (fn_1_1188C()) {
        MgSeqModeNext();
    }
}

void fn_1_3BC(OMOBJ *obj)
{
}

void fn_1_3C0(void)
{
    HuVecF pos[4] = { { -210.0f, 1370.0f, -1940.0f }, { -70.0f, 1360.0f, -1940.0f }, { 70.0f, 1360.0f, -1940.0f }, { 210.0f, 1370.0f, -1940.0f } };
    HuVecF rot[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_24C[i].playerNo = i;
        lbl_1_bss_24C[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_24C[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_24C[i].grpNo = GwPlayerConf[i].grpNo;
        lbl_1_bss_24C[i].comF = GwPlayerConf[i].type;
        lbl_1_bss_24C[i].comDif = GwPlayerConf[i].comDif;
        lbl_1_bss_24C[i].pos = pos[i];
        lbl_1_bss_24C[i].rot = rot[i];
        lbl_1_bss_24C[i].unk1B = 0;
    }
}

void fn_1_670(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_24C[i].comF != 0 || lbl_1_bss_24C[i].unk1B != 0) {
            memset(&lbl_1_bss_24C[i], 0, sizeof(M609_PAD));
        } else {
            lbl_1_bss_24C[i].pad.btn = HuPadBtn[lbl_1_bss_24C[i].padNo];
            lbl_1_bss_24C[i].pad.btnDown = HuPadBtnDown[lbl_1_bss_24C[i].padNo];
            lbl_1_bss_24C[i].pad.btnRep = HuPadBtnRep[lbl_1_bss_24C[i].padNo];
            lbl_1_bss_24C[i].pad.stkX = (HuPadStkX[lbl_1_bss_24C[i].padNo] > 0) ? HuPadStkX[lbl_1_bss_24C[i].padNo]
                : ((HuPadStkX[lbl_1_bss_24C[i].padNo] * -1 < 10) ? 0 : HuPadStkX[lbl_1_bss_24C[i].padNo]);
            lbl_1_bss_24C[i].pad.stkY = (s8)HuPadStkY[lbl_1_bss_24C[i].padNo];
            lbl_1_bss_24C[i].pad.subStkX = (s8)HuPadSubStkX[lbl_1_bss_24C[i].padNo];
            lbl_1_bss_24C[i].pad.subStkY = (s8)HuPadSubStkY[lbl_1_bss_24C[i].padNo];
            lbl_1_bss_24C[i].pad.trigL = HuPadTrigL[lbl_1_bss_24C[i].padNo];
            lbl_1_bss_24C[i].pad.trigR = HuPadTrigR[lbl_1_bss_24C[i].padNo];
            lbl_1_bss_24C[i].pad.dStk = HuPadDStk[lbl_1_bss_24C[i].padNo];
            lbl_1_bss_24C[i].pad.dStkRep = HuPadDStkRep[lbl_1_bss_24C[i].padNo];
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_30.pad[i].btn = HuPadBtn[i];
        lbl_1_bss_30.pad[i].btnDown = HuPadBtnDown[i];
        lbl_1_bss_30.pad[i].btnRep = HuPadBtnRep[i];
        lbl_1_bss_30.pad[i].stkX = (s8)HuPadStkX[i];
        lbl_1_bss_30.pad[i].stkY = (s8)HuPadStkY[i];
        lbl_1_bss_30.pad[i].subStkX = (s8)HuPadSubStkX[i];
        lbl_1_bss_30.pad[i].subStkY = (s8)HuPadSubStkY[i];
        lbl_1_bss_30.pad[i].trigL = HuPadTrigL[i];
        lbl_1_bss_30.pad[i].trigR = HuPadTrigR[i];
        lbl_1_bss_30.pad[i].dStk = HuPadDStk[i];
        lbl_1_bss_30.pad[i].dStkRep = HuPadDStkRep[i];
    }
}

void fn_1_C30(void)
{
    s32 i;

    for (i = 4; i <= 16; i++) {
        Hu3DModelPosSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].pos.x, lbl_1_bss_8BC[i].pos.y, lbl_1_bss_8BC[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].rot.x, lbl_1_bss_8BC[i].rot.y, lbl_1_bss_8BC[i].rot.z);
    }
    for (i = 17; i <= 26; i++) {
        Hu3DModelPosSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].pos.x, lbl_1_bss_8BC[i].pos.y, lbl_1_bss_8BC[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].rot.x, lbl_1_bss_8BC[i].rot.y, lbl_1_bss_8BC[i].rot.z);
    }
    for (i = 28; i <= 31; i++) {
        Hu3DModelPosSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].pos.x, lbl_1_bss_8BC[i].pos.y, lbl_1_bss_8BC[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].rot.x, lbl_1_bss_8BC[i].rot.y, lbl_1_bss_8BC[i].rot.z);
    }
    for (i = 80; i <= 143; i++) {
        Hu3DModelPosSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].pos.x, lbl_1_bss_8BC[i].pos.y, lbl_1_bss_8BC[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].rot.x, lbl_1_bss_8BC[i].rot.y, lbl_1_bss_8BC[i].rot.z);
    }
    for (i = 144; i <= 153; i++) {
        Hu3DModelPosSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].pos.x, lbl_1_bss_8BC[i].pos.y, lbl_1_bss_8BC[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].rot.x, lbl_1_bss_8BC[i].rot.y, lbl_1_bss_8BC[i].rot.z);
    }
    for (i = 0; i <= 3; i++) {
        if (lbl_1_bss_24C[i].unk6F == 0 || lbl_1_bss_24C[i].unk6F == 2) {
            Hu3DModelPosSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_24C[i].pos.x, lbl_1_bss_24C[i].pos.y, lbl_1_bss_24C[i].pos.z);
            Hu3DModelRotSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_24C[i].rot.x, lbl_1_bss_24C[i].rot.y, lbl_1_bss_24C[i].rot.z);
        }
    }
}

void fn_1_10FC(void)
{
    u32 motFile[11] = { DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x02), DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x14),
        DATANUM(DATA_mariomot, 0x16), DATANUM(0x8E, 0x1C), DATANUM(DATA_mariomot, 0x18), DATANUM(0x8E, 0x21), DATANUM(DATA_mariomot, 0x22),
        DATANUM(DATA_mariomot, 0x32), DATANUM(DATA_mariomot, 0x4F) };
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 11; j++) {
            lbl_1_bss_70C[i].motId[j] = CharMotionCreate(lbl_1_bss_24C[i].charNo, motFile[j]);
        }
    }
}

void fn_1_120C(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_70C[i].no != lbl_1_bss_70C[i].curNo) {
            Hu3DMotionSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_70C[i].motId[lbl_1_bss_70C[i].no]);
            lbl_1_bss_70C[i].curNo = lbl_1_bss_70C[i].no;
            lbl_1_bss_70C[i].maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_8BC[i].mdlId);
        }
        if (lbl_1_bss_70C[i].speed != lbl_1_bss_70C[i].curSpeed) {
            Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_70C[i].speed);
            lbl_1_bss_70C[i].curSpeed = lbl_1_bss_70C[i].speed;
        }
        if (lbl_1_bss_70C[i].attr != lbl_1_bss_70C[i].curAttr) {
            Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_70C[i].attr);
            lbl_1_bss_70C[i].curAttr = lbl_1_bss_70C[i].attr;
        }
        if (lbl_1_bss_70C[i].attrReset != 0) {
            Hu3DModelAttrReset(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_70C[i].attrReset);
            lbl_1_bss_70C[i].attrReset = ~lbl_1_bss_70C[i].attrReset;
            lbl_1_bss_70C[i].curAttr = lbl_1_bss_70C[i].attr = lbl_1_bss_70C[i].attr & lbl_1_bss_70C[i].attrReset;
            lbl_1_bss_70C[i].attrReset = 0;
        }
        if (lbl_1_bss_70C[i].time != lbl_1_bss_70C[i].curTime) {
            Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_70C[i].time);
        }
        switch (lbl_1_bss_70C[i].shiftMode) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_70C[i].motId[lbl_1_bss_70C[i].shiftNo], lbl_1_bss_70C[i].shiftStart,
                    lbl_1_bss_70C[i].shiftEnd, lbl_1_bss_70C[i].shiftAttr);
                lbl_1_bss_70C[i].shiftMaxTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_8BC[i].mdlId);
                lbl_1_bss_70C[i].shiftMode = 2;
                break;
            case 2:
                lbl_1_bss_70C[i].shiftTime = Hu3DMotionShiftTimeGet(lbl_1_bss_8BC[i].mdlId);
                if (!(lbl_1_bss_70C[i].shiftAttr & HU3D_MOTATTR_LOOP) && lbl_1_bss_70C[i].shiftTime >= lbl_1_bss_70C[i].shiftEnd - 1.0f) {
                    lbl_1_bss_70C[i].shiftMode = 3;
                }
                break;
            case 3:
                lbl_1_bss_70C[i].shiftMode = 0;
                break;
        }
        lbl_1_bss_70C[i].time = Hu3DMotionTimeGet(lbl_1_bss_8BC[i].mdlId);
        lbl_1_bss_70C[i].curTime = lbl_1_bss_70C[i].time;
        lbl_1_bss_70C[i].endF = Hu3DMotionEndCheck(lbl_1_bss_8BC[i].mdlId);
        if (lbl_1_bss_70C[i].endF != 0 && lbl_1_bss_70C[i].nextF != 0) {
            lbl_1_bss_70C[i].endF = 0;
            lbl_1_bss_70C[i].nextF = 0;
            lbl_1_bss_70C[i].no = lbl_1_bss_70C[i].nextNo;
            lbl_1_bss_70C[i].time = lbl_1_bss_70C[i].nextTime;
            lbl_1_bss_70C[i].attr = lbl_1_bss_70C[i].nextAttr;
            lbl_1_bss_70C[i].attrReset = lbl_1_bss_70C[i].nextAttrReset;
        }
    }
}

void fn_1_19D0(s16 no)
{
    M609_CAMERAINIT camInit[4] = {
        { { 0.0f, 1454.0f, -1850.0f }, { -44.0f, 0.0f, 0.0f }, 812.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 32.2f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
        { { 0.0f, 208.0f, 75.0f }, { -21.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    };
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

    lbl_1_bss_6C34.cam[no].no = no;
    lbl_1_bss_6C34.cam[no].center.x = camInit[no].center.x;
    lbl_1_bss_6C34.cam[no].center.y = camInit[no].center.y;
    lbl_1_bss_6C34.cam[no].center.z = camInit[no].center.z;
    lbl_1_bss_6C34.cam[no].rot.x = camInit[no].rot.x;
    lbl_1_bss_6C34.cam[no].rot.y = camInit[no].rot.y;
    lbl_1_bss_6C34.cam[no].rot.z = camInit[no].rot.z;
    lbl_1_bss_6C34.cam[no].zoom = camInit[no].zoom;
    lbl_1_bss_6C34.cam[no].aspect = camInit[no].aspect;
    lbl_1_bss_6C34.cam[no].vpX = camInit[no].vpX;
    lbl_1_bss_6C34.cam[no].vpY = camInit[no].vpY;
    lbl_1_bss_6C34.cam[no].vpW = camInit[no].vpW;
    lbl_1_bss_6C34.cam[no].vpH = camInit[no].vpH;
    lbl_1_bss_6C34.cam[no].fov = camInit[no].fov;
    Hu3DCameraCreate(camBit[no]);
    Hu3DCameraViewportSet(camBit[no], lbl_1_bss_6C34.cam[no].vpX, lbl_1_bss_6C34.cam[no].vpY, lbl_1_bss_6C34.cam[no].vpW, lbl_1_bss_6C34.cam[no].vpH, 0.0f,
        1.0f);
    Hu3DCameraPerspectiveSet(camBit[no], lbl_1_bss_6C34.cam[no].fov, 20.0f, 40000.0f, lbl_1_bss_6C34.cam[no].aspect);
    Center.x = camInit[no].center.x;
    Center.y = camInit[no].center.y;
    Center.z = camInit[no].center.z;
    CRot.x = camInit[no].rot.x;
    CRot.y = camInit[no].rot.y;
    CRot.z = camInit[no].rot.z;
    CZoom = camInit[no].zoom;
    fn_1_1E80(no);
}

void fn_1_1E80(s16 no)
{
    s16 camBit[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };
}

void fn_1_1EB4(void)
{
    Hu3DLighInit();
    lbl_1_bss_6BF8.pos.x = 0.0f;
    lbl_1_bss_6BF8.pos.y = 0.0f;
    lbl_1_bss_6BF8.pos.z = 0.0f;
    lbl_1_bss_6BF8.target.x = 0.0f;
    lbl_1_bss_6BF8.target.y = 0.0f;
    lbl_1_bss_6BF8.target.z = 0.0f;
    lbl_1_bss_6BF8.rot.x = -100.0f;
    lbl_1_bss_6BF8.rot.y = 0.0f;
    lbl_1_bss_6BF8.rot.z = 0.0f;
    lbl_1_bss_6BF8.dist = 1000.0f;
    if (lbl_1_bss_30.time == 0) {
        lbl_1_bss_6BF8.color.r = 255;
        lbl_1_bss_6BF8.color.g = 255;
        lbl_1_bss_6BF8.color.b = 255;
        lbl_1_bss_6BF8.color.a = 255;
    } else {
        lbl_1_bss_6BF8.color.r = 64;
        lbl_1_bss_6BF8.color.g = 64;
        lbl_1_bss_6BF8.color.b = 64;
        lbl_1_bss_6BF8.color.a = 64;
    }
    PSVECSubtract(&lbl_1_bss_6BF8.target, &lbl_1_bss_6BF8.pos, &lbl_1_bss_6BF8.dir);
    lbl_1_bss_6BF8.id = Hu3DGLightCreateV(&lbl_1_bss_6BF8.pos, &lbl_1_bss_6BF8.dir, &lbl_1_bss_6BF8.color);
    fn_1_20E0();
    Hu3DGLightStaticSet(lbl_1_bss_6BF8.id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_6BF8.id);
}

void fn_1_20E0(void)
{
    lbl_1_bss_6BF8.pos.x = lbl_1_bss_6BF8.target.x
        + (lbl_1_bss_6BF8.dist * (cos((M_PI * lbl_1_bss_6BF8.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_6BF8.rot.y) / 180.0)));
    lbl_1_bss_6BF8.pos.y = lbl_1_bss_6BF8.target.y + (lbl_1_bss_6BF8.dist * -sin((M_PI * lbl_1_bss_6BF8.rot.x) / 180.0));
    lbl_1_bss_6BF8.pos.z = lbl_1_bss_6BF8.target.z
        + (lbl_1_bss_6BF8.dist * (cos((M_PI * lbl_1_bss_6BF8.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_6BF8.rot.y) / 180.0)));
    PSVECSubtract(&lbl_1_bss_6BF8.target, &lbl_1_bss_6BF8.pos, &lbl_1_bss_6BF8.dir);
    PSVECNormalize(&lbl_1_bss_6BF8.dir, &lbl_1_bss_6BF8.dir);
    Hu3DGLightPosSetV(lbl_1_bss_6BF8.id, &lbl_1_bss_6BF8.pos, &lbl_1_bss_6BF8.dir);
    Hu3DGLightColorSet(lbl_1_bss_6BF8.id, lbl_1_bss_6BF8.color.r, lbl_1_bss_6BF8.color.g, lbl_1_bss_6BF8.color.b, lbl_1_bss_6BF8.color.a);
}

void fn_1_234C(void)
{
    Hu3DShadowCreate(5.0f, 16000.0f, 21000.0f);
    Hu3DShadowSizeSet(480);
    lbl_1_bss_6B6C.rot.x = -90.0f;
    lbl_1_bss_6B6C.rot.y = 0.0f;
    lbl_1_bss_6B6C.rot.z = 0.0f;
    lbl_1_bss_6B6C.target.x = 0.0f;
    lbl_1_bss_6B6C.target.y = -100.0f;
    lbl_1_bss_6B6C.target.z = 0.0f;
    lbl_1_bss_6B6C.tpLvl = 0.2f;
    lbl_1_bss_6B6C.dist = 21000.0f;
    fn_1_245C();
}

void fn_1_245C(void)
{
    lbl_1_bss_6B6C.pos.x = lbl_1_bss_6B6C.target.x
        + (lbl_1_bss_6B6C.dist * (cos((M_PI * lbl_1_bss_6B6C.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_6B6C.rot.y) / 180.0)));
    lbl_1_bss_6B6C.pos.y = lbl_1_bss_6B6C.target.y + (lbl_1_bss_6B6C.dist * -sin((M_PI * lbl_1_bss_6B6C.rot.x) / 180.0));
    lbl_1_bss_6B6C.pos.z = lbl_1_bss_6B6C.target.z
        + (lbl_1_bss_6B6C.dist * (cos((M_PI * lbl_1_bss_6B6C.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_6B6C.rot.y) / 180.0)));
    lbl_1_bss_6B6C.up.x = sin((M_PI * lbl_1_bss_6B6C.rot.x) / 180.0) * sin((M_PI * lbl_1_bss_6B6C.rot.y) / 180.0);
    lbl_1_bss_6B6C.up.y = cos((M_PI * lbl_1_bss_6B6C.rot.x) / 180.0);
    lbl_1_bss_6B6C.up.z = sin((M_PI * lbl_1_bss_6B6C.rot.x) / 180.0) * cos((M_PI * lbl_1_bss_6B6C.rot.y) / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_6B6C.tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_6B6C.pos, &lbl_1_bss_6B6C.up, &lbl_1_bss_6B6C.target);
}

void fn_1_2780(void)
{
    s16 i;
    HuVecF pos;

    fontcolor = 0;
    for (i = 0; i < 4; i++) {
        pos.x = lbl_1_bss_24C[i].pos.x;
        pos.y = lbl_1_bss_24C[i].pos.y;
        pos.z = lbl_1_bss_24C[i].pos.z;
        MgActorPosSetRaw(lbl_1_bss_4.player[i]->actor, &pos);
        lbl_1_bss_4.player[i]->actor->rotY = lbl_1_bss_24C[i].rot.y;
    }
    fn_1_C30();
    fn_1_120C();
    fn_1_1E80(0);
    fn_1_20E0();
    fn_1_245C();
}

void fn_1_2DF4(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_24C[i].unk6F != 0) {
            if (lbl_1_bss_24C[i].unk1A != 0) {
                MgPlayerPadSet(lbl_1_bss_4.player[i], 0, 0, 0, 0);
            } else if (lbl_1_bss_24C[i].comF != 0) {
                MgPlayerPadSet(lbl_1_bss_4.player[i], lbl_1_bss_24C[i].comStkX, lbl_1_bss_24C[i].comStkY, lbl_1_bss_24C[i].comBtnDown,
                    lbl_1_bss_24C[i].comBtn);
            }
            MgActorPosGet(lbl_1_bss_4.player[i]->actor, &pos);
            lbl_1_bss_24C[i].unk30.x = pos.x;
            lbl_1_bss_24C[i].unk30.y = pos.y;
            lbl_1_bss_24C[i].unk30.z = pos.z;
            lbl_1_bss_24C[i].unk73 = lbl_1_bss_24C[i].unk72;
            lbl_1_bss_24C[i].unk72 = -1;
            lbl_1_bss_24C[i].unk75 = lbl_1_bss_24C[i].unk74;
            lbl_1_bss_24C[i].unk74 = -1;
        }
    }
    MgActorExec();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_24C[i].unk6F != 0) {
            MgActorPosGet(lbl_1_bss_4.player[i]->actor, &pos);
            lbl_1_bss_24C[i].pos.x = pos.x;
            lbl_1_bss_24C[i].pos.y = pos.y;
            lbl_1_bss_24C[i].pos.z = pos.z;
            lbl_1_bss_24C[i].rot.y = lbl_1_bss_4.player[i]->actor->rotY;
        }
    }
}

/* A distance that never goes negative the way retail computes it (m541's M541_DIST). */
#define M609_DIST(a, b) ((((a) - (b)) > 0.0f) ? ((a) - (b)) : ((a) - (-1.0f * (b))))

s16 fn_1_30D8(float *value, float div, float start, float end)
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
    step = M609_DIST(start, end);
    start = M609_DIST(start, *value);
    if (step <= start) {
        *value = end;
        count = 0;
    }
    return count;
}

float fn_1_31F8(float max)
{
    s32 value = max;
    value = frandmod(value);
    max = value;
    return max;
}

MGTIMER *fn_1_3270(int type, int maxTime, int endTime, float x, float y)
{
    MGTIMER *timer;

    timer = MgTimerCreate(type);
    MgTimerParamSet(timer, maxTime * 60, endTime * 60, 0);
    MgTimerPosSet(timer, x, y);
    return timer;
}

void fn_1_32E4(MGTIMER *timer)
{
    MgTimerModeOnSet(timer, 1);
}

BOOL fn_1_3310(MGTIMER *timer)
{
    return MgTimerDoneCheck(timer);
}

void fn_1_3338(MGTIMER *timer)
{
    MgTimerDispOff(timer);
    MgTimerKill(timer);
}

void fn_1_3370(s16 padNo, s16 no)
{
    if (HuPadStkX[padNo] > 10) {
        lbl_1_bss_24C[no].pos.x += 10.0f;
    }
    if (HuPadStkX[padNo] < -10) {
        lbl_1_bss_24C[no].pos.x -= 10.0f;
    }
    if (HuPadStkY[padNo] > 10) {
        lbl_1_bss_24C[no].pos.z -= 10.0f;
    }
    if (HuPadStkY[padNo] < -10) {
        lbl_1_bss_24C[no].pos.z += 10.0f;
    }
    if (HuPadSubStkY[padNo] < 10) {
        lbl_1_bss_24C[no].pos.y -= 10.0f;
    }
    if (HuPadSubStkY[padNo] > -10) {
        lbl_1_bss_24C[no].pos.y += 10.0f;
    }
    print8(25, 86, 1.5f, "OBJ X:%.1f Y:%.1f Z:%.1f", lbl_1_bss_24C[no].pos.x, lbl_1_bss_24C[no].pos.y, lbl_1_bss_24C[no].pos.z);
}

void fn_1_35D8(void)
{
    u32 file[1] = { DATANUM(DATA_m609, 0x32) };
    s16 num[1] = { 1000 };
    s16 layer[1] = { 6 };
    s16 cam[1] = { HU3D_CAM0 };
    s16 blend[1] = { 1 };
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 j;
    ANIMDATA *anim;

    for (i = 0; i < 1; i++) {
        lbl_1_bss_6B64.num[i] = num[i];
        anim = HuSprAnimRead(HuDataSelHeapReadNum(file[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_6B64.work[i] = HuMemDirectMallocNum(HEAP_HEAP, num[i] * sizeof(M609_PARTWORK), HU_MEMNUM_OVL);
        lbl_1_bss_6B64.id[i] = Hu3DParticleCreate(anim, num[i]);
        Hu3DModelLayerSet(lbl_1_bss_6B64.id[i], layer[i]);
        Hu3DParticleHookSet(lbl_1_bss_6B64.id[i], fn_1_3BCC);
        Hu3DModelCameraSet(lbl_1_bss_6B64.id[i], cam[i]);
        Hu3DParticleBlendModeSet(lbl_1_bss_6B64.id[i], blend[i]);
        particle = Hu3DData[lbl_1_bss_6B64.id[i]].hookData;
        particle->emitCnt = 0;
        particle->work = lbl_1_bss_6B64.work[i];
        particle->count = 0;
        for (j = 0, data = particle->data; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
        }
    }
}

void fn_1_3860(HuVecF *pos)
{
    M609_PARTWORK work;
    HuVecF vel;
    HuVecF p;
    s16 i;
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
    work.velMul.x = 1.0f;
    work.velMul.y = 0.9f;
    work.velMul.z = 1.0f;
    work.rotSpeed = 0.0f;
    work.scaleSpeed = 0.0f;
    work.scaleMul = 0.0f;
    work.alphaSpeed = 0.01f;
    work.colorSpeed = 0.01f;
    for (i = 0; i < 12; i++) {
        work.gravity = 0.0f;
        p.x = pos->x;
        p.y = pos->y;
        p.z = pos->z;
        vel.x = 0.0f;
        vel.y = 10.0f;
        vel.z = 0.0f;
        scale = 80.0f;
        fn_1_3A48(0, p, vel, scale, 120, &work);
    }
}

s16 fn_1_3A48(s16 no, HuVecF pos, HuVecF vel, float scale, s16 time, M609_PARTWORK *work)
{
    HU3D_PARTICLE_DATA *data;
    M609_PARTWORK *partWork;
    s16 i;
    HU3D_PARTICLE *particle;
    HU3D_MODEL *model;
    s16 result;

    result = -1;
    model = &Hu3DData[lbl_1_bss_6B64.id[no]];
    particle = model->hookData;
    partWork = particle->work;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->scale == 0.0f) {
            partWork[i] = *work;
            data->pos = pos;
            data->vel = vel;
            data->color = partWork[i].color;
            data->scale = scale;
            data->time = time;
            particle->emitCnt = i;
            result = i;
            break;
        }
    }
    return result;
}

void fn_1_3BCC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    M609_PARTWORK *work;
    s16 color;
    s16 i;

    work = particle->work;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->scale > 0.0f) {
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
            if (--data->time <= 0) {
                data->scale = 0.0f;
            }
            DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
        }
    }
}

void fn_1_3FF0(M609_PLAYER *player, s16 type)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type == 0 || type == 1 || type == 6) {
        if (lbl_1_bss_30.sound[0].posMax >= player->pos.x && lbl_1_bss_30.sound[0].posMin <= player->pos.x) {
            panRate = (lbl_1_bss_30.sound[0].max - lbl_1_bss_30.sound[0].min) / (lbl_1_bss_30.sound[0].posMax - lbl_1_bss_30.sound[0].posMin);
            ofs = player->pos.x - lbl_1_bss_30.sound[0].posMin;
            ofs *= panRate;
            pan = ofs;
            pan += lbl_1_bss_30.sound[0].min;
        } else if (lbl_1_bss_30.sound[0].posMax < player->pos.x) {
            pan = lbl_1_bss_30.sound[0].max;
        } else if (lbl_1_bss_30.sound[0].posMin > player->pos.x) {
            pan = lbl_1_bss_30.sound[0].min;
        }
    }
    if (type == 0 || type == 2) {
        if (lbl_1_bss_30.sound[1].posMax >= player->pos.z && lbl_1_bss_30.sound[1].posMin <= player->pos.z) {
            volRate = (lbl_1_bss_30.sound[1].max - lbl_1_bss_30.sound[1].min) / (lbl_1_bss_30.sound[1].posMax - lbl_1_bss_30.sound[1].posMin);
            ofs = player->pos.z - lbl_1_bss_30.sound[1].posMin;
            ofs *= volRate;
            vol = ofs;
            vol += lbl_1_bss_30.sound[1].min;
        } else if (lbl_1_bss_30.sound[1].posMax < player->pos.z) {
            vol = lbl_1_bss_30.sound[1].max;
        } else if (lbl_1_bss_30.sound[1].posMin > player->pos.z) {
            vol = lbl_1_bss_30.sound[1].min;
        }
    }
    if (type == 2 || type == 3 || type == 4 || type == 5) {
        pan = lbl_1_bss_30.sound[0].min + (lbl_1_bss_30.sound[0].max - lbl_1_bss_30.sound[0].min) / 2;
    }
    if (type == 1 || type == 3) {
        vol = lbl_1_bss_30.sound[1].min + (lbl_1_bss_30.sound[1].max - lbl_1_bss_30.sound[1].min) / 2;
    }
    if (type == 4) {
        vol = lbl_1_bss_30.sound[1].min;
    }
    if (type == 5 || type == 6) {
        vol = lbl_1_bss_30.sound[1].max;
    }
    CharModelVoicePanSet(player->charNo, pan);
    CharModelVoiceVolSet(player->charNo, vol);
}

void fn_1_43F4(void)
{
    s16 i;

    lbl_1_bss_30.bgmNo = -1;
    lbl_1_bss_30.jingleNo = -1;
    lbl_1_bss_30.bgmId = 72;
    lbl_1_bss_30.jingleId = -1;
    lbl_1_bss_30.sound[0].min = 32;
    lbl_1_bss_30.sound[0].max = 96;
    lbl_1_bss_30.sound[0].posMin = -500.0f;
    lbl_1_bss_30.sound[0].posMax = 500.0f;
    lbl_1_bss_30.sound[1].min = 32;
    lbl_1_bss_30.sound[1].max = 96;
    lbl_1_bss_30.sound[1].posMin = -800.0f;
    lbl_1_bss_30.sound[1].posMax = 300.0f;
    for (i = 0; i < 9; i++) {
        lbl_1_bss_30.seF[i] = -1;
        lbl_1_bss_30.seNo[i] = -1;
    }
}

void fn_1_4538(void)
{
    if (lbl_1_bss_30.jingleId != -1 && lbl_1_bss_30.jingleNo == -1) {
        lbl_1_bss_30.jingleNo = HuAudJinglePlay(lbl_1_bss_30.jingleId);
    }
}

void fn_1_459C(void)
{
    if (lbl_1_bss_30.bgmNo == -1) {
        lbl_1_bss_30.bgmNo = HuAudBGMPlay(lbl_1_bss_30.bgmId);
    }
}

void fn_1_45EC(s16 bgmF, s16 speed)
{
    s16 no = bgmF ? lbl_1_bss_30.bgmNo : lbl_1_bss_30.jingleNo;

    if (no != -1) {
        HuAudSStreamFadeOut(no, speed);
        if (bgmF) {
            lbl_1_bss_30.bgmNo = -1;
        } else {
            lbl_1_bss_30.jingleNo = -1;
        }
    }
}

void fn_1_4698(s16 bgmF)
{
    s16 no;

    if (bgmF) {
        no = lbl_1_bss_30.bgmNo;
    } else {
        no = lbl_1_bss_30.jingleNo;
    }
    HuAudSStreamStop(no);
}

s16 lbl_1_data_42[9] = { 0x65D, 0x65E, 0x65F, 0x660, 0x661, 0x662, 0x663, 0x664, 0x665 };

void fn_1_46F8(s16 no, s16 type, HuVecF *pos)
{
    float ofs;
    float panRate;
    float volRate;
    s16 pan;
    s16 vol;

    if (type <= 5 && (no != 7 || lbl_1_bss_30.seF[no] == -1)) {
        if (type == 0 || type == 1) {
            if (lbl_1_bss_30.sound[0].posMax >= pos->x && lbl_1_bss_30.sound[0].posMin <= pos->x) {
                panRate = (lbl_1_bss_30.sound[0].max - lbl_1_bss_30.sound[0].min) / (lbl_1_bss_30.sound[0].posMax - lbl_1_bss_30.sound[0].posMin);
                ofs = pos->x - lbl_1_bss_30.sound[0].posMin;
                ofs *= panRate;
                pan = ofs;
                pan += lbl_1_bss_30.sound[0].min;
            } else if (lbl_1_bss_30.sound[0].posMax < pos->x) {
                pan = lbl_1_bss_30.sound[0].max;
            } else if (lbl_1_bss_30.sound[0].posMin > pos->x) {
                pan = lbl_1_bss_30.sound[0].min;
            }
        }
        if (type == 0 || type == 2) {
            if (lbl_1_bss_30.sound[1].posMax >= pos->z && lbl_1_bss_30.sound[1].posMin <= pos->z) {
                volRate = (lbl_1_bss_30.sound[1].max - lbl_1_bss_30.sound[1].min) / (lbl_1_bss_30.sound[1].posMax - lbl_1_bss_30.sound[1].posMin);
                ofs = pos->z - lbl_1_bss_30.sound[1].posMin;
                ofs *= volRate;
                vol = ofs;
                vol += lbl_1_bss_30.sound[1].min;
            } else if (lbl_1_bss_30.sound[1].posMax < pos->z) {
                vol = lbl_1_bss_30.sound[1].max;
            } else if (lbl_1_bss_30.sound[1].posMin > pos->z) {
                vol = lbl_1_bss_30.sound[1].min;
            }
        }
        if (type == 2 || type == 3 || type == 4 || type == 5) {
            pan = lbl_1_bss_30.sound[0].min + (lbl_1_bss_30.sound[0].max - lbl_1_bss_30.sound[0].min) / 2;
        }
        if (type == 1 || type == 3) {
            vol = lbl_1_bss_30.sound[1].min + (lbl_1_bss_30.sound[1].max - lbl_1_bss_30.sound[1].min) / 2;
        }
        if (type == 4) {
            vol = lbl_1_bss_30.sound[1].min;
        }
        if (type == 5) {
            vol = lbl_1_bss_30.sound[1].max;
        }
        lbl_1_bss_30.seF[no] = 1;
        lbl_1_bss_30.seNo[no] = HuAudFXPlayVolPan(lbl_1_data_42[no], vol, pan);
    }
}

void fn_1_4B48(s16 no, s16 pan)
{
    if (lbl_1_bss_30.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_30.seNo[no]) == 2) {
        HuAudFXPanning(lbl_1_bss_30.seNo[no], pan);
    }
}

void fn_1_4BD8(s16 no, s16 pitch)
{
    if (lbl_1_bss_30.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_30.seNo[no]) == 2) {
        HuAudFXPitchSet(lbl_1_bss_30.seNo[no], pitch);
    }
}

void fn_1_4C68(s16 no, s16 vol)
{
    if (lbl_1_bss_30.seF[no] == 1 && HuAudFXStatusGet(lbl_1_bss_30.seNo[no]) == 2) {
        HuAudFXVolSet(lbl_1_bss_30.seNo[no], vol);
    }
}

void fn_1_4CF8(s16 no, s16 speed)
{
    if (lbl_1_bss_30.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_30.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_30.seNo[no]) == 3)) {
        lbl_1_bss_30.seF[no] = -1;
        HuAudFXFadeOut(lbl_1_bss_30.seNo[no], speed);
    }
}

void fn_1_4DC8(s16 no)
{
    if (lbl_1_bss_30.seF[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_30.seNo[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_30.seNo[no]) == 3)) {
        lbl_1_bss_30.seF[no] = -1;
        HuAudFXStop(lbl_1_bss_30.seNo[no]);
    }
}

void fn_1_4E90(void)
{
    HuAudAllStop();
}
