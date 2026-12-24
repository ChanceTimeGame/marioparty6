#include "stdio.h"

/* The quiz board: player motions, scores, choosing a panel, the panel events and the host's messages */

/* The effects at the pipes when stars are taken: [the taker, the victim] */
HU3D_PARMAN_PARAM lbl_1_data_AEC = {
    60, 0, 1.6f, 50.0f, 7.0f, { 0.0f, -0.05f, 0.0f }, 2.0f, 1.0f, 5.0f, 1.035f, 2,
    { { 255, 128, 128, 0 }, { 255, 64, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};
HU3D_PARMAN_PARAM lbl_1_data_B3C = {
    60, 0, 1.6f, 50.0f, 7.0f, { 0.0f, 0.05f, 0.0f }, 2.0f, 1.0f, 30.0f, 0.98f, 2,
    { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 128, 128, 0 }, { 255, 64, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};
/* The chance of an event: [players - 2][rank - 1][round - 1] */
s32 lbl_1_data_B8C[3][4][5] = {
    { { 10, 15, 20, 30, 40 }, { 10, 25, 40, 50, 60 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 } },
    { { 10, 10, 10, 20, 30 }, { 10, 20, 30, 40, 50 }, { 10, 25, 40, 50, 60 }, { 0, 0, 0, 0, 0 } },
    { { 10, 10, 10, 20, 30 }, { 10, 15, 20, 30, 40 }, { 10, 20, 30, 40, 50 }, { 10, 25, 40, 50, 60 } }
};
s32 lbl_1_data_C7C[3][4][5] = {
    { { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 } }
};
/* Which event, by rank: the highest number out of 100 for each */
s32 lbl_1_data_D6C[4][4] = { { 29, 39, 70, 99 }, { 24, 49, 74, 99 }, { 29, 59, 89, 99 }, { 19, 59, 89, 99 } };
s32 lbl_1_data_DAC[4][4] = { { 29, 59, 79, 99 }, { 24, 49, 74, 99 }, { 19, 39, 79, 99 }, { 14, 29, 79, 99 } };

/* Unused: a position over the board, and a wipe */
void fn_1_A570(void)
{
    HuVecF pos;

    pos.x = -130.0f;
    pos.y = 920.0f;
    pos.z = -600.0f;
    pos.x += 108.0f * (float)quizWork->difficulty;
    pos.y -= 108.0f * (float)quizWork->type;
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    fn_1_A7E4(0, 20);
}

/* Changes the motion of a player */
void fn_1_A678(s32 playerNo, s32 motNo, float time, u32 attr)
{
    HU3D_MOTIONID motId;

    motId = Hu3DMotionIDGet(lbl_1_bss_2FC[playerNo]);
    if (motId != lbl_1_bss_2AC[playerNo][motNo]) {
        CharMotionShiftSet(lbl_1_bss_2F4[playerNo], lbl_1_bss_2AC[playerNo][motNo], 0.0f, time, attr);
    }
}

/* Waits for a player's motion to end */
void fn_1_A748(s32 playerNo)
{
    do {
        HuPrcVSleep();
    } while (!CharMotionEndCheck(lbl_1_bss_2F4[playerNo]));
}

void fn_1_A790(s32 type, s32 time)
{
    WipeCreate(1, type, time);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
}

void fn_1_A7E4(s32 type, s32 time)
{
    WipeCreate(2, type, time);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
}

void fn_1_A838(OM_CAMERA_VIEW view, s32 time, s32 cameraBit)
{
    s32 i;

    omCameraViewMoveSimpleMulti(cameraBit, &view, time);
    for (i = 0; i < time; i++) {
        HuPrcVSleep();
    }
}

/* Ranks the players by score */
void fn_1_A898(void)
{
    s32 i;
    s32 j;
    s32 score[4];

    for (i = 0; i < 4; i++) {
        score[i] = quizWork->score[i];
    }
    fn_1_A97C(score, 4);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (quizWork->score[i] == score[j]) {
                quizWork->rank[i] = j + 1;
                break;
            }
        }
    }
}

/* Sorts in descending order */
void fn_1_A97C(s32 *value, s32 num)
{
    s32 i;
    s32 j;
    s32 maxNo;
    s32 max;
    s32 tmp;

    for (i = 0; i < num - 1; i++) {
        max = value[i];
        maxNo = i;
        for (j = i + 1; j < num; j++) {
            if (value[j] > max) {
                max = value[j];
                maxNo = j;
            }
        }
        tmp = value[i];
        value[i] = value[maxNo];
        value[maxNo] = tmp;
    }
}

/* The same, moving two more arrays with the first */
void fn_1_AA1C(s32 *value, s32 *value2, s32 *value3, s32 num)
{
    s32 i;
    s32 maxNo;
    s32 j;
    s32 max;
    s32 tmp;
    s32 tmp2;
    s32 tmp3;

    for (i = 0; i < num - 1; i++) {
        max = value[i];
        maxNo = i;
        for (j = i + 1; j < num; j++) {
            if (value[j] > max) {
                max = value[j];
                maxNo = j;
            }
        }
        tmp = value[i];
        tmp2 = value2[i];
        tmp3 = value3[i];
        value[i] = value[maxNo];
        value2[i] = value2[maxNo];
        value3[i] = value3[maxNo];
        value[maxNo] = tmp;
        value2[maxNo] = tmp2;
        value3[maxNo] = tmp3;
    }
}

/* Moves the difficulty one step after an event */
void fn_1_AAFC(void)
{
    switch (quizWork->event) {
        case 2:
            quizWork->prevDifficulty = quizWork->difficulty;
            quizWork->difficulty--;
            if (!quizWork->difficulty) {
                quizWork->difficulty = 0;
            }
            break;
        case 5:
            quizWork->prevDifficulty = quizWork->difficulty;
            quizWork->difficulty++;
            if (quizWork->difficulty >= 4) {
                quizWork->difficulty = 4;
            }
            break;
    }
}

/* Event 6: a player takes stars from another */
void fn_1_ABF4(void)
{
    s32 playerNo;
    s32 dstPlayer;
    s32 i;
    s32 num;
    s32 playerNo2;
    s32 score;
    s32 no;
    s16 choice;
    HUPROCESS *proc;
    float angle;
    float ofs;
    HuVecF srcPos;
    HuVecF dstPos;
    HuVecF srcEffPos;
    HuVecF dstEffPos;

    proc = NULL;
    playerNo = quizWork->winPlayer;
    if (mqFn_9330() == 6 && (quizWork->unk14[0] != 1 || quizWork->unk14[1] != 1)) {
        if (quizWork->unk14[0] == 2 || quizWork->unk14[1] == 2) {
            return;
        }
        fn_1_18B50();
        HuPrcSleep(120);
        if (HuMCMicGet() == 1) {
            mqFn_5BB0(playerNo);
            while (1) {
                if (fn_1_BE70() != -1) {
                    mqFn_E8A4(0);
                    if (lbl_1_bss_8C == 0) {
                        for (i = 0; i < 4; i++) {
                            lbl_1_bss_9C[i] = -1;
                            lbl_1_bss_90[i] = -1;
                        }
                        for (i = 0, num = 0; i < 4; i++) {
                            if (i != playerNo && quizWork->playerF[i] != 0) {
                                lbl_1_bss_9C[num] = i;
                                lbl_1_bss_90[num] = quizWork->charNo[i];
                                num++;
                            }
                        }
                        if (quizWork->playerNum == 2) {
                            dstPlayer = lbl_1_bss_9C[0];
                        } else {
                            no = frandmod(quizWork->playerNum - 1);
                            dstPlayer = lbl_1_bss_9C[no];
                        }
                        mqFn_5EF0();
                        fn_1_19294(dstPlayer);
                        HuPrcSleep(120);
                        break;
                    } else if (lbl_1_bss_8C - 1 == quizWork->charNo[playerNo]) {
                        mqFn_E8A4(0);
                        fn_1_18E98(lbl_1_bss_8C - 1);
                        HuPrcSleep(120);
                        fn_1_18B50();
                        mqFn_E8A4(1);
                    } else if (fn_1_BE04(lbl_1_bss_8C - 1) == 0) {
                        mqFn_E8A4(0);
                        fn_1_18FEC(lbl_1_bss_8C - 1);
                        HuPrcSleep(120);
                        fn_1_18B50();
                        mqFn_E8A4(1);
                    } else {
                        mqFn_5EF0();
                        fn_1_19140(lbl_1_bss_8C - 1);
                        dstPlayer = fn_1_BD9C(lbl_1_bss_8C - 1);
                        mqFn_5EF0();
                        break;
                    }
                }
            }
        } else {
            choice = fn_1_196BC(quizWork->winPlayer);
            if (choice == quizWork->playerNum - 1) {
                if (quizWork->playerNum == 2) {
                    dstPlayer = lbl_1_bss_9C[0];
                } else {
                    no = frandmod(quizWork->playerNum - 1);
                    dstPlayer = lbl_1_bss_9C[no];
                }
                fn_1_19294(dstPlayer);
                HuPrcSleep(120);
            } else {
                dstPlayer = lbl_1_bss_9C[choice];
            }
            fn_1_19C84(dstPlayer);
        }
        Hu3DMotionSet(lbl_1_bss_20C[playerNo], lbl_1_bss_1E0);
        srcPos.x = lbl_1_data_668[playerNo].x;
        srcPos.y = 450.0f + lbl_1_data_668[playerNo].y;
        srcPos.z = lbl_1_data_668[playerNo].z;
        dstPos.x = lbl_1_data_668[dstPlayer].x;
        dstPos.y = 450.0f + lbl_1_data_668[dstPlayer].y;
        dstPos.z = lbl_1_data_668[dstPlayer].z;
        Hu3DModelPosSet(lbl_1_bss_1EC[0], srcPos.x, srcPos.y, srcPos.z);
        Hu3DModelPosSet(lbl_1_bss_1EC[1], dstPos.x, dstPos.y, dstPos.z);
        Hu3DModelRotSet(lbl_1_bss_1EC[0], 0.0f, -75.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1EC[1], 0.0f, -75.0f, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_1EC[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1EC[1], HU3D_ATTR_DISPOFF);
        angle = 0.0f;
        HuAudFXPlay(1291);
        while (1) {
            HuPrcVSleep();
            ofs = 200.0 * HuSin(angle);
            Hu3DModelPosSet(lbl_1_bss_1EC[0], srcPos.x, srcPos.y - ofs, srcPos.z);
            Hu3DModelPosSet(lbl_1_bss_1EC[1], dstPos.x, dstPos.y - ofs, dstPos.z);
            angle += 2.25f;
            if (angle >= 90.0f) {
                break;
            }
        }
        srcPos.y -= ofs;
        dstPos.y -= ofs;
        Hu3DModelPosSet(lbl_1_bss_1EC[0], srcPos.x, srcPos.y, srcPos.z);
        Hu3DModelPosSet(lbl_1_bss_1EC[1], dstPos.x, dstPos.y, dstPos.z);
        HuPrcSleep(30);
        srcEffPos = srcPos;
        dstEffPos = dstPos;
        srcEffPos.y += 20.0f;
        dstEffPos.y -= 120.0f;
        lbl_1_bss_1E4[0] = fn_1_C1DC(lbl_1_bss_1E8, 0, &srcEffPos);
        lbl_1_bss_1E4[1] = fn_1_C1DC(lbl_1_bss_1E8, 1, &dstEffPos);
        Hu3DParManAttrSet(lbl_1_bss_1E4[0], HU3D_PARMAN_ATTR_TIMEUP);
        Hu3DParManAttrSet(lbl_1_bss_1E4[1], HU3D_PARMAN_ATTR_TIMEUP);
        if (quizWork->score[dstPlayer] < quizWork->unk1C) {
            score = quizWork->score[dstPlayer];
        } else {
            score = quizWork->unk1C;
        }
        HuAudFXPlay(1293);
        Hu3DParManAttrReset(lbl_1_bss_1E4[1], HU3D_PARMAN_ATTR_TIMEUP);
        HuAudFXPlay(lbl_1_data_3E0[quizWork->charNo[dstPlayer]]);
        fn_1_A678(dstPlayer, 8, 8.0f, 0);
        fn_1_9F38(dstPlayer, score);
        HuPrcSleep(80);
        Hu3DParManAttrSet(lbl_1_bss_1E4[1], HU3D_PARMAN_ATTR_TIMEUP);
        HuPrcSleep(40);
        HuAudFXPlay(1293);
        Hu3DParManAttrReset(lbl_1_bss_1E4[0], HU3D_PARMAN_ATTR_TIMEUP);
        HuPrcSleep(20);
        CharMotionVoiceOnSet(quizWork->charNo[playerNo], lbl_1_data_420[5], FALSE);
        fn_1_A678(playerNo, 5, 8.0f, 0);
        fn_1_9DB8(playerNo, score);
        HuPrcSleep(60);
        Hu3DParManAttrSet(lbl_1_bss_1E4[0], HU3D_PARMAN_ATTR_TIMEUP);
        HuPrcSleep(100);
        angle = 0.0f;
        HuAudFXPlay(1291);
        while (1) {
            HuPrcVSleep();
            ofs = 250.0 * HuSin(angle);
            Hu3DModelPosSet(lbl_1_bss_1EC[0], srcPos.x, srcPos.y + ofs, srcPos.z);
            Hu3DModelPosSet(lbl_1_bss_1EC[1], dstPos.x, dstPos.y + ofs, dstPos.z);
            angle += 2.25f;
            if (angle >= 90.0f) {
                break;
            }
        }
        Hu3DModelAttrSet(lbl_1_bss_1EC[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_1EC[1], HU3D_ATTR_DISPOFF);
        Hu3DModelKill(lbl_1_bss_20C[playerNo]);
        lbl_1_bss_20C[playerNo] = Hu3DModelCreateData(0xA20057);
        Hu3DModelAttrSet(lbl_1_bss_20C[playerNo], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_20C[playerNo], 4);
        Hu3DModelPosSet(lbl_1_bss_20C[playerNo], lbl_1_data_83C[playerNo].x, lbl_1_data_83C[playerNo].y, lbl_1_data_83C[playerNo].z);
        fn_1_1959C();
        fn_1_A678(playerNo, 0, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_A678(dstPlayer, 0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
        if (quizWork->unk14[0] == 1) {
            proc = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            proc->property = (void *)quizWork->unk16[0];
            fn_1_112B0();
            HuPrcSleep(185);
            playerNo2 = quizWork->unk16[0];
            fn_1_A678(playerNo2, 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    }
}

/* The player with a character */
s32 fn_1_BD9C(s32 charNo)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->charNo[i] == charNo) {
            return i;
        }
    }
}

/* Whether somebody plays a character */
s32 fn_1_BE04(s32 charNo)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->charNo[i] == charNo) {
            return 1;
        }
    }
    return 0;
}

/* Listens for the name of the victim: 0 when there is an answer */
s32 fn_1_BE70(void)
{
    HUPROCESS *proc;
    s32 result;
    s32 playerNo;

    proc = NULL;
    playerNo = mqFn_9134();
    lbl_1_bss_1C = 1;
    mqFn_E8A4(1);
    proc = HuPrcChildCreate(fn_1_C9B4, 100, 0x1800, 0, lbl_1_bss_288);
    HuMCSessionSet(playerNo);
    HuMCListenerMQCreate(lbl_1_bss_AE, 0, quizWork->turnPlayer);
    HuMCListenerMQWait();
    quizWork->pauseEnableF = 1;
    HuPrcKill(proc);
    mqFn_E8A4(0);
    mqBss_8 = HuMCCurResponseGet();
    HuMCListenerMQKill();
    lbl_1_bss_8C = mqBss_8->val;
    lbl_1_bss_1C = 0;
    mqFn_10DFC(lbl_1_bss_288);
    if (mqBss_8->result == HUMC_RESPONSE_DROPPED || mqBss_8->result == HUMC_RESPONSE_ABNORMCOND) {
        mqFn_E8A4(0);
        fn_1_18C68();
        HuPrcSleep(120);
        mqFn_E8A4(1);
        return -1;
    } else if (mqBss_8->result == HUMC_RESPONSE_OVERLOAD) {
        mqFn_E8A4(0);
        fn_1_18D80();
        HuPrcSleep(120);
        mqFn_E8A4(1);
        return -1;
    } else {
        if (HuMCRetypeResponseCheck()) {
            quizWork->pauseEnableF = 0;
            mqFn_E8A4(1);
            proc = HuPrcChildCreate(fn_1_C9B4, 100, 0x1800, 0, lbl_1_bss_288);
            lbl_1_bss_1C = 1;
            HuPrcVSleep();
            mqFn_E8A4(1);
            mqFn_10DFC(lbl_1_bss_288);
            result = HuMCRetypeResponse(0x49006A);
            if (result == -1) {
                mqFn_E8A4(0);
                mqFn_10DBC();
                quizWork->pauseEnableF = 1;
                return -1;
            }
            lbl_1_bss_8C = result;
            lbl_1_bss_1C = 1;
            HuPrcKill(proc);
            quizWork->pauseEnableF = 1;
            mqFn_E8A4(0);
        }
        mqFn_10DFC(lbl_1_bss_288);
        return 0;
    }
}

/* Creates the effect at a pipe */
HU3D_PARMANID fn_1_C1DC(ANIMDATA *anim, s32 no, HuVecF *pos)
{
    HU3D_PARMANID parManId;
    HU3D_MODELID modelId;

    if (no == 0) {
        parManId = Hu3DParManCreate(anim, 100, &lbl_1_data_AEC);
    } else {
        parManId = Hu3DParManCreate(anim, 100, &lbl_1_data_B3C);
    }
    Hu3DParManAttrSet(parManId, 100);
    if (no == 0) {
        Hu3DParManRotSet(parManId, 90.0f, 0.0f, 0.0f);
    } else {
        Hu3DParManRotSet(parManId, -90.0f, 0.0f, 0.0f);
    }
    modelId = Hu3DParManModelIDGet(parManId);
    if (no == 0) {
        Hu3DParticleBlendModeSet(modelId, 1);
    } else {
        Hu3DParticleBlendModeSet(modelId, 1);
    }
    Hu3DModelLayerSet(modelId, 2);
    Hu3DModelCameraSet(modelId, 4);
    Hu3DParManPosSet(parManId, pos->x, pos->y, pos->z);
    return parManId;
}

/* Moves score from one player to another */
void fn_1_C320(s32 dstPlayer, s32 srcPlayer, s32 num)
{
    s32 delay;
    s32 score;

    delay = 1;
    score = quizWork->score[dstPlayer];
    if (num <= 50) {
        delay = 5;
    } else if (num <= 100) {
        delay = 3;
    } else if (num <= 150) {
        delay = 1;
    }
    while (1) {
        HuPrcSleep(delay);
        if (quizWork->score[dstPlayer] == score + num || quizWork->score[srcPlayer] == 0) {
            break;
        }
        quizWork->score[srcPlayer]--;
        quizWork->score[dstPlayer]++;
        if (quizWork->score[srcPlayer] == 0) {
            break;
        }
        HuAudFXPlay(1272);
    }
}

/* Chooses a panel, by voice or with the pad */
s32 fn_1_C458(void)
{
    s32 playerNo;
    HUPROCESS *proc;
    s32 y;
    s32 result;

    proc = NULL;
    playerNo = mqFn_9134();
    if (HuMCMicGet() == 1) {
        while (1) {
            lbl_1_bss_1C = 1;
            mqFn_E8A4(1);
            proc = HuPrcChildCreate(fn_1_C9B4, 100, 0x1800, 0, lbl_1_bss_288);
            HuMCSessionSet(HUMC_SESSION_RESET);
            HuMCListenerMQCreate(lbl_1_bss_B0, 0, quizWork->turnPlayer);
            HuMCListenerMQWait();
            quizWork->pauseEnableF = 1;
            HuPrcKill(proc);
            mqFn_E8A4(0);
            mqBss_8 = HuMCCurResponseGet();
            HuMCListenerMQKill();
            y = mqBss_8->val;
            lbl_1_bss_1C = 0;
            mqFn_10DFC(lbl_1_bss_288);
            if (mqBss_8->result == HUMC_RESPONSE_DROPPED) {
                mqFn_E8A4(1);
                fn_1_11FA8();
            } else if (mqBss_8->result == HUMC_RESPONSE_ABNORMCOND) {
                mqFn_E8A4(1);
                fn_1_11FA8();
            } else if (mqBss_8->result == HUMC_RESPONSE_OVERLOAD) {
                mqFn_E8A4(1);
                fn_1_121A4();
            } else {
                if (HuMCRetypeResponseCheck()) {
                    quizWork->pauseEnableF = 0;
                    mqFn_E8A4(1);
                    proc = HuPrcChildCreate(fn_1_C9B4, 100, 0x1800, 0, lbl_1_bss_288);
                    lbl_1_bss_1C = 1;
                    HuPrcVSleep();
                    mqFn_E8A4(1);
                    mqFn_10DFC(lbl_1_bss_288);
                    result = HuMCRetypeResponse(0x490000);
                    if (result == -1) {
                        mqFn_E8A4(0);
                        mqFn_10DBC();
                        quizWork->pauseEnableF = 1;
                        return -1;
                    }
                    y = result;
                    lbl_1_bss_1C = 0;
                    HuPrcKill(proc);
                    quizWork->pauseEnableF = 1;
                    mqFn_E8A4(0);
                }
                mqFn_10DFC(lbl_1_bss_288);
                if (fn_1_CBAC(0, y) != 0) {
                    break;
                }
                mqFn_E8A4(1);
            }
        }
    } else {
        Hu3DModelAttrReset(lbl_1_bss_FC, HU3D_ATTR_DISPOFF);
        HuPrcSleep(5);
        while (1) {
            HuPrcVSleep();
            if (HuPadDStkRep[playerNo] & PAD_BUTTON_UP) {
                HuAudFXPlay(0);
                lbl_1_bss_5C--;
                if (lbl_1_bss_5C < 0) {
                    lbl_1_bss_5C = 4;
                }
            } else if (HuPadDStkRep[playerNo] & PAD_BUTTON_DOWN) {
                HuAudFXPlay(0);
                lbl_1_bss_5C++;
                if (lbl_1_bss_5C > 4) {
                    lbl_1_bss_5C = 0;
                }
            }
            if (HuPadBtnDown[playerNo] & PAD_BUTTON_A) {
                HuAudFXPlay(2);
                Hu3DModelAttrSet(lbl_1_bss_FC, HU3D_ATTR_DISPOFF);
                if (fn_1_CBAC(0, lbl_1_bss_5C) != 0) {
                    break;
                }
                Hu3DModelAttrReset(lbl_1_bss_FC, HU3D_ATTR_DISPOFF);
            }
            Hu3DModelPosSet(lbl_1_bss_FC, -425.0f, 40.0f + (-300.0f + (500.0f - 100.0f * (float)lbl_1_bss_5C)), 10.0f);
        }
    }
    return 0;
}

/* Shows the marks of the microphone window while the button is held */
void fn_1_C9B4(void)
{
    s32 selF;

    selF = 0;
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_1C != 0) {
            if (HuMCSelWinCheck()) {
                if (HuMCSelModeGet() == 1) {
                    if (selF == 0) {
                        quizWork->pauseEnableF = 0;
                        if (!mqBss_0) {
                            mqBss_0 = HuPrcChildCreate(mqFn_8464, 100, 0x2000, 0, mqBss_254);
                        }
                        mqFn_E8A4(3);
                        selF = 1;
                    }
                } else {
                    selF = 0;
                }
            } else {
                if (HuMCButtonGet()) {
                    quizWork->pauseEnableF = 0;
                    if (lbl_1_bss_1C != 0 && !mqBss_0) {
                        mqBss_0 = HuPrcChildCreate(mqFn_8464, 100, 0x2000, 0, mqBss_254);
                    }
                    mqFn_E8A4(3);
                } else if (mqBss_0) {
                    HuPrcKill(mqBss_0);
                    mqBss_0 = NULL;
                }
                if (HuMCButtonDownGet()) {
                    if (selF == 0) {
                        quizWork->pauseEnableF = 0;
                        if (!mqBss_0) {
                            mqBss_0 = HuPrcChildCreate(mqFn_8464, 100, 0x2000, 0, mqBss_254);
                        }
                        mqFn_E8A4(3);
                    }
                } else {
                    selF = 0;
                }
            }
        }
    }
}

