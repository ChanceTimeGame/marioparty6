/* @@HEAD@@ */
#include "REL/m640dll/m640.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
M640_TEAM lbl_1_bss_4FC[2];
M640_WORK lbl_1_bss_4E8;
M640_PLAYER lbl_1_bss_3F8[4];
OMOBJ *lbl_1_bss_3F4;
OMOBJ *lbl_1_bss_3F0;
HU3D_MODELID lbl_1_bss_3E4[6];
HU3D_MODELID lbl_1_bss_3CC[3][4];
M640_ITEM lbl_1_bss_C[12][2];
void *lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    300,
    0,
    fn_1_F0,
    fn_1_114,
    fn_1_13C,
    fn_1_170,
    fn_1_1B8,
    fn_1_220,
    fn_1_240,
    fn_1_268,
    fn_1_26C,
};

HuVecF lbl_1_data_28 = { 500.0f, 2000.0f, 400.0f };
HuVecF lbl_1_data_34 = { -5.0f, -20.0f, -4.0f };
GXColor lbl_1_data_40 = { 0xE0, 0xE0, 0xE0, 0xE0 };

M640_MOTDATA lbl_1_data_44[5] = {
    { DATANUM(DATA_mariomot, 0x00), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_mariomot, 0x01), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_mariomot, 0x06), 0 },
    { DATANUM(DATA_mariomot, 0x07), 0 },
    { DATANUM(DATA_mariomot, 0x0B), 0 },
};

u32 lbl_1_data_6C[2] = { DATANUM(DATA_m640, 0x04), DATANUM(DATA_m640, 0x05) };
float lbl_1_data_74[2] = { -450.0f, 450.0f };
u32 lbl_1_data_7C[2] = { DATANUM(DATA_m640, 0x0A), DATANUM(DATA_m640, 0x0B) };

/* first used by part 2 */
u32 lbl_1_data_84[12][2] = {
    { 0, 0 },
    { 0, 0 },
    { DATANUM(DATA_m640, 0x1A), DATANUM(DATA_m640, 0x1B) },
    { DATANUM(DATA_m640, 0x1F), DATANUM(DATA_m640, 0x20) },
    { 0, 0 },
    { 0, 0 },
    { DATANUM(DATA_m640, 0x2E), DATANUM(DATA_m640, 0x2F) },
    { DATANUM(DATA_m640, 0x33), DATANUM(DATA_m640, 0x34) },
    { 0, 0 },
    { 0, 0 },
    { DATANUM(DATA_m640, 0x42), DATANUM(DATA_m640, 0x43) },
    { DATANUM(DATA_m640, 0x47), DATANUM(DATA_m640, 0x48) },
};
u32 lbl_1_data_E4[12][4] = {
    { 0, DATANUM(DATA_m640, 0x11), DATANUM(DATA_m640, 0x12), DATANUM(DATA_m640, 0x13) },
    { DATANUM(DATA_m640, 0x14), 0, DATANUM(DATA_m640, 0x15), DATANUM(DATA_m640, 0x16) },
    { DATANUM(DATA_m640, 0x17), DATANUM(DATA_m640, 0x18), 0, DATANUM(DATA_m640, 0x19) },
    { DATANUM(DATA_m640, 0x1C), DATANUM(DATA_m640, 0x1D), DATANUM(DATA_m640, 0x1E), 0 },
    { 0, DATANUM(DATA_m640, 0x25), DATANUM(DATA_m640, 0x26), DATANUM(DATA_m640, 0x27) },
    { DATANUM(DATA_m640, 0x28), 0, DATANUM(DATA_m640, 0x29), DATANUM(DATA_m640, 0x2A) },
    { DATANUM(DATA_m640, 0x2B), DATANUM(DATA_m640, 0x2C), 0, DATANUM(DATA_m640, 0x2D) },
    { DATANUM(DATA_m640, 0x30), DATANUM(DATA_m640, 0x31), DATANUM(DATA_m640, 0x32), 0 },
    { 0, DATANUM(DATA_m640, 0x39), DATANUM(DATA_m640, 0x3A), DATANUM(DATA_m640, 0x3B) },
    { DATANUM(DATA_m640, 0x3C), 0, DATANUM(DATA_m640, 0x3D), DATANUM(DATA_m640, 0x3E) },
    { DATANUM(DATA_m640, 0x3F), DATANUM(DATA_m640, 0x40), 0, DATANUM(DATA_m640, 0x41) },
    { DATANUM(DATA_m640, 0x44), DATANUM(DATA_m640, 0x45), DATANUM(DATA_m640, 0x46), 0 },
};
u32 lbl_1_data_1A4[12] = {
    DATANUM(DATA_m640, 0x0D), DATANUM(DATA_m640, 0x0E),
    DATANUM(DATA_m640, 0x0F), DATANUM(DATA_m640, 0x10),
    DATANUM(DATA_m640, 0x21), DATANUM(DATA_m640, 0x22),
    DATANUM(DATA_m640, 0x23), DATANUM(DATA_m640, 0x24),
    DATANUM(DATA_m640, 0x35), DATANUM(DATA_m640, 0x36),
    DATANUM(DATA_m640, 0x37), DATANUM(DATA_m640, 0x38),
};
u32 lbl_1_data_1D4[12] = {
    DATANUM(DATA_m640, 0x4A), DATANUM(DATA_m640, 0x4B),
    DATANUM(DATA_m640, 0x4C), DATANUM(DATA_m640, 0x4D),
    DATANUM(DATA_m640, 0x4E), DATANUM(DATA_m640, 0x4F),
    DATANUM(DATA_m640, 0x50), DATANUM(DATA_m640, 0x51),
    DATANUM(DATA_m640, 0x52), DATANUM(DATA_m640, 0x53),
    DATANUM(DATA_m640, 0x54), DATANUM(DATA_m640, 0x55),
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
    lbl_1_bss_4 = omInitObjMan(256, 0x2000);
    omGameSysInit(lbl_1_bss_4);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F0(s16 mode, s16 frameNo)
{
    fn_1_86C();
    MgSeqModeNext();
}

void fn_1_114(s16 mode, s16 frameNo)
{
    fn_1_270(frameNo);
}

void fn_1_13C(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuAudBGMPlay(83);
    }
}

void fn_1_170(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        fn_1_351C(0, 0);
        fn_1_351C(1, 0);
    }
    fn_1_4CD8();
}

void fn_1_1B8(s16 mode, s16 frameNo)
{
    lbl_1_bss_4E8.mode = 0;
    lbl_1_bss_4E8.time = 0;
    if (frameNo == 0) {
        fn_1_3090();
        HuAudSStreamFadeOut(lbl_1_bss_4E8.streamNo, 100);
    }
    fn_1_355C();
}

void fn_1_220(s16 mode, s16 frameNo)
{
    fn_1_60C();
}

void fn_1_240(s16 mode, s16 frameNo)
{
    fn_1_868(frameNo);
}

void fn_1_268(s16 mode, s16 frameNo) { }

void fn_1_26C(s16 mode, s16 frameNo) { }

