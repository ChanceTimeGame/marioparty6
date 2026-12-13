/* @@HEAD@@ */
#include "REL/m644dll/m644.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

int rand8(void);

OMOBJMAN *lbl_1_bss_0;
M644_CAMERA lbl_1_bss_8;
M644_STAGE lbl_1_bss_40;

s16 lbl_1_data_0 = 1;
s16 lbl_1_data_2[4] = { -1, -1, -1, -1 };
s16 lbl_1_data_A = -1;
s32 lbl_1_data_C = -1;
s32 lbl_1_data_10 = -1;

MGSEQ_PARAM lbl_1_data_14 = {
    300,
    0,
    fn_1_234,
    fn_1_254,
    fn_1_2D4,
    fn_1_330,
    fn_1_334,
    fn_1_490,
    fn_1_4BC,
    fn_1_528,
    fn_1_52C,
};

s32 lbl_1_data_40[7] = {
    DATANUM(DATA_m644, 0x00),
    DATANUM(DATA_m644, 0x01),
    DATANUM(DATA_m644, 0x02),
    DATANUM(DATA_m644, 0x03),
    DATANUM(DATA_m644, 0x04),
    DATANUM(DATA_m644, 0x05),
    DATANUM(DATA_m644, 0x06),
};

s32 lbl_1_data_70[4] = {
    DATANUM(DATA_m644, 0x38),
    DATANUM(DATA_m644, 0x39),
    DATANUM(DATA_m644, 0x3A),
    DATANUM(DATA_m644, 0x3B),
};

HU3D_MOTIONID lbl_1_data_80[4] = { -1, -1, -1, -1 };

/* com walk speed by difficulty */
float lbl_1_data_178[4] = { 10.0f, 10.0f, 11.0f, 14.0f };

s32 lbl_1_data_188[17] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x05),
    DATANUM(DATA_mariomot, 0x38),
    DATANUM(DATA_mario, 0xCB),
    DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mario, 0xCA),
    DATANUM(DATA_mariomot, 0x0F),
    DATANUM(DATA_mariomot, 0x10),
    DATANUM(DATA_mariomot, 0x11),
    DATANUM(DATA_mariomot, 0x12),
    DATANUM(DATA_mariomot, 0x16),
    DATANUM(DATA_mariomot, 0x16),
    0,
};

s32 lbl_1_data_1CC = -1;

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

/* Called, never inlined, by the other retail files. */
#pragma auto_inline off
OMOBJMAN *fn_1_A0(void)
{
    return lbl_1_bss_0;
}
#pragma auto_inline reset

void fn_1_B0(s16 grpNo)
{
    s32 i = 0;
    s32 winGrp;

    for (i = 0; i < 4; i++) {
        if (grpNo == GwPlayerConf[i].grpNo) {
            lbl_1_data_2[i] = GwPlayerConf[i].charNo;
        }
    }
    lbl_1_data_0 = 0;
    lbl_1_data_A = grpNo;
    if (lbl_1_data_2[0] != -1 && lbl_1_data_2[1] != -1 && lbl_1_data_2[2] != -1 && lbl_1_data_2[3] != -1) {
        winGrp = rand8() % 2;
        for (i = 0; i < 4; i++) {
            if (winGrp == GwPlayerConf[i].grpNo) {
                lbl_1_data_2[i] = -1;
            }
        }
        lbl_1_data_A = 1 - winGrp;
    }
}

#pragma auto_inline off
s32 fn_1_224(void)
{
    return lbl_1_data_A;
}
#pragma auto_inline reset

void fn_1_234(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

void fn_1_254(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0) {
        lbl_1_data_10 = HuAudFXPlay(1974);
    }
    if (MgSeqFrameNoGet() == 170 && lbl_1_data_10 != -1) {
        HuAudFXFadeOut(lbl_1_data_10, 500);
    }
    if (MgSeqFrameNoGet() == 200) {
        MgSeqModeNext();
    }
}

void fn_1_2D4(s16 mode, s16 frameNo)
{
    if (lbl_1_data_C == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        lbl_1_data_C = HuAudSStreamPlay(0x4F);
    }
}

void fn_1_330(s16 mode, s16 frameNo) { }