/* Opens the next panel of a genre: FALSE if there is none */
s32 fn_1_CBAC(s32 x, s32 y)
{
    s32 level;
    s32 event;

    level = fn_1_D94C(x, y);
    if (level == -1) {
        HuAudFXPlay(4);
        fn_1_11BB0();
        HuPrcSleep(120);
        return 0;
    } else {
        x = level;
        if (fn_1_E69C(x, y, 1)) {
            fn_1_E670(x, y, 1);
            fn_1_E644(x, y, 2);
            if (x + 1 < 5) {
                fn_1_E644(x + 1, y, 1);
            }
            quizWork->type = y;
            quizWork->difficulty = x;
            fn_1_FAF4();
            mqFn_5EF0();
        } else {
            if (fn_1_E69C(x, y, 2)) {
                HuAudFXPlay(4);
                fn_1_11BB0();
                HuPrcSleep(120);
            } else {
                HuAudFXPlay(4);
                fn_1_11DAC();
            }
            return 0;
        }
        event = fn_1_DA48();
        fn_1_CE28(x, y, event, 0);
        return 1;
    }
}

/* Turns a panel over, flies it to the front, plays its event and flies it back */
void fn_1_CE28(s32 x, s32 y, s32 event, s32 mode)
{
    s32 playerNo;
    float angle;
    float time;
    float angle2;
    float speedRot;
    float rotY;
    float tpLvl;
    HuVecF pos;
    HuVecF posOrg;
    HuVecF speed;
    HuVecF posEnd;
    HuVecF posLight;

    angle = 0.0f;
    if (event != 8) {
        fn_1_DD68(x, y, event);
    }
    playerNo = quizWork->turnPlayer;
    fn_1_DD10(x, y, playerNo);
    HuAudFXPlay(1276);
    angle = 0.0f;
    rotY = 0.0f;
    while (1) {
        HuPrcVSleep();
        rotY = 180.0 * HuSin(angle);
        Hu3DModelRotSet(lbl_1_bss_198[x][y], 0.0f, rotY, 0.0f);
        angle += 7.5f;
        if (angle >= 90.0f) {
            break;
        }
    }
    Hu3DModelRotSet(lbl_1_bss_198[x][y], 0.0f, 180.0f, 0.0f);
    Hu3DModelPosGet(lbl_1_bss_198[x][y], &posLight);
    Hu3DModelLayerSet(lbl_1_bss_198[x][y], 2);
    Hu3DModelPosSet(lbl_1_bss_100, posLight.x, posLight.y, 10.0f + posLight.z);
    Hu3DModelLayerSet(lbl_1_bss_100, 1);
    Hu3DModelAttrReset(lbl_1_bss_100, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_100, HU3D_MOTATTR_PAUSE);
    if (event == 8) {
        fn_1_E7F4(8);
    } else {
        Hu3DModelPosGet(lbl_1_bss_198[x][y], &pos);
        posOrg = pos;
        time = 0.0f;
        posEnd.x = 0.0f;
        posEnd.y = 0.0f;
        posEnd.z = 1500.0f;
        angle = 180.0f;
        speedRot = 30.0f;
        HuAudFXPlay(1277);
        while (1) {
            HuPrcVSleep();
            speed.x = (posEnd.x - pos.x) / (60.0f - time);
            speed.y = (posEnd.y - pos.y) / (60.0f - time);
            speed.z = (posEnd.z - pos.z) / (60.0f - time);
            pos.x += speed.x;
            pos.y += speed.y;
            pos.z += speed.z;
            time += 1.0f;
            if (time > 60.0f) {
                pos.x = posEnd.x;
                pos.y = posEnd.y;
                pos.z = posEnd.z;
                break;
            }
            Hu3DModelPosSetV(lbl_1_bss_198[x][y], &pos);
            angle += speedRot;
            Hu3DModelRotSet(lbl_1_bss_198[x][y], 0.0f, angle, 0.0f);
        }
        if (event != 8) {
            if (event == 0 || event == 1) {
                HuPrcSleep(3);
                fn_1_1A524(1, 0, 0);
                fn_1_1A854(pos.x, pos.y, 10.0f + pos.z, 0.0f);
            } else if (event == 3) {
                fn_1_1A524(1, 1, 0);
                fn_1_1A854(pos.x, pos.y, 10.0f + pos.z, 0.0f);
                HuPrcSleep(15);
                Hu3DModelPosSet(lbl_1_bss_FE, pos.x, pos.y, 5.0f + pos.z);
                Hu3DModelLayerSet(lbl_1_bss_FE, 6);
                Hu3DModelAttrReset(lbl_1_bss_FE, HU3D_ATTR_DISPOFF);
                Hu3DModelTPLvlSet(lbl_1_bss_FE, 0.0f);
                angle2 = 0.0f;
                while (1) {
                    HuPrcVSleep();
                    tpLvl = HuSin(angle2);
                    Hu3DModelTPLvlSet(lbl_1_bss_FE, tpLvl);
                    angle2 += 9.0f;
                    if (angle2 >= 180.0f) {
                        break;
                    }
                }
                Hu3DModelTPLvlSet(lbl_1_bss_FE, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_FE, HU3D_ATTR_DISPOFF);
            } else if (event == 2) {
                fn_1_D6EC(lbl_1_bss_62, pos.x, pos.y, pos.z);
            } else if (event == 4 || event == 7 || event == 5) {
                fn_1_D6EC(lbl_1_bss_60, pos.x, pos.y, pos.z);
            } else if (event == 6) {
                fn_1_1A524(1, 0, 1);
                fn_1_1A854(pos.x, pos.y, 10.0f + pos.z, 0.0f);
            }
            if (mode == 0) {
                fn_1_69D0(event);
            }
        } else if (mode == 0) {
            fn_1_E7F4(8);
        }
        if (mode != 0) {
            fn_1_1C300(x, y);
        } else {
            HuPrcSleep(30);
        }
        time = 0.0f;
        posEnd = posOrg;
        angle = 180.0f;
        speedRot = 30.0f;
        HuAudFXPlay(1297);
        while (1) {
            HuPrcVSleep();
            speed.x = (posEnd.x - pos.x) / (60.0f - time);
            speed.y = (posEnd.y - pos.y) / (60.0f - time);
            speed.z = (posEnd.z - pos.z) / (60.0f - time);
            pos.x += speed.x;
            pos.y += speed.y;
            pos.z += speed.z;
            time += 1.0f;
            if (time > 60.0f) {
                pos.x = posEnd.x;
                pos.y = posEnd.y;
                pos.z = posEnd.z;
                break;
            }
            Hu3DModelPosSetV(lbl_1_bss_198[x][y], &pos);
            angle += speedRot;
            Hu3DModelRotSet(lbl_1_bss_198[x][y], 0.0f, angle, 0.0f);
        }
    }
}

