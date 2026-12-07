/* @@HEAD@@ */
#include "REL/m636dll/m636.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

M636_WORK lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_2D0,
    fn_1_2F4,
    fn_1_494,
    fn_1_5F0,
    fn_1_12E0,
    fn_1_151C,
    fn_1_1C74,
    fn_1_1F58,
    fn_1_1F78,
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

void fn_1_140(s32 seNo, HuVecF *pos)
{
    s32 pan;
    HuVecF pos2D;

    Hu3D3Dto2D(pos, 1, &pos2D);
    pan = pos2D.x;
    pan /= 5;
    if (pan < 32) {
        pan = 32;
    }
    else if (pan > 96) {
        pan = 96;
    }
    HuAudFXPanning(seNo, pan);
    OSReport("pan ... %d ( %f, %f, %f )\n", pan, pos2D.x, pos2D.y, pos2D.z);
}

void fn_1_1EC(void)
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

void fn_1_2D0(s16 mode, s16 frameNo)
{
    MgActorExec();
    MgSeqModeNext();
}

void fn_1_2F4(s16 mode, s16 frameNo)
{
    HU3D_MODELID modelId;

    if (frameNo == 0) {
        fn_1_3834(0, 0);
        modelId = lbl_1_bss_0.unk112[lbl_1_bss_0.pic];
        Hu3DMotionTimeSet(modelId, 0.0f);
        Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
        HuAudFXPlay(1867);
        fn_1_6398(0);
    }
    else {
        modelId = lbl_1_bss_0.unk112[lbl_1_bss_0.pic];
        if (Hu3DMotionEndCheck(modelId) == TRUE) {
            fn_1_6398(1);
            HuAudFXPlay(1868);
            MgSeqModeNext();
        }
    }
    fn_1_1EC();
}

void fn_1_494(s16 mode, s16 frameNo)
{
    s32 i;
    MGPLAYER *player;

    if (frameNo == 0) {
        lbl_1_bss_0.unk98 = 0;
        for (i = 0; i < 4; i++) {
            lbl_1_bss_0.unk9C[i] = 1;
            lbl_1_bss_0.unkBC[i] = -1;
        }
        lbl_1_bss_0.round = 0;
        lbl_1_bss_0.winCnt[0] = lbl_1_bss_0.winCnt[1] = 0;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_0.player[i];
            MgPlayerAttrSet(player, MGPLAYER_ATTR_COMSTK);
        }
        lbl_1_bss_0.mode = 0;
        lbl_1_bss_0.time = 0;
    }
    lbl_1_bss_0.streamNo = fn_1_A0(lbl_1_bss_0.streamNo, 83);
}

void fn_1_5F0(s16 mode, s16 frameNo)
{
    s32 i;
    s32 result;
    MGPLAYER *player;
    MGPLAYER *player2;
    MGPLAYER *player3;
    MGPLAYER *player4;
    MGPLAYER *player5;
    MGPLAYER *player6;
    s32 done0;
    s32 done1;
    s32 unused;

    if (frameNo == 0) {
        fn_1_6790(1);
    }
    if (lbl_1_bss_0.unk98 == 1) {
        for (i = 0; i < 4; i++) {
            if (GwPlayerConf[i].type != 0) {
                fn_1_3C98(i);
            }
        }
    }
    MgActorExec();
    fn_1_1EC();
    switch (lbl_1_bss_0.mode) {
        case 0:
            fn_1_3460(lbl_1_bss_0.pic, lbl_1_bss_0.order[lbl_1_bss_0.round]);
            fn_1_3834(lbl_1_bss_0.pic, lbl_1_bss_0.order[lbl_1_bss_0.round]);
            Hu3DMotionSet(lbl_1_bss_0.unk184, lbl_1_bss_0.unk186[1]);
            Hu3DModelAttrSet(lbl_1_bss_0.unk184, HU3D_MOTATTR_LOOP);
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_0.player[i];
                MgPlayerAttrSet(player, MGPLAYER_ATTR_COMSTK);
                lbl_1_bss_0.unk9C[i] = 1;
                lbl_1_bss_0.unkBC[i] = -1;
                lbl_1_bss_0.unkAC[i] = 0;
            }
            lbl_1_bss_0.unk98 = 0;
            lbl_1_bss_0.mode = 1;
            lbl_1_bss_0.time = 0;
            break;
        case 1:
            if (fn_1_35E0(lbl_1_bss_0.pic, lbl_1_bss_0.order[lbl_1_bss_0.round])) {
                for (i = 0; i < 4; i++) {
                    player2 = lbl_1_bss_0.player[i];
                    MgPlayerAttrReset(player2, MGPLAYER_ATTR_COMSTK);
                }
                lbl_1_bss_0.unk98 = 1;
                MgTimerParamSet(lbl_1_bss_0.timer, 1200, 0, 0);
                MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
                MgTimerRecordDispOn(lbl_1_bss_0.timer);
                lbl_1_bss_0.unk1D8 = 0;
                lbl_1_bss_0.mode = 2;
                lbl_1_bss_0.time = 0;
            }
            break;
        case 2:
            unused = 0;
            result = 0;
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_0.unk88[i] != 0) {
                    lbl_1_bss_0.unk88[i]--;
                }
            }
            if (lbl_1_bss_0.unk1D8 == 0 && fn_1_35E0(lbl_1_bss_0.pic, lbl_1_bss_0.order[lbl_1_bss_0.round])) {
                lbl_1_bss_0.unk1D8 = 1;
                Hu3DMotionSet(lbl_1_bss_0.unk184, lbl_1_bss_0.unk186[0]);
            }
            done0 = fn_1_3984(0);
            done1 = fn_1_3984(1);
            if (done0 && done1) {
                result = (frandmod(2) == 0) ? 1 : 2;
            }
            else if (done0) {
                result = 1;
            }
            else if (done1) {
                result = 2;
            }
            else if (MgTimerDoneCheck(lbl_1_bss_0.timer)) {
                result = 3;
            }
            if (result != 0) {
                switch (result) {
                    case 1:
                        lbl_1_bss_0.winCnt[0]++;
                        HuAudFXPlay(1870);
                        break;
                    case 2:
                        lbl_1_bss_0.winCnt[1]++;
                        HuAudFXPlay(1870);
                        break;
                }
                lbl_1_bss_0.result = result;
                (void)(result != 3);
                lbl_1_bss_0.round++;
                if (result != 3) {
                    MgTimerRecordDispOff(lbl_1_bss_0.timer);
                }
                if (lbl_1_bss_0.winCnt[0] == 2 || lbl_1_bss_0.winCnt[1] == 2 || lbl_1_bss_0.round == 5) {
                    for (i = 0; i < 4; i++) {
                        MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
                    }
                    lbl_1_bss_0.unk98 = 0;
                    if (lbl_1_bss_0.result == 1) {
                        Hu3DMotionSet(lbl_1_bss_0.unk184, lbl_1_bss_0.unk186[2]);
                        Hu3DMotionSet(lbl_1_bss_0.unk1DC, lbl_1_bss_0.unk1DE[1]);
                    }
                    else if (lbl_1_bss_0.result == 2) {
                        Hu3DMotionSet(lbl_1_bss_0.unk184, lbl_1_bss_0.unk186[3]);
                        Hu3DMotionSet(lbl_1_bss_0.unk1DC, lbl_1_bss_0.unk1DE[2]);
                    }
                    MgSeqModeNext();
                }
                else {
                    lbl_1_bss_0.mode = (result == 3) ? 5 : 3;
                    lbl_1_bss_0.time = 0;
                }
            }
            else {
                fn_1_3BA0();
            }
            break;
        case 3:
            if (lbl_1_bss_0.time == 0) {
                for (i = 0; i < 4; i++) {
                    player3 = lbl_1_bss_0.player[i];
                    MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
                }
                lbl_1_bss_0.unk98 = 0;
                if (lbl_1_bss_0.result == 1) {
                    Hu3DMotionSet(lbl_1_bss_0.unk184, lbl_1_bss_0.unk186[2]);
                    Hu3DMotionSet(lbl_1_bss_0.unk1DC, lbl_1_bss_0.unk1DE[1]);
                }
                else if (lbl_1_bss_0.result == 2) {
                    Hu3DMotionSet(lbl_1_bss_0.unk184, lbl_1_bss_0.unk186[3]);
                    Hu3DMotionSet(lbl_1_bss_0.unk1DC, lbl_1_bss_0.unk1DE[2]);
                }
                else {
                    Hu3DMotionSet(lbl_1_bss_0.unk184, lbl_1_bss_0.unk186[1]);
                }
                Hu3DModelAttrSet(lbl_1_bss_0.unk184, HU3D_MOTATTR_LOOP);
            }
            else {
                for (i = 0; i < 4; i++) {
                    player4 = lbl_1_bss_0.player[i];
                    if (player4->omObj->mtnId[0] != Hu3DMotionIDGet(player4->actor->mdlId)) {
                        break;
                    }
                }
                if (i == 4) {
                    for (i = 0; i < 4; i++) {
                        player5 = lbl_1_bss_0.player[i];
                        if (lbl_1_bss_0.grpNo[i] == 0) {
                            CharMotionShiftSet(lbl_1_bss_0.charNo[i], player5->omObj->mtnId[(lbl_1_bss_0.result == 1) ? 5 : 6], 0.0f, 0.8f, HU3D_MOTATTR_NONE);
                        }
                        else {
                            CharMotionShiftSet(lbl_1_bss_0.charNo[i], player5->omObj->mtnId[(lbl_1_bss_0.result == 2) ? 5 : 6], 0.0f, 0.8f, HU3D_MOTATTR_NONE);
                        }
                    }
                    OSReport("****************************************\n");
                    lbl_1_bss_0.mode = 4;
                    lbl_1_bss_0.time = 0;
                    break;
                }
            }
            lbl_1_bss_0.time++;
            break;
        case 4:
            if (lbl_1_bss_0.result != 3) {
                for (i = 0; i < 4; i++) {
                    if (!Hu3DMotionEndCheck(lbl_1_bss_0.player[i]->actor->mdlId)) {
                        break;
                    }
                }
                if (i == 4) {
                    OSReport("**** all charracter motion end.\n");
                    for (i = 0; i < 4; i++) {
                        player6 = lbl_1_bss_0.player[i];
                        CharMotionShiftSet(lbl_1_bss_0.charNo[i], player6->omObj->mtnId[0], 0.0f, 10.0f, HU3D_MOTATTR_NONE);
                    }
                    Hu3DMotionSet(lbl_1_bss_0.unk184, lbl_1_bss_0.unk186[0]);
                    Hu3DMotionSet(lbl_1_bss_0.unk1DC, lbl_1_bss_0.unk1DE[0]);
                    if (lbl_1_bss_0.result != 1) {
                        lbl_1_bss_0.result == 2;
                    }
                    lbl_1_bss_0.mode = 5;
                    lbl_1_bss_0.time = 0;
                }
            }
            else {
                lbl_1_bss_0.mode = 5;
                lbl_1_bss_0.time = 0;
            }
            break;
        case 5:
            if (lbl_1_bss_0.time == 0) {
                fn_1_364C(lbl_1_bss_0.pic, lbl_1_bss_0.order[lbl_1_bss_0.round - 1]);
            }
            else if (fn_1_37A8(lbl_1_bss_0.pic, lbl_1_bss_0.order[lbl_1_bss_0.round - 1])) {
                lbl_1_bss_0.mode = 0;
                lbl_1_bss_0.time = 0;
                break;
            }
            lbl_1_bss_0.time++;
            break;
        case 6:
            for (i = 0; i < 4; i++) {
                if (Hu3DMotionShiftIDGet(lbl_1_bss_0.player[i]->actor->mdlId) != HU3D_MOTIONID_NONE) {
                    break;
                }
            }
            if (i == 4) {
                Hu3DMotionSet(lbl_1_bss_0.unk1DC, lbl_1_bss_0.unk1DE[0]);
                lbl_1_bss_0.mode = 0;
                lbl_1_bss_0.time = 0;
            }
            break;
    }
    fn_1_67F4();
}

