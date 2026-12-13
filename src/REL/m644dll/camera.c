#include "REL/m644dll/m644.h"

M644_CAMERA lbl_1_bss_8;

s32 lbl_1_data_40[7] = {
    DATANUM(DATA_m644, 0x00),
    DATANUM(DATA_m644, 0x01),
    DATANUM(DATA_m644, 0x02),
    DATANUM(DATA_m644, 0x03),
    DATANUM(DATA_m644, 0x04),
    DATANUM(DATA_m644, 0x05),
    DATANUM(DATA_m644, 0x06),
};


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

