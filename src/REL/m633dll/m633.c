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
            if (lbl_1_bss_0.com[i]) {
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_32C0;
            }
            else {
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_26B8;
            }
        }
    }
    else if (fn_1_7F40()) {
        for (i = 0; i < 4; i++) {
            if (!lbl_1_bss_0.com[i] && lbl_1_bss_0.playerObj[i]->work[1] == 4) {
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
            if (!lbl_1_bss_0.com[i]) {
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
            if (!lbl_1_bss_0.com[i]) {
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
            if (!lbl_1_bss_0.com[i]) {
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
                if (!lbl_1_bss_0.com[i]) {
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
                if (lbl_1_bss_0.com[i]) {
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
        lbl_1_bss_0.comWork[i].unk0 = -1;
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

void fn_1_1598(OMOBJ *obj) { }

void fn_1_24EC(s32 seNo, HuVecF *pos) { }

void fn_1_258C(void) { }

void fn_1_26B4(OMOBJ *obj) { }

void fn_1_26B8(OMOBJ *obj) { }

void fn_1_28A4(OMOBJ *obj) { }

void fn_1_32C0(OMOBJ *obj) { }

void fn_1_34A8(OMOBJ *obj) { }

void fn_1_34AC(OMOBJ *obj) { }

void fn_1_34B0(OMOBJ *obj) { }

void fn_1_36BC(OMOBJ *obj) { }

void fn_1_3828(OMOBJ *obj) { }

void fn_1_382C(OMOBJ *obj) { }

void fn_1_3830(s32 playerNo) { }

void fn_1_38C0(s32 playerNo) { }

/* @@PART2@@ */
void fn_1_3FFC(s32 playerNo) { }
void fn_1_5ED0(HuVecF *pos, HuVecF *dir) { }
void fn_1_6DE8(void) { }
void fn_1_70A8(s32 no) { }
void fn_1_7E70(s32 no) { }
s32 fn_1_7F40(void) { return 0; }
/* @@END@@ */