void fn_1_270(s16 frameNo)
{
    s16 camTime[4] = { 40, 80, 120, 160 };
    u16 camBit[2] = { 1, 2 };
    OM_CAMERA_VIEW view;
    s32 i;
    s32 j;

    if (frameNo == 30) {
        lbl_1_bss_0 = HuAudFXPlay(1919);
    }
    switch (lbl_1_bss_4E8.mode) {
        case 0:
            MgSeqModeChangeOff();
            lbl_1_bss_4E8.mode++;
            break;
        case 1:
            if (lbl_1_bss_4E8.time++ >= 200) {
                lbl_1_bss_4E8.time = 0;
                lbl_1_bss_4E8.mode++;
            }
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 4; j++) {
                    if (lbl_1_bss_4E8.time == camTime[j]) {
                        fn_1_519C(i, j);
                        view.center.x = i * 1300;
                        view.center.y = 150.0f + j * 10;
                        view.center.z = 0.0f;
                        view.rot.x = (-5.0f - 2.0f * i) + 0.5f * j;
                        view.rot.y = 0.0f;
                        view.rot.z = 0.0f;
                        view.zoom = 1400.0f;
                        omCameraViewMoveSimpleMulti(camBit[i], &view, 40);
                    }
                }
            }
            break;
        case 2:
            if (fn_1_112C(lbl_1_bss_4E8.time++)) {
                HuAudFXPlay(1908);
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 3:
            if (fn_1_BEC()) {
                HuAudFXFadeOut(lbl_1_bss_0, 500);
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 4:
            if (fn_1_EC8()) {
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 5:
            MgSeqModeNext();
            break;
    }
}

void fn_1_60C(void)
{
    s32 i;
    s32 playerNo1;
    s32 playerNo2;

    switch (lbl_1_bss_4E8.mode) {
        case 0:
            MgSeqModeChangeOff();
            lbl_1_bss_4E8.mode++;
            break;
        case 1:
            if (lbl_1_bss_4E8.winnerNum == 0 || lbl_1_bss_4E8.winnerNum == 2) {
                MgSeqWinnerSet(-1, -1, -1, -1);
                for (i = 0; i < 4; i++) {
                    fn_1_26B8(i, 3);
                }
                MgSeqModeNext();
            } else {
                MgSeqWinnerSet(lbl_1_bss_4FC[lbl_1_bss_4E8.winTeam].player[0]->charNo, lbl_1_bss_4FC[lbl_1_bss_4E8.winTeam].player[1]->charNo, -1, -1);
                playerNo1 = lbl_1_bss_4FC[lbl_1_bss_4E8.winTeam].player[0]->playerNo;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[playerNo1].mgCoinBonus = 10;
                }
                playerNo2 = lbl_1_bss_4FC[lbl_1_bss_4E8.winTeam].player[1]->playerNo;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[playerNo2].mgCoinBonus = 10;
                }
                lbl_1_bss_4E8.time = 0;
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 2:
            if (fn_1_1C48((s32)lbl_1_bss_4E8.time++)) {
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 3:
            MgSeqModeNext();
            break;
    }
}

void fn_1_868(s16 frameNo) { }

void fn_1_86C(void)
{
    memset(&lbl_1_bss_4E8, 0, sizeof(lbl_1_bss_4E8));
    memset(lbl_1_bss_4FC, 0, sizeof(lbl_1_bss_4FC));
    lbl_1_bss_4E8.winnerNum = 0;
    fn_1_8D4();
    fn_1_15C8();
    fn_1_2820();
    fn_1_5A28();
    fn_1_5DF0();
}

void fn_1_8D4(void)
{
    OMOBJ *obj;
    s32 i;

    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 20.0f, 60.0f, 25000.0f, 1.2f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DCameraCreate(2);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(2, 20.0f, 60.0f, 25000.0f, 1.2f);
    Hu3DCameraScissorSet(2, 0, 480, 640, 480);
    obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 0, 0, -1, omOutViewMulti);
    omOutViewMultiCntSet(obj, 2);
    for (i = 0; i < 2; i++) {
        CenterM[i].x = i * 1300;
        CenterM[i].y = 150.0f - i * 75;
        CenterM[i].z = 0.0f;
        CRotM[i].x = -5.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CZoomM[i] = 1400.0f + i * 400;
    }
}

