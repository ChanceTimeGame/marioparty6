/* @@HEAD@@ */
#include "REL/m633dll/m633.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

M633_WORK lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_224,
    fn_1_310,
    fn_1_55C,
    fn_1_690,
    fn_1_AB0,
    fn_1_C78,
    fn_1_118C,
    fn_1_1284,
    fn_1_1288,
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

s32 fn_1_A0(s32 streamNo, s32 bgmNo)
{
    s32 result = streamNo;
    if (result == -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & GAMEMES_STAT_FXPLAY)) {
        result = HuAudBGMPlay(bgmNo);
    }
    return result;
}

void fn_1_104(s32 streamNo)
{
    if (streamNo != -1) {
        HuAudSStreamFadeOut(streamNo, 100);
    }
}

void fn_1_140(void)
{
    s32 pan;
    s32 i;
    HuVecF pos;
    HuVecF pos2D;

    for (i = 0; i < 4; i++) {
        pos = lbl_1_bss_0.player[i]->actor->pos;
        Hu3D3Dto2D(&pos, 1, &pos2D);
        pan = pos2D.x;
        pan /= 5;
        if (pan < 32) {
            pan = 32;
        }
        else if (pan > 96) {
            pan = 96;
        }
        CharModelVoicePanSet(lbl_1_bss_0.charNo[i], pan);
    }
}

void fn_1_224(s16 mode, s16 frameNo)
{
    MgActorExec();
    fn_1_140();
    MgSeqModeNext();
}

void fn_1_310(s16 mode, s16 frameNo)
{
    s32 i;
    s32 num = 0;

    fn_1_6DE8();
    lbl_1_bss_0.unk198--;
    if (lbl_1_bss_0.unkAD4) {
        HuAudFXPlay(1850);
    }
    lbl_1_bss_0.unkAD4 = 0;
    MgActorExec();
    fn_1_140();
    lbl_1_bss_0.unkADC = 1;
    if (frameNo == 0) {
        fn_1_7E70(0);
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_0.runner[i]) {
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_32C0;
            }
            else {
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_26B8;
            }
        }
    }
    else if (fn_1_7F40()) {
        for (i = 0; i < 4; i++) {
            if (!lbl_1_bss_0.runner[i] && lbl_1_bss_0.playerObj[i]->work[1] == 4) {
                num++;
            }
        }
        if (num == 3) {
            MgSeqModeNext();
        }
    }
}

void fn_1_55C(s16 mode, s16 frameNo)
{
    lbl_1_bss_0.streamNo = fn_1_A0(lbl_1_bss_0.streamNo, 75);
    MgActorExec();
    fn_1_140();
}

void fn_1_690(s16 mode, s16 frameNo)
{
    s32 i;
    MGPLAYER *player;
    HU3D_MODELID modelId;
    HuVecF pos;

    if (frameNo == 0) {
        fn_1_7E70(1);
        fn_1_70A8(0);
        for (i = 0; i < 4; i++) {
            lbl_1_bss_0.unk80[i] = 0;
            if (!lbl_1_bss_0.runner[i]) {
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_28A4;
            }
            else {
                modelId = lbl_1_bss_0.player[i]->actor->mdlId;
                Hu3DModelPosGet(modelId, &pos);
                MgPlayerSpawn(lbl_1_bss_0.player[i], &pos);
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_34AC;
                CharMotionShiftSet(lbl_1_bss_0.player[i]->charNo, lbl_1_bss_0.player[i]->omObj->mtnId[0], 0.0f, 6.0f, 0);
            }
        }
        MgTimerParamSet(lbl_1_bss_0.timer, 1800, 0, 0);
        MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
        MgTimerRecordDispOn(lbl_1_bss_0.timer);
        lbl_1_bss_0.unkAD4 = 0;
        lbl_1_bss_0.unkAD8 = 0;
    }
    lbl_1_bss_0.unkADC = 0;
    for (i = 0; i < 4; i++) {
        fn_1_3830(i);
    }
    if (lbl_1_bss_0.unkAD4) {
        HuAudFXPlay(1850);
    }
    MgActorExec();
    fn_1_140();
    fn_1_6DE8();
    lbl_1_bss_0.unk198--;
    lbl_1_bss_0.unkAD4 = 0;
    if (lbl_1_bss_0.unkE0 == 0 || MgTimerDoneCheck(lbl_1_bss_0.timer)) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_0.player[i];
            MgPlayerDespawn(player);
            if (!lbl_1_bss_0.runner[i]) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 6.0f, 0);
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_26B4;
            }
            else if (!lbl_1_bss_0.unk80[i]) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 6.0f, 0);
            }
        }
        MgSeqModeNext();
    }
}

void fn_1_AB0(s16 mode, s16 frameNo)
{
    lbl_1_bss_0.unkADC = 1;
    MgActorExec();
    fn_1_140();
    if (frameNo == 0) {
        fn_1_104(lbl_1_bss_0.streamNo);
        if (lbl_1_bss_0.seNo != -1) {
            HuAudFXStop(lbl_1_bss_0.seNo);
            lbl_1_bss_0.seNo = -1;
        }
    }
    if (!MgTimerDoneCheck(lbl_1_bss_0.timer)) {
        MgTimerRecordDispOff(lbl_1_bss_0.timer);
    }
    if (lbl_1_bss_0.unk198 > 0) {
        lbl_1_bss_0.unk198 = 0;
    }
    else {
        lbl_1_bss_0.unk198--;
    }
}

void fn_1_C78(s16 mode, s16 frameNo)
{
    s16 winner[4] = { -1, -1, -1, -1 };
    char *pattern1[1] = { "633biribiri-EDpattern1P1" };
    char *pattern2[2] = { "633biribiri-EDpattern2P1", "633biribiri-EDpattern2P2" };
    char *pattern3[3] = { "633biribiri-EDpattern3P1", "633biribiri-EDpattern3P2", "633biribiri-EDpattern3P3" };
    s16 coin[4] = { 0, 0, 0, 0 };
    s32 i;
    s32 num;
    char **pattern;
    MGPLAYER *player;
    HuVecF pos;

    if (frameNo == 0) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        for (i = 0; i < 60; i++) {
            HuPrcVSleep();
        }
        switch (lbl_1_bss_0.unkE0) {
            case 1:
                pattern = pattern1;
                break;
            case 2:
                pattern = pattern2;
                break;
            case 3:
                pattern = pattern3;
                break;
        }
        num = 0;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_0.player[i];
            if (!lbl_1_bss_0.runner[i]) {
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_26B4;
                Hu3DModelRotSet(lbl_1_bss_0.cannonModel, 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(lbl_1_bss_0.unk112, 0.0f, 0.0f, 0.0f);
                Hu3DMotionSet(lbl_1_bss_0.cannonModel, lbl_1_bss_0.cannonMot[0]);
            }
            else if (!lbl_1_bss_0.unk80[i]) {
                Hu3DModelObjPosGet(lbl_1_bss_0.stageModel, pattern[num], &pos);
                Hu3DModelPosSetV(player->actor->mdlId, &pos);
                Hu3DModelAttrReset(player->actor->mdlId, HU3D_ATTR_DISPOFF);
                CharMotionSet(lbl_1_bss_0.charNo[i], player->omObj->mtnId[0]);
                Hu3DModelRotSet(player->actor->mdlId, 0.0f, 0.0f, 0.0f);
                num++;
            }
        }
        Hu3DModelAttrSet(lbl_1_bss_0.unk180[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_0.unk180[1], HU3D_ATTR_DISPOFF);
        fn_1_70A8(3);
        if (lbl_1_bss_0.unkE0 == 0) {
            fn_1_7E70(2);
        }
        else {
            fn_1_7E70(3);
        }
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
        for (i = 0; i < 60; i++) {
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_0.winFlag[i] = 0;
        }
        if (lbl_1_bss_0.unkE0 == 0) {
            for (i = 0; i < 4; i++) {
                if (!lbl_1_bss_0.runner[i]) {
                    winner[0] = lbl_1_bss_0.charNo[i];
                    lbl_1_bss_0.winFlag[i] = 1;
                    coin[i] = 10;
                    break;
                }
            }
        }
        else {
            num = 0;
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_0.runner[i]) {
                    winner[num++] = lbl_1_bss_0.charNo[i];
                    lbl_1_bss_0.winFlag[i] = 1;
                    coin[i] = 10;
                }
            }
        }
        MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        for (i = 0; i < 4; i++) {
            GWMgCoinBonusSet(i, coin[i]);
        }
        MgSeqModeNext();
    }
}