void fn_1_12E0(s16 mode, s16 frameNo)
{
    MgActorExec();
    fn_1_1EC();
    if (frameNo == 0) {
        fn_1_364C(lbl_1_bss_0.pic, lbl_1_bss_0.order[lbl_1_bss_0.round - 1]);
        Hu3DMotionSet(lbl_1_bss_0.unk184, lbl_1_bss_0.unk186[1]);
        Hu3DModelAttrSet(lbl_1_bss_0.unk184, HU3D_MOTATTR_LOOP);
        Hu3DMotionSet(lbl_1_bss_0.unk1E4, lbl_1_bss_0.unk1E6[1]);
        Hu3DModelAttrReset(lbl_1_bss_0.unk1E4, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_0.unk17E[lbl_1_bss_0.pic], HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(lbl_1_bss_0.unk17E[lbl_1_bss_0.pic], 0.0f);
        (void)(lbl_1_bss_0.result != 3);
        HuAudFXPlay(1871);
        fn_1_104(lbl_1_bss_0.streamNo);
    }
}

void fn_1_151C(s16 mode, s16 frameNo)
{
    s16 winner[4] = { -1, -1, -1, -1 };
    s32 draw = 0;
    s32 i;
    s32 j;
    s32 num;
    HU3D_MODELID modelId;
    s32 grpNo;
    MGPLAYER *player;
    HuVecF *target;
    float dist;
    HuVecF pos;
    HuVecF dir;

    MgActorExec();
    fn_1_1EC();
    if (frameNo == 0) {
        if (lbl_1_bss_0.winCnt[0] == 2 && lbl_1_bss_0.winCnt[1] == 2) {
            for (i = 0; i < 4; i++) {
                winner[i] = lbl_1_bss_0.charNo[i];
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[i].mgCoinBonus = 10;
                }
            }
        }
        else if (lbl_1_bss_0.winCnt[0] == 2 && lbl_1_bss_0.winCnt[1] != 2) {
            for (j = 0, i = 0; i < 4; i++) {
                if (lbl_1_bss_0.grpNo[i] == 0) {
                    winner[j++] = lbl_1_bss_0.charNo[i];
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[i].mgCoinBonus = 10;
                    }
                }
            }
        }
        else if (lbl_1_bss_0.winCnt[0] != 2 && lbl_1_bss_0.winCnt[1] == 2) {
            for (j = 0, i = 0; i < 4; i++) {
                if (lbl_1_bss_0.grpNo[i] == 1) {
                    winner[j++] = lbl_1_bss_0.charNo[i];
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[i].mgCoinBonus = 10;
                    }
                }
            }
        }
        else {
            draw = 1;
        }
        if (draw) {
            MgSeqDrawSet();
            lbl_1_bss_0.result = 3;
        }
        else {
            MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        }
    }
    if (fn_1_37A8(lbl_1_bss_0.pic, lbl_1_bss_0.order[lbl_1_bss_0.round - 1])) {
        modelId = lbl_1_bss_0.unk118[lbl_1_bss_0.pic];
        Hu3DMotionTimeSet(modelId, 0.0f);
        Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(modelId, HU3D_MOTATTR_LOOP);
    }
    for (i = 0; i < 4; i++) {
        MgPlayerAttrReset(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
        MgActorColAttrSet(lbl_1_bss_0.player[i]->actor, 0x100000C);
    }
    num = 0;
    do {
        s32 cnt[2] = { 0, 0 };
        HuVecF targetPos[4] = {
            { -650.0f, 0.0f, 0.0f },
            { -250.0f, 0.0f, 0.0f },
            { 250.0f, 0.0f, 0.0f },
            { 650.0f, 0.0f, 0.0f },
        };

        num = 0;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_0.player[i];
            pos = player->actor->pos;
            grpNo = lbl_1_bss_0.grpNo[i];
            target = &targetPos[grpNo * 2 + cnt[grpNo]];
            MgActorColAttrSet(lbl_1_bss_0.player[i]->actor, 0x100000C);
            pos.y = 0.0f;
            VECSubtract(&pos, target, &dir);
            dist = VECMag(&dir);
            if (dist >= 10.0f) {
                fn_1_5F54(i, &pos, target, &dir, 0);
                MgPlayerPadSet(player, 56.0f * dir.x, 56.0f * dir.z, 0, 0);
            }
            else {
                MgPlayerPadSet(player, 0, 0, 0, 0);
                MgPlayerAttrSet(player, MGPLAYER_ATTR_COMSTK);
                MgActorRotYSet(player->actor, 0.0f);
                num++;
            }
            cnt[grpNo]++;
        }
        MgActorExec();
        fn_1_1EC();
        HuPrcVSleep();
    } while (num != 4);
    for (i = 0; i < 120; i++) {
        HuPrcVSleep();
        MgActorExec();
    }
    MgSeqModeNext();
}