s32 fn_1_BEC(void)
{
    char *hookName[4] = { "itemhook_fx1", "itemhook_fx2", "itemhook_fx3", NULL };
    float time;
    s32 i;
    s32 j;

    Hu3DMotionSpeedSet(lbl_1_bss_4FC[0].model6, 1.5f);
    Hu3DMotionSpeedSet(lbl_1_bss_4FC[0].model8, 1.5f);
    Hu3DMotionSpeedSet(lbl_1_bss_4FC[1].model6, 1.5f);
    Hu3DMotionSpeedSet(lbl_1_bss_4FC[1].model8, 1.5f);
    time = Hu3DMotionTimeGet(lbl_1_bss_4FC[0].model6);
    if (time >= 90.0f) {
        for (i = 0; i < 2; i++) {
            Hu3DModelHookReset(lbl_1_bss_4FC[i].model8);
            Hu3DModelAttrSet(lbl_1_bss_4FC[i].model6, HU3D_MOTATTR_REV);
            Hu3DModelAttrSet(lbl_1_bss_4FC[i].model8, HU3D_MOTATTR_REV);
            Hu3DMotionTimeSet(lbl_1_bss_4FC[i].model6, 90.0f);
            Hu3DMotionTimeSet(lbl_1_bss_4FC[i].model8, 90.0f);
            lbl_1_bss_4FC[i].unk30 = -1;
            for (j = 0; j < 4; j++) {
                Hu3DModelAttrSet(lbl_1_bss_4FC[i].itemModel[j], HU3D_ATTR_DISPOFF);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 12; j++) {
                Hu3DModelPosSet(lbl_1_bss_C[j][i].model, i * 1300, 400.0f, 200.0f);
                Hu3DModelAttrSet(lbl_1_bss_C[j][i].model, HU3D_ATTR_DISPOFF);
                lbl_1_bss_C[j][i].unk20 = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

s16 fn_1_EC8(void)
{
    char *hookName[4] = { "itemhook_fx0", "itemhook_fx1", "itemhook_fx2", "itemhook_fx3" };
    float time;
    s32 i;
    s32 j;

    Hu3DMotionSpeedSet(lbl_1_bss_4FC[0].model6, 2.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_4FC[0].model8, 2.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_4FC[1].model6, 2.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_4FC[1].model8, 2.0f);
    time = Hu3DMotionTimeGet(lbl_1_bss_4FC[0].model6);
    if (time <= 1.0f) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 4; j++) {
                if (j == 0) {
                    lbl_1_bss_4FC[i].itemModel2[j] = Hu3DModelCreateData(DATANUM(DATA_m640, 0x0C));
                } else {
                    lbl_1_bss_4FC[i].itemModel2[j] = Hu3DModelCreateData(DATANUM(DATA_m640, 0x09));
                }
                Hu3DMotionSpeedSet(lbl_1_bss_4FC[i].itemModel2[j], 0.0f);
                Hu3DMotionTimeSet(lbl_1_bss_4FC[i].itemModel2[j], 0.0f);
                Hu3DModelHookSet(lbl_1_bss_4FC[i].model8, hookName[j], lbl_1_bss_4FC[i].itemModel2[j]);
                Hu3DModelAttrSet(lbl_1_bss_4FC[i].itemModel2[j], HU3D_ATTR_DISPOFF);
            }
        }
        return TRUE;
    }
    return FALSE;
}

s16 fn_1_112C(s16 time)
{
    float split;
    float ofs;
    float aspect;
    s32 i;

    if (60.0f == time) {
        Hu3DMotionSpeedSet(lbl_1_bss_4FC[0].model6, 1.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4FC[1].model6, 1.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4FC[0].model8, 1.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4FC[1].model8, 1.0f);
    }
    lbl_1_bss_4E8.camTime += 4.0f;
    {
        u16 camBit[2] = { 1, 2 };
        float vp[2];

        split = 480.0f - 4.0f * time;
        ofs = (40.0f * time) / 60.0f;
        for (i = 0; i < 2; i++) {
            CenterM[i].y -= 1.0f / 3.0f;
            CenterM[i].z += 5.0f / 3.0f;
            CRotM[i].x -= 1.0f / 60.0f;
            CZoomM[i] += 10.0f / 3.0f;
        }
        for (i = 0; i < 2; i++) {
            switch (i) {
                case 0:
                    vp[0] = 0.0f;
                    vp[1] = split + ofs;
                    Hu3DCameraScissorSet(camBit[i], 0, 0, 640, split - 2.0f);
                    aspect = 576.0 / (1.0f + split);
                    Hu3DCameraPerspectiveSet(camBit[i], 20.0f, 60.0f, 25000.0f, aspect);
                    break;
                case 1:
                    vp[0] = split - ofs;
                    vp[1] = (480.0f - split) + ofs;
                    Hu3DCameraScissorSet(camBit[i], 0, 2.0f + split, 640, (480.0f - split) - 2.0f);
                    aspect = 2.4f;
                    Hu3DCameraPerspectiveSet(camBit[i], 20.0f, 60.0f, 25000.0f, aspect);
                    break;
            }
            Hu3DCameraViewportSet(camBit[i], 0.0f, vp[0], 640.0f, vp[1], 0.0f, 1.0f);
        }
    }
    if (lbl_1_bss_4E8.camTime > 240.0f) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_15C8(void)
{
    u16 camBit[2] = { 1, 2 };
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    char *hookName[4] = { "itemhook_fx0", "itemhook_fx1", "itemhook_fx2", "itemhook_fx3" };
    HU3D_MODELID modelId;
    s32 i;
    s32 j;
    HU3D_LIGHTID lightId;

    lightId = Hu3DGLightCreateV(&lbl_1_data_28, &lbl_1_data_34, &lbl_1_data_40);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(30.0f, 20.0f, 13000.0f);
    pos.x = 500.0f;
    pos.y = 8000.0f;
    pos.z = 2000.0f;
    up.y = 1.0f;
    up.x = up.z = 0.0f;
    target.x = target.y = target.z = 0.0f;
    Hu3DShadowPosSet(&pos, &up, &target);
    for (i = 0; i < 2; i++) {
        modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x01));
        Hu3DModelCameraSet(modelId, camBit[i]);
        Hu3DModelShadowMapSet(modelId);
        Hu3DModelPosSet(modelId, i * 1300, 0.0f, 0.0f);
        lbl_1_bss_4FC[i].modelBase = modelId;
        modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x02));
        Hu3DModelCameraSet(modelId, camBit[i]);
        Hu3DModelPosSet(modelId, i * 1300, 0.0f, 0.0f);
        lbl_1_bss_4FC[i].model2 = modelId;
        modelId = Hu3DModelCreateData(lbl_1_data_6C[i]);
        Hu3DModelPosSet(modelId, i * 1300, 0.0f, 0.0f);
        Hu3DModelCameraSet(modelId, camBit[i]);
        lbl_1_bss_4FC[i].model4 = modelId;
        modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x06));
        Hu3DModelPosSet(modelId, i * 1300, 0.0f, 0.0f);
        Hu3DModelCameraSet(modelId, camBit[i]);
        lbl_1_bss_4FC[i].model6 = modelId;
        Hu3DModelShadowMapSet(modelId);
        Hu3DMotionSpeedSet(modelId, 0.0f);
        modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x07));
        Hu3DModelPosSet(modelId, i * 1300, 0.0f, 0.0f);
        Hu3DModelCameraSet(modelId, camBit[i]);
        lbl_1_bss_4FC[i].model8 = modelId;
        Hu3DMotionSpeedSet(modelId, 0.0f);
        Hu3DModelShadowSet(modelId);
        modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x08));
        Hu3DModelPosSet(modelId, i * 1300, 0.0f, 0.0f);
        Hu3DModelCameraSet(modelId, camBit[i]);
        Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
        lbl_1_bss_4FC[i].modelA = modelId;
        for (j = 0; j < 4; j++) {
            if (j == 0) {
                modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x0C));
            } else {
                modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x09));
            }
            Hu3DModelHookSet(lbl_1_bss_4FC[i].model8, hookName[j], modelId);
            Hu3DModelCameraSet(modelId, camBit[i]);
            Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(modelId, 0.0f);
            lbl_1_bss_4FC[i].itemModel[j] = modelId;
        }
        modelId = Hu3DModelCreateData(lbl_1_data_7C[1]);
        Hu3DModelCameraSet(modelId, camBit[i]);
        Hu3DModelPosSet(modelId, i * 1300, 0.0f, 0.0f);
        Hu3DMotionSpeedSet(modelId, 0.0f);
        lbl_1_bss_4FC[i].model1C = modelId;
    }
}