void fn_1_118C(s16 mode, s16 frameNo)
{
    s32 i;
    MGPLAYER *player;
    s32 motNo;

    if (frameNo == 0) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_0.player[i];
            if (!lbl_1_bss_0.unk80[i]) {
                if (lbl_1_bss_0.winFlag[i] == 1) {
                    motNo = 5;
                }
                else {
                    motNo = 6;
                }
                CharMotionShiftSet(lbl_1_bss_0.charNo[i], player->omObj->mtnId[motNo], 0.0f, 6.0f, 0);
            }
        }
    }
}

void fn_1_1284(s16 mode, s16 frameNo) { }

void fn_1_1288(s16 mode, s16 frameNo) { }

void ObjectSetup(void)
{
    s32 i;
    float timerX;
    float timerY;

    lbl_1_bss_0.objman = MgActorObjectSetup();
    lbl_1_bss_0.unk194 = 0.0f;
    lbl_1_bss_0.unk108 = 0;
    lbl_1_bss_0.unk10C = 3;
    lbl_1_bss_0.unkE0 = 3;
    lbl_1_bss_0.unkF4 = 0;
    lbl_1_bss_0.unkA34 = 0.0f;
    for (i = 0; i < 4; i++) {
        memset(&lbl_1_bss_0.comWork[i], 0, sizeof(M633_COM));
        lbl_1_bss_0.comWork[i].timer = -1;
        lbl_1_bss_0.comWork[i].unk4 = -1;
    }
    for (i = 0; i < 50; i++) {
        lbl_1_bss_0.shot[i].no = i;
    }
    CRot.x = -35.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 700.0f;
    Center.z = 400.0f;
    CZoom = 1000.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 8000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    timerX = 528.0f;
    timerY = 64.0f;
    lbl_1_bss_0.timer = MgTimerCreate(0);
    MgTimerPosSet(lbl_1_bss_0.timer, timerX, timerY);
    lbl_1_bss_0.stageObj = omAddObjEx(lbl_1_bss_0.objman, 0x2000, 1, 5, -1, fn_1_1598);
    MgSeqCreate(&lbl_1_data_0);
}

u32 lbl_1_data_1B8[6] = {
    DATANUM(DATA_m633, 0x0C),
    DATANUM(DATA_m633, 0x0D),
    DATANUM(DATA_m633, 0x0E),
    DATANUM(DATA_m633, 0x0F),
    DATANUM(DATA_m633, 0x14),
    DATANUM(DATA_m633, 0x15),
};

u32 lbl_1_data_1D0[4] = {
    DATANUM(DATA_m633, 0x19),
    DATANUM(DATA_m633, 0x1B),
    DATANUM(DATA_m633, 0x1A),
    DATANUM(DATA_m633, 0x18),
};

unsigned int lbl_1_data_1E0[16] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x28),
    DATANUM(DATA_mariomot, 0x23),
    DATANUM(DATA_mariomot, 0x0A),
    DATANUM(DATA_mariomot, 0x09),
    DATANUM(DATA_mariomot, 0x1E),
    DATANUM(DATA_mariomot, 0x14),
    DATANUM(DATA_mariomot, 0x3D),
    DATANUM(DATA_mario, 0x56),
    DATANUM(DATA_mariomot, 0x18),
    0,
};

unsigned int lbl_1_data_220[16] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x26),
    DATANUM(DATA_mariomot, 0x28),
    DATANUM(DATA_mariomot, 0x23),
    DATANUM(DATA_mariomot, 0x0A),
    DATANUM(DATA_mariomot, 0x09),
    DATANUM(DATA_mariomot, 0x1E),
    DATANUM(DATA_mariomot, 0x14),
    DATANUM(DATA_mariomot, 0x3D),
    DATANUM(DATA_mario, 0x56),
    DATANUM(DATA_mariomot, 0x18),
    0,
};

char *lbl_1_data_F4[4] = { "", "633biribiri-P2st", "633biribiri-P3st", "633biribiri-P4st" };

void fn_1_1598(OMOBJ *obj)
{
    s32 i;
    s32 num;
    HU3D_LIGHTID lightId;
    HU3D_LLIGHTID llightId;
    float mag;
    MGACTOR_PARAM param;
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    HuVecF pos;
    HuVecF dir;
    HuVecF playerPos;
    HU3D_MODELID colModel;

    lbl_1_bss_0.stageModel = Hu3DModelCreateData(DATANUM(DATA_m633, 0x03));
    Hu3DModelAttrSet(lbl_1_bss_0.stageModel, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0.camMot[i] = Hu3DMotionCreateData(lbl_1_data_1B8[i]);
        lbl_1_bss_0.camId[i] = Hu3DModelCameraCreate(lbl_1_bss_0.camMot[i], 1);
        Hu3DCameraMotionOff(lbl_1_bss_0.camId[i]);
    }
    lbl_1_bss_0.camMotNo = -1;
    lightId = Hu3DGLightCreate(0.0f, 300.0f, 0.0f, 0.0f, 1.0f, 0.0f, 255, 255, 255);
    Hu3DGLightPointSet(lightId, 1600.0f, 1.0f, GX_DA_OFF);
    Hu3DGLightStaticSet(0, TRUE);
    shadowPos.x = 0.0f;
    shadowPos.y = 10000.0f;
    shadowPos.z = 0.0f;
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    shadowTarget.x = 0.0f;
    shadowTarget.y = 0.0f;
    shadowTarget.z = -0.1f;
    Hu3DShadowCreate(8.5f, 5000.0f, 13000.0f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    lbl_1_bss_0.unkA38[0] = Hu3DModelCreateData(DATANUM(DATA_m606, 0x14));
    for (i = 1; i < 4; i++) {
        lbl_1_bss_0.unkA38[i] = Hu3DModelLink(lbl_1_bss_0.unkA38[0]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unkA38[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_0.unkA38[i], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(lbl_1_bss_0.unkA38[i], 5);
    }
    lbl_1_bss_0.cannonModel = Hu3DModelCreateData(DATANUM(DATA_m633, 0x10));
    lbl_1_bss_0.unk112 = Hu3DModelCreateData(DATANUM(DATA_m633, 0x11));
    lbl_1_bss_0.cannonMot[0] = Hu3DJointMotionData(lbl_1_bss_0.cannonModel, DATANUM(DATA_m633, 0x12));
    lbl_1_bss_0.cannonMot[1] = Hu3DJointMotionData(lbl_1_bss_0.cannonModel, DATANUM(DATA_m633, 0x13));
    Hu3DModelLayerSet(lbl_1_bss_0.cannonModel, 5);
    Hu3DModelLayerSet(lbl_1_bss_0.unk112, 4);
    Hu3DModelShadowMapObjSet(lbl_1_bss_0.cannonModel, "633biribiri-cannonA_shadow");
    Hu3DMotionSet(lbl_1_bss_0.cannonModel, lbl_1_bss_0.cannonMot[0]);
    Hu3DReflectNoSet(2);
    lbl_1_bss_0.unk118 = Hu3DModelCreateData(DATANUM(DATA_m633, 0x14));
    lbl_1_bss_0.unk11A = Hu3DModelCreateData(DATANUM(DATA_m633, 0x15));
    Hu3DModelLayerSet(lbl_1_bss_0.unk118, 6);
    Hu3DModelLayerSet(lbl_1_bss_0.unk11A, 6);
    for (i = 0; i < 50; i++) {
        if (i == 0) {
            lbl_1_bss_0.shotModel[i] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x16));
        }
        else {
            lbl_1_bss_0.shotModel[i] = Hu3DModelLink(lbl_1_bss_0.shotModel[0]);
        }
        Hu3DModelLayerSet(lbl_1_bss_0.shotModel[i], 6);
        Hu3DModelAttrSet(lbl_1_bss_0.shotModel[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_0.unk180[i] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x17));
        Hu3DModelLayerSet(lbl_1_bss_0.unk180[i], 5);
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0.unk184[i] = Hu3DJointMotionData(lbl_1_bss_0.unk180[0], lbl_1_data_1D0[i]);
        lbl_1_bss_0.unk18C[i] = Hu3DJointMotionData(lbl_1_bss_0.unk180[1], lbl_1_data_1D0[i]);
    }
    Hu3DModelHookSet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", lbl_1_bss_0.unk180[0]);
    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &pos);
    dir = pos;
    PSVECNormalize(&dir, &dir);
    mag = PSVECMag(&pos);
    pos.x += dir.x * -(2.0f * mag);
    pos.z += dir.z * -(2.0f * mag);
    Hu3DModelPosSetV(lbl_1_bss_0.unk180[1], &pos);
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x00));
    colModel = Hu3DModelCreateData(DATANUM(DATA_m633, 0x02));
    Hu3DModelLayerSet(obj->mdlId[0], 2);
    obj->mtnId[0] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_m633, 0x04));
    obj->mtnId[1] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_m633, 0x05));
    obj->mtnId[2] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_m633, 0x06));
    obj->mtnId[3] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_m633, 0x07));
    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(colModel, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapObjSet(obj->mdlId[0], "633biribiri-stage_shadow");
    lbl_1_bss_0.unk3C = Hu3DModelCreateData(DATANUM(DATA_m633, 0x01));
    Hu3DModelLayerSet(lbl_1_bss_0.unk3C, 2);
    lbl_1_bss_0.unk34[0] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x08));
    lbl_1_bss_0.unk34[1] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x09));
    lbl_1_bss_0.unk34[2] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x0A));
    lbl_1_bss_0.unk34[3] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x0B));
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk34[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_0.unk34[i], 2);
    }
    Hu3DModelAttrReset(lbl_1_bss_0.unk34[0], HU3D_ATTR_DISPOFF);
    MgActorColMapInit(&colModel, 1, 25);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    num = 1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0.charNo[i] = GwPlayerConf[i].charNo;
        lbl_1_bss_0.padNo[i] = GwPlayerConf[i].padNo;
        if (GwPlayerConf[i].grpNo == 0) {
            lbl_1_bss_0.runner[i] = 0;
        }
        else {
            lbl_1_bss_0.runner[i] = 1;
        }
        if (lbl_1_bss_0.charNo[i] == 3) {
            lbl_1_bss_0.player[i] = MgPlayerCreate(i, &param, 2, 1, -15, lbl_1_data_220);
        }
        else {
            lbl_1_bss_0.player[i] = MgPlayerCreate(i, &param, 2, 1, -15, lbl_1_data_1E0);
        }
        MgPlayerVibrateCreate(lbl_1_bss_0.player[i]);
        param.param++;
        llightId = Hu3DLLightCreate(lbl_1_bss_0.player[i]->actor->mdlId, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 160, 160, 160);
        Hu3DLLightInfinitytSet(lbl_1_bss_0.player[i]->actor->mdlId, llightId);
        if (!lbl_1_bss_0.runner[i]) {
            Hu3DModelHookSet(lbl_1_bss_0.cannonModel, "633biribiri-P1st", lbl_1_bss_0.player[i]->actor->mdlId);
            MgPlayerDespawn(lbl_1_bss_0.player[i]);
            lbl_1_bss_0.playerObj[i] = omAddObjEx(lbl_1_bss_0.objman, 32730, 0, 0, -1, fn_1_26B4);
            CharMotionShiftSet(lbl_1_bss_0.charNo[i], lbl_1_bss_0.player[i]->omObj->mtnId[13], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        }
        else {
            Hu3DModelObjPosGet(lbl_1_bss_0.stageModel, lbl_1_data_F4[num], &playerPos);
            lbl_1_bss_0.player[i]->actor->pos = playerPos;
            lbl_1_bss_0.playerObj[i] = omAddObjEx(lbl_1_bss_0.objman, 32730, 0, 0, -1, fn_1_34AC);
            MgPlayerDespawn(lbl_1_bss_0.player[i]);
            lbl_1_bss_0.comWork[i].angle = 180.0 * (atan2(playerPos.z, playerPos.x) / M_PI);
            lbl_1_bss_0.comWork[i].unk10 = (frandmod(100) < 50) ? -1.0f : 1.0f;
            num++;
        }
        lbl_1_bss_0.playerObj[i]->work[0] = i;
        lbl_1_bss_0.playerObj[i]->work[1] = 0;
        Hu3DModelShadowSet(lbl_1_bss_0.player[i]->actor->mdlId);
    }
    CharEffectLayerSet(5);
    lbl_1_bss_0.seNo = -1;
    lbl_1_bss_0.streamNo = -1;
    fn_1_70A8(3);
    obj->objFunc = NULL;
}