/* Enlarges a model while it fades out */
void fn_1_D6EC(HU3D_MODELID modelId, float x, float y, float z)
{
    float angle;
    float scale;
    float tpLvl;

    Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(modelId, x, y, z - 5.0f);
    Hu3DModelLayerSet(modelId, 6);
    angle = 0.0f;
    scale = 1.0f;
    while (1) {
        HuPrcVSleep();
        scale = 1.0 + 0.5 * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        Hu3DModelTPLvlSet(modelId, tpLvl);
        Hu3DModelScaleSet(modelId, scale, scale, scale);
        angle += 2.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
}

void fn_1_D870(s32 x, s32 y)
{
    Hu3DModelAttrReset(lbl_1_bss_198[x][y], HU3D_MOTATTR_PAUSE);
}

void fn_1_D8C4(s32 x, s32 y)
{
    Hu3DModelAttrSet(lbl_1_bss_198[x][y], HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(lbl_1_bss_198[x][y], 0.0f);
}

/* The first difficulty of a genre that has not been taken */
s32 fn_1_D94C(s32 x, s32 y)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (!fn_1_E69C(i, y, 2)) {
            return i;
        }
    }
    return -1;
}

/* Draws an event by rank */
s32 fn_1_D9AC(s32 value, s32 rank)
{
    s32 i;
    s32 max;

    for (i = 0; i < 4; i++) {
        if (quizWork->unk50 == 0) {
            max = lbl_1_data_D6C[rank - 1][i];
        } else {
            max = lbl_1_data_DAC[rank - 1][i];
        }
        if (value <= max) {
            return i;
        }
    }
}