s32 fn_1_1C48(s16 time)
{
    M640_TEAM *team = &lbl_1_bss_4FC[lbl_1_bss_4E8.winTeam];
    u16 camBit[2] = { 1, 2 };
    OM_CAMERA_VIEW view;
    HuVecF rot;
    HuVecF pos;
    float split;
    float ofs;
    float base;
    float aspect;
    s32 i;
    M640_ITEM *item;
    s32 cam;

    if (time == 0) {
        for (i = 0; i < 2; i++) {
            fn_1_26B8(team->player[i]->playerNo, 1);
        }
        view.center.x = lbl_1_bss_4E8.winTeam * 1300;
        view.center.y = 100.0f;
        view.center.z = -320.0f;
        view.rot.x = -5.0f;
        view.rot.y = view.rot.z = 0.0f;
        view.zoom = 2500.0f;
        omCameraViewMoveSimpleMulti(camBit[lbl_1_bss_4E8.winTeam], &view, 80);
    }
    if (time < 25) {
        for (i = 0; i < 2; i++) {
            Hu3DModelRotGet(team->player[i]->model, &rot);
            rot.y += 3.0f - 6.0f * i;
            Hu3DModelRotSetV(team->player[i]->model, &rot);
        }
    } else if (time < 66) {
        for (i = 0; i < 2; i++) {
            Hu3DModelPosGet(team->player[i]->model, &pos);
            pos.x += 5.0f - 10.0f * i;
            pos.z += 2.0f;
            if (time > 48 && pos.y > 0.0f) {
                pos.y -= 4.0f;
            }
            Hu3DModelPosSetV(team->player[i]->model, &pos);
        }
    } else if (time < 96) {
        for (i = 0; i < 2; i++) {
            Hu3DModelRotGet(team->player[i]->model, &rot);
            rot.y -= 3.0f - 6.0f * i;
            Hu3DModelRotSetV(team->player[i]->model, &rot);
        }
    } else if (time == 96) {
        for (i = 0; i < 2; i++) {
            fn_1_26B8(team->player[i]->playerNo, 0);
        }
    }
    if (time < 60) {
        u16 camBit2[2] = { 1, 2 };
        float vp[2];

        base = 4.0f * (60 - time);
        if (lbl_1_bss_4E8.winTeam != 0) {
            split = base;
        } else {
            split = 480.0f - base;
        }
        ofs = (40.0f * (60 - time)) / 60.0f;
        for (cam = 0; cam < 2; cam++) {
            switch (cam) {
                case 0:
                    vp[0] = 0.0f;
                    vp[1] = split + ofs;
                    Hu3DCameraScissorSet(camBit2[cam], 0, 0, 640, split - 2.0f);
                    aspect = 576.0 / (1.0f + split);
                    break;
                case 1:
                    vp[0] = split - ofs;
                    vp[1] = (480.0f - split) + ofs;
                    Hu3DCameraScissorSet(camBit2[cam], 0, 2.0f + split, 640, (480.0f - split) - 2.0f);
                    aspect = 576.0 / (1.0f + (480.0f - split));
                    break;
            }
            if (cam == lbl_1_bss_4E8.winTeam) {
                Hu3DCameraPerspectiveSet(camBit2[cam], 20.0f, 60.0f, 25000.0f, aspect);
            }
            Hu3DCameraViewportSet(camBit2[cam], 0.0f, vp[0], 640.0f, vp[1], 0.0f, 1.0f);
        }
    }
    if (lbl_1_bss_4E8.jackpotF) {
        switch (team->reel[0]) {
            case 0:
                if (time == 67) {
                    for (i = 0; i < 4; i++) {
                        item = &lbl_1_bss_C[team->reel[i]][lbl_1_bss_4E8.winTeam];
                        if (item->motId[1]) {
                            Hu3DMotionStartEndSet(item->model, 27.0f, 240.0f);
                        }
                    }
                }
                break;
            case 4:
                if (time == 100) {
                    for (i = 0; i < 4; i++) {
                        item = &lbl_1_bss_C[team->reel[i]][lbl_1_bss_4E8.winTeam];
                        if (item->motId[1]) {
                            Hu3DMotionStartEndSet(item->model, 60.0f, 240.0f);
                        }
                    }
                }
                break;
            case 8:
                if (time == 90) {
                    for (i = 0; i < 4; i++) {
                        item = &lbl_1_bss_C[team->reel[i]][lbl_1_bss_4E8.winTeam];
                        if (item->motId[1]) {
                            Hu3DMotionStartEndSet(item->model, 50.0f, 240.0f);
                        }
                    }
                }
                break;
        }
    }
    if (time == 40) {
        HuAudFXPlay(1917);
        if ((s16)(team->reel[0] / 4) == (s16)(team->reel[1] / 4) && (s16)(team->reel[0] / 4) == (s16)(team->reel[2] / 4)
            && (s16)(team->reel[0] / 4) == (s16)(team->reel[3] / 4)) {
            lbl_1_bss_4E8.jackpotF = TRUE;
        }
        if (lbl_1_bss_4E8.jackpotF) {
            for (i = 0; i < 4; i++) {
                item = &lbl_1_bss_C[team->reel[i]][lbl_1_bss_4E8.winTeam];
                if (item->motId[1]) {
                    Hu3DMotionSet(item->model, item->motId[1]);
                    Hu3DMotionSpeedSet(item->model, 1.0f);
                    Hu3DModelAttrSet(item->model, HU3D_MOTATTR_LOOP);
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                item = &lbl_1_bss_C[team->reel[i]][lbl_1_bss_4E8.winTeam];
                if (item->motId[0]) {
                    Hu3DMotionSet(item->model, item->motId[0]);
                    Hu3DMotionSpeedSet(item->model, 1.0f);
                    Hu3DModelAttrSet(item->model, HU3D_MOTATTR_LOOP);
                }
            }
        }
    }
    if (time == 150) {
        for (i = 0; i < 2; i++) {
            fn_1_26B8(team->player[i]->playerNo, 2);
        }
        return TRUE;
    }
    return FALSE;
}

void fn_1_26B8(s16 playerNo, s16 motNo)
{
    if (motNo == 4) {
        CharMotionSpeedSet(lbl_1_bss_3F8[playerNo].charNo, 1.5f);
        CharMotionSet(lbl_1_bss_3F8[playerNo].charNo, lbl_1_bss_3F8[playerNo].motId[motNo]);
        Hu3DModelAttrReset(lbl_1_bss_3F8[playerNo].model, HU3D_MOTATTR_LOOP);
    } else {
        CharMotionSpeedSet(lbl_1_bss_3F8[playerNo].charNo, 1.0f);
        CharMotionShiftSet(lbl_1_bss_3F8[playerNo].charNo, lbl_1_bss_3F8[playerNo].motId[motNo], 0.0f, 8.0f, lbl_1_data_44[motNo].attr);
    }
}

void fn_1_2820(void)
{
    u16 camBit[2] = { 1, 2 };
    char *slotHook[2] = { "R_slot_hook", "L_slot_hook" };
    char *lumpHook[2] = { "R_lump_hook", "L_lump_hook" };
    s16 teamTbl[4] = { 0, 0, 1, 1 };
    s16 teamNum[2];
    GXColor color;
    HuVecF pos;
    HuVecF dir;
    float rotY;
    s32 i;
    s32 j;
    HU3D_MODELID modelId;
    s16 charNo;
    s16 team;
    s16 errorF;
    HU3D_MOTIONID motId;

    errorF = teamNum[0] = teamNum[1] = 0;
    memset(lbl_1_bss_3F8, 0, sizeof(lbl_1_bss_3F8));
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo >= 2) {
            errorF = TRUE;
            break;
        }
        teamNum[GwPlayerConf[i].grpNo]++;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_3F8[i].playerNo = i;
        charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_3F8[i].charNo = charNo;
        lbl_1_bss_3F8[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_3F8[i].unk28 = lbl_1_bss_3F8[i].unk24 = -1;
        if (errorF || teamNum[0] > 2 || teamNum[1] > 2) {
            lbl_1_bss_3F8[i].team = team = teamTbl[i];
        } else {
            lbl_1_bss_3F8[i].team = team = GwPlayerConf[i].grpNo;
        }
        if (GwPlayerConf[i].type == 1) {
            lbl_1_bss_3F8[i].comDif = GwPlayerConf[i].comDif;
        } else {
            lbl_1_bss_3F8[i].comDif = -1;
        }
        modelId = CharModelCreate(charNo, 4);
        lbl_1_bss_3F8[i].model = modelId;
        Hu3DModelShadowSet(modelId);
        Hu3DModelCameraSet(modelId, camBit[team]);
        for (j = 0; j < 5; j++) {
            motId = CharMotionCreate(charNo, lbl_1_data_44[j].dataNum);
            lbl_1_bss_3F8[i].motId[j] = motId;
        }
        CharMotionShiftSet(charNo, lbl_1_bss_3F8[i].motId[0], 0.0f, 0.0f, lbl_1_data_44[0].attr);
        for (j = 0; j < 2; j++) {
            if (lbl_1_bss_4FC[team].player[j] == NULL) {
                lbl_1_bss_4FC[team].player[j] = &lbl_1_bss_3F8[i];
                break;
            }
        }
        lbl_1_bss_3F8[i].slot = j;
        Hu3DModelPosSet(modelId, lbl_1_data_74[j] + team * 1300, 20.0f, 200.0f);
        Hu3DModelRotSet(modelId, 0.0f, 10.0f - 20.0f * j, 0.0f);
        modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x00));
        Hu3DModelCameraSet(modelId, camBit[team]);
        Hu3DModelHookSet(lbl_1_bss_4FC[team].modelBase, slotHook[j], modelId);
        Hu3DMotionSpeedSet(modelId, 0.0f);
        Hu3DMotionTimeSet(modelId, 45.0f);
        rotY = 30.0f * frandmod(4);
        Hu3DModelRotSet(modelId, 0.0f, rotY, 0.0f);
        lbl_1_bss_3F8[i].model2C = modelId;
        modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x49));
        Hu3DModelCameraSet(modelId, camBit[team]);
        Hu3DModelHookSet(lbl_1_bss_4FC[team].modelBase, lumpHook[j], modelId);
        Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(modelId, 0.0f);
        lbl_1_bss_3F8[i].model20 = modelId;
        modelId = Hu3DModelCreateData(DATANUM(DATA_m640, 0x03));
        Hu3DModelPosSet(modelId, team * 1300, 0.0f, 0.0f);
        Hu3DModelCameraSet(modelId, camBit[team]);
        Hu3DMotionSpeedSet(modelId, 0.0f);
        lbl_1_bss_3F8[i].model1E = modelId;
        if (j != 0) {
            Hu3DModelScaleSet(modelId, -1.0f, 1.0f, 1.0f);
            Hu3DModelAttrSet(modelId, HU3D_ATTR_CULL_FRONT);
        }
    }
    pos.x = 0.0f;
    pos.y = 400.0f;
    pos.z = 1000.0f;
    dir.x = 0.0f;
    dir.y = -0.1f;
    dir.z = -1.0f;
    color.r = color.g = color.b = color.a = 0xC0;
    CharLightCreateV(&pos, &dir, &color);
    CharLightInfinitytSet();
}