void fn_1_24EC(s32 seId, HuVecF *pos)
{
    s32 pan;
    s32 seNo;
    HuVecF pos2D;

    Hu3D3Dto2D(pos, 1, &pos2D);
    pan = pos2D.x;
    pan /= 5;
    if (pan < 48) {
        pan = 48;
    }
    else if (pan > 127) {
        pan = 127;
    }
    seNo = HuAudFXPlay(seId);
    HuAudFXPanning(seNo, pan);
}

void fn_1_258C(void)
{
    float mag;
    HuVecF pos;
    HuVecF dir;

    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &pos);
    pos.y -= 50.0f;
    dir = pos;
    PSVECNormalize(&dir, &dir);
    lbl_1_bss_0.unk198 = 90;
    fn_1_5ED0(&pos, &dir);
    mag = PSVECMag(&pos);
    pos.x += dir.x * -(2.0f * mag);
    pos.z += dir.z * -(2.0f * mag);
    dir.x = -dir.x;
    dir.z = -dir.z;
    fn_1_5ED0(&pos, &dir);
    HuAudFXPlay(1849);
}

void fn_1_26B4(OMOBJ *obj) { }

void fn_1_26B8(OMOBJ *obj)
{
    s32 playerNo;
    MGPLAYER *player;
    HU3D_MODELID modelId;

    playerNo = obj->work[0];
    player = lbl_1_bss_0.player[playerNo];
    modelId = player->actor->mdlId;
    switch (obj->work[1]) {
        case 0:
            fn_1_70A8(0);
            obj->work[1] = 1;
            break;
        case 1:
            if (lbl_1_bss_0.unk10C == 2) {
                fn_1_258C();
                obj->work[1] = 2;
                fn_1_70A8(1);
            }
            break;
        case 2:
            if (lbl_1_bss_0.unk108 == 0) {
                obj->work[1] = 4;
            }
            break;
    }
}