void fn_1_334(s16 mode, s16 frameNo)
{
    s32 i;

    if (MgSeqFrameNoGet() == 0) {
        if (lbl_1_data_C != -1) {
            HuAudSStreamFadeOut(lbl_1_data_C, 100);
            lbl_1_data_C = -1;
        }
        if (lbl_1_data_0 != 0) {
            MgSeqDrawSet();
            fn_1_913C(0);
            fn_1_913C(1);
            fn_1_1124(0);
            fn_1_1124(1);
        }
        else {
            fn_1_913C(1 - lbl_1_data_A);
            fn_1_1124(1 - lbl_1_data_A);
            for (i = 0; i < 4; i++) {
                if (lbl_1_data_2[i] != -1) {
                    GWMgCoinBonusSet(i, 10);
                }
            }
            MgSeqWinnerSet(lbl_1_data_2[0], lbl_1_data_2[1], lbl_1_data_2[2], lbl_1_data_2[3]);
        }
    }
}

void fn_1_490(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() > 120) {
        MgSeqModeNext();
    }
}

void fn_1_4BC(s16 mode, s16 frameNo)
{
    s32 unused = 0;

    if (MgSeqFrameNoGet() == 0) {
        if (lbl_1_data_0 != 0) {
            fn_1_56D4(1 - lbl_1_data_A);
        }
        else {
            fn_1_559C(lbl_1_data_A);
        }
    }
}

void fn_1_528(s16 mode, s16 frameNo) { }

void fn_1_52C(s16 mode, s16 frameNo) { }

void ObjectSetup(void)
{
    lbl_1_bss_0 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_14);
    fn_1_1690();
    HuPrcChildCreate(fn_1_590, 0x220, 0x2000, 0, lbl_1_bss_0);
}

void fn_1_590(void)
{
    while (TRUE) {
        MgActorExec();
        HuPrcVSleep();
    }
}

/* camera */

void fn_1_5A8(void)
{
    s32 j;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            lbl_1_bss_8.model[i][j] = Hu3DModelCreateData(lbl_1_data_40[j]);
            Hu3DModelAttrSet(lbl_1_bss_8.model[i][j], HU3D_MOTATTR_PAUSE);
            Hu3DModelTPLvlSet(lbl_1_bss_8.model[i][j], 0.0f);
        }
    }
}

void fn_1_690(s32 side, s32 motNo)
{
    s32 camBit[2] = { HU3D_CAM0, HU3D_CAM1 };
    lbl_1_bss_8.motNo[side] = motNo;
    fn_1_1180(side);
}

BOOL fn_1_6F8(s32 side)
{
    s16 motNo = lbl_1_bss_8.motNo[side];
    return Hu3DMotionEndCheck(lbl_1_bss_8.model[side][motNo]);
}

float fn_1_760(s32 side)
{
    s16 motNo = lbl_1_bss_8.motNo[side];
    return Hu3DMotionTimeGet(lbl_1_bss_8.model[side][motNo]);
}

s32 fn_1_7C8(s32 no)
{
    s32 seqNo[12] = { 0, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, 6 };
    return seqNo[no];
}

void fn_1_848(void)
{
    s32 i;
    OMOBJ *obj;
    M644_CAMERA *work;

    Hu3DCameraCreate(HU3D_CAM0 | HU3D_CAM1);
    Hu3DCameraPerspectiveSet(HU3D_CAM0 | HU3D_CAM1, 45.0f, 100.0f, 160000.0f, 1.2f);
    Hu3DCameraPosSet(HU3D_CAM0 | HU3D_CAM1, 0.0f, 1000.0f, 2400.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 80000.0f);
    for (i = 0; i < 2; i++) {
        s32 camBit[2] = { HU3D_CAM0, HU3D_CAM1 };
        s32 x[2] = { 0, 0 };
        s32 y[2] = { 0, 0 };
        s32 w[2] = { 640, 0 };
        s32 h[2] = { 480, 0 };
        Hu3DCameraViewportSet(camBit[i], 0.0f, 0.0f, w[i], h[i], 0.0f, 1.0f);
        Hu3DCameraScissorSet(camBit[i], x[i], y[i], w[i], h[i]);
    }
    obj = omAddObjEx(fn_1_A0(), 0x110, 0, 0, 0, fn_1_C0C);
    obj->data = &lbl_1_bss_8;
    memset(obj->data, 0, sizeof(M644_CAMERA));
    work = obj->data;
    work->split = 0.0f;
    fn_1_5A8();
    fn_1_690(0, 0);
    fn_1_690(1, 0);
    fn_1_11F0();
}

void fn_1_C0C(OMOBJ *obj)
{
    fn_1_11F0();
    obj->objFunc = fn_1_C44;
}