/* The event of the chosen panel, 8: none */
s32 fn_1_DA48(void)
{
    s32 event;
    s32 rank;
    s32 value;
    s32 eventF;
    s32 per;
    s32 round;
    s32 playerNum;
    s32 playerNo;

    round = quizWork->quizNo / quizWork->playerNum + 1;
    playerNum = quizWork->playerNum;
    playerNo = quizWork->turnPlayer;
    rank = quizWork->rank[playerNo];
    if (quizWork->unk50 == 0) {
        per = lbl_1_data_B8C[playerNum - 2][rank - 1][round - 1];
    } else {
        per = lbl_1_data_C7C[playerNum - 2][rank - 1][round - 1];
    }
    eventF = mqFn_11344(per);
    if (eventF != 0) {
        while (1) {
            value = frandmod(100);
            event = fn_1_D9AC(value, rank);
            if (quizWork->unk50 != 0) {
                if (event + 4 == 5 && quizWork->difficulty == 4) {
                    continue;
                }
                if (event + 4 == 6) {
                    if (fn_1_639C()) {
                        break;
                    }
                    continue;
                }
            } else if (event == 2 && quizWork->difficulty == 0) {
                continue;
            }
            break;
        }
        if (quizWork->unk50 != 0) {
            event += 4;
        }
        return event;
    } else {
        return 8;
    }
}