void fn_1_28A4(OMOBJ *obj)
{
    s32 i;
    s32 playerNo;
    u16 dirBtn;
    MGPLAYER *player;
    s32 hit;
    s32 changed;
    u16 btn;
    u16 btnDown;
    u16 mask;
    HU3D_MODELID modelId;
    float dist;
    float mag;
    float mag2;
    HuVecF pos80;
    HuVecF dir74;
    HuVecF pos68;
    HuVecF pos5C;
    HuVecF dir50;
    HuVecF playerPos;
    HuVecF diff;
    HuVecF hitPos;

    playerNo = obj->work[0];
    if (GwPlayerConf[playerNo].type != 0) {
        btn = lbl_1_bss_0.unkAD0;
        btnDown = lbl_1_bss_0.unkAD2;
    }
    else {
        btn = HuPadBtn[lbl_1_bss_0.padNo[playerNo]];
        btnDown = HuPadBtnDown[lbl_1_bss_0.padNo[playerNo]];
    }
    if (lbl_1_bss_0.unk108 != 0) {
        return;
    }
    mask = 0x6000;
    dirBtn = btn & mask;
    changed = 0;
    if (dirBtn == mask) {
        dirBtn = 0;
    }
    if (lbl_1_bss_0.unkF4 != dirBtn) {
        changed = 1;
    }
    lbl_1_bss_0.unkF4 = dirBtn;
    if (dirBtn == 0x2000) {
        lbl_1_bss_0.unk194 += 358.0f;
        if (changed) {
            CharMotionShiftSet(lbl_1_bss_0.charNo[playerNo], lbl_1_bss_0.player[playerNo]->omObj->mtnId[12], 6.0f, 6.0f, HU3D_MOTATTR_REV);
            Hu3DMotionShiftSet(lbl_1_bss_0.cannonModel, lbl_1_bss_0.cannonMot[1], 6.0f, 6.0f, HU3D_MOTATTR_REV);
        }
        if (lbl_1_bss_0.seNo == -1) {
            lbl_1_bss_0.seNo = HuAudFXPlay(1852);
        }
    }
    else if (dirBtn == 0x4000) {
        lbl_1_bss_0.unk194 += 2.0f;
        if (changed) {
            Hu3DModelAttrReset(lbl_1_bss_0.player[playerNo]->actor->mdlId, HU3D_MOTATTR_REV);
            CharMotionShiftSet(lbl_1_bss_0.charNo[playerNo], lbl_1_bss_0.player[playerNo]->omObj->mtnId[12], 6.0f, 6.0f, 0);
            Hu3DMotionShiftSet(lbl_1_bss_0.cannonModel, lbl_1_bss_0.cannonMot[1], 6.0f, 6.0f, 0);
        }
        if (lbl_1_bss_0.seNo == -1) {
            lbl_1_bss_0.seNo = HuAudFXPlay(1852);
        }
    }
    else {
        player = lbl_1_bss_0.player[playerNo];
        modelId = player->actor->mdlId;
        if (Hu3DMotionShiftIDGet(modelId) < 0 && Hu3DMotionIDGet(modelId) != player->omObj->mtnId[13]) {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[13], 0.0f, 6.0f, 0);
            Hu3DMotionShiftSet(lbl_1_bss_0.cannonModel, lbl_1_bss_0.cannonMot[0], 0.0f, 6.0f, 0);
        }
        if (lbl_1_bss_0.seNo != -1) {
            HuAudFXStop(lbl_1_bss_0.seNo);
            lbl_1_bss_0.seNo = -1;
        }
    }
    while (lbl_1_bss_0.unk194 >= 360.0f) {
        lbl_1_bss_0.unk194 -= 360.0f;
    }
    Hu3DModelRotSet(lbl_1_bss_0.cannonModel, 0.0f, lbl_1_bss_0.unk194, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_0.unk112, 0.0f, lbl_1_bss_0.unk194, 0.0f);
    dirBtn = btnDown;
    if (lbl_1_bss_0.unk10C == 2 && (dirBtn & PAD_BUTTON_A)) {
        fn_1_258C();
        fn_1_70A8(1);
        omVibrate(playerNo, 20, 4, 4);
        if (lbl_1_bss_0.seNo != -1) {
            HuAudFXStop(lbl_1_bss_0.seNo);
            lbl_1_bss_0.seNo = -1;
        }
    }
    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &pos80);
    dir74 = pos80;
    PSVECNormalize(&dir74, &dir74);
    mag = PSVECMag(&pos80);
    pos80.x += dir74.x * -(2.0f * mag);
    pos80.z += dir74.z * -(2.0f * mag);
    Hu3DModelPosSetV(lbl_1_bss_0.unk180[1], &pos80);
    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &pos68);
    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &dir50);
    PSVECNormalize(&dir50, &dir50);
    mag2 = PSVECMag(&pos68);
    pos5C.x = pos68.x + dir50.x * -(2.0f * mag2);
    pos5C.y = pos68.y = 0.0f;
    pos5C.z = pos68.z + dir50.z * -(2.0f * mag2);
    for (i = 0; i < 4; i++) {
        playerPos = lbl_1_bss_0.player[i]->actor->pos;
        hit = 0;
        playerPos.y = 0.0f;
        if (lbl_1_bss_0.runner[i] && !lbl_1_bss_0.unk80[i]) {
            PSVECSubtract(&pos68, &playerPos, &diff);
            dist = PSVECMag(&diff);
            if (dist < lbl_1_bss_0.unkA34) {
                hit++;
            }
            PSVECSubtract(&pos5C, &playerPos, &diff);
            dist = PSVECMag(&diff);
            if (dist < lbl_1_bss_0.unkA34) {
                hit++;
            }
            if (hit) {
                OSReport("hit!!!!!!!!(%f)\n", dist);
                MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
                MgPlayerDespawn(lbl_1_bss_0.player[i]);
                lbl_1_bss_0.unk80[i] = 1;
                lbl_1_bss_0.unkE0--;
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_34B0;
                hitPos = lbl_1_bss_0.player[i]->actor->pos;
                fn_1_24EC(1851, &playerPos);
            }
        }
    }
}

void fn_1_32C0(OMOBJ *obj)
{
    s32 playerNo;
    MGPLAYER *player;
    HU3D_MODELID modelId;
    HuVecF pos;

    playerNo = obj->work[0];
    player = lbl_1_bss_0.player[playerNo];
    modelId = player->actor->mdlId;
    switch (obj->work[1]) {
        case 0:
            pos = player->actor->pos;
            Hu3DModelPosSetV(modelId, &pos);
            obj->work[1] = 1;
            obj->work[2] = 0;
            break;
        case 1:
            if (lbl_1_bss_0.unk108 != 0) {
                obj->work[2]++;
                if (obj->work[2] >= 30) {
                    obj->work[1] = 3;
                    obj->work[2] = 0;
                    CharMotionShiftSet(lbl_1_bss_0.player[playerNo]->charNo, lbl_1_bss_0.player[playerNo]->omObj->mtnId[14], 0.0f, 6.0f, 0);
                }
            }
            break;
        case 2:
            break;
        case 3:
            if (Hu3DMotionShiftIDGet(modelId) == -1 && Hu3DMotionEndCheck(modelId)) {
                CharMotionShiftSet(lbl_1_bss_0.player[playerNo]->charNo, lbl_1_bss_0.player[playerNo]->omObj->mtnId[0], 0.0f, 6.0f, 0);
                obj->work[1] = 4;
            }
            break;
    }
}

void fn_1_34A8(OMOBJ *obj) { }

void fn_1_34AC(OMOBJ *obj) { }

void fn_1_34B0(OMOBJ *obj)
{
    s32 playerNo;
    s32 pan;
    s32 seNo;
    HuVecF dir;
    HuVecF pos2D;
    HuVecF pos;

    playerNo = obj->work[0];
    omVibrate(playerNo, 60, 20, 0);
    obj->objFunc = fn_1_36BC;
    dir = lbl_1_bss_0.player[playerNo]->actor->pos;
    PSVECNormalize(&dir, &dir);
    lbl_1_bss_0.unk90[playerNo] = dir;
    lbl_1_bss_0.unkC0[playerNo] = 0;
    lbl_1_bss_0.unkD0[playerNo] = 40.0f;
    CharMotionShiftSet(lbl_1_bss_0.player[playerNo]->charNo, lbl_1_bss_0.player[playerNo]->omObj->mtnId[11], 0.0f, 5.0f, 0);
    pos = lbl_1_bss_0.player[playerNo]->actor->pos;
    seNo = CharFXPlay(lbl_1_bss_0.charNo[playerNo], 576);
    Hu3D3Dto2D(&pos, 1, &pos2D);
    pan = pos2D.x;
    pan /= 5;
    if (pan < 48) {
        pan = 48;
    }
    else if (pan > 127) {
        pan = 127;
    }
    HuAudFXPanning(seNo, pan);
}