void fn_1_1C74(s16 mode, s16 frameNo)
{
    s32 i;
    MGPLAYER *player;
    MGPLAYER *player2;
    MGPLAYER *player3;

    MgActorExec();
    if (frameNo == 0) {
        Hu3DMotionSet(lbl_1_bss_0.unk1DC, lbl_1_bss_0.unk1DE[0]);
        if (lbl_1_bss_0.result == 1) {
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_0.player[i];
                if (lbl_1_bss_0.grpNo[i] == 0) {
                    CharMotionShiftSet(lbl_1_bss_0.charNo[i], player->omObj->mtnId[5], 0.0f, 0.8f, HU3D_MOTATTR_NONE);
                }
                else {
                    CharMotionShiftSet(lbl_1_bss_0.charNo[i], player->omObj->mtnId[6], 0.0f, 0.8f, HU3D_MOTATTR_NONE);
                }
            }
        }
        else if (lbl_1_bss_0.result == 2) {
            for (i = 0; i < 4; i++) {
                player2 = lbl_1_bss_0.player[i];
                if (lbl_1_bss_0.grpNo[i] == 0) {
                    CharMotionShiftSet(lbl_1_bss_0.charNo[i], player2->omObj->mtnId[6], 0.0f, 0.8f, HU3D_MOTATTR_NONE);
                    OSReport("### lose ... %d\n", i);
                }
                else {
                    CharMotionShiftSet(lbl_1_bss_0.charNo[i], player2->omObj->mtnId[5], 0.0f, 0.8f, HU3D_MOTATTR_NONE);
                    OSReport("### win ... %d\n", i);
                }
            }
        }
        else {
            for (i = 0; i < 4; i++) {
                player3 = lbl_1_bss_0.player[i];
                CharMotionShiftSet(lbl_1_bss_0.charNo[i], player3->omObj->mtnId[6], 0.0f, 0.8f, HU3D_MOTATTR_NONE);
                OSReport("### timeover ... ", i);
            }
        }
    }
}

void fn_1_1F58(s16 mode, s16 frameNo)
{
    MgActorExec();
}

void fn_1_1F78(s16 mode, s16 frameNo)
{
    MgActorExec();
}

void ObjectSetup(void)
{
    HU3D_LIGHTID lightId;

    lbl_1_bss_0.objman = MgActorObjectSetup();
    CRot.x = -35.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 700.0f;
    Center.z = 400.0f;
    CZoom = 1000.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    lbl_1_bss_0.camObj = omAddObjEx(lbl_1_bss_0.objman, 32730, 0, 0, -1, fn_1_6360);
    lbl_1_bss_0.camModel = HU3D_MODELID_NONE;
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    lbl_1_bss_0.timer = MgTimerCreate(0);
    omAddObjEx(lbl_1_bss_0.objman, 10, 10, 0, -1, fn_1_21E4);
    MgSeqCreate(&lbl_1_data_0);
}

unsigned int lbl_1_data_E0[11] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mariomot, 0x08),
    DATANUM(DATA_mariomot, 0x0A),
    DATANUM(DATA_mariomot, 0x09),
    0,
};