void fn_1_DD10(s32 x, s32 y, s32 bank)
{
    Hu3DAnimBankSet(lbl_1_bss_134[x][y], bank);
}

void fn_1_DD68(s32 x, s32 y, s32 event)
{
    Hu3DAnimBankSet(lbl_1_bss_102[x][y], event + 1);
}

/* Turns the panels that are taken */
void fn_1_DDC4(void)
{
    s32 i;
    s32 j;
    s32 playerNo;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (fn_1_E69C(j, i, 2)) {
                if (fn_1_E69C(j, i, 4)) {
                    playerNo = 0;
                } else if (fn_1_E69C(j, i, 8)) {
                    playerNo = 1;
                } else if (fn_1_E69C(j, i, 16)) {
                    playerNo = 2;
                } else if (fn_1_E69C(j, i, 32)) {
                    playerNo = 3;
                } else {
                    playerNo = -1;
                }
                if (playerNo != -1) {
                    Hu3DAnimBankSet(lbl_1_bss_134[j][i], playerNo);
                    Hu3DModelRotSet(lbl_1_bss_198[j][i], 0.0f, 180.0f, 0.0f);
                }
                if (playerNo == -1) {
                    Hu3DAnimBankSet(lbl_1_bss_134[j][i], 4);
                    Hu3DModelRotSet(lbl_1_bss_198[j][i], 0.0f, 180.0f, 0.0f);
                }
            }
        }
    }
}