void fn_1_36BC(OMOBJ *obj)
{
    s32 playerNo;
    HU3D_MODELID modelId;
    HuVecF pos;

    playerNo = obj->work[0];
    modelId = lbl_1_bss_0.player[playerNo]->actor->mdlId;
    Hu3DModelPosGet(modelId, &pos);
    pos.x += 24.0f * lbl_1_bss_0.unk90[playerNo].x;
    pos.y += lbl_1_bss_0.unkD0[playerNo];
    pos.z += 24.0f * lbl_1_bss_0.unk90[playerNo].z;
    Hu3DModelPosSetV(modelId, &pos);
    lbl_1_bss_0.unkC0[playerNo]++;
    lbl_1_bss_0.unkD0[playerNo] -= 1.2f;
    if (lbl_1_bss_0.unkC0[playerNo] >= 120) {
        obj->objFunc = fn_1_3828;
        Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_3828(OMOBJ *obj) { }

void fn_1_382C(OMOBJ *obj) { }

void fn_1_3830(s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0 && !lbl_1_bss_0.unk80[playerNo]) {
        if (!lbl_1_bss_0.runner[playerNo]) {
            fn_1_38C0(playerNo);
        }
        else {
            fn_1_3FFC(playerNo);
        }
    }
}

s32 lbl_1_data_260[4] = { 100, 70, 30, 0 };

void fn_1_38C0(s32 playerNo)
{
    M633_COM *com;
    s32 target;
    MGPLAYER *player;
    s32 mode;
    float angle;
    float rotY;
    float rotY2;
    float angle2;
    float t;
    float radius;
    float diff;
    float diff2;
    HuVecF nozzle;
    HuVecF targetPos;
    HuVecF rot;
    HuVecF rot2;

    com = &lbl_1_bss_0.comWork[playerNo];
    lbl_1_bss_0.unkAD0 = 0;
    lbl_1_bss_0.unkAD2 = 0;
    if (lbl_1_bss_0.unkE0 == 0) {
        return;
    }
    if (com->timer < 0.0f) {
        if (frandmod(100) < lbl_1_data_260[GwPlayerConf[playerNo].comDif]) {
            mode = 1;
        }
        else {
            mode = 0;
        }
        com->mode = mode;
        switch (com->mode) {
            case 0:
                do {
                    target = frandmod(4);
                } while (target == playerNo || lbl_1_bss_0.unk80[target]);
                com->target = target;
                com->timer = frandmod(60) + 60;
                break;
            case 1:
                radius = 250.0f;
                t = frandmod(360);
                com->angle = t;
                com->targetPos.x = radius * cos(M_PI * t / 180.0) - radius * sin(M_PI * t / 180.0);
                com->targetPos.y = 0.0f;
                com->targetPos.z = radius * sin(M_PI * t / 180.0) + radius * cos(M_PI * t / 180.0);
                com->timer = frandmod(180) + 180;
                break;
        }
    }
    switch (com->mode) {
        case 0:
            target = com->target;
            player = lbl_1_bss_0.player[target];
            Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &nozzle);
            targetPos = player->actor->pos;
            break;
        case 1:
            targetPos = com->targetPos;
            Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &nozzle);
            break;
    }
    com->timer--;
    Hu3DModelRotGet(lbl_1_bss_0.cannonModel, &rot);
    angle = 180.0 * (atan2(targetPos.x, targetPos.z) / M_PI);
    rotY = rot.y;
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    while (angle > 360.0f) {
        angle -= 360.0f;
    }
    while (rotY < 0.0f) {
        rotY += 360.0f;
    }
    while (rotY > 360.0f) {
        rotY -= 360.0f;
    }
    diff = angle - rotY;
    if (abs(diff) >= 15.0f) {
        lbl_1_bss_0.unkAD8 = 1;
    }
    else if (abs(diff) < 7) {
        lbl_1_bss_0.unkAD8 = 0;
    }
    if (lbl_1_bss_0.unkAD8) {
        PSVECSubtract(&targetPos, &nozzle, &targetPos);
        t = nozzle.x * targetPos.z - nozzle.z * targetPos.x;
        if (t >= 0.0f) {
            lbl_1_bss_0.unkAD0 = 0x2000;
        }
        else {
            lbl_1_bss_0.unkAD0 = 0x4000;
        }
    }
    Hu3DModelRotGet(lbl_1_bss_0.cannonModel, &rot2);
    rotY2 = rot2.y;
    angle2 = 180.0 * (atan2(targetPos.z, targetPos.x) / M_PI);
    while (rotY2 < 0.0f) {
        rotY2 += 360.0f;
    }
    while (rotY2 > 360.0f) {
        rotY2 -= 360.0f;
    }
    while (angle2 < 0.0f) {
        angle2 += 360.0f;
    }
    while (angle2 > 360.0f) {
        angle2 -= 360.0f;
    }
    diff2 = angle2 - rotY2;
    if (lbl_1_bss_0.unk10C == 2) {
        if (abs(diff2) < 20.0f || com->timer < 0.0f) {
            lbl_1_bss_0.unkAD2 = PAD_BUTTON_A;
            com->timer = -1;
        }
    }
}

/* @@PART2@@ */
/* part 2's data (part 1 owns the unit's data; these follow fn_1_38C0's lbl_1_data_260) */
s32 lbl_1_data_270[4] = { 20, 45, 55, 100 };
s32 lbl_1_data_280[4] = { 15, 25, 40, 100 };

#include "humath.h"

void fn_1_3FFC(s32 playerNo)
{
    MGPLAYER *player;
    M633_COM *com;
    HuVecF pos;

    player = lbl_1_bss_0.player[playerNo];
    com = &lbl_1_bss_0.comWork[playerNo];
    if (lbl_1_bss_0.unk108 == 0) {
        fn_1_55D0(player, com);
        if (com->mode == 2) {
            pos = player->actor->pos;
            com->angle = HuAtan(pos.z, pos.x);
            com->targetPos = pos;
            com->timer = 0;
        }
        com->mode = 0;
    } else if (com->mode == 0) {
        if (frandmod(100) < lbl_1_data_270[GwPlayerConf[playerNo].comDif]) {
            com->mode = 2;
        } else {
            com->mode = 1;
        }
    }
    if (com->mode == 1 && lbl_1_bss_0.unkAD4 != 0) {
        if (frandmod(100) < lbl_1_data_280[GwPlayerConf[playerNo].comDif]) {
            com->mode = 2;
        }
    }
    switch (com->mode) {
        case 0:
        case 1:
            fn_1_55D0(player, com);
            break;
        case 2:
            switch (lbl_1_bss_0.unk108) {
                case 0:
                    fn_1_55D0(player, com);
                    break;
                case 1:
                    fn_1_45EC(player, com, NULL);
                    break;
                case 2:
                    fn_1_4A00(player, com, NULL, NULL);
                    break;
                default:
                    fn_1_51D4(player, com);
                    break;
            }
            break;
    }
}