void fn_1_21E4(OMOBJ *obj)
{
    s32 i;
    s32 k;
    s32 j;
    s32 l;
    s32 grpNo;
    HU3D_MODELID colModel;
    HU3D_MODELID linkModel;
    HU3D_LIGHTID lightId;
    float posX;
    float posY;
    float posZ;
    MGACTOR_PARAM param;

    for (i = 0; i < 2; i++) {
        lbl_1_bss_0.camMot[i] = Hu3DMotionCreateData(lbl_1_data_280[i]);
    }
    {
        HuVecF lightPos = { 0.0f, 500.0f, 0.0f };
        HuVecF lightDir = { 0.0f, -1.0f, -1.0f };
        GXColor lightColor = { 255, 255, 255, 255 };
        HuVecF shadowPos;
        HuVecF shadowUp;
        HuVecF shadowTarget;

        lightId = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
        Hu3DGLightInfinitytSet(lightId);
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
    }
    fn_1_6478();
    fn_1_6790(1);
    lbl_1_bss_0.unk184 = Hu3DModelCreateData(DATANUM(DATA_m636, 0x22));
    lbl_1_bss_0.unk186[0] = Hu3DJointMotionData(lbl_1_bss_0.unk184, DATANUM(DATA_m636, 0x23));
    lbl_1_bss_0.unk186[1] = Hu3DJointMotionData(lbl_1_bss_0.unk184, DATANUM(DATA_m636, 0x24));
    lbl_1_bss_0.unk186[2] = Hu3DJointMotionData(lbl_1_bss_0.unk184, DATANUM(DATA_m636, 0x25));
    lbl_1_bss_0.unk186[3] = Hu3DJointMotionData(lbl_1_bss_0.unk184, DATANUM(DATA_m636, 0x26));
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m636, 0x00));
    obj->mdlId[1] = colModel = Hu3DModelCreateData(DATANUM(DATA_m636, 0x01));
    Hu3DModelAttrSet(obj->mdlId[1], HU3D_ATTR_DISPOFF);
    lbl_1_bss_0.unk1DC = Hu3DModelCreateData(DATANUM(DATA_m636, 0x15));
    for (i = 0; i < 3; i++) {
        lbl_1_bss_0.unk1DE[i] = Hu3DJointMotionData(lbl_1_bss_0.unk1DC, lbl_1_data_36C[i]);
    }
    Hu3DMotionSet(lbl_1_bss_0.unk1DC, lbl_1_bss_0.unk1DE[0]);
    Hu3DModelAttrSet(lbl_1_bss_0.unk1DC, HU3D_MOTATTR_LOOP);
    lbl_1_bss_0.unk10E = Hu3DModelCreateData(DATANUM(DATA_m636, 0x03));
    {
        u32 dataNum[16] = {
            DATANUM(DATA_m636, 0x05),
            DATANUM(DATA_m636, 0x06),
            DATANUM(DATA_m636, 0x07),
            DATANUM(DATA_m636, 0x08),
            DATANUM(DATA_m636, 0x09),
            DATANUM(DATA_m636, 0x0A),
            DATANUM(DATA_m636, 0x0B),
            DATANUM(DATA_m636, 0x0C),
            DATANUM(DATA_m636, 0x0D),
            DATANUM(DATA_m636, 0x0E),
            DATANUM(DATA_m636, 0x0F),
            DATANUM(DATA_m636, 0x10),
            DATANUM(DATA_m636, 0x11),
            DATANUM(DATA_m636, 0x12),
            DATANUM(DATA_m636, 0x13),
            DATANUM(DATA_m636, 0x14),
        };

        for (i = 0; i < 16; i++) {
            lbl_1_bss_0.unk242[i] = Hu3DModelCreateData(dataNum[i]);
            Hu3DModelAttrSet(lbl_1_bss_0.unk242[i], HU3D_ATTR_DISPOFF);
        }
    }
    lbl_1_bss_0.unk1E4 = Hu3DModelCreateData(DATANUM(DATA_m636, 0x27));
    lbl_1_bss_0.unk1E6[0] = Hu3DJointMotionData(lbl_1_bss_0.unk1E4, DATANUM(DATA_m636, 0x28));
    lbl_1_bss_0.unk1E6[1] = Hu3DJointMotionData(lbl_1_bss_0.unk1E4, DATANUM(DATA_m636, 0x29));
    Hu3DModelAttrSet(lbl_1_bss_0.unk1E4, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(lbl_1_bss_0.unk1E4, lbl_1_bss_0.unk1E6[0]);
    lbl_1_bss_0.unk278 = Hu3DModelCreateData(DATANUM(DATA_m636, 0x37));
    lbl_1_bss_0.unk27A = Hu3DJointMotionData(lbl_1_bss_0.unk278, DATANUM(DATA_m636, 0x38));
    lbl_1_bss_0.panelModel = Hu3DModelCreateData(DATANUM(DATA_m636, 0x32));
    lbl_1_bss_0.panelMot[0] = Hu3DJointMotionData(lbl_1_bss_0.panelModel, DATANUM(DATA_m636, 0x33));
    lbl_1_bss_0.panelMot[1] = Hu3DJointMotionData(lbl_1_bss_0.panelModel, DATANUM(DATA_m636, 0x34));
    lbl_1_bss_0.panelMot[2] = Hu3DJointMotionData(lbl_1_bss_0.panelModel, DATANUM(DATA_m636, 0x35));
    lbl_1_bss_0.panelMot[3] = Hu3DJointMotionData(lbl_1_bss_0.panelModel, DATANUM(DATA_m636, 0x36));
    Hu3DModelShadowMapObjSet(lbl_1_bss_0.panelModel, "636dot-StagePCPanel");
    posY = 0.0f;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            posX = -850.0f;
            posY = 0.02f;
            posZ = -400.0f;
        }
        else {
            posX = 50.0f;
            posY = 0.02f;
            posZ = -400.0f;
        }
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 4; k++) {
                linkModel = Hu3DModelLink(lbl_1_bss_0.panelModel);
                Hu3DModelPosSet(linkModel, posX + k * 200, posY, posZ + j * 200);
                lbl_1_bss_0.panelLink[i][k + j * 4] = linkModel;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_0.unk112[i] = Hu3DModelCreateData(lbl_1_data_288[i]);
        lbl_1_bss_0.unk118[i] = Hu3DModelCreateData(lbl_1_data_294[i]);
        lbl_1_bss_0.unk17E[i] = Hu3DModelCreateData(lbl_1_data_2A0[i]);
        Hu3DModelAttrSet(lbl_1_bss_0.unk112[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_0.unk118[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_0.unk17E[i], HU3D_ATTR_DISPOFF);
        for (l = 0; l < 16; l++) {
            lbl_1_bss_0.unk11E[i][l] = Hu3DModelCreateData(lbl_1_data_2AC[i][l]);
            Hu3DModelAttrSet(lbl_1_bss_0.unk11E[i][l], HU3D_ATTR_DISPOFF);
        }
    }
    MgActorColMapInit(&colModel, 1, 5);
    {
        s32 cnt[2] = { 0, 0 };

        param.height = 150.0f;
        param.radius = 50.0f;
        param.param = 0;
        param.type = 0;
        param.attr = 0;
        param.narrowHook = NULL;
        param.correctHook = fn_1_2F10;
        for (i = 0; i < 4; i++) {
            param.correctHookParam = i;
            lbl_1_bss_0.charNo[i] = GwPlayerConf[i].charNo;
            lbl_1_bss_0.padNo[i] = GwPlayerConf[i].padNo;
            grpNo = GwPlayerConf[i].grpNo;
            lbl_1_bss_0.grpNo[i] = grpNo;
            OSReport("player %d -> pad %d, group %d\n", i, lbl_1_bss_0.padNo[i], lbl_1_bss_0.grpNo[i]);
            lbl_1_bss_0.player[i] = MgPlayerCreate(i, &param, 8, 1, -13, lbl_1_data_E0);
            MgPlayerVibrateCreate(lbl_1_bss_0.player[i]);
            param.param++;
            lbl_1_bss_0.player[i]->actor->pos.x = lbl_1_data_240[grpNo * 2 + cnt[grpNo]].x;
            lbl_1_bss_0.player[i]->actor->pos.y = lbl_1_data_240[grpNo * 2 + cnt[grpNo]].y;
            lbl_1_bss_0.player[i]->actor->pos.z = lbl_1_data_240[grpNo * 2 + cnt[grpNo]].z;
            cnt[grpNo]++;
            /* retail passes the player, not its actor */
            MgActorRotYSet((MGACTOR *)lbl_1_bss_0.player[i], 90.0f);
            Hu3DModelShadowSet(lbl_1_bss_0.player[i]->actor->mdlId);
            MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
        }
    }
    fn_1_31BC();
    lbl_1_bss_0.timer = MgTimerCreate(0);
    Hu3DZClearLayerSet(8);
    fn_1_6790(0);
    lbl_1_bss_0.streamNo = -1;
    obj->objFunc = NULL;
}

void fn_1_2F10(MGACTOR *actor, int param)
{
    s32 playerNo;
    s32 grpNo;
    MGPLAYER *player;
    s32 ofsX;
    s32 ofsZ;
    s32 x;
    s32 z;
    HuVecF pos;

    playerNo = param;
    grpNo = lbl_1_bss_0.grpNo[playerNo];
    player = lbl_1_bss_0.player[playerNo];
    if (MgPlayerVibAttrCheck(player, 0x200) && (actor->colGroundAttr & 1)) {
        MgActorPosGet(actor, &pos);
        lbl_1_bss_0.unk88[playerNo] = 90;
        ofsX = lbl_1_data_270[grpNo][0];
        ofsZ = lbl_1_data_270[grpNo][1];
        x = (pos.x + ofsX) / 200.0f;
        z = (pos.z + ofsZ) / 200.0f;
        if (fn_1_3AE0(grpNo, x, z) == 1) {
            return;
        }
        if (fn_1_3984(0) || fn_1_3984(1) || MgTimerDoneCheck(lbl_1_bss_0.timer)) {
            return;
        }
        if (lbl_1_bss_0.panel[grpNo][x + z * 4] == 1) {
            lbl_1_bss_0.panel[grpNo][x + z * 4] = 0;
            Hu3DMotionSet(lbl_1_bss_0.panelLink[grpNo][x + z * 4], lbl_1_bss_0.panelMot[3]);
        }
        else {
            lbl_1_bss_0.panel[grpNo][x + z * 4] = 1;
            Hu3DMotionSet(lbl_1_bss_0.panelLink[grpNo][x + z * 4], lbl_1_bss_0.panelMot[2]);
        }
    }
}

u8 lbl_1_data_140[16] ATTRIBUTE_ALIGN(4) = { 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0 };

void fn_1_31BC(void)
{
    s32 i;
    s32 piece;
    HU3D_MODELID modelId;
    s32 j;
    s32 corner;
    s32 prevCorner;

    lbl_1_bss_0.hookModel = Hu3DHookFuncCreate(fn_1_3C94);
    Hu3DModelLayerSet(lbl_1_bss_0.hookModel, 0);
    for (i = 0; i < 16; i++) {
        lbl_1_bss_0.panel[0][i] = lbl_1_data_140[i];
        lbl_1_bss_0.panel[1][i] = lbl_1_data_140[i];
        modelId = lbl_1_bss_0.panelLink[0][i];
        if (lbl_1_bss_0.panel[0][i] == 0) {
            Hu3DMotionSet(modelId, lbl_1_bss_0.panelMot[0]);
        }
        else {
            Hu3DMotionSet(modelId, lbl_1_bss_0.panelMot[1]);
        }
        modelId = lbl_1_bss_0.panelLink[1][i];
        if (lbl_1_bss_0.panel[1][i] == 0) {
            Hu3DMotionSet(modelId, lbl_1_bss_0.panelMot[0]);
        }
        else {
            Hu3DMotionSet(modelId, lbl_1_bss_0.panelMot[1]);
        }
    }
    lbl_1_bss_0.pic = frand() % 3;
    prevCorner = 0;
    corner = 0;
    for (i = 0; i < 5; i++) {
        while (TRUE) {
            piece = frand() & 15;
            for (j = 0; j < i; j++) {
                if (lbl_1_bss_0.order[j] == piece) {
                    break;
                }
            }
            if (j != i) {
                continue;
            }
            if (piece == 0 || piece == 3 || piece == 12 || piece == 15) {
                corner = 1;
            }
            else {
                corner = 0;
            }
            if (lbl_1_bss_0.pic == 2 && (piece == 0 || piece == 3)) {
                if (piece == 0) {
                    OSReport("\x8D\xB6\x8F\xE3\x8F\x6F\x82\xBD\x82\xCC\x82\xC5\x83\x58\x83\x4C\x83\x62\x83\x76\n");
                }
                if (piece == 3) {
                    OSReport("\x89\x45\x8F\xE3\x8F\x6F\x82\xBD\x82\xCC\x82\xC5\x83\x58\x83\x4C\x83\x62\x83\x76\n");
                }
                continue;
            }
            if (corner && prevCorner) {
                continue;
            }
            break;
        }
        prevCorner = corner;
        lbl_1_bss_0.order[i] = piece;
        OSReport("piece %d ... %d\n", i, piece);
    }
}

/* @@PART2@@ */
/* part 2 locals: not in m636.h */
s32 fn_1_39FC(s32 grpNo);
s32 fn_1_3A84(s32 grpNo, s32 no);
void fn_1_40E0(s32 playerNo);
void fn_1_48FC(s32 playerNo);
void fn_1_50A8(s32 playerNo);
void fn_1_582C(s32 playerNo);

s32 fn_1_3D28(s32 playerNo);
s32 fn_1_3D80(s32 playerNo);
s32 fn_1_3E30(s32 playerNo);
s32 fn_1_644C(void);

void fn_1_3460(s32 pic, s32 piece)
{
    HU3D_MODELID modelId;
    s32 i;

    modelId = lbl_1_bss_0.unk11E[pic][piece];
    Hu3DModelAttrSet(lbl_1_bss_0.unk112[pic], HU3D_ATTR_DISPOFF);
    for (i = 0; i < 16; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk11E[pic][i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    Hu3DMotionTimeSet(modelId, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_0.unk10E, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 16; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk242[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DMotionTimeSet(lbl_1_bss_0.unk242[piece], 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_0.unk242[piece], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_0.unk242[piece], HU3D_MOTATTR_REV);
    HuAudFXPlay(1869);
}

s32 fn_1_35E0(s32 pic, s32 piece)
{
    HU3D_MODELID modelId;

    modelId = lbl_1_bss_0.unk11E[pic][piece];
    if (Hu3DMotionEndCheck(modelId) == TRUE) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_364C(s32 pic, s32 piece)
{
    s32 i;
    HU3D_MODELID modelId;
    float maxTime;

    modelId = lbl_1_bss_0.unk11E[pic][piece];
    maxTime = Hu3DMotionMotionMaxTimeGet(Hu3DMotionIDGet(modelId));
    for (i = 0; i < 16; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk11E[pic][i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_REV);
    Hu3DMotionTimeSet(modelId, maxTime);
    for (i = 0; i < 16; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk242[i], HU3D_ATTR_DISPOFF);
    }
    modelId = lbl_1_bss_0.unk242[piece];
    maxTime = Hu3DMotionMotionMaxTimeGet(Hu3DMotionIDGet(modelId));
    Hu3DMotionTimeSet(modelId, maxTime);
    Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_REV);
    HuAudFXPlay(1869);
}

s32 fn_1_37A8(s32 pic, s32 piece)
{
    HU3D_MODELID modelId;

    modelId = lbl_1_bss_0.unk11E[pic][piece];
    if (Hu3DMotionEndCheck(modelId) == TRUE || Hu3DMotionTimeGet(modelId) <= 0.0f) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_3834(s32 pic, s32 piece)
{
    u8 (*picP)[16];
    s32 x;
    s32 y;
    u8 *src;
    s32 i;

    x = (piece % 4) * 4;
    y = (piece / 4) * 4;
    picP = lbl_1_data_378[pic];
    src = &picP[y][x];
    OSReport("***********\n");
    OSReport("pic:%d, pat:%d (%d, %d)\n", pic, piece, x, y);
    for (i = 0; i < 4; i++) {
        memcpy(&lbl_1_bss_0.unk232[i * 4], src, 4);
        src += 16;
    }
    for (i = 0; i < 4; i++) {
        OSReport("%02X %02X %02X %02X\n", lbl_1_bss_0.unk232[i * 4], lbl_1_bss_0.unk232[i * 4 + 1], lbl_1_bss_0.unk232[i * 4 + 2], lbl_1_bss_0.unk232[i * 4 + 3]);
    }
}

s32 fn_1_3984(s32 grpNo)
{
    u8 *board;
    u8 *answer;

    board = lbl_1_bss_0.panel[grpNo];
    answer = lbl_1_bss_0.unk232;
    if (memcmp(board, answer, 16) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma auto_inline off
s32 fn_1_39FC(s32 grpNo)
{
    u8 *board;
    u8 *answer;
    s32 i;
    s32 num;

    board = lbl_1_bss_0.panel[grpNo];
    answer = lbl_1_bss_0.unk232;
    num = 0;
    for (i = 0; i < 16; i++) {
        if (*board != *answer) {
            num++;
        }
        board++;
        answer++;
    }
    return num;
}

s32 fn_1_3A84(s32 grpNo, s32 no)
{
    u8 *board;
    u8 *answer;

    board = lbl_1_bss_0.panel[grpNo];
    answer = lbl_1_bss_0.unk232;
    if (board[no] == answer[no]) {
        return TRUE;
    }
    return FALSE;
}
#pragma auto_inline reset

s32 fn_1_3AE0(s32 grpNo, s32 x, s32 z)
{
    HU3D_MODELID modelId;
    HU3D_MOTIONID motId;

    modelId = lbl_1_bss_0.panelLink[grpNo][x + z * 4];
    motId = Hu3DMotionIDGet(modelId);
    if (motId == lbl_1_bss_0.panelMot[2] || motId == lbl_1_bss_0.panelMot[3]) {
        OSReport("crossfading...\n");
        return TRUE;
    }
    return FALSE;
}

void fn_1_3BA0(void)
{
    HU3D_MODELID modelId;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 16; j++) {
            modelId = lbl_1_bss_0.panelLink[i][j];
            if (Hu3DMotionEndCheck(modelId) == TRUE) {
                if (lbl_1_bss_0.panelMot[2] == Hu3DMotionIDGet(modelId)) {
                    Hu3DMotionSet(modelId, lbl_1_bss_0.panelMot[1]);
                }
                else if (lbl_1_bss_0.panelMot[3] == Hu3DMotionIDGet(modelId)) {
                    Hu3DMotionSet(modelId, lbl_1_bss_0.panelMot[0]);
                }
            }
        }
    }
}

void fn_1_3C94(HU3D_MODEL *modelP, Mtx *mtx) { }

void fn_1_3C98(s32 playerNo)
{
    switch (GwPlayerConf[playerNo].comDif) {
        case 0:
            fn_1_40E0(playerNo);
            break;
        case 1:
            fn_1_48FC(playerNo);
            break;
        case 2:
            fn_1_50A8(playerNo);
            break;
        case 3:
            fn_1_582C(playerNo);
            break;
    }
}

s32 fn_1_3D28(s32 playerNo)
{
    s32 no;

    do {
        no = frandmod(16);
    } while (no == lbl_1_bss_0.unkBC[playerNo]);
    return no;
}

s32 fn_1_3D80(s32 playerNo)
{
    s32 grp;
    s32 i;
    s32 num;
    s32 list[16];

    grp = lbl_1_bss_0.grpNo[playerNo];
    num = 0;
    for (i = 0; i < 16; i++) {
        if (fn_1_3A84(grp, i) != TRUE) {
            list[num] = i;
            num++;
        }
    }
    if (num == 0) {
        return -1;
    }
    return list[frandmod(num)];
}

s32 fn_1_3E30(s32 playerNo)
{
    s32 i;
    s32 j;
    s32 grp;
    MGPLAYER *player;
    s32 no;
    float dist;
    float minDist;
    float ofsX;
    float ofsZ;
    HuVecF pos;
    HuVecF target;
    HuVecF diff;

    minDist = 99999.0f;
    player = lbl_1_bss_0.player[playerNo];
    grp = lbl_1_bss_0.grpNo[playerNo];
    pos = player->actor->pos;
    no = -1;
    ofsX = lbl_1_data_270[grp][0];
    ofsZ = lbl_1_data_270[grp][1];
    pos.x += ofsX;
    pos.y = 0.0f;
    pos.z += ofsZ;
    for (i = 0; i < 16; i++) {
        if (fn_1_3A84(grp, i) != FALSE) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (j != playerNo && lbl_1_bss_0.grpNo[j] == grp && lbl_1_bss_0.unkBC[playerNo] != -1 && lbl_1_bss_0.unkBC[j] == i
                && fn_1_39FC(grp) >= 2) {
                break;
            }
        }
        if (j == 4) {
            target.x = 100.0f + 200.0f * (i % 4);
            target.y = 0.0f;
            target.z = 100.0f + 200.0f * (i / 4);
            PSVECSubtract(&target, &pos, &diff);
            dist = PSVECMag(&diff);
            if (dist < minDist) {
                minDist = dist;
                no = i;
            }
        }
    }
    return no;
}

void fn_1_40E0(s32 playerNo)
{
    MGPLAYER *player;
    s32 stkX;
    s32 stkY;
    s32 btnDown;
    s32 btn;
    s32 no;
    s32 rand;
    s32 targetNo;
    float ofsX;
    float ofsZ;
    float dist;
    float mag;
    HuVecF pos;
    HuVecF target;
    HuVecF diff;
    HuVecF dir;

    player = lbl_1_bss_0.player[playerNo];
    pos = player->actor->pos;
    stkX = 0;
    stkY = 0;
    btnDown = 0;
    btn = 0;
    ofsX = lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][0];
    ofsZ = lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][1];
    pos.x += ofsX;
    pos.y = 0.0f;
    pos.z += ofsZ;
    switch (lbl_1_bss_0.unk9C[playerNo]) {
        case 1:
            rand = frandmod(100);
            if (rand < 5) {
                no = fn_1_3D80(playerNo);
            }
            else if (rand < 15) {
                lbl_1_bss_0.unk9C[playerNo] = 0;
                lbl_1_bss_0.unkAC[playerNo] = frandmod(120) + 60;
                break;
            }
            else {
                no = fn_1_3D28(playerNo);
            }
            lbl_1_bss_0.unkBC[playerNo] = no;
            lbl_1_bss_0.unk9C[playerNo] = 4;
            lbl_1_bss_0.unkAC[playerNo] = 0;
            break;
        case 4:
            targetNo = lbl_1_bss_0.unkBC[playerNo];
            target.x = 100.0f + 200.0f * (targetNo % 4);
            target.y = 0.0f;
            target.z = 100.0f + 200.0f * (targetNo / 4);
            PSVECSubtract(&target, &pos, &diff);
            dist = PSVECMag(&diff);
            if (dist < 100.0f) {
                if (frandmod(100) < 60 && fn_1_3A84(lbl_1_bss_0.grpNo[playerNo], lbl_1_bss_0.unkBC[playerNo]) == FALSE) {
                    btnDown = 0x100;
                    btn = 0x100;
                    lbl_1_bss_0.unk9C[playerNo] = 2;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                    OSReport("to jump\n");
                }
                else {
                    lbl_1_bss_0.unk9C[playerNo] = 1;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                }
            }
            else {
                PSVECSubtract(&target, &pos, &dir);
                mag = PSVECMag(&dir);
                if (0.0f != mag) {
                    dir.x /= mag;
                    dir.y /= mag;
                    dir.z /= mag;
                }
                pos.x += 56.0f * dir.x;
                pos.y += 56.0f * dir.y;
                pos.z += 56.0f * dir.z;
                fn_1_5F54(playerNo, &pos, &target, &diff, TRUE);
                stkX = 56.0f * diff.x;
                stkY = 56.0f * diff.z;
                lbl_1_bss_0.unkCC[playerNo] = diff;
            }
            if (lbl_1_bss_0.unkAC[playerNo] >= 120) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
                break;
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            if (lbl_1_bss_0.unkAC[playerNo] >= 180) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
            }
            break;
        case 0:
            lbl_1_bss_0.unkAC[playerNo]--;
            if (lbl_1_bss_0.unkAC[playerNo] <= 0) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
            }
            break;
        case 2:
            if (lbl_1_bss_0.unkAC[playerNo] < 15) {
                btn = 0x100;
            }
            else if (lbl_1_bss_0.unkAC[playerNo] >= 16) {
                if (lbl_1_bss_0.unkAC[playerNo] < 17) {
                    btnDown = 0x100;
                    btn = 0x100;
                }
                else {
                    lbl_1_bss_0.unk9C[playerNo] = 3;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                    OSReport("to hipdrop\n");
                    break;
                }
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            break;
        case 3:
            if (lbl_1_bss_0.unkAC[playerNo] >= 10) {
                btnDown = 0x100;
                lbl_1_bss_0.unk9C[playerNo] = 1;
                OSReport("to search\n");
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            break;
    }
    MgPlayerPadSet(player, stkX, stkY, btnDown, btn);
}

void fn_1_48FC(s32 playerNo)
{
    MGPLAYER *player;
    s32 stkX;
    s32 stkY;
    s32 btnDown;
    s32 btn;
    s32 no;
    s32 rand;
    s32 targetNo;
    float ofsX;
    float ofsZ;
    float dist;
    float mag;
    HuVecF pos;
    HuVecF target;
    HuVecF diff;
    HuVecF dir;

    player = lbl_1_bss_0.player[playerNo];
    pos = player->actor->pos;
    stkX = 0;
    stkY = 0;
    btnDown = 0;
    btn = 0;
    ofsX = lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][0];
    ofsZ = lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][1];
    pos.x += ofsX;
    pos.y = 0.0f;
    pos.z += ofsZ;
    switch (lbl_1_bss_0.unk9C[playerNo]) {
        case 1:
            rand = frandmod(100);
            if (rand < 5) {
                lbl_1_bss_0.unk9C[playerNo] = 0;
                lbl_1_bss_0.unkAC[playerNo] = frandmod(120) + 60;
                break;
            }
            else if (rand < 30) {
                no = fn_1_3E30(playerNo);
            }
            else {
                no = fn_1_3D28(playerNo);
            }
            lbl_1_bss_0.unkBC[playerNo] = no;
            lbl_1_bss_0.unk9C[playerNo] = 4;
            lbl_1_bss_0.unkAC[playerNo] = 0;
            break;
        case 4:
            targetNo = lbl_1_bss_0.unkBC[playerNo];
            target.x = 100.0f + 200.0f * (targetNo % 4);
            target.y = 0.0f;
            target.z = 100.0f + 200.0f * (targetNo / 4);
            PSVECSubtract(&target, &pos, &diff);
            dist = PSVECMag(&diff);
            if (dist < 80.0f) {
                if (frandmod(100) < 80 && fn_1_3A84(lbl_1_bss_0.grpNo[playerNo], lbl_1_bss_0.unkBC[playerNo]) == FALSE) {
                    btnDown = 0x100;
                    lbl_1_bss_0.unk9C[playerNo] = 2;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                    OSReport("to jump\n");
                }
                else {
                    lbl_1_bss_0.unk9C[playerNo] = 1;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                }
            }
            else {
                PSVECSubtract(&target, &pos, &dir);
                mag = PSVECMag(&dir);
                if (0.0f != mag) {
                    dir.x /= mag;
                    dir.y /= mag;
                    dir.z /= mag;
                }
                pos.x += 56.0f * dir.x;
                pos.y += 56.0f * dir.y;
                pos.z += 56.0f * dir.z;
                fn_1_5F54(playerNo, &pos, &target, &diff, TRUE);
                stkX = 56.0f * diff.x;
                stkY = 56.0f * diff.z;
                lbl_1_bss_0.unkCC[playerNo] = diff;
            }
            if (lbl_1_bss_0.unkAC[playerNo] >= 120) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
                break;
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            if (lbl_1_bss_0.unkAC[playerNo] >= 180) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
            }
            break;
        case 0:
            lbl_1_bss_0.unkAC[playerNo]--;
            if (lbl_1_bss_0.unkAC[playerNo] <= 0) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
            }
            break;
        case 2:
            if (lbl_1_bss_0.unkAC[playerNo] < 15) {
                btn = 0x100;
            }
            else if (lbl_1_bss_0.unkAC[playerNo] >= 16) {
                if (lbl_1_bss_0.unkAC[playerNo] < 17) {
                    btnDown = 0x100;
                    btn = 0x100;
                }
                else {
                    lbl_1_bss_0.unk9C[playerNo] = 3;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                    OSReport("to hipdrop\n");
                    break;
                }
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            break;
        case 3:
            if (lbl_1_bss_0.unkAC[playerNo] >= 10) {
                btnDown = 0x100;
                lbl_1_bss_0.unk9C[playerNo] = 1;
                OSReport("to search\n");
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            break;
    }
    MgPlayerPadSet(player, stkX, stkY, btnDown, btn);
}

void fn_1_50A8(s32 playerNo)
{
    MGPLAYER *player;
    s32 stkX;
    s32 stkY;
    s32 btnDown;
    s32 btn;
    s32 no;
    s32 targetNo;
    float ofsX;
    float ofsZ;
    float dist;
    float mag;
    HuVecF pos;
    HuVecF target;
    HuVecF diff;
    HuVecF dir;

    player = lbl_1_bss_0.player[playerNo];
    pos = player->actor->pos;
    stkX = 0;
    stkY = 0;
    btnDown = 0;
    btn = 0;
    ofsX = lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][0];
    ofsZ = lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][1];
    pos.x += ofsX;
    pos.y = 0.0f;
    pos.z += ofsZ;
    switch (lbl_1_bss_0.unk9C[playerNo]) {
        case 1:
            no = fn_1_3D80(playerNo);
            lbl_1_bss_0.unkBC[playerNo] = no;
            lbl_1_bss_0.unk9C[playerNo] = 4;
            lbl_1_bss_0.unkAC[playerNo] = 0;
            break;
        case 4:
            targetNo = lbl_1_bss_0.unkBC[playerNo];
            if (targetNo < 0) {
                break;
            }
            target.x = 100.0f + 200.0f * (targetNo % 4);
            target.y = 0.0f;
            target.z = 100.0f + 200.0f * (targetNo / 4);
            PSVECSubtract(&target, &pos, &diff);
            dist = PSVECMag(&diff);
            if (dist < 80.0f) {
                if (fn_1_3A84(lbl_1_bss_0.grpNo[playerNo], lbl_1_bss_0.unkBC[playerNo]) == FALSE) {
                    btnDown = 0x100;
                    lbl_1_bss_0.unk9C[playerNo] = 2;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                    OSReport("to jump\n");
                }
                else {
                    lbl_1_bss_0.unk9C[playerNo] = 1;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                }
            }
            else {
                PSVECSubtract(&target, &pos, &dir);
                mag = PSVECMag(&dir);
                if (0.0f != mag) {
                    dir.x /= mag;
                    dir.y /= mag;
                    dir.z /= mag;
                }
                pos.x += 56.0f * dir.x;
                pos.y += 56.0f * dir.y;
                pos.z += 56.0f * dir.z;
                fn_1_5F54(playerNo, &pos, &target, &diff, TRUE);
                stkX = 56.0f * diff.x;
                stkY = 56.0f * diff.z;
                lbl_1_bss_0.unkCC[playerNo] = diff;
            }
            if (lbl_1_bss_0.unkAC[playerNo] >= 120) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
                break;
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            if (lbl_1_bss_0.unkAC[playerNo] >= 180) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
            }
            break;
        case 0:
            lbl_1_bss_0.unkAC[playerNo]--;
            if (lbl_1_bss_0.unkAC[playerNo] <= 0) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
            }
            break;
        case 2:
            if (lbl_1_bss_0.unkAC[playerNo] < 15) {
                btn = 0x100;
            }
            else if (lbl_1_bss_0.unkAC[playerNo] >= 16) {
                if (lbl_1_bss_0.unkAC[playerNo] < 17) {
                    btnDown = 0x100;
                    btn = 0x100;
                }
                else {
                    lbl_1_bss_0.unk9C[playerNo] = 3;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                    OSReport("to hipdrop\n");
                    break;
                }
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            break;
        case 3:
            if (lbl_1_bss_0.unkAC[playerNo] >= 10) {
                btnDown = 0x100;
                lbl_1_bss_0.unk9C[playerNo] = 1;
                OSReport("to search\n");
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            break;
    }
    MgPlayerPadSet(player, stkX, stkY, btnDown, btn);
}