void fn_1_C44(OMOBJ *obj)
{
    M644_CAMERA *work = obj->data;
    float t;

    fn_1_11F0();
    if (MgSeqFrameNoGet() > 139) {
        s32 camBit[2] = { HU3D_CAM0, HU3D_CAM1 };
        work->split = (MgSeqFrameNoGet() - 139) / 60.0f;
        t = work->split;
        Hu3DCameraPerspectiveSet(HU3D_CAM0 | HU3D_CAM1, 45.0f, 100.0f, 160000.0f, (576.0f - 288.0f * t) / 480.0f);
        Hu3DCameraViewportSet(camBit[0], 0.0f, 0.0f, 640.0f - 320.0f * t, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(camBit[0], 0, 0, 640.0 - 320.0 * t, 480);
        Hu3DCameraViewportSet(camBit[1], 640.0f - 320.0f * t, 0.0f, 320.0 * t, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(camBit[1], 640.0 - 320.0 * t, 0, 320.0 * t, 480);
    }
    if (MgSeqModeGet() == 3) {
        fn_1_9664();
        work->split = 0.0f;
        obj->objFunc = fn_1_EE0;
    }
}

void fn_1_EE0(OMOBJ *obj)
{
    M644_CAMERA *work = obj->data;
    s32 i;
    s16 motNo;
    float speed;

    fn_1_11F0();
    if (fn_1_6F8(0) == FALSE && lbl_1_bss_8.playF[0] == 0) {
        fn_1_94A4(0);
    }
    if (fn_1_6F8(1) == FALSE && lbl_1_bss_8.playF[1] == 0) {
        fn_1_94A4(1);
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_8.playF[i] == 1) {
            motNo = lbl_1_bss_8.motNo[i];
            speed = fn_1_9178(i);
            Hu3DMotionSpeedSet(lbl_1_bss_8.model[i][motNo], speed);
        }
    }
    if (fn_1_9114()) {
        obj->objFunc = fn_1_1060;
    }
}

void fn_1_1060(OMOBJ *obj)
{
    M644_CAMERA *work = obj->data;
    s32 i;
    s16 motNo;
    float speed;

    fn_1_11F0();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_8.playF[i] == 1) {
            motNo = lbl_1_bss_8.motNo[i];
            speed = fn_1_9178(i);
            Hu3DMotionSpeedSet(lbl_1_bss_8.model[i][motNo], speed);
        }
    }
}

void fn_1_1124(s32 side)
{
    s16 motNo = lbl_1_bss_8.motNo[side];
    lbl_1_bss_8.playF[side] = 1;
    lbl_1_bss_8.speed[side] = 1.0f;
}

void fn_1_1180(s32 side)
{
    s16 motNo = lbl_1_bss_8.motNo[side];
    Hu3DModelAttrReset(lbl_1_bss_8.model[side][motNo], HU3D_MOTATTR_PAUSE);
}

void fn_1_11F0(void)
{
    s32 i;
    s32 motNo;
    HuVecF pos;
    HuVecF target;

    for (i = 0; i < 2; i++) {
        s32 camBit[2] = { HU3D_CAM0, HU3D_CAM1 };
        HU3D_MODELID modelId;
        motNo = lbl_1_bss_8.motNo[i];
        modelId = lbl_1_bss_8.model[i][motNo];
        if (Hu3DMotionEndCheck(lbl_1_bss_8.model[i][motNo]) != TRUE) {
            Hu3DModelObjPosGet(lbl_1_bss_8.model[i][motNo], "CAMgrid", &pos);
            Hu3DModelObjPosGet(lbl_1_bss_8.model[i][motNo], "CAMintgrid", &target);
            Hu3DCameraPosSet(camBit[i], pos.x, pos.y, pos.z, 0.0f, 1.0f, 0.0f, target.x, target.y, target.z);
        }
    }
}

void fn_1_134C(void)
{
    Mtx mtx;
    HuVecF target;
    HuVecF pos;

    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    pos.x = 100.0f;
    pos.y = 500.0f;
    pos.z = 1400.0f;
    fn_1_80D4(0, mtx);
    PSMTXMultVec(mtx, &target, &target);
    PSMTXMultVec(mtx, &pos, &pos);
    Hu3DCameraPosSet(HU3D_CAM0, pos.x, pos.y, pos.z, 0.0f, 1.0f, 0.0f, target.x, target.y, target.z);
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    pos.x = 100.0f;
    pos.y = 500.0f;
    pos.z = 1400.0f;
    fn_1_80D4(1, mtx);
    PSMTXMultVec(mtx, &target, &target);
    PSMTXMultVec(mtx, &pos, &pos);
    Hu3DCameraPosSet(HU3D_CAM1, pos.x, pos.y, pos.z, 0.0f, 1.0f, 0.0f, target.x, target.y, target.z);
}