BOOL fn_1_4260(HuVecF *start, HuVecF *end, HuVecF *pos, HuVecF *out, float *dist)
{
    HuVecF line;
    HuVecF ofs;
    HuVecF diff;
    float dot;
    float len;

    if (start->x == end->x && start->y == end->y) {
        return FALSE;
    }
    PSVECSubtract(end, start, &line);
    PSVECSubtract(pos, start, &ofs);
    dot = PSVECDotProduct(&line, &ofs);
    len = PSVECMag(&line);
    if (dot >= 0.0f && dot <= len * len) {
        PSVECNormalize(&line, &line);
        dot = PSVECDotProduct(&ofs, &line);
        out->x = start->x + dot * line.x;
        out->y = start->y + dot * line.y;
        out->z = start->z + dot * line.z;
        if (dist) {
            PSVECSubtract(out, pos, &diff);
            *dist = PSVECMag(&diff);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_43D4(M633_SHOT *shot, HuVecF *pos, HuVecF *out, float *dist)
{
    BOOL result = FALSE;
    HuVecF start;
    HuVecF end;

    start = shot->start;
    end = shot->pos;
    start.y = end.y = pos->y = 0.0f;
    return fn_1_4260(&start, &end, pos, out, dist);
}

void fn_1_4598(M633_SHOT *shot, HuVecF *out)
{
    out->x = (shot->start.x + shot->pos.x) / 2.0f;
    out->y = 0.0f;
    out->z = (shot->start.z + shot->pos.z) / 2.0f;
}

#pragma auto_inline off
void fn_1_45EC(MGPLAYER *player, M633_COM *com, M633_SHOT *shot)
{
    M633_SHOT *b;
    HuVecF pos;
    HuVecF near;
    HuVecF dir;
    float dist;

    b = (shot == NULL) ? &lbl_1_bss_0.shot[0] : shot;
    pos = player->actor->pos;
    if (b->start.x == b->pos.x && b->start.z == b->pos.z) {
        fn_1_55D0(player, com);
        return;
    }
    pos.y = 0.0f;
    if (fn_1_43D4(b, &pos, &near, &dist)) {
        if (dist < 100.0f) {
            PSVECSubtract(&pos, &near, &dir);
            PSVECNormalize(&dir, &dir);
            MgPlayerPadSet(player, 56.0f * dir.x, -56.0f * dir.z, 0, 0);
        } else {
            com->angle = HuAtan(pos.z, pos.x);
            com->targetPos = pos;
        }
    } else {
        PSVECSubtract(&pos, &b->pos, &dir);
        dist = PSVECMag(&dir);
        if (dist < 300.0f) {
            PSVECNormalize(&dir, &dir);
            com->timer = 0;
            com->targetPos.x = pos.x + 100.0f * dir.x;
            com->targetPos.y = 0.0f;
            com->targetPos.z = pos.z + 100.0f * dir.z;
            fn_1_55D0(player, com);
        } else {
            com->angle = HuAtan(pos.z, pos.x);
            com->targetPos = pos;
            fn_1_55D0(player, com);
        }
    }
}

#pragma auto_inline reset

void fn_1_4A00(MGPLAYER *player, M633_COM *com, M633_SHOT *shot0, M633_SHOT *shot1)
{
    M633_SHOT *b0;
    M633_SHOT *b1;
    BOOL hit0;
    BOOL hit1;
    HuVecF mid0;
    HuVecF mid1;
    HuVecF mid;
    HuVecF near0;
    HuVecF near1;
    HuVecF dir;
    HuVecF pos;
    float dist;
    float dist0;
    float dist1;

    b0 = (shot0 == NULL) ? &lbl_1_bss_0.shot[0] : shot0;
    b1 = (shot1 == NULL) ? &lbl_1_bss_0.shot[1] : shot1;
    pos = player->actor->pos;
    pos.y = 0.0f;
    hit0 = fn_1_43D4(b0, &pos, &near0, &dist0);
    hit1 = fn_1_43D4(b1, &pos, &near1, &dist1);
    fn_1_4598(b0, &mid0);
    fn_1_4598(b1, &mid1);
    if (!hit0 && !hit1) {
        PSVECSubtract(&pos, &b0->pos, &dir);
        dist = PSVECMag(&dir);
        if (dist < 300.0f) {
            fn_1_45EC(player, com, b0);
        } else {
            PSVECSubtract(&pos, &b1->pos, &dir);
            dist = PSVECMag(&dir);
            if (dist < 300.0f) {
                fn_1_45EC(player, com, b1);
            } else {
                fn_1_55D0(player, com);
            }
        }
    } else if (hit0 != hit1) {
        if (hit0) {
            PSVECSubtract(&pos, &b1->pos, &dir);
            dist = PSVECMag(&dir);
            (dist < 300.0f) ? fn_1_45EC(player, com, b1) : fn_1_45EC(player, com, b0);
        } else {
            PSVECSubtract(&pos, &b0->pos, &dir);
            dist = PSVECMag(&dir);
            (dist < 300.0f) ? fn_1_45EC(player, com, b0) : fn_1_45EC(player, com, b1);
        }
    } else {
        if (!fn_1_4260(&near0, &near1, &pos, &mid, &dist)) {
            if (dist0 < dist1) {
                fn_1_45EC(player, com, b0);
            } else {
                fn_1_45EC(player, com, b1);
            }
        }
        mid.x = (near0.x + near1.x) / 2.0f;
        mid.y = 0.0f;
        mid.z = (near0.z + near1.z) / 2.0f;
        PSVECSubtract(&mid, &pos, &dir);
        if (PSVECMag(&dir) > 70.0f) {
            com->timer = 0;
            com->targetPos = mid;
        }
    }
}

void fn_1_51D4(MGPLAYER *player, M633_COM *com)
{
    M633_SHOT *near[2] = { NULL, NULL };
    float nearDist[2] = { 99999.0f, 99999.0f };
    HuVecF pos;
    HuVecF dir;
    HuVecF nearPos;
    M633_SHOT *shot;
    s32 i;
    BOOL hit;
    float lineDist;
    float dist;
    float d;
    s32 j;

    pos = player->actor->pos;
    pos.y = 0.0f;
    for (shot = &lbl_1_bss_0.shot[0], i = 0; i < lbl_1_bss_0.unk108; shot++, i++) {
        hit = fn_1_43D4(shot, &pos, &nearPos, &lineDist);
        PSVECSubtract(&pos, &shot->pos, &dir);
        dist = PSVECMag(&dir);
        for (j = 0; j < 2; j++) {
            if (near[j] == NULL) {
                if (hit || dist < 300.0f) {
                    near[j] = shot;
                    nearDist[j] = hit ? lineDist : dist;
                }
                break;
            }
            d = hit ? lineDist : dist;
            if (d < nearDist[j]) {
                near[j] = shot;
                nearDist[j] = d;
                break;
            }
        }
    }
    if (near[0] == NULL && near[1] == NULL) {
        fn_1_55D0(player, com);
    } else if (near[0] != NULL && near[1] != NULL) {
        fn_1_4A00(player, com, near[0], near[1]);
    } else if (near[0] != NULL) {
        fn_1_45EC(player, com, near[0]);
    } else {
        fn_1_45EC(player, com, near[1]);
    }
}

void fn_1_55D0(MGPLAYER *player, M633_COM *com)
{
    BOOL nextF;
    s32 rnd;
    HuVecF pos;
    HuVecF target;
    HuVecF stick;
    HuVecF playerPos;
    HuVecF rot;
    float angle;
    float rotY;
    float speed;
    float comAngle;
    float dist;
    float diff;
    float x;
    float z;

    nextF = FALSE;
    if (com->timer < 0) {
        com->timer++;
        if (com->timer >= 0) {
            nextF = TRUE;
        }
    } else {
        pos = player->actor->pos;
        target = com->targetPos;
        com->timer++;
        if (com->timer >= 90) {
            nextF = TRUE;
            com->angle = HuAtan(pos.z, pos.x);
            com->unk10 = -com->unk10;
        }
        pos.y = 0.0f;
        PSVECSubtract(&target, &pos, &stick);
        dist = PSVECMag(&stick);
        if (dist < 20.0f) {
            nextF = TRUE;
        }
        fn_1_5B20(player, &pos, &target, &stick);
        MgPlayerPadSet(player, 56.0f * stick.x, -56.0f * stick.z, 0, 0);
    }
    rnd = frandmod(100);
    if (GwPlayerConf[player->playerNo == 3].comDif != 0 || GwPlayerConf[player->playerNo == 2].comDif != 0) {
        playerPos = player->actor->pos;
        Hu3DModelRotGet(lbl_1_bss_0.cannonModel, &rot);
        angle = HuAtan(playerPos.x, playerPos.z);
        rotY = rot.y;
        while (angle < 0.0f) {
            angle += 360.0f;
        }
        while (angle > 360.0f) {
            angle -= 360.0f;
        }
        while (rotY < 0.0f) {
            rotY += 360.0f;
        }
        while (rotY > 360.0f) {
            rotY -= 360.0f;
        }
        diff = angle - rotY;
        if (abs((int)diff) < 30 && com->timer < 0) {
            rnd = 100;
            nextF = TRUE;
        }
    }
    if (nextF) {
        if (rnd < 10) {
            com->timer = -(frandmod(120) + 60);
        } else {
            if (frandmod(100) < 4) {
                com->unk10 = -com->unk10;
            }
            speed = frandmod(30) + 35;
            com->angle += speed * com->unk10;
            comAngle = com->angle;
            speed = 310.0f;
            x = speed * HuCos(comAngle) - speed * HuSin(comAngle);
            z = speed * HuSin(comAngle) + speed * HuCos(comAngle);
            com->targetPos.x = x;
            com->targetPos.y = 0.0f;
            com->targetPos.z = z;
            com->timer = 0;
        }
    }
}

void fn_1_5B20(MGPLAYER *player, HuVecF *pos, HuVecF *target, HuVecF *out)
{
    float startDist;
    float angle;
    float side;
    float adjust;
    float otherDist;
    float dist;
    BOOL hitF;
    MGPLAYER *self;
    MGPLAYER *other;
    s32 i;
    HuVecF otherPos;
    HuVecF diff;
    HuVecF start;

    adjust = 0.0f;
    hitF = FALSE;
    start = *pos;
    PSVECSubtract(target, pos, out);
    dist = PSVECMag(out);
    self = player;
    angle = HuAtan(out->z, out->x);
    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_0.player[i];
        if (self == other) {
            continue;
        }
        if (!lbl_1_bss_0.runner[i]) {
            continue;
        }
        if (lbl_1_bss_0.unk80[i]) {
            continue;
        }
        otherPos = other->actor->pos;
        otherPos.y = 0.0f;
        PSVECSubtract(target, &otherPos, &diff);
        otherDist = PSVECMag(&diff);
        if (dist < otherDist) {
            continue;
        }
        if (otherDist < 40.0f) {
            continue;
        }
        hitF = TRUE;
        PSVECSubtract(&start, &otherPos, &diff);
        startDist = PSVECMag(&diff);
        if (startDist < 140.0f) {
            side = (otherPos.x - target->x) * HuSin(angle) + (target->z - otherPos.z) * HuCos(angle);
            side /= 90.0f;
            if (side >= 0.0f) {
                adjust += 80.0f / (1.0f + side);
            } else {
                adjust -= 80.0f / (1.0f - side);
            }
        }
    }
    if (hitF) {
        angle += adjust;
        out->x = HuCos(angle);
        out->z = HuSin(angle);
    }
    startDist = PSVECMag(out);
    if (0.0f != startDist) {
        out->x /= startDist;
        out->y /= startDist;
        out->z /= startDist;
    }
}

s32 fn_1_5ED0(HuVecF *pos, HuVecF *dir)
{
    OMOBJ *obj;
    M633_SHOT *shot;
    float rotY;

    dir->y = 0.0f;
    rotY = HuAtan(dir->x, dir->z) - 90.0;
    obj = omAddObjEx(lbl_1_bss_0.objman, 10000, 1, 0, 0, fn_1_60F4);
    obj->grpNo = -1;
    obj->memberNo = 0;
    shot = &lbl_1_bss_0.shot[lbl_1_bss_0.unk108];
    shot->start = *pos;
    shot->pos = *pos;
    shot->dir = *dir;
    obj->work[0] = (u32)shot;
    obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_0.unk11A);
    Hu3DModelLayerSet(obj->mdlId[0], 6);
    omSetRot(obj, 0.0f, rotY, 0.0f);
    omSetTra(obj, pos->x, pos->y, pos->z);
    omSetSca(obj, 1.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 1.0f, 0.0f, 0.0f);
    shot->state = 0;
    lbl_1_bss_0.unk108++;
}

void fn_1_60F4(OMOBJ *obj)
{
    float scale;
    float dot;
    float dot2;
    float len;
    float width;
    float mag;
    float width2;
    float mag2;
    float range;
    float range2;
    M633_SHOT *shot;
    s32 i;
    HU3D_MODELID modelId;
    MGACTOR_COLMAP_POLY poly;
    HuVecF step;
    HuVecF next;
    HuVecF reflect;
    HuVecF nbt;
    HuVecF pos;
    HuVecF playerPos;
    HuVecF start;
    HuVecF cur;
    HuVecF line;
    HuVecF ofs;
    HuVecF near;
    HuVecF hitPos;
    HuVecF playerPos2;
    HuVecF start2;
    HuVecF cur2;
    HuVecF line2;
    HuVecF ofs2;
    HuVecF near2;
    HuVecF hitPos2;

    shot = (M633_SHOT *)obj->work[0];
    switch (shot->state) {
        case 0:
            step.x = 22.5f * shot->dir.x;
            step.y = 22.5f * shot->dir.y;
            step.z = 22.5f * shot->dir.z;
            next.x = shot->pos.x + step.x;
            next.y = shot->pos.y + step.y;
            next.z = shot->pos.z + step.z;
            if (MgActorColMapPolyGet(&shot->pos, &next, 1, &poly) == TRUE) {
                nbt = *(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt;
                if (!(poly.code & 0x80) && PSVECDotProduct(&shot->dir, &nbt) <= 0.0f) {
                    C_VECReflect(&shot->dir, &nbt, &step);
                    reflect.x = poly.pos.x + step.x;
                    reflect.y = poly.pos.y + step.y;
                    reflect.z = poly.pos.z + step.z;
                    fn_1_5ED0(&reflect, &step);
                    shot->state = 1;
                    shot->pos = poly.pos;
                    Hu3DModelAttrSet(lbl_1_bss_0.shotModel[shot->no], HU3D_ATTR_DISPOFF);
                    lbl_1_bss_0.unkAD4 = 1;
                    break;
                }
            }
            shot->pos = next;
            break;
        case 1:
            break;
    }
    if (shot->state == 0) {
        scale = 1.0f;
        if (lbl_1_bss_0.unk198 <= 0) {
            scale = (lbl_1_bss_0.unk198 + 6) / 6.0f;
            scale += 0.2f;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
        }
        pos = shot->pos;
        modelId = lbl_1_bss_0.shotModel[shot->no];
        Hu3DModelPosSet(modelId, pos.x, (70.0f + pos.y) - 70.0f * (1.0f - scale), pos.z);
        Hu3DModelScaleSet(modelId, scale, scale, scale);
        Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    }
    if (lbl_1_bss_0.unk198 <= 0) {
        if (lbl_1_bss_0.unk198 < -6) {
            lbl_1_bss_0.unk108--;
            if (lbl_1_bss_0.unk108 == 0 && lbl_1_bss_0.unkADC == 0) {
                fn_1_70A8(0);
            }
            Hu3DModelAttrSet(lbl_1_bss_0.shotModel[shot->no], HU3D_ATTR_DISPOFF);
            Hu3DModelKill(obj->mdlId[0]);
            obj->mdlId[0] = HU3D_MODELID_NONE;
            omDelObjEx(lbl_1_bss_0.objman, obj);
            return;
        }
        width = (lbl_1_bss_0.unk198 + 6) / 6.0f;
        PSVECSubtract(&shot->pos, &shot->start, &step);
        len = PSVECMag(&step);
        omSetSca(obj, len / 100.0f, width, width);
        Hu3DModelScaleSet(obj->mdlId[0], len / 100.0f, width, width);
        for (i = 0; i < 4; i++) {
            playerPos = lbl_1_bss_0.player[i]->actor->pos;
            start = shot->start;
            cur = shot->pos;
            if (lbl_1_bss_0.runner[i]) {
                range = 90.0f * width;
                playerPos.y = start.y = cur.y = 0.0f;
                PSVECSubtract(&cur, &start, &line);
                PSVECSubtract(&playerPos, &start, &ofs);
                dot = PSVECDotProduct(&line, &ofs);
                mag = PSVECMag(&line);
                if (dot >= 0.0f && dot <= mag * mag) {
                    PSVECNormalize(&line, &line);
                    dot = PSVECDotProduct(&ofs, &line);
                    near.x = start.x + dot * line.x;
                    near.y = start.y + dot * line.y;
                    near.z = start.z + dot * line.z;
                    PSVECSubtract(&near, &playerPos, &near);
                    mag = PSVECMag(&near);
                    if (mag < range && !lbl_1_bss_0.unk80[i]) {
                        OSReport("hit!!!!!!!!(%f)\n", mag);
                        MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
                        MgPlayerDespawn(lbl_1_bss_0.player[i]);
                        lbl_1_bss_0.unk80[i] = TRUE;
                        lbl_1_bss_0.unkE0--;
                        lbl_1_bss_0.playerObj[i]->objFunc = fn_1_34B0;
                        hitPos = lbl_1_bss_0.player[i]->actor->pos;
                        fn_1_24EC(1851, &hitPos);
                    }
                }
            }
        }
    } else if (lbl_1_bss_0.unk198 > 1) {
        width2 = 1.0f;
        PSVECSubtract(&shot->pos, &shot->start, &step);
        len = PSVECMag(&step);
        omSetSca(obj, len / 100.0f, width2, width2);
        Hu3DModelScaleSet(obj->mdlId[0], len / 100.0f, width2, width2);
        for (i = 0; i < 4; i++) {
            playerPos2 = lbl_1_bss_0.player[i]->actor->pos;
            start2 = shot->start;
            cur2 = shot->pos;
            if (lbl_1_bss_0.runner[i]) {
                range2 = 90.0f * width2;
                playerPos2.y = start2.y = cur2.y = 0.0f;
                PSVECSubtract(&cur2, &start2, &line2);
                PSVECSubtract(&playerPos2, &start2, &ofs2);
                dot2 = PSVECDotProduct(&line2, &ofs2);
                mag2 = PSVECMag(&line2);
                if (dot2 >= 0.0f && dot2 <= mag2 * mag2) {
                    PSVECNormalize(&line2, &line2);
                    dot2 = PSVECDotProduct(&ofs2, &line2);
                    near2.x = start2.x + dot2 * line2.x;
                    near2.y = start2.y + dot2 * line2.y;
                    near2.z = start2.z + dot2 * line2.z;
                    PSVECSubtract(&near2, &playerPos2, &near2);
                    mag2 = PSVECMag(&near2);
                    if (mag2 < range2 && !lbl_1_bss_0.unk80[i]) {
                        OSReport("hit!!!!!!!!(%f)\n", mag2);
                        MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
                        MgPlayerDespawn(lbl_1_bss_0.player[i]);
                        CharMotionShiftSet(lbl_1_bss_0.player[i]->charNo, lbl_1_bss_0.player[i]->omObj->mtnId[MGPLAYER_MOT_HIT_FRONT], 0.0f, 5.0f, HU3D_MOTATTR_NONE);
                        lbl_1_bss_0.unk80[i] = TRUE;
                        lbl_1_bss_0.unkE0--;
                        lbl_1_bss_0.playerObj[i]->objFunc = fn_1_34B0;
                        hitPos2 = lbl_1_bss_0.player[i]->actor->pos;
                        fn_1_24EC(1851, &hitPos2);
                    }
                }
            }
        }
    }
}

void fn_1_6DE8(void)
{
    float time;
    float maxTime;
    float time2;
    float maxTime2;
    s32 i;
    s32 endF;

    switch (lbl_1_bss_0.unk10C) {
        case 3:
            lbl_1_bss_0.unkA34 = 0.0f;
            break;
        case 2:
            lbl_1_bss_0.unkA34 = 90.0f;
            break;
        case 0:
            endF = FALSE;
            for (i = 0; i < 2; i++) {
                if (Hu3DMotionEndCheck(lbl_1_bss_0.unk180[i]) == TRUE) {
                    fn_1_70A8(2);
                    endF = TRUE;
                } else if (i == 0) {
                    maxTime = Hu3DMotionMotionMaxTimeGet(lbl_1_bss_0.unk180[i]);
                    time = Hu3DMotionTimeGet(lbl_1_bss_0.unk180[i]);
                    lbl_1_bss_0.unkA34 = 90.0f * time / maxTime;
                }
            }
            if (endF && lbl_1_bss_0.unkADC == 0) {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_0.runner[i] == 0) {
                        omVibrate(i, 20, 7, 3);
                        break;
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                if (Hu3DMotionEndCheck(lbl_1_bss_0.unk180[i]) == TRUE) {
                    fn_1_70A8(3);
                } else if (i == 0) {
                    maxTime2 = Hu3DMotionMotionMaxTimeGet(lbl_1_bss_0.unk180[i]);
                    time2 = Hu3DMotionTimeGet(lbl_1_bss_0.unk180[i]);
                    lbl_1_bss_0.unkA34 = 90.0f * time2 / maxTime2;
                }
            }
            break;
    }
    if (lbl_1_bss_0.unkA34 > 90.0f) {
        lbl_1_bss_0.unkA34 = 90.0f;
    }
}

void fn_1_70A8(s32 mode)
{
    s16 no;
    s32 i;
    s32 loopF;
    HU3D_MOTIONID motId0;
    HU3D_MOTIONID motId1;
    HU3D_MOTIONID motId2;

    switch (mode) {
        case 3:
            loopF = TRUE;
            motId0 = lbl_1_bss_0.unk184[mode];
            motId1 = lbl_1_bss_0.unk18C[mode];
            motId2 = lbl_1_bss_0.stageObj->mtnId[0];
            no = 0;
            break;
        case 2:
            loopF = TRUE;
            motId0 = lbl_1_bss_0.unk184[mode];
            motId1 = lbl_1_bss_0.unk18C[mode];
            motId2 = lbl_1_bss_0.stageObj->mtnId[2];
            no = 2;
            break;
        case 0:
            loopF = FALSE;
            motId0 = lbl_1_bss_0.unk184[mode];
            motId1 = lbl_1_bss_0.unk18C[mode];
            motId2 = lbl_1_bss_0.stageObj->mtnId[1];
            no = 1;
            break;
        case 1:
            loopF = FALSE;
            motId0 = lbl_1_bss_0.unk184[mode];
            motId1 = lbl_1_bss_0.unk18C[mode];
            motId2 = lbl_1_bss_0.stageObj->mtnId[3];
            no = 3;
            break;
    }
    Hu3DMotionSet(lbl_1_bss_0.unk180[0], motId0);
    Hu3DMotionSet(lbl_1_bss_0.unk180[1], motId1);
    Hu3DMotionSet(lbl_1_bss_0.stageObj->mdlId[0], motId2);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk34[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(lbl_1_bss_0.unk34[no], HU3D_ATTR_DISPOFF);
    Hu3DMotionTimeSet(lbl_1_bss_0.unk34[no], 0.0f);
    if (loopF) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk180[0], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_0.unk180[1], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_0.stageObj->mdlId[0], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_0.unk34[no], HU3D_MOTATTR_LOOP);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_0.unk180[0], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_0.unk180[1], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_0.stageObj->mdlId[0], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_0.unk34[no], HU3D_MOTATTR_LOOP);
    }
    lbl_1_bss_0.unk10C = mode;
}