void fn_1_582C(s32 playerNo)
{
    MGPLAYER *player;
    s32 stkX;
    s32 stkY;
    s32 btnDown;
    s32 btn;
    s32 no;
    s32 targetNo;
    float dist;
    float mag;
    HuVecF pos;
    HuVecF diff;
    HuVecF target;
    HuVecF dir;

    player = lbl_1_bss_0.player[playerNo];
    stkX = 0;
    stkY = 0;
    btnDown = 0;
    btn = 0;
    switch (lbl_1_bss_0.unk9C[playerNo]) {
        case 2:
            if (lbl_1_bss_0.unkAC[playerNo] < 15) {
                btn = 0x100;
            }
            else if (lbl_1_bss_0.unkAC[playerNo] >= 16) {
                if (lbl_1_bss_0.unkAC[playerNo] < 17) {
                    btnDown = 0x100;
                    btn = 0x100;
                }
                else {
                    lbl_1_bss_0.unk9C[playerNo] = 3;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                    OSReport("to hipdrop(%d)\n", playerNo);
                    break;
                }
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            break;
        case 3:
            if (lbl_1_bss_0.unkAC[playerNo] >= 10) {
                btnDown = 0x100;
                lbl_1_bss_0.unk9C[playerNo] = 1;
                OSReport("to search(%d)\n", playerNo);
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            break;
        case 1:
            if (lbl_1_bss_0.unkAC[playerNo] == 0) {
                no = fn_1_3D28(playerNo);
            }
            else if (frandmod(100) < 20) {
                no = fn_1_3D80(playerNo);
            }
            else {
                no = fn_1_3E30(playerNo);
            }
            lbl_1_bss_0.unkBC[playerNo] = no;
            lbl_1_bss_0.unk9C[playerNo] = 4;
            lbl_1_bss_0.unkAC[playerNo] = 0;
            break;
        case 4:
            targetNo = lbl_1_bss_0.unkBC[playerNo];
            pos = player->actor->pos;
            pos.x += lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][0];
            pos.y = 0.0f;
            pos.z += lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][1];
            if (targetNo == -1) {
                OSReport("idx : -1\n");
            }
            if (targetNo == -1) {
                break;
            }
            lbl_1_bss_0.unkBC[playerNo] = targetNo;
            target.x = 100.0f + 200.0f * (targetNo % 4);
            target.y = 0.0f;
            target.z = 100.0f + 200.0f * (targetNo / 4);
            PSVECSubtract(&target, &pos, &diff);
            dist = PSVECMag(&diff);
            if (dist < 80.0f) {
                if (fn_1_3A84(lbl_1_bss_0.grpNo[playerNo], lbl_1_bss_0.unkBC[playerNo]) == FALSE) {
                    btnDown = 0x100;
                    lbl_1_bss_0.unk9C[playerNo] = 2;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                    OSReport("to jump(%d)\n", playerNo);
                }
                else {
                    lbl_1_bss_0.unk9C[playerNo] = 1;
                    lbl_1_bss_0.unkAC[playerNo] = 0;
                }
            }
            else {
                PSVECSubtract(&target, &pos, &dir);
                mag = PSVECMag(&dir);
                if (0.0f != mag) {
                    dir.x /= mag;
                    dir.y /= mag;
                    dir.z /= mag;
                }
                pos.x += 56.0f * dir.x;
                pos.y += 56.0f * dir.y;
                pos.z += 56.0f * dir.z;
                fn_1_5F54(playerNo, &pos, &target, &diff, TRUE);
                stkX = 56.0f * diff.x;
                stkY = 56.0f * diff.z;
            }
            if (lbl_1_bss_0.unkAC[playerNo] >= 120) {
                lbl_1_bss_0.unk9C[playerNo] = 1;
                lbl_1_bss_0.unkAC[playerNo] = 0;
                break;
            }
            lbl_1_bss_0.unkAC[playerNo]++;
            break;
    }
    MgPlayerPadSet(player, stkX, stkY, btnDown, btn);
}