s16 fn_1_2FF8(void)
{
    s32 i;

    if (lbl_1_bss_4E8.winnerNum) {
        return lbl_1_bss_4E8.winnerNum;
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4FC[i].reel[3]) {
            lbl_1_bss_4E8.winnerNum++;
            lbl_1_bss_4E8.winTeam = i;
        }
    }
    return lbl_1_bss_4E8.winnerNum;
}

void fn_1_3090(void)
{
    M640_PLAYER *player;
    float time;
    float maxTime;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_3F8[i];
        time = Hu3DMotionTimeGet(player->model1E);
        if (time > 60.0f) {
            Hu3DModelAttrSet(player->model1E, HU3D_MOTATTR_REV);
            Hu3DModelAttrReset(player->model1E, HU3D_MOTATTR_LOOP);
            Hu3DMotionTimeSet(player->model1E, 60.0f);
        } else if (time) {
            Hu3DModelAttrSet(player->model1E, HU3D_MOTATTR_REV);
            Hu3DModelAttrReset(player->model1E, HU3D_MOTATTR_LOOP);
            Hu3DMotionTimeSet(player->model1E, time);
        }
        time = Hu3DMotionTimeGet(player->model20);
        maxTime = Hu3DMotionMaxTimeGet(player->model20);
        if (!(time >= maxTime)) {
            if (time > 60.0f) {
                Hu3DMotionStartEndSet(player->model20, 81.0f, 140.0f);
                Hu3DModelAttrReset(player->model20, HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(player->model20, 81.0f);
            } else if (time) {
                Hu3DModelAttrSet(player->model20, HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(player->model20, HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(player->model20, 0.0f);
            }
        }
        Hu3DMotionTimeSet(player->model2C, 45.0f);
    }
}

/* @@PART2@@ */
void fn_1_4DDC(s16 team, s16 slot);
void fn_1_4FFC(s16 team, s16 slot);

s16 fn_1_3274(M640_PLAYER *player, HuVecF *rot)
{
    float target = player->unk3A;
    float dist;
    if (rot->y == target) {
        return;
    }
    dist = fabs(rot->y - target);
    if (dist > 1.8f) {
        if (rot->y < player->unk3A) {
            rot->y += 1.8f;
        }
        else {
            rot->y -= 1.8f;
        }
    }
    else {
        rot->y = player->unk3A;
        return 1;
    }
    return 0;
}

s16 fn_1_33D0(float angle)
{
    angle += 15.0f;
    while (angle < 0.0f) {
        angle += 120.0f;
    }
    while (angle >= 120.0f) {
        angle -= 120.0f;
    }
    return angle / 30.0f;
}

void fn_1_345C(s16 team, s16 side, s16 frame)
{
    M640_PLAYER *player = lbl_1_bss_4FC[team].player[side];
    s16 time[5] = { 5, 15, 25, 35, 45 };
    Hu3DMotionTimeSet(player->model2C, time[frame]);
}

void fn_1_351C(s16 team, s16 side)
{
    M640_PLAYER *player = lbl_1_bss_4FC[team].player[side];
    player->unk34 = 1;
}

void fn_1_355C(void)
{
    s32 i;
    M640_PLAYER *player;
    HuVecF rot;

    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_3F8[i];
        Hu3DModelRotGet(player->model2C, &rot);
        if (rot.y < 0.0f) {
            rot.y += 360.0f;
        }
        if (player->unk34 >= 1 && player->unk34 <= 4) {
            if (player->unk30 > 0.1f) {
                player->unk30 -= 0.1f;
            }
            else {
                player->unk30 = 0.0f;
            }
        }
        if (player->unk28 != -1) {
            HuAudFXStop(player->unk28);
            player->unk28 = -1;
        }
        if (player->unk24 != -1) {
            s16 seNo[4] = { 0x788, 0x789, 0x78A, 0x78B };
            HuAudFXPlay(seNo[player->slot + player->team * 2]);
            player->unk24 = -1;
        }
        Hu3DModelRotSet(player->model2C, rot.x, rot.y - player->unk30, rot.z);
    }
}

void fn_1_36D8(M640_PLAYER *player)
{
    s16 delayBase[4] = { 140, 100, 60, 10 };
    s16 delayRange[4] = { 120, 40, 20, 40 };
    s16 missChance[4] = { 80, 60, 20, 5 };
    s16 chance;

    if (player->comDif != -1) {
        player->unk18 = delayBase[player->comDif] + frandmod(delayRange[player->comDif]);
        chance = frandmod(100);
        if (chance < missChance[player->comDif]) {
            player->unk1A = 1;
        }
        else {
            player->unk1A = 0;
        }
    }
}

s16 fn_1_37F4(s16 team, M640_PLAYER *player)
{
    s16 slotTbl[4] = { 0, 3, 2, 1 };
    s16 unused[4] = { 8, 6, 2, 1 };
    HuVecF rot;
    float angle;
    s16 slot;

    if (player->unk18 != 0) {
        player->unk18--;
        return 0;
    }
    Hu3DModelRotGet(player->model2C, &rot);
    angle = rot.y - 34.2f;
    slot = fn_1_33D0(angle);
    slot = slotTbl[slot];
    if (player->unk1A != 0) {
        if (slot == lbl_1_bss_4FC[team].unk32) {
            return 0;
        }
        else {
            return 1;
        }
    }
    else {
        if (slot == lbl_1_bss_4FC[team].unk32) {
            return 1;
        }
        else {
            return 0;
        }
    }
}

u16 fn_1_39F0(s16 team, M640_PLAYER *player)
{
    if (player->comDif == -1) {
        return HuPadBtn[player->padNo] & PAD_BUTTON_A;
    }
    if (fn_1_37F4(team, player)) {
        return PAD_BUTTON_A;
    }
    else {
        return 0;
    }
}

void fn_1_3C24(s16 teamNo, s16 side)
{
    M640_PLAYER *player = lbl_1_bss_4FC[teamNo].player[side];
    s16 slotTbl[4] = { 0, 3, 2, 1 };
    M640_TEAM *team = &lbl_1_bss_4FC[teamNo];
    HuVecF rot;
    s16 time;

    Hu3DModelRotGet(player->model2C, &rot);
    if (rot.y < 0.0f) {
        rot.y += 360.0f;
    }
    switch (player->unk34) {
        case 1: {
            s16 seNo1[4] = { 0x78C, 0x78D, 0x78E, 0x78F };
            player->unk28 = HuAudFXPlay(seNo1[side + teamNo * 2]);
            player->unk34 = 2;
            {
                s16 seNo2[4] = { 0x780, 0x781, 0x782, 0x783 };
                player->unk24 = HuAudFXPlay(seNo2[side + teamNo * 2]);
            }
            Hu3DMotionTimeSet(player->model1E, 0.0f);
            Hu3DMotionStartEndSet(player->model1E, 0.0f, Hu3DMotionMaxTimeGet(player->model1E));
            Hu3DModelAttrReset(player->model1E, HU3D_MOTATTR_REV);
            Hu3DMotionSpeedSet(player->model1E, 1.0f);
            Hu3DMotionSpeedSet(player->model20, 1.0f);
            Hu3DMotionTimeSet(player->model20, 0.0f);
            Hu3DModelAttrReset(player->model20, HU3D_MOTATTR_REV);
            Hu3DMotionStartEndSet(player->model20, 0.0f, 80.0f);
            fn_1_345C(teamNo, side, lbl_1_bss_4FC[teamNo].unk32);
            break;
        }
        case 2:
            if (player->unk30 < 1.8f) {
                player->unk30 += 0.1;
            }
            else {
                player->unk30 = 1.8f;
            }
            time = Hu3DMotionTimeGet(player->model1E);
            if (time == 60) {
                HuAudFXStop(player->unk28);
                player->unk28 = -1;
                player->unk34 = 3;
                Hu3DMotionStartEndSet(player->model1E, 61.0f, 80.0f);
                Hu3DMotionStartEndSet(player->model20, 61.0f, 80.0f);
                Hu3DModelAttrSet(player->model1E, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(player->model20, HU3D_MOTATTR_LOOP);
                fn_1_36D8(player);
            }
            else if (time == 40) {
                omVibrate(player->playerNo, 20, 4, 4);
            }
            break;
        case 3:
            if (fn_1_39F0(teamNo, player)) {
                s16 playerNo;
                player->unk1C = 0;
                playerNo = player->playerNo;
                CharMotionSpeedSet(lbl_1_bss_3F8[playerNo].charNo, 1.5f);
                CharMotionSet(lbl_1_bss_3F8[playerNo].charNo, lbl_1_bss_3F8[playerNo].motId[4]);
                Hu3DModelAttrReset(lbl_1_bss_3F8[playerNo].model, HU3D_MOTATTR_LOOP);
                player->unk34 = 4;
            }
            break;
        case 4:
            player->unk1C++;
            if ((s16)CharModelTimingHookNoGet(player->charNo)) {
                player->unk24 = -1;
                player->unk30 = 0.0f;
                player->unk38 = fn_1_33D0(rot.y);
                player->unk38 = slotTbl[player->unk38];
                player->unk3A = (s32)((15.0f + rot.y) / 30.0f) * 30;
                if (player->unk3A == 0 && rot.y >= 345.0f) {
                    player->unk3A = 360;
                }
                Hu3DModelAttrReset(player->model1E, HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(player->model1E, 81.0f);
                Hu3DMotionStartEndSet(player->model1E, 81.0f, 110.0f);
                Hu3DModelAttrReset(player->model20, HU3D_MOTATTR_LOOP);
                Hu3DMotionStartEndSet(player->model20, 81.0f, 140.0f);
                player->unk34 = 5;
                if (player->unk38 == lbl_1_bss_4FC[teamNo].unk32) {
                    fn_1_4FFC(teamNo, player->unk38);
                    {
                        s16 seNo[4] = { 0x784, 0x785, 0x786, 0x787 };
                        HuAudFXPlay(seNo[side + teamNo * 2]);
                        player->unk24 = -1;
                    }
                }
                else {
                    fn_1_4DDC(teamNo, player->unk38);
                    {
                        s16 seNo[4] = { 0x788, 0x789, 0x78A, 0x78B };
                        HuAudFXPlay(seNo[side + teamNo * 2]);
                        player->unk24 = -1;
                    }
                }
            }
            break;
        case 5:
            if (CharMotionTimeGet(player->charNo) >= 62.0f) {
                s16 playerNo;
                playerNo = player->playerNo;
                CharMotionSpeedSet(lbl_1_bss_3F8[playerNo].charNo, 1.0f);
                CharMotionShiftSet(lbl_1_bss_3F8[playerNo].charNo, lbl_1_bss_3F8[playerNo].motId[0], 0.0f, 8.0f, lbl_1_data_44[0].attr);
            }
            if (Hu3DMotionTimeGet(player->model1E) >= 109.0f) {
                s16 seNo[4] = { 0x78C, 0x78D, 0x78E, 0x78F };
                player->unk28 = HuAudFXPlay(seNo[side + teamNo * 2]);
                Hu3DMotionStartEndSet(player->model1E, 0.0f, 60.0f);
                Hu3DMotionTimeSet(player->model1E, 60.0f);
                Hu3DModelAttrSet(player->model1E, HU3D_MOTATTR_REV);
                player->unk34 = 6;
            }
            fn_1_3274(player, &rot);
            break;
        case 6:
            if (fn_1_3274(player, &rot)) {
                fn_1_345C(teamNo, side, 4);
            }
            if (team->unk30 != -1) {
                M640_ITEM *item = &lbl_1_bss_C[team->unk30][teamNo];
                if (item->unk20 == 0 || item->unk20 == 3) {
                    HuAudFXStop(player->unk28);
                    player->unk28 = -1;
                    if (team->unk32 == player->unk38) {
                        team->reel[team->unk32] = team->unk30;
                        team->unk32++;
                    }
                    team->unk30 = -1;
                    if (team->unk32 < 4) {
                        team->player[1 - side]->unk34 = 1;
                    }
                    player->unk34 = 0;
                    fn_1_345C(teamNo, side, 4);
                    HuAudFXStop(player->unk28);
                    player->unk28 = -1;
                }
            }
            break;
    }
    Hu3DModelRotSet(player->model2C, rot.x, rot.y - player->unk30, rot.z);
}

void fn_1_4C90(s16 teamNo)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        fn_1_3C24(teamNo, i);
    }
}

void fn_1_4CD8(void)
{
    s32 i;
    s32 j;
    s32 k;
    s16 done;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            fn_1_3C24(i, j);
        }
    }
    if (lbl_1_bss_4E8.winnerNum != 0) {
        done = lbl_1_bss_4E8.winnerNum;
    }
    else {
        for (k = 0; k < 2; k++) {
            if (lbl_1_bss_4FC[k].reel[3] != 0) {
                lbl_1_bss_4E8.winnerNum++;
                lbl_1_bss_4E8.winTeam = k;
            }
        }
        done = lbl_1_bss_4E8.winnerNum;
    }
    if (done) {
        MgSeqModeNext();
    }
}