void fn_1_1510(void)
{
    s32 camBit[2] = { HU3D_CAM0, HU3D_CAM1 };
    s32 side = fn_1_224();

    Hu3DCameraPerspectiveSet(camBit[side], 45.0f, 100.0f, 160000.0f, 1.2f);
    Hu3DCameraViewportSet(camBit[side], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(camBit[side], 0, 0, 640, 480);
    Hu3DCameraViewportSet(camBit[1 - side], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(camBit[1 - side], 0, 0, 0, 0);
    fn_1_9614();
}

/* stage */

void fn_1_1690(void)
{
    OMOBJ *obj = omAddObjEx(fn_1_A0(), 0x100, 0, 0, 0, fn_1_16F4);
    obj->data = &lbl_1_bss_40;
    memset(obj->data, 0, sizeof(M644_STAGE));
}

void fn_1_16F4(OMOBJ *obj)
{
    s32 j;
    s32 i;
    s32 k;
    M644_STAGE *work = obj->data;
    HU3D_LIGHTID lightId;
    HU3D_MODELID colMdl[2];

    Hu3DLighInit();
    work->colMdl[0] = Hu3DModelCreateData(DATANUM(DATA_m644, 0x17));
    work->colMdl[1] = Hu3DModelCreateData(DATANUM(DATA_m644, 0x18));
    work->rockMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x29));
    if (GWMgTimeGet() == 0) {
        work->mapMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1A));
        work->lightMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x19));
        work->rockMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x29));
        work->mdl8 = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1C));
        work->mdlA = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1D));
        work->mdlC = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1B));
        work->mdlE = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1E));
        work->camMdl[0] = Hu3DModelCreateData(DATANUM(DATA_m644, 0x37));
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                s32 mdlFile[3] = { DATANUM(DATA_m644, 0x4D), DATANUM(DATA_m644, 0x4F), DATANUM(DATA_m644, 0x51) };
                s32 motFile[3] = { DATANUM(DATA_m644, 0x4E), DATANUM(DATA_m644, 0x50), DATANUM(DATA_m644, 0x52) };
                if (i == 0) {
                    work->sideMdl[i][j] = Hu3DModelCreateData(mdlFile[j]);
                }
                else {
                    work->sideMdl[i][j] = Hu3DModelLink(work->sideMdl[0][j]);
                }
                work->sideMot[i][j] = Hu3DJointMotionData(work->sideMdl[i][j], motFile[j]);
                Hu3DMotionSet(work->sideMdl[i][j], work->sideMot[i][j]);
            }
            Hu3DModelAttrReset(work->sideMdl[i][0], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(work->sideMdl[i][1], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(work->sideMdl[i][2], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(work->sideMdl[i][2], HU3D_MOTATTR_PAUSE);
        }
    }
    else {
        work->mapMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x20));
        work->lightMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1F));
        work->mdl8 = Hu3DModelCreateData(DATANUM(DATA_m644, 0x23));
        work->mdlA = Hu3DModelCreateData(DATANUM(DATA_m644, 0x22));
        work->mdlC = Hu3DModelCreateData(DATANUM(DATA_m644, 0x21));
        work->mdlE = Hu3DModelCreateData(DATANUM(DATA_m644, 0x24));
        work->camMdl[0] = Hu3DModelCreateData(DATANUM(DATA_m644, 0x3D));
        work->mdl18 = Hu3DModelCreateData(DATANUM(DATA_m644, 0x25));
        work->mot18 = Hu3DJointMotionData(work->mdl18, DATANUM(DATA_m644, 0x26));
        Hu3DMotionSet(work->mdl18, work->mot18);
        Hu3DModelAttrSet(work->mdl18, HU3D_MOTATTR_LOOP);
    }
    for (k = 0; k < 4; k++) {
        lbl_1_data_80[k] = Hu3DJointMotionData(work->camMdl[0], lbl_1_data_70[k]);
    }
    work->camMdl[1] = Hu3DModelLink(work->camMdl[0]);
    Hu3DMotionSet(work->camMdl[0], lbl_1_data_80[0]);
    Hu3DMotionSet(work->camMdl[1], lbl_1_data_80[0]);
    work->mot8 = Hu3DJointMotionData(work->mdl8, DATANUM(DATA_m644, 0x27));
    work->motA = Hu3DJointMotionData(work->mdlA, DATANUM(DATA_m644, 0x28));
    Hu3DMotionSet(work->mdl8, work->mot8);
    Hu3DMotionSet(work->mdlA, work->motA);
    Hu3DModelAttrSet(work->mdl8, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->mdlA, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->mdlC, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(work->camMdl[0], HU3D_CAM0);
    Hu3DModelCameraSet(work->camMdl[1], HU3D_CAM1);
    colMdl[0] = work->colMdl[0];
    colMdl[1] = work->colMdl[1];
    MgActorColMapInit(colMdl, 2, 28);
    MgActorColMapMaskSet(0, 0x60);
    MgActorColMapMaskSet(1, 0x80);
    Hu3DModelAttrSet(work->colMdl[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->colMdl[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work->camMdl[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(work->camMdl[1], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(work->camMdl[0], 0);
    Hu3DModelLayerSet(work->camMdl[1], 0);
    Hu3DModelLayerSet(work->mapMdl, 1);
    Hu3DModelLayerSet(work->lightMdl, 1);
    Hu3DModelLayerSet(work->mdlC, 2);
    Hu3DModelLayerSet(work->mdlA, 3);
    Hu3DModelLayerSet(work->mdl8, 3);
    Hu3DModelLayerSet(work->mdlE, 3);
    Hu3DModelAttrSet(work->mdlA, HU3D_MOTATTR_LOOP);
    Hu3DModelLightInfoSet(work->lightMdl, 1);
    lightId = Hu3DModelLightIdGet(work->lightMdl, "no644douro-inf_light1");
    Hu3DGLightInfinitytSet(lightId);
    Hu3DGLightStaticSet(lightId, TRUE);
    {
        HuVecF pos = { -100.0f, 3000.0f, 0.0f };
        HuVecF up = { 0.0f, 0.0f, 1.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
    }
    Hu3DShadowMultiCreate(45.0f, 20.0f, 5000.0f, HU3D_CAM0 | HU3D_CAM1);
    Hu3DShadowMultiSizeSet(64, HU3D_CAM0 | HU3D_CAM1);
    if (GWMgTimeGet() == 0) {
        Hu3DShadowMultiTPLvlSet(0.7f, HU3D_CAM0 | HU3D_CAM1);
        Hu3DShadowMultiColSet(79, 110, 128, HU3D_CAM0 | HU3D_CAM1);
    }
    else {
        Hu3DShadowMultiTPLvlSet(0.6f, HU3D_CAM0 | HU3D_CAM1);
        Hu3DShadowMultiColSet(15, 46, 64, HU3D_CAM0 | HU3D_CAM1);
    }
    Hu3DModelShadowMapSet(work->mapMdl);
    fn_1_7D98();
    fn_1_4E84();
    fn_1_6838();
    fn_1_848();
    fn_1_9190();
    obj->objFunc = NULL;
}

void fn_1_1EA4(void) { }

#pragma auto_inline off
void fn_1_1EA8(s32 no, HuVecF *pos, Mtx mtx)
{
    char *objName[5] = { "no644douro-rockPOS01", "no644douro-rockPOS02", "no644douro-rockPOS03", "no644douro-rockPOS04",
        "no644douro-rockPOS05" };
    Hu3DModelObjMtxGet(lbl_1_bss_40.rockMdl, objName[no], mtx);
    Hu3DMtxTransGet(mtx, pos);
}
#pragma auto_inline reset

void fn_1_1F38(s32 no, Mtx mtx)
{
    char *objName[5] = { "no644douro-col1", "no644douro-col2", "no644douro-col3", "no644douro-col4", "no644douro-col5" };
    Hu3DModelObjMtxGet(lbl_1_bss_40.colMdl[0], objName[no >> 1], mtx);
}

void fn_1_1FB4(s32 side, s32 seqNo)
{
    if ((seqNo >> 1) <= 3) {
        OSReport("camera index = %d, seq = %d\n", side, seqNo >> 1);
        Hu3DMotionSet(lbl_1_bss_40.camMdl[side], lbl_1_data_80[seqNo >> 1]);
        Hu3DModelAttrReset(lbl_1_bss_40.camMdl[side], HU3D_MOTATTR_LOOP);
    }
}

void fn_1_205C(s32 side)
{
    Hu3DModelAttrSet(lbl_1_bss_40.camMdl[side], HU3D_MOTATTR_PAUSE);
}

void fn_1_20A0(s32 side)
{
    Hu3DModelAttrReset(lbl_1_bss_40.sideMdl[side][2], HU3D_MOTATTR_PAUSE);
}

/* player */

void fn_1_20E4(MGPLAYER *player)
{
    MgPlayerAttrSet(player, MGPLAYER_ATTR_COMSTK);
}

void fn_1_2110(MGPLAYER *player)
{
    MgPlayerAttrReset(player, MGPLAYER_ATTR_COMSTK);
}

int fn_1_213C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->paramB & 0x100) {
        return 0;
    }
    else {
        return 1;
    }
}

void fn_1_215C(M644_PLAYER *work)
{
    if (work->type) {
        work->comMode = 0;
        work->comTimer = 0;
        work->comTarget = -1;
        fn_1_21B8(work);
        fn_1_24D4(work);
    }
}

void fn_1_21B8(M644_PLAYER *work)
{
    s32 rockNo = fn_1_9124(work->grpNo);
    s32 unused = fn_1_6588(rockNo);
    HuVecF pos;
    s32 i;

    fn_1_1EA8(rockNo >> 1, &pos, work->comMtx);
    for (i = 0; i < 3; i++) {
        work->comDist[i] = fn_1_65A4(work->grpNo, rockNo, i);
        fn_1_6684(rockNo, i, &work->comPosB[i]);
        fn_1_671C(rockNo, i, &work->comPosA[i]);
    }
    work->comLen = fn_1_6768(rockNo, 0);
}

void fn_1_2288(M644_PLAYER *work)
{
    HuVecF pos;
    s32 target = work->comTarget;
    HuVecF a = work->comPosA[target];
    HuVecF b = work->comPosB[target];
    s32 rockNo = fn_1_9124(work->grpNo);
    s32 type = fn_1_67CC(rockNo, 0);
    float scaleZ[3] = { 1.8f, 1.2f, 1.1f };
    float scaleX[3] = { 1.45f, 1.0f, 1.0f };
    s32 side;

    MgActorPosGet(work->partner->player->actor, &pos);
    a.z += work->comLen * scaleZ[type];
    PSMTXMultVec(work->comMtx, &a, &a);
    side = a.x * (pos.z - b.z) + (pos.x * (b.z - a.z) + b.x * (a.z - pos.z));
    if (side != 0) {
        a = work->comPosA[target];
        a.z += work->comLen * scaleZ[type];
        if (side > 0) {
            a.x += (work->comLen / 2.0f) * scaleX[type];
        }
        else {
            a.x -= (work->comLen / 2.0f) * scaleX[type];
        }
        PSMTXMultVec(work->comMtx, &a, &a);
    }
    work->comGoal = a;
}

void fn_1_24D4(M644_PLAYER *work)
{
    s32 i;
    s32 target = 0;
    float min = -1.0f;

    if (work->comDif == 2 || work->comDif == 3) {
        for (i = 0; i < 3; i++) {
            if (work->comDist[i] < 0.0f) {
                continue;
            }
            if (min < 0.0f) {
                min = work->comDist[i];
                target = i;
            }
            else {
                if (work->comDist[i] < min) {
                    target = i;
                }
                if (work->comDist[i] == min && rand8() % 100 < 50) {
                    target = i;
                }
            }
        }
        if ((work->partner->comDif == 2 || work->partner->comDif == 3) && work->partner->comTarget != -1) {
            target = work->partner->comTarget;
        }
    }
    else {
        s32 tries = 10;
        do {
            i = rand8() % 3;
            if (--tries == 0) {
                break;
            }
        } while (work->comDist[i] < 0.0f);
        target = i;
    }
    work->comTarget = target;
    fn_1_2288(work);
    MgPlayerComStkOn(work->player);
    MgPlayerVecChase(work->player, &work->comGoal, work->comSpeed, 0.0f);
}

void fn_1_28CC(M644_PLAYER *work)
{
    s32 rockNo = fn_1_9124(work->grpNo);
    Mtx mtx;
    HuVecF rockPos;
    HuVecF mid;
    HuVecF a;
    HuVecF b;

    work->comTarget = 0;
    fn_1_1EA8(rockNo >> 1, &rockPos, mtx);
    fn_1_7FF4(work->grpNo, 0, &a);
    fn_1_7FF4(work->grpNo, 1, &b);
    mid.x = (a.x + b.x) / 2.0f;
    mid.y = (a.y + b.y) / 2.0f;
    mid.z = (a.z + b.z) / 2.0f;
    work->comGoal.x = (rockPos.x + mid.x) / 2.0f;
    work->comGoal.y = (rockPos.y + mid.y) / 2.0f;
    work->comGoal.z = (rockPos.z + mid.z) / 2.0f;
    OSReport("%d,  %d : %f, %f, %f\n", rockNo >> 1, work->no, work->comGoal.x, work->comGoal.y, work->comGoal.z);
    work->comGoal.x += frandmod(400) - 200.0f;
    if ((rockNo >> 1) == 4) {
        work->comGoal.z += frandmod(140) - 40.0f;
    }
    else {
        work->comGoal.z += frandmod(200) - 100.0f;
    }
    MgPlayerComStkOn(work->player);
    MgPlayerVecChase(work->player, &work->comGoal, work->comSpeed, 0.0f);
    OSReport("target %d : %f, %f, %f\n", work->no, work->comGoal.x, work->comGoal.y, work->comGoal.z);
}

BOOL fn_1_2B44(M644_PLAYER *work)
{
    work->comMode = 2;
    if (work->comTarget == -1) {
        fn_1_21B8(work);
        fn_1_24D4(work);
    }
    if (MgPlayerVecChase(work->player, &work->comGoal, work->comSpeed, 40.0f)) {
        s32 target = work->comTarget;
        HuVecF pos = work->comPosA[target];
        PSMTXMultVec(work->comMtx, &pos, &pos);
        MgPlayerComStkOff(work->player);
        work->comMode = 3;
        MgActorVecChase(work->player->actor, &pos, 0.0f, 0.0f);
        return TRUE;
    }
    if (work->comMode != 7 && (work->comDif == 0 || work->comDif == 1)) {
        float range = 112.0f;
        HuVecF pos;
        HuVecF partnerPos;
        HuVecF dir;
        range *= range;
        MgActorPosGet(work->player->actor, &pos);
        MgActorPosGet(work->partner->player->actor, &partnerPos);
        PSVECSubtract(&pos, &partnerPos, &dir);
        dir.y = 0.0f;
        if (PSVECSquareMag(&dir) < range && work->partner->comMode != 7
            && (work->partner->player->mode != MGPLAYER_MODE_JUMP || work->partner->player->mode != MGPLAYER_MODE_KICK)) {
            MgPlayerModeLandSet(work->player, MGPLAYER_MODE_JUMP);
            work->comMode = 7;
        }
    }
    if (work->comDif != 0 && work->comDif != 1) {
        fn_1_2288(work);
    }
    return FALSE;
}

s32 fn_1_2FE0(M644_PLAYER *work)
{
    s32 chance;

    if (work->player->mode != MGPLAYER_MODE_PUNCH && work->player->mode != MGPLAYER_MODE_KICK) {
    if (work->player->mode == MGPLAYER_MODE_JUMP) {
        work->comTimer--;
        if (work->comTimer == 0) {
            MgPlayerPadSet(work->player, 0, 0, PAD_BUTTON_B, 0);
            work->comMode = 6;
        }
        else if (work->comTimer != 1) {
            MgPlayerPadSet(work->player, 0, 0, 0, PAD_BUTTON_A);
        }
    }
    else {
        chance = 0;
        switch (work->comDif) {
            case 0:
                chance = 5;
                break;
            case 1:
                chance = 40;
                break;
            case 2:
                chance = 50;
                break;
            case 3:
                chance = 65;
                if (lbl_1_data_1CC != work->grpNo || lbl_1_data_1CC == -1) {
                    chance = 80;
                }
                break;
        }
        if (rand8() % 100 > chance) {
            MgPlayerModeLandSet(work->player, MGPLAYER_MODE_PUNCH);
            work->comMode = 6;
            work->comTimer = 0;
        }
        else {
            MgPlayerPadSet(work->player, 0, 0, PAD_BUTTON_A, 0);
            switch (work->comDif) {
                case 0:
                    work->comTimer = rand8() % 4 + 12;
                    break;
                case 1:
                    work->comTimer = rand8() % 4 + 10;
                    break;
                case 2:
                    work->comTimer = rand8() % 4 + 6;
                    break;
                case 3:
                    work->comTimer = rand8() % 4 + 4;
                    if (lbl_1_data_1CC != work->grpNo || lbl_1_data_1CC == -1) {
                        work->comTimer = rand8() % 2 + 4;
                    }
                    break;
            }
        }
    }
    if (work->comTimer == 0 && work->comMode != 6) {
        work->comMode != 6;
    }
    }
}

s32 fn_1_32D0(M644_PLAYER *work)
{
    if (work->player->mode != MGPLAYER_MODE_PUNCH && work->player->mode != MGPLAYER_MODE_KICK
        && !MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
        work->comMode = 0;
    }
}

void fn_1_3338(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *player = work->player;

    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_HIT | MGPLAYER_VIBATTR_KNOCKBACK)) {
        fn_1_215C(work);
    }
    switch (work->comMode) {
        case 0:
            fn_1_21B8(work);
            if (rand8() % 100 < 50) {
                fn_1_24D4(work);
            }
            else {
                fn_1_28CC(work);
            }
            work->comTimer = 0;
            fn_1_2B44(work);
            break;
        case 2:
        case 7:
            fn_1_2B44(work);
            break;
        case 3:
            if (rand8() % 100 < 50) {
                work->comMode = 4;
                work->comTimer = 10;
            }
            else {
                work->comMode = 1;
                work->comTimer = 40;
            }
            break;
        case 4:
            work->comTimer--;
            if (work->comTimer == 0) {
                work->comMode = 5;
                fn_1_2FE0(work);
            }
            break;
        case 5:
            fn_1_2FE0(work);
            break;
        case 6:
            fn_1_32D0(work);
            break;
        case 1:
            work->comTimer--;
            if (work->comTimer == 0) {
                fn_1_21B8(work);
                if (rand8() % 100 < 50) {
                    fn_1_24D4(work);
                }
                else {
                    fn_1_28CC(work);
                }
                work->comTimer = 0;
                fn_1_2B44(work);
            }
            break;
    }
}

void fn_1_3BBC(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *player = work->player;

    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_HIT | MGPLAYER_VIBATTR_KNOCKBACK)) {
        fn_1_215C(work);
    }
    switch (work->comMode) {
        case 0:
            fn_1_21B8(work);
            if (rand8() % 100 < 75) {
                fn_1_24D4(work);
            }
            else {
                fn_1_28CC(work);
            }
            work->comTimer = 0;
            fn_1_2B44(work);
            break;
        case 2:
        case 7:
            fn_1_2B44(work);
            break;
        case 3:
            if (rand8() % 100 < 70) {
                work->comMode = 4;
                work->comTimer = 8;
            }
            else {
                work->comMode = 1;
                work->comTimer = 40;
            }
            break;
        case 4:
            work->comTimer--;
            if (work->comTimer == 0) {
                work->comMode = 5;
                fn_1_2FE0(work);
            }
            break;
        case 5:
            fn_1_2FE0(work);
            break;
        case 6:
            fn_1_32D0(work);
            break;
        case 1:
            work->comTimer--;
            if (work->comTimer == 0) {
                fn_1_21B8(work);
                if (rand8() % 100 < 75) {
                    fn_1_24D4(work);
                }
                else {
                    fn_1_28CC(work);
                }
                work->comTimer = 0;
                fn_1_2B44(work);
            }
            break;
    }
}