float lbl_1_data_230[4] = { 44.0f, 56.0f, 528.0f, 56.0f };
HuVecF lbl_1_data_240[4] = {
    { -650.0f, 0.0f, 0.0f },
    { -250.0f, 0.0f, 0.0f },
    { 250.0f, 0.0f, 0.0f },
    { 650.0f, 0.0f, 0.0f },
};
float lbl_1_data_270[2][2] = { { 850.0f, 400.0f }, { -50.0f, 400.0f } };
u32 lbl_1_data_280[2] = { DATANUM(DATA_m636, 0x31), DATANUM(DATA_m636, 0x30) };
u32 lbl_1_data_288[3] = { DATANUM(DATA_m636, 0x19), DATANUM(DATA_m636, 0x1A), DATANUM(DATA_m636, 0x1B) };
u32 lbl_1_data_294[3] = { DATANUM(DATA_m636, 0x1C), DATANUM(DATA_m636, 0x1D), DATANUM(DATA_m636, 0x1E) };
u32 lbl_1_data_2A0[3] = { DATANUM(DATA_m636, 0x1F), DATANUM(DATA_m636, 0x20), DATANUM(DATA_m636, 0x21) };
u32 lbl_1_data_2AC[3][16] = {
    {
        DATANUM(DATA_m636, 0x3B), DATANUM(DATA_m636, 0x3C), DATANUM(DATA_m636, 0x3D), DATANUM(DATA_m636, 0x3E),
        DATANUM(DATA_m636, 0x3F), DATANUM(DATA_m636, 0x40), DATANUM(DATA_m636, 0x41), DATANUM(DATA_m636, 0x42),
        DATANUM(DATA_m636, 0x43), DATANUM(DATA_m636, 0x44), DATANUM(DATA_m636, 0x45), DATANUM(DATA_m636, 0x46),
        DATANUM(DATA_m636, 0x47), DATANUM(DATA_m636, 0x48), DATANUM(DATA_m636, 0x49), DATANUM(DATA_m636, 0x4A),
    },
    {
        DATANUM(DATA_m636, 0x4B), DATANUM(DATA_m636, 0x4C), DATANUM(DATA_m636, 0x4D), DATANUM(DATA_m636, 0x4E),
        DATANUM(DATA_m636, 0x4F), DATANUM(DATA_m636, 0x50), DATANUM(DATA_m636, 0x51), DATANUM(DATA_m636, 0x52),
        DATANUM(DATA_m636, 0x53), DATANUM(DATA_m636, 0x54), DATANUM(DATA_m636, 0x55), DATANUM(DATA_m636, 0x56),
        DATANUM(DATA_m636, 0x57), DATANUM(DATA_m636, 0x58), DATANUM(DATA_m636, 0x59), DATANUM(DATA_m636, 0x5A),
    },
    {
        DATANUM(DATA_m636, 0x5B), DATANUM(DATA_m636, 0x5C), DATANUM(DATA_m636, 0x5D), DATANUM(DATA_m636, 0x5E),
        DATANUM(DATA_m636, 0x5F), DATANUM(DATA_m636, 0x60), DATANUM(DATA_m636, 0x61), DATANUM(DATA_m636, 0x62),
        DATANUM(DATA_m636, 0x63), DATANUM(DATA_m636, 0x64), DATANUM(DATA_m636, 0x65), DATANUM(DATA_m636, 0x66),
        DATANUM(DATA_m636, 0x67), DATANUM(DATA_m636, 0x68), DATANUM(DATA_m636, 0x69), DATANUM(DATA_m636, 0x6A),
    },
};
u32 lbl_1_data_36C[3] = { DATANUM(DATA_m636, 0x16), DATANUM(DATA_m636, 0x17), DATANUM(DATA_m636, 0x18) };
u8 lbl_1_data_378[3][16][16] = {
    {
        { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0 },
        { 0, 0, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0 },
        { 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0 },
        { 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0 },
        { 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1 },
        { 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1 },
        { 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1 },
        { 1, 0, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 1 },
        { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1 },
        { 1, 1, 1, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 1, 1 },
        { 0, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 1, 0 },
        { 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0 },
        { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 },
    },
    {
        { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 },
        { 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0 },
        { 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1 },
        { 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1 },
        { 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1 },
        { 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1 },
        { 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1 },
        { 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0 },
        { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 },
        { 0, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 1, 0 },
        { 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1 },
        { 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1 },
        { 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1 },
        { 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0 },
        { 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 1, 0, 0 },
        { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
    },
    {
        { 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0 },
        { 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0 },
        { 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0 },
        { 0, 1, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0 },
        { 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1 },
        { 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1 },
    },
};

void fn_1_5F54(s32 playerNo, HuVecF *pos, HuVecF *target, HuVecF *dir, s32 flag)
{
    MGPLAYER *other;
    s32 i;
    s32 hitF;
    float cross;
    float dist;
    float angle;
    float ofs;
    HuVecF otherPos;
    HuVecF diff;
    HuVecF curPos;
    MGPLAYER *player;
    float mag;

    ofs = 0.0f;
    hitF = 0;
    curPos = *pos;
    PSVECSubtract(target, pos, dir);
    mag = PSVECMag(dir);
    player = lbl_1_bss_0.player[playerNo];
    angle = HuAtan(dir->z, dir->x);
    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_0.player[i];
        if (playerNo == i) {
            continue;
        }
        if (lbl_1_bss_0.grpNo[playerNo] != lbl_1_bss_0.grpNo[i]) {
            continue;
        }
        if (MgPlayerModeAttrCheck(other, MGPLAYER_MODEATTR_AIR) == MGPLAYER_MODEATTR_AIR) {
            continue;
        }
        otherPos = other->actor->pos;
        if (flag) {
            otherPos.x += lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][0];
            otherPos.y = 0.0f;
            otherPos.z += lbl_1_data_270[lbl_1_bss_0.grpNo[playerNo]][1];
        }
        hitF = 1;
        PSVECSubtract(&curPos, &otherPos, &diff);
        dist = PSVECMag(&diff);
        if (dist < 160.0f) {
            cross = (otherPos.x - target->x) * HuSin(angle) + (target->z - otherPos.z) * HuCos(angle);
            cross /= 90.0f;
            if (cross >= 0.0f) {
                ofs += 80.0f / (1.0f + cross);
            }
            else {
                ofs -= 80.0f / (1.0f - cross);
            }
        }
    }
    if (hitF) {
        angle += ofs;
        dir->x = HuCos(angle);
        dir->z = HuSin(angle);
    }
    dist = PSVECMag(dir);
    if (0.0f != dist) {
        dir->x /= dist;
        dir->y /= dist;
        dir->z /= dist;
    }
    dir->z *= -1.0f;
}