void fn_1_4DDC(s16 teamNo, s16 slot)
{
    M640_TEAM *team = &lbl_1_bss_4FC[teamNo];
    s16 col = frandmod(3);
    s32 i;
    M640_ITEM *item;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_C[slot + col * 4][teamNo].unk20 == 0) {
            break;
        }
        col = (col + 1) % 3;
    }
    if (i == 3) {
        OSReport("no part is waiting\n");
        return;
    }
    Hu3DMotionSpeedSet(lbl_1_bss_4FC[teamNo].model1C, 1.0f);
    Hu3DMotionTimeSet(lbl_1_bss_4FC[teamNo].model1C, 0.0f);
    item = &lbl_1_bss_C[slot + col * 4][teamNo];
    if (item->unk16[team->unk32] != 0) {
        Hu3DMotionSet(item->model, item->unk16[team->unk32]);
        Hu3DMotionSpeedSet(item->model, 1.0f);
        item->unk20 = 4;
        item->unk22 = col;
        Hu3DModelAttrReset(item->model, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(item->model, teamNo * 1300, 0.0f, 0.0f);
        team->unk30 = slot + col * 4;
    }
    item->unk22 = col;
    item->unk1E = slot;
}

void fn_1_4FFC(s16 teamNo, s16 slot)
{
    M640_TEAM *team = &lbl_1_bss_4FC[teamNo];
    s16 col = frandmod(3);
    s32 i;
    M640_ITEM *item;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_C[slot + col * 4][teamNo].unk20 == 0) {
            break;
        }
        col = (col + 1) % 3;
    }
    if (i == 3) {
        OSReport("no part is waiting\n");
        return;
    }
    item = &lbl_1_bss_C[slot + col * 4][teamNo];
    team->unk30 = slot + col * 4;
    item->unk20 = 1;
    item->unk22 = col;
    item->unk1E = slot;
    Hu3DModelAttrReset(item->model, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(item->model, teamNo * 1300, 400.0f, 200.0f);
    item->unk24 = 0;
    item->unkC = 1.0f;
}

