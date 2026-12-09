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
void fn_1_3FFC(s32 playerNo) { }
void fn_1_5ED0(HuVecF *pos, HuVecF *dir) { }
void fn_1_6DE8(void) { }
void fn_1_70A8(s32 no) { }
void fn_1_7E70(s32 no) { }
s32 fn_1_7F40(void) { return 0; }
/* @@END@@ */