/* Shows the right or wrong mark on the panel */
void fn_1_DF9C(s32 correctF)
{
    s16 modelId;
    float angle;
    float scale;
    float tpLvl;
    HuVecF pos;
    float startX;

    startX = 700.0f;
    if (correctF != 0) {
        modelId = Hu3DModelLink(lbl_1_bss_248);
    } else {
        modelId = Hu3DModelLink(lbl_1_bss_246);
    }
    scale = 3.0f;
    tpLvl = 0.0f;
    pos.x = 100.0f * (float)quizWork->difficulty;
    pos.y = -300.0f + (500.0f - 100.0f * (float)quizWork->type);
    pos.z = 10.0f;
    Hu3DModelPosSet(modelId, pos.x, pos.y, pos.z);
    Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(modelId, 1);
    Hu3DModelLayerSet(modelId, 2);
    Hu3DModelScaleSet(modelId, 3.0f, 3.0f, 1.0f);
    Hu3DModelTPLvlSet(modelId, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_244, pos.x, pos.y, pos.z);
    Hu3DModelCameraSet(lbl_1_bss_244, 1);
    Hu3DModelLayerSet(lbl_1_bss_244, 1);
    angle = 90.0f;
    scale = 3.0f;
    if (correctF != 0) {
        HuAudFXPlay(1279);
    } else {
        HuAudFXPlay(1280);
    }
    while (1) {
        HuPrcVSleep();
        scale = 1.0 + 2.0 * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        Hu3DModelScaleSet(modelId, scale, scale, 1.0f);
        Hu3DModelTPLvlSet(modelId, tpLvl);
        angle += 3.0f;
        if (angle >= 180.0f) {
            break;
        }
    }
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    Hu3DModelTPLvlSet(modelId, 1.0f);
    Hu3DModelScaleSet(lbl_1_bss_244, 0.0f, 0.0f, 1.0f);
    Hu3DModelAttrReset(lbl_1_bss_244, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_244, HU3D_MOTATTR_PAUSE);
    scale = 0.0f;
    tpLvl = 1.0f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        scale = 4.0 * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        Hu3DModelScaleSet(lbl_1_bss_244, scale, scale, 1.0f);
        Hu3DModelTPLvlSet(lbl_1_bss_244, tpLvl);
        angle += 6.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuPrcSleep(30);
}

/* Puts the marks on the panels taken before */
void fn_1_E474(void)
{
    s32 i;
    s32 j;
    s16 modelId;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (fn_1_E69C(j, i, 2) && (i != quizWork->type || j != quizWork->difficulty)) {
                if (fn_1_E69C(j, i, 64)) {
                    modelId = Hu3DModelLink(lbl_1_bss_248);
                } else if (fn_1_E69C(j, i, 128)) {
                    modelId = Hu3DModelLink(lbl_1_bss_246);
                }
                Hu3DModelPosSet(modelId, 100.0f * (float)j, -300.0f + (500.0f - 100.0f * (float)i), 10.0f);
                Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
                Hu3DModelCameraSet(modelId, 1);
                Hu3DModelLayerSet(modelId, 2);
            }
        }
    }
}

void fn_1_E634(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_1_E644(s32 x, s32 y, s32 flag)
{
    quizWork->panelF[x][y] |= flag;
}

void fn_1_E670(s32 x, s32 y, s32 flag)
{
    quizWork->panelF[x][y] &= ~flag;
}

/* Panel flags. 1: can be chosen, 2: taken, 4-0x20: by player 1-4, 0x40: right, 0x80: wrong */
u32 fn_1_E69C(s32 x, s32 y, s32 flag)
{
    return quizWork->panelF[x][y] & flag;
}

void fn_1_E6C0(s32 x, s32 y, s32 playerNo, s32 correctF)
{
    s32 flag;

    if (correctF != 0) {
        switch (playerNo) {
            case 0:
                flag = 4;
                break;
            case 1:
                flag = 8;
                break;
            case 2:
                flag = 0x10;
                break;
            case 3:
                flag = 0x20;
                break;
        }
        quizWork->panelF[x][y] |= flag;
    }
    if (correctF != 0) {
        quizWork->panelF[x][y] |= 0x40;
        quizWork->panelF[x][y] &= ~0x80;
    } else {
        quizWork->panelF[x][y] |= 0x80;
        quizWork->panelF[x][y] &= ~0x40;
    }
}

void fn_1_E7F4(s32 event)
{
    quizWork->event = event;
}

void fn_1_E80C(void)
{
    quizWork->event = 8;
}

/* Shows the scores */
void fn_1_E824(OMOBJ *obj)
{
    s32 i;
    s32 score;
    s32 digit100;
    s32 digit10;
    s32 digit1;

    for (i = 0; i < 4; i++) {
        score = quizWork->score[i];
        digit100 = score / 100;
        digit10 = (score - digit100 * 100) / 10;
        digit1 = score - digit100 * 100 - digit10 * 10;
        Hu3DAnimBankSet(lbl_1_bss_B4[i][0], digit100);
        Hu3DAnimBankSet(lbl_1_bss_B4[i][1], digit10);
        Hu3DAnimBankSet(lbl_1_bss_B4[i][2], digit1);
    }
    fn_1_31FCC();
}

void fn_1_E91C(void)
{
    mqFn_1CD0(2);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0000, 1, 2);
    mqFn_1DF0();
    mqFn_1C80();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0001, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0002, 1, 1);
    mqFn_1DF0();
}

s16 fn_1_EF58(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x1C0003, 1, 1);
    mqFn_1DF0();
    return mqFn_1E30(-1);
}

s16 fn_1_F084(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x1C003B, 1, 1);
    mqFn_1DF0();
    return mqFn_1E30(-1);
}

void fn_1_F1B0(void)
{
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0004, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
}

void fn_1_F3CC(s32 playerNo)
{
    char str[20];

    mqFn_1CD0(0);
    sprintf(str, "%d", playerNo + 1);
    mqFn_1E64(0, (u32)str, 0);
    mqFn_1E64(0, mqData_A0[quizWork->charNo[playerNo]], 1);
    mqFn_1BAC(0x1C0005, 1, 0);
    mqFn_1DF0();
}

void fn_1_F568(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x1C0006, 1, 2);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_F6B4(void)
{
    mqFn_1CD0(0);
    mqFn_1E64(0, mqData_A0[quizWork->charNo[quizWork->turnPlayer]], 0);
    mqFn_1BAC(0x1C0007, 1, 0);
    mqFn_1DF0();
}

void fn_1_F824(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mqData_A0[quizWork->charNo[quizWork->turnPlayer]], 0);
        mqFn_1BAC(0x1C0008, 1, 0);
        mqFn_1DF0();
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->turnPlayer]], 0);
        mqFn_1BAC(0x1C0064, 1, 3);
        mqFn_1DF0();
    }
}

void fn_1_FAF4(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1E64(1, lbl_1_data_40C[quizWork->type], 0);
        mqFn_1E64(1, lbl_1_data_3F8[quizWork->difficulty], 1);
        mqFn_1BAC(0x1C000B, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, lbl_1_data_40C[quizWork->type], 0);
        mqFn_1E64(3, lbl_1_data_3F8[quizWork->difficulty], 1);
        mqFn_1BAC(0x1C004A, 1, 3);
    }
    mqFn_1DF0();
    HuPrcSleep(30);
    mqFn_1C80();
}

void fn_1_FE40(void)
{
    char str[20];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(2);
        sprintf(str, "%d", quizWork->quizNo);
        mqFn_1E64(2, (u32)str, 0);
        mqFn_1BAC(0x1C000C, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C004B, 1, 3);
    }
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1C80();
}