void fn_1_4440(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *player = work->player;

    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_HIT | MGPLAYER_VIBATTR_KNOCKBACK)) {
        fn_1_215C(work);
    }
    switch (work->comMode) {
        case 0:
            fn_1_21B8(work);
            fn_1_24D4(work);
            fn_1_2B44(work);
            break;
        case 2:
        case 7:
            fn_1_2B44(work);
            break;
        case 3:
            work->comMode = 4;
            work->comTimer = 8;
            break;
        case 4:
            work->comTimer--;
            if (work->comTimer == 0) {
                work->comMode = 5;
                fn_1_2FE0(work);
            }
            break;
        case 5:
            fn_1_2FE0(work);
            break;
        case 6:
            fn_1_32D0(work);
            break;
    }
}

void fn_1_46C0(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *player = work->player;

    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_HIT | MGPLAYER_VIBATTR_KNOCKBACK)) {
        fn_1_215C(work);
    }
    switch (work->comMode) {
        case 0:
            fn_1_21B8(work);
            fn_1_24D4(work);
            fn_1_2B44(work);
            break;
        case 2:
        case 7:
            fn_1_2B44(work);
            break;
        case 3:
            work->comMode = 4;
            work->comTimer = 5;
            break;
        case 4:
            work->comTimer--;
            if (work->comTimer == 0) {
                work->comMode = 5;
                fn_1_2FE0(work);
            }
            break;
        case 5:
            fn_1_2FE0(work);
            break;
        case 6:
            fn_1_32D0(work);
            break;
    }
}

void fn_1_4940(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;

    switch (work->comDif) {
        case 0:
            fn_1_3338(obj);
            break;
        case 1:
            fn_1_3BBC(obj);
            break;
        case 2:
            fn_1_4440(obj);
            break;
        case 3:
            fn_1_46C0(obj);
            break;
    }
}

/* @@PART2@@ */
/* @@END@@ */