void fn_1_519C(s16 teamNo, s16 slot)
{
    M640_TEAM *team = &lbl_1_bss_4FC[teamNo];
    s16 col;
    s32 i;
    M640_ITEM *item;

    if (slot == 0) {
        col = frandmod(3);
    }
    else {
        for (i = 0; i < 3; i++) {
            if (lbl_1_bss_C[i * 4][teamNo].unk20 != 0) {
                break;
            }
        }
        if (i < 3) {
            col = (i + slot) % 3;
        }
        else {
            col = 0;
        }
    }
    item = &lbl_1_bss_C[slot + col * 4][teamNo];
    item->unk20 = 5;
    item->unkC = 1.0f;
    item->unk1E = slot;
    Hu3DModelAttrReset(item->model, HU3D_ATTR_DISPOFF);
}

void fn_1_52D0(OMOBJ *obj)
{
    HuVecF pos;
    float floorY[4] = { 40.0f, 100.0f, 160.0f, 220.0f };
    char *hookName[4] = { "itemhook1", "itemhook2", "itemhook3", "itemhook4" };
    float seTime[4][4] = {
        { 0.0f, 40.0f, 47.0f, 40.0f },
        { 35.0f, 0.0f, 44.0f, 36.0f },
        { 35.0f, 33.0f, 0.0f, 33.0f },
        { 32.0f, 30.0f, 33.0f, 0.0f },
    };
    s32 i;
    s32 j;
    M640_TEAM *team;
    M640_ITEM *item;
    HSF_DATA *hsf;
    float maxTime;
    float time;

    for (i = 0; i < 2; i++) {
        team = &lbl_1_bss_4FC[i];
        for (j = 0; j < 12; j++) {
            item = &lbl_1_bss_C[j][i];
            Hu3DModelPosGet(item->model, &pos);
            if (pos.y <= 300.0f) {
                Hu3DModelShadowSet(item->model);
            }
            else {
                Hu3DModelShadowReset(item->model);
            }
            switch (item->unk20) {
                case 1:
                    if (item->unk24++ > 10) {
                        pos.y -= item->unkC;
                        item->unkC += 1.0f;
                    }
                    if (pos.y <= floorY[team->unk32]) {
                        pos.y = floorY[team->unk32];
                        item->unkC *= -0.18f;
                        if (item->unk1E == 0) {
                            HuAudFXPlay(0x772);
                        }
                        else {
                            HuAudFXPlay(0x773);
                        }
                        item->unk20 = 2;
                        Hu3DMotionSpeedSet(team->itemModel2[team->unk32], 1.0f);
                        Hu3DModelAttrReset(team->itemModel2[team->unk32], HU3D_ATTR_DISPOFF);
                        Hu3DMotionTimeSet(team->itemModel2[team->unk32], 0.0f);
                    }
                    break;
                case 2:
                    pos.y -= item->unkC;
                    item->unkC += 1.0f;
                    if (pos.y <= floorY[team->unk32]) {
                        pos.y = floorY[team->unk32];
                        item->unkC = 0.0f;
                        item->unk20 = 3;
                    }
                    break;
                case 4:
                    maxTime = Hu3DMotionMaxTimeGet(item->model);
                    time = Hu3DMotionTimeGet(item->model);
                    if (time == seTime[team->unk32][item->unk1E]) {
                        HuAudFXPlay(0x77E);
                    }
                    if (time >= maxTime) {
                        if (item->unk1E == 1) {
                            Hu3DMotionSet(item->model, -1);
                        }
                        else {
                            Hu3DMotionTimeSet(item->model, 0.0f);
                            Hu3DMotionSet(item->model, item->motId[0]);
                            Hu3DMotionSpeedSet(item->model, 0.0f);
                        }
                        Hu3DModelPosSet(item->model, i * 1300, 400.0f, 200.0f);
                        pos.x = i * 1300;
                        pos.y = 400.0f;
                        pos.z = 200.0f;
                        Hu3DModelAttrSet(item->model, HU3D_ATTR_DISPOFF);
                        item->unk20 = 0;
                        Hu3DModelTPLvlSet(item->model, 1.0f);
                        if (j == 11) {
                            hsf = Hu3DData[item->model].hsf;
                            memcpy(hsf->material, lbl_1_bss_8, hsf->materialNum * sizeof(HSF_MATERIAL));
                        }
                        return;
                    }
                    else if (20.0f + time > maxTime) {
                        Hu3DModelTPLvlSet(item->model, (maxTime - time) / 20.0f);
                    }
                    break;
                case 5:
                    pos.y -= item->unkC;
                    item->unkC += 1.0f;
                    if (pos.y <= floorY[item->unk1E]) {
                        if (item->unk1E == 0) {
                            HuAudFXPlay(0x772);
                        }
                        else {
                            HuAudFXPlay(0x773);
                        }
                        pos.y = floorY[item->unk1E];
                        item->unkC *= -0.18f;
                        item->unk20 = 6;
                        Hu3DModelAttrReset(team->itemModel[item->unk1E], HU3D_ATTR_DISPOFF);
                        Hu3DMotionSpeedSet(team->itemModel[item->unk1E], 1.0f);
                    }
                    break;
                case 6:
                    pos.y -= item->unkC;
                    item->unkC += 1.0f;
                    if (pos.y <= floorY[item->unk1E]) {
                        pos.y = floorY[item->unk1E];
                        item->unkC *= -0.18f;
                        if (fabsf(item->unkC) < 1.0f) {
                            item->unkC = 0.0f;
                            item->unk20 = 7;
                            Hu3DModelHookSet(team->model8, hookName[item->unk1E], item->model);
                            pos.x = pos.y = pos.z = 0.0f;
                        }
                    }
                    break;
            }
            Hu3DModelPosSet(item->model, pos.x, pos.y, pos.z);
        }
    }
}