void fn_1_6360(OMOBJ *obj)
{
    lbl_1_bss_0.camTime = Hu3DMotionTimeGet(lbl_1_bss_0.camModel);
}

void fn_1_6398(s32 no)
{
    HU3D_MODELID modelId;

    modelId = Hu3DModelCameraCreate(lbl_1_bss_0.camMot[no], HU3D_CAM0);
    Hu3DCameraMotionStart(modelId, HU3D_CAM0);
    lbl_1_bss_0.camTime = 0.0f;
    lbl_1_bss_0.camMaxTime = Hu3DMotionMaxTimeGet(modelId);
    if (lbl_1_bss_0.camModel != HU3D_MODELID_NONE) {
        Hu3DModelKill(lbl_1_bss_0.camModel);
    }
    lbl_1_bss_0.camModel = modelId;
}

s32 fn_1_644C(void)
{
    return Hu3DMotionEndCheck(lbl_1_bss_0.camModel);
}


void fn_1_6478(void)
{
    s32 i;
    s32 j;
    HUSPR_GROUPID grpId;
    HUSPR_GROUPID boxId;

    for (i = 0; i < 2; i++) {
        boxId = lbl_1_bss_0.unk262[i] = MgScoreBoxCreate(64, 40);
        MgScoreBoxPosSet(boxId, lbl_1_data_230[i * 2], lbl_1_data_230[i * 2 + 1]);
        MgScoreBoxDispSet(boxId, FALSE);
        if (i == 0) {
            MgScoreBoxColorSet(boxId, 250, 0, 30);
        }
        else {
            MgScoreBoxColorSet(boxId, 0, 50, 250);
        }
    }
    lbl_1_bss_0.unk26C = HuSprAnimDataRead(DATANUM(DATA_mgconst, 0x1F));
    lbl_1_bss_0.unk270 = HuSprAnimDataRead(DATANUM(DATA_mgconst, 0x1E));
    for (i = 0; i < 2; i++) {
        grpId = lbl_1_bss_0.unk266[i] = HuSprGrpCreate(4);
        for (j = 0; j < 2; j++) {
            HuSprGrpMemberSet(grpId, j, HuSprCreate(lbl_1_bss_0.unk26C, 0, 0));
            HuSprPosSet(grpId, j, (j * 24) + lbl_1_data_230[i * 2] - 12.0f, lbl_1_data_230[i * 2 + 1]);
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
            HuSprGrpMemberSet(grpId, j + 2, HuSprCreate(lbl_1_bss_0.unk270, 0, 0));
            HuSprTPLvlSet(grpId, j + 2, 0.5f);
            HuSprPosSet(grpId, j + 2, (j * 24) + lbl_1_data_230[i * 2] - 12.0f, lbl_1_data_230[i * 2 + 1]);
            HuSprAttrSet(grpId, j + 2, HUSPR_ATTR_DISPOFF);
        }
    }
    fn_1_6790(FALSE);
}

void fn_1_6790(s32 flag)
{
    s32 i;
    HUSPR_GROUPID boxId;

    for (i = 0; i < 2; i++) {
        boxId = lbl_1_bss_0.unk262[i];
        MgScoreBoxDispSet(boxId, flag);
    }
}

void fn_1_67F4(void)
{
    s32 j;
    s32 i;
    HUSPR_GROUPID grpId;

    for (i = 0; i < 2; i++) {
        grpId = lbl_1_bss_0.unk266[i];
        for (j = 0; j < lbl_1_bss_0.winCnt[i]; j++) {
            HuSprAttrReset(grpId, j, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(grpId, j + 2, HUSPR_ATTR_DISPOFF);
        }
        for (; j < 2; j++) {
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(grpId, j + 2, HUSPR_ATTR_DISPOFF);
        }
    }
}

/* @@END@@ */