/* MSL's sqrtf with plain constants (0.5 and 3.0 sit in this unit's .rodata pool) */
static inline float M633Sqrtf(float x)
{
    const double _half = .5;
    const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

void fn_1_73D8(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF newUp;
    HuVecF camUp;
    HuVecF axis;
    float rotX;
    float rotY;
    float rotZ;

    lbl_1_bss_0.camTime = Hu3DMotionTimeGet(lbl_1_bss_0.camMotNo);
    Hu3DCameraPosGet(1, &pos, &up, &target);
    Center = target;
    dir.x = pos.x - target.x;
    dir.y = pos.y - target.y;
    dir.z = pos.z - target.z;
    CRot.x = HuAtan(-dir.y, M633Sqrtf((dir.x * dir.x) + (dir.z * dir.z)));
    CRot.y = HuAtan(dir.x, dir.z);
    CRot.z = 0.0f;
    CZoom = M633Sqrtf((dir.z * dir.z) + ((dir.x * dir.x) + (dir.y * dir.y)));
    rotX = CRot.x;
    rotY = CRot.y;
    rotZ = CRot.z;
    camPos.x = Center.x + (CZoom * (HuSin(rotY) * HuCos(rotX)));
    camPos.y = Center.y + (CZoom * -HuSin(rotX));
    camPos.z = Center.z + (CZoom * (HuCos(rotY) * HuCos(rotX)));
    camTarget.x = Center.x;
    camTarget.y = Center.y;
    camTarget.z = Center.z;
    camUp.x = HuSin(rotY) * HuSin(rotX);
    camUp.y = HuCos(rotX);
    camUp.z = HuCos(rotY) * HuSin(rotX);
    PSVECSubtract(&camPos, &camTarget, &axis);
    PSVECNormalize(&axis, &axis);
    newUp.x = (camUp.x * ((axis.x * axis.x) + ((1.0f - (axis.x * axis.x)) * HuCos(rotZ))))
        + (camUp.y * (((axis.x * axis.y) * (1.0 - HuCos(rotZ))) - (axis.z * HuSin(rotZ))))
        + (camUp.z * (((axis.x * axis.z) * (1.0 - HuCos(rotZ))) + (axis.y * HuSin(rotZ))));
    newUp.y = (camUp.y * ((axis.y * axis.y) + ((1.0f - (axis.y * axis.y)) * HuCos(rotZ))))
        + (camUp.x * (((axis.x * axis.y) * (1.0 - HuCos(rotZ))) + (axis.z * HuSin(rotZ))))
        + (camUp.z * (((axis.y * axis.z) * (1.0 - HuCos(rotZ))) - (axis.x * HuSin(rotZ))));
    newUp.z = (camUp.z * ((axis.z * axis.z) + ((1.0f - (axis.z * axis.z)) * HuCos(rotZ))))
        + ((camUp.x * (((axis.x * axis.z) * (1.0 - HuCos(rotZ))) - (axis.y * HuSin(rotZ))))
        + (camUp.y * (((axis.y * axis.z) * (1.0 - HuCos(rotZ))) + (axis.x * HuSin(rotZ)))));
    PSVECNormalize(&newUp, &newUp);
    Hu3DCameraPosSet(1, camPos.x, camPos.y, camPos.z, newUp.x, newUp.y, newUp.z, camTarget.x, camTarget.y, camTarget.z);
}

void fn_1_7E70(s32 camNo)
{
    HU3D_MOTIONID motId = lbl_1_bss_0.camMot[camNo];
    HU3D_MODELID mdlId = lbl_1_bss_0.camId[camNo];

    Hu3DCameraMotionStart(mdlId, HU3D_CAM0);
    lbl_1_bss_0.camTime = 0.0f;
    lbl_1_bss_0.camSpeed = Hu3DMotionMaxTimeGet(mdlId);
    if (lbl_1_bss_0.camMotNo != -1) {
        Hu3DCameraMotionOff(lbl_1_bss_0.camMotNo);
    }
    lbl_1_bss_0.camMotNo = mdlId;
    Hu3DCameraMotionOn(mdlId, HU3D_CAM0);
}

s32 fn_1_7F40(void)
{
    return Hu3DMotionEndCheck(lbl_1_bss_0.camMotNo);
}
/* @@END@@ */