void fn_1_5A28(void)
{
    u16 cameraBit[2] = { 1, 2 };
    s32 i;
    s32 j;
    s32 k;
    HSF_DATA *hsf;

    memset(lbl_1_bss_C, 0, sizeof(lbl_1_bss_C));
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 12; j++) {
            lbl_1_bss_C[j][i].model = Hu3DModelCreateData(lbl_1_data_1A4[j]);
            lbl_1_bss_C[j][i].unk1E = j % 4;
            Hu3DModelPosSet(lbl_1_bss_C[j][i].model, i * 1300, 400.0f, 200.0f);
            Hu3DModelCameraSet(lbl_1_bss_C[j][i].model, cameraBit[i]);
            Hu3DModelAttrSet(lbl_1_bss_C[j][i].model, HU3D_ATTR_DISPOFF);
            for (k = 0; k < 2; k++) {
                if (lbl_1_data_84[j][k] != 0) {
                    lbl_1_bss_C[j][i].motId[k] = Hu3DJointMotionData(lbl_1_bss_C[j][i].model, lbl_1_data_84[j][k]);
                }
            }
            for (k = 0; k < 4; k++) {
                if (lbl_1_data_E4[j][k] != 0) {
                    lbl_1_bss_C[j][i].unk16[k] = Hu3DJointMotionData(lbl_1_bss_C[j][i].model, lbl_1_data_E4[j][k]);
                }
            }
            if (i == 0 && j == 11) {
                hsf = Hu3DData[lbl_1_bss_C[j][i].model].hsf;
                OSReport("testtesttest");
                lbl_1_bss_8 = HuMemDirectMallocNum(HEAP_HEAP, hsf->materialNum * sizeof(HSF_MATERIAL), HU_MEMNUM_OVL);
                memcpy(lbl_1_bss_8, hsf->material, hsf->materialNum * sizeof(HSF_MATERIAL));
            }
        }
    }
    lbl_1_bss_3F0 = omAddObjEx(lbl_1_bss_4, 50, 0, 0, -1, fn_1_52D0);
}

void fn_1_60AC(OMOBJ *obj);

void fn_1_5DF0(void)
{
    float ofsY[4] = { 0.0f, 60.0f, 120.0f, 180.0f };
    s32 i;
    s32 j;
    s16 r;
    s16 k;

    for (i = 0; i < 5; i++) {
        r = frandmod(12);
        lbl_1_bss_3E4[i] = Hu3DModelCreateData(lbl_1_data_1D4[r]);
        Hu3DModelCameraSet(lbl_1_bss_3E4[i], 3);
        Hu3DModelPosSet(lbl_1_bss_3E4[i], -750.0f + i * 480, 75.0f, -300.0f);
    }
    for (i = 0; i < 3; i++) {
        r = frandmod(3);
        for (j = 0; j < 4; j++) {
            k = (r + j) % 3;
            lbl_1_bss_3CC[i][j] = Hu3DModelCreateData(lbl_1_data_1D4[j + k * 4]);
            Hu3DModelCameraSet(lbl_1_bss_3CC[i][j], 3);
            Hu3DModelPosSet(lbl_1_bss_3CC[i][j], -750.0f + i * 800, 75.0f + ofsY[j], -900.0f);
        }
    }
    lbl_1_bss_3F4 = omAddObjEx(lbl_1_bss_4, 80, 0, 0, -1, fn_1_60AC);
}

void fn_1_60AC(OMOBJ *obj)
{
    HuVecF pos;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        Hu3DModelPosGet(lbl_1_bss_3E4[i], &pos);
        pos.x += 2.0f;
        if (pos.x >= 1950.0f) {
            pos.x -= 2700.0f;
        }
        Hu3DModelPosSet(lbl_1_bss_3E4[i], pos.x, pos.y, pos.z);
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            Hu3DModelPosGet(lbl_1_bss_3CC[i][j], &pos);
            pos.x -= 2.0f;
            if (pos.x <= -750.0f) {
                pos.x += 2700.0f;
            }
            Hu3DModelPosSet(lbl_1_bss_3CC[i][j], pos.x, pos.y, pos.z);
        }
    }
}

void fn_1_623C(void) { }
/* @@END@@ */