void fn_1_100BC(void)
{
    char str[20];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1E64(1, mqData_A0[quizWork->charNo[quizWork->winPlayer]], 0);
        sprintf(str, "%d", quizWork->unk1C);
        mqFn_1E64(1, (u32)str, 1);
        mqFn_1BAC(0x1C000E, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->winPlayer]], 0);
        sprintf(str, "%d", quizWork->unk1C);
        mqFn_1E64(3, (u32)str, 1);
        mqFn_1BAC(0x1C004D, 1, 3);
    }
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1042C(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C0033, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C006B, 1, 3);
    }
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1065C(s32 playerNo)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mqData_A0[quizWork->charNo[playerNo]], 0);
        mqFn_1BAC(0x1C0029, 1, 0);
        mqFn_1DF0();
        mqFn_1C80();
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0061, 1, 3);
        mqFn_1DF0();
        mqFn_1C80();
    }
}

void fn_1_10934(s32 playerNo)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1E64(1, mqData_A0[quizWork->charNo[playerNo]], 0);
        mqFn_1BAC(0x1C002A, 1, 1);
        mqFn_1DF0();
        mqFn_1C80();
    }
}

void fn_1_10AE4(void)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->unk16[0]]], 0);
    mqFn_1BAC(0x1C006A, 1, 3);
    mqFn_1DF0();
}

void fn_1_10C58(void)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->unk16[0]]], 0);
    mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->unk16[1]]], 1);
    mqFn_1BAC(0x1C006C, 1, 3);
    mqFn_1DF0();
}

void fn_1_10E28(void)
{
    s32 messNo;

    messNo = frandmod(2);
    if (quizWork->unk50 == 0) {
        if (messNo != 0) {
            mqFn_1CD0(0);
            mqFn_1E64(0, mqData_A0[quizWork->charNo[quizWork->winPlayer]], 0);
            mqFn_1BAC(0x1C0029, 1, 0);
        } else {
            mqFn_1CD0(1);
            mqFn_1E64(1, mqData_A0[quizWork->charNo[quizWork->winPlayer]], 0);
            mqFn_1BAC(0x1C002A, 1, 1);
        }
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->winPlayer]], 0);
        if (messNo != 0) {
            mqFn_1BAC(0x1C0061, 1, 3);
        } else {
            mqFn_1BAC(0x1C0062, 1, 3);
        }
    }
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_112B0(void)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->unk16[0]]], 0);
    mqFn_1BAC(0x1C006A, 1, 3);
    mqFn_1DF0();
}

void fn_1_11424(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C006B, 1, 3);
    mqFn_1DF0();
}

void fn_1_1153C(void)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->unk16[0]]], 0);
    mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->unk16[1]]], 1);
    mqFn_1BAC(0x1C006C, 1, 3);
    mqFn_1DF0();
}

