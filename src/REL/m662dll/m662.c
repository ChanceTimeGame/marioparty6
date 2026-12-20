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
u8 lbl_1_bss_A74[8];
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

    for (i = 0; i < 4; i++) {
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
    u32 motFile[6] = { 0x930000, 0x930002, 0x930003, 0x930004, 0x930006, 0x930028 };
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
            lbl_1_bss_2F4[i].pad.stkY = HuPadStkY[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.subStkX = HuPadSubStkX[lbl_1_bss_2F4[i].padNo];
            lbl_1_bss_2F4[i].pad.subStkY = HuPadSubStkY[lbl_1_bss_2F4[i].padNo];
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
        lbl_1_bss_210.pad[i].stkX = HuPadStkX[i];
        lbl_1_bss_210.pad[i].stkY = HuPadStkY[i];
        lbl_1_bss_210.pad[i].subStkX = HuPadSubStkX[i];
        lbl_1_bss_210.pad[i].subStkY = HuPadSubStkY[i];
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

/* @@PART2@@ */
/* @@END@@ */