void fn_1_1170C(void)
{
    char str[20];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        sprintf(str, "%d", quizWork->quizNo);
        mqFn_1E64(0, (u32)str, 0);
        mqFn_1E64(0, mqData_A0[quizWork->charNo[quizWork->turnPlayer]], 1);
        mqFn_1BAC(0x1C000F, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->turnPlayer]], 0);
        mqFn_1BAC(0x1C004E, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_119FC(void)
{
    char str[20];

    mqFn_1CD0(3);
    sprintf(str, "%d", quizWork->quizNo);
    mqFn_1E64(3, (u32)str, 0);
    mqFn_1E64(3, mqData_A0[quizWork->charNo[quizWork->turnPlayer]], 1);
    mqFn_1BAC(0x1C0046, 1, 3);
    mqFn_1DF0();
}

void fn_1_11BB0(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C000A, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0049, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_11DAC(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C0008, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0047, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_11FA8(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C0009, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0048, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_121A4(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C0037, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0072, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_123A0(void)
{
    s32 playerNo;
    s32 playerNo2;

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        playerNo = quizWork->turnPlayer;
        mqFn_1E64(1, mqData_A0[quizWork->charNo[playerNo]], 0);
        mqFn_1BAC(0x1C002B, 1, 1);
    } else {
        mqFn_1CD0(3);
        playerNo2 = quizWork->turnPlayer;
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo2]], 0);
        mqFn_1BAC(0x1C0063, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1264C(s32 num1, s32 num2)
{
    char str2[20];
    char str[20];

    mqFn_1CD0(0);
    sprintf(str2, "%d", num1);
    sprintf(str, "%d", num2);
    mqFn_1E64(0, (u32)str2, 0);
    mqFn_1E64(0, (u32)str, 1);
    mqFn_1BAC(0x1C002D, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_12810(s32 num1, s32 num2)
{
    char str2[20];
    char str[20];

    mqFn_1CD0(0);
    sprintf(str2, "%d", num1);
    sprintf(str, "%d", num2);
    mqFn_1E64(0, (u32)str2, 0);
    mqFn_1E64(0, (u32)str, 1);
    mqFn_1BAC(0x1C002E, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

/* The final result */
void fn_1_129D4(void)
{
    s32 i;
    s32 j;
    s32 rank;
    s32 k;
    s32 playerNo;
    s32 tieF;
    s32 mode;
    s32 rankNum[4];
    s32 score[4];

    mode = frandmod(2);
    if (quizWork->unk50 != 0) {
        Hu3DModelAttrReset(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    } else {
        for (k = 0; k < 2; k++) {
            Hu3DModelAttrReset(lbl_1_bss_2A6[k], HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelAttrReset(lbl_1_bss_222, HU3D_ATTR_DISPOFF);
    fn_1_A838(lbl_1_data_5F8, 120, 4);
    HuAudFXPlay(1281);
    fn_1_13B54();
    if (mode == 0) {
        quizWork->unk50 = 1;
        quizWork->pauseEnableF = 0;
        fn_1_40FC();
        quizWork->pauseEnableF = 1;
        fn_1_13878();
    }
    fn_1_A838(lbl_1_data_5C0, 120, 4);
    if (fn_1_632C()) {
        playerNo = -1;
        for (i = 0; i < 4; i++) {
            if (quizWork->playerF[i] != 0) {
                if (playerNo == -1) {
                    playerNo = i;
                }
                HuAudFXPlay(lbl_1_data_3E0[quizWork->charNo[i]]);
                fn_1_A678(i, 2, 8.0f, 0);
            }
        }
        fn_1_15EF8();
        HuPrcSleep(8);
        fn_1_A748(playerNo);
        HuPrcSleep(60);
        for (i = 0; i < 4; i++) {
            if (quizWork->playerF[i] != 0) {
                fn_1_A678(i, 0, 8.0f, HU3D_MOTATTR_LOOP);
            }
        }
        return;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0, rankNum[j] = 0; i < 4; i++) {
            if (quizWork->rank[i] == 1) {
                rankNum[j]++;
            }
        }
    }
    for (j = 0, rank = 4; j < 3; j++, rank--) {
        tieF = 0;
        for (i = 0; i < 4; i++) {
            if (quizWork->rank[i] == rank) {
                if (tieF == 0) {
                    if (quizWork->playerF[i] != 0) {
                        fn_1_13D70(rank, i);
                        HuAudFXPlay(lbl_1_data_3E0[quizWork->charNo[i]]);
                        fn_1_A678(i, 2, 8.0f, 0);
                        HuPrcSleep(8);
                        fn_1_A748(i);
                        HuPrcSleep(60);
                        fn_1_A678(i, 0, 16.0f, HU3D_MOTATTR_LOOP);
                    }
                } else if (quizWork->playerF[i] != 0) {
                    fn_1_142F4(rank, i);
                    HuAudFXPlay(lbl_1_data_3E0[quizWork->charNo[i]]);
                    fn_1_A678(i, 2, 8.0f, 0);
                    HuPrcSleep(8);
                    fn_1_A748(i);
                    HuPrcSleep(60);
                    fn_1_A678(i, 0, 16.0f, HU3D_MOTATTR_LOOP);
                }
                tieF = 1;
            }
        }
    }
    HuPrcSleep(30);
    for (i = 0; i < 4; i++) {
        score[i] = quizWork->score[i];
    }
    fn_1_A97C(score, 4);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_7C[i] = -1;
    }
    for (i = 0, j = 0; i < 4; i++) {
        if (quizWork->score[i] == score[0]) {
            lbl_1_bss_7C[j] = i;
            j++;
        }
    }
    if (quizWork->playerNum == rankNum[0]) {
        fn_1_15AB0(lbl_1_bss_7C[0]);
    } else {
        switch (rankNum[0]) {
            case 1:
                fn_1_148E4(lbl_1_bss_7C[0]);
                HuAudFXPlay(lbl_1_data_3CA[quizWork->charNo[lbl_1_bss_7C[0]]]);
                fn_1_13740(lbl_1_bss_7C[0], -1, -1, -1, 7);
                HuPrcSleep(8);
                fn_1_A748(lbl_1_bss_7C[0]);
                fn_1_13740(lbl_1_bss_7C[0], -1, -1, -1, 0);
                break;
            case 2:
                fn_1_14E48(lbl_1_bss_7C[0], lbl_1_bss_7C[1]);
                HuAudFXPlay(lbl_1_data_3CA[quizWork->charNo[lbl_1_bss_7C[0]]]);
                HuAudFXPlay(lbl_1_data_3CA[quizWork->charNo[lbl_1_bss_7C[1]]]);
                fn_1_13740(lbl_1_bss_7C[0], lbl_1_bss_7C[1], -1, -1, 7);
                HuPrcSleep(8);
                fn_1_A748(lbl_1_bss_7C[0]);
                fn_1_13740(lbl_1_bss_7C[0], lbl_1_bss_7C[1], -1, -1, 0);
                break;
            case 3:
                fn_1_15424(lbl_1_bss_7C[0], lbl_1_bss_7C[1], lbl_1_bss_7C[2]);
                HuAudFXPlay(lbl_1_data_3CA[quizWork->charNo[lbl_1_bss_7C[0]]]);
                HuAudFXPlay(lbl_1_data_3CA[quizWork->charNo[lbl_1_bss_7C[1]]]);
                HuAudFXPlay(lbl_1_data_3CA[quizWork->charNo[lbl_1_bss_7C[2]]]);
                fn_1_13740(lbl_1_bss_7C[0], lbl_1_bss_7C[1], lbl_1_bss_7C[2], -1, 7);
                HuPrcSleep(8);
                fn_1_A748(lbl_1_bss_7C[0]);
                fn_1_13740(lbl_1_bss_7C[0], lbl_1_bss_7C[1], lbl_1_bss_7C[2], -1, 0);
                break;
        }
    }
    if (quizWork->unk50 == 0) {
        fn_1_1E56C();
    } else {
        fn_1_1E944();
    }
}

/* Changes the motion of up to four players */
void fn_1_13740(s32 player1, s32 player2, s32 player3, s32 player4, s32 motNo)
{
    s32 i;
    s32 playerNo;
    s32 player[4];

    player[0] = player1;
    player[1] = player2;
    player[2] = player3;
    player[3] = player4;
    for (i = 0; i < 4; i++) {
        if (player[i] != -1) {
            playerNo = player[i];
            fn_1_A678(playerNo, motNo, 8.0f, 0);
        }
    }
}

void fn_1_13878(void)
{
    mqFn_1CD0(3);
    fn_1_A4CC(3, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C003C, 1, 3);
    mqFn_1DF0();
    mqFn_1BAC(0x1C003D, 1, 3);
    fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1DF0();
    mqFn_1BAC(0x1C003E, 1, 3);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_13B54(void)
{
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0012, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1C80();
}

void fn_1_13D70(s32 rank, s32 playerNo)
{
    char str[20];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(0, lbl_1_data_8A0[rank - 1], 0);
        mqFn_1E64(0, mqData_A0[quizWork->charNo[playerNo]], 1);
        sprintf(str, "%d", quizWork->score[playerNo]);
        mqFn_1E64(0, (u32)str, 2);
        mqFn_1BAC(0x1C0013, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, lbl_1_data_8A0[rank - 1], 0);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo]], 1);
        sprintf(str, "%d", quizWork->score[playerNo]);
        mqFn_1E64(3, (u32)str, 2);
        mqFn_1BAC(0x1C003F, 1, 3);
        mqFn_1DF0();
        mqFn_1C80();
    }
}

void fn_1_142F4(s32 rank, s32 playerNo)
{
    char str[20];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(1, lbl_1_data_8A0[rank - 1], 0);
        mqFn_1E64(1, mqData_A0[quizWork->charNo[playerNo]], 1);
        sprintf(str, "%d", quizWork->score[playerNo]);
        mqFn_1E64(1, (u32)str, 2);
        mqFn_1BAC(0x1C0014, 1, 1);
        mqFn_1DF0();
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, lbl_1_data_8A0[rank - 1], 0);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo]], 1);
        sprintf(str, "%d", quizWork->score[playerNo]);
        mqFn_1E64(3, (u32)str, 2);
        mqFn_1BAC(0x1C0040, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    }
}

void fn_1_148E4(s32 playerNo)
{
    char str[20];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(1, mqData_A0[quizWork->charNo[playerNo]], 0);
        sprintf(str, "%d", quizWork->score[playerNo]);
        mqFn_1E64(1, (u32)str, 1);
        mqFn_1BAC(0x1C0015, 1, 1);
        mqFn_1DF0();
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo]], 0);
        sprintf(str, "%d", quizWork->score[playerNo]);
        mqFn_1E64(3, (u32)str, 1);
        mqFn_1BAC(0x1C0041, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    }
}

void fn_1_14E48(s32 player1, s32 player2)
{
    char str[20];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(0, mqData_A0[quizWork->charNo[player1]], 0);
        mqFn_1E64(0, mqData_A0[quizWork->charNo[player2]], 1);
        sprintf(str, "%d", quizWork->score[player1]);
        mqFn_1E64(0, (u32)str, 2);
        mqFn_1BAC(0x1C0016, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[player1]], 0);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[player2]], 1);
        sprintf(str, "%d", quizWork->score[player1]);
        mqFn_1E64(3, (u32)str, 2);
        mqFn_1BAC(0x1C0042, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

void fn_1_15424(s32 player1, s32 player2, s32 player3)
{
    char str[20];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(0, mqData_A0[quizWork->charNo[player1]], 0);
        mqFn_1E64(0, mqData_A0[quizWork->charNo[player2]], 1);
        mqFn_1E64(0, mqData_A0[quizWork->charNo[player3]], 2);
        sprintf(str, "%d", quizWork->score[player1]);
        mqFn_1E64(0, (u32)str, 3);
        mqFn_1BAC(0x1C0017, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[player1]], 0);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[player2]], 1);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[player3]], 2);
        sprintf(str, "%d", quizWork->score[player1]);
        mqFn_1E64(3, (u32)str, 3);
        mqFn_1BAC(0x1C0043, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}
