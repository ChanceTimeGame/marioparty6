/* @@HEAD@@ */
/* The four players: models, motions, movement and bracket queries */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);
#include "REL/mgmtournamentdll/mgmtournament.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/hsfex.h"
#include "humath.h"
#include "string.h"

/* frandmod is called unprototyped: game/frand.h stays out of this file */

/* .bss is laid out in reverse definition order */
OMOBJ *lbl_1_bss_114[4];
HU3D_PARMANID lbl_1_bss_10C[4];
s16 lbl_1_bss_10A;
s16 lbl_1_bss_108;

s32 lbl_1_data_510[13] = {
    0x930000, 0x930001, 0x930002, 0x930003, 0x930004, 0x8E0078, 0x930006,
    0x930028, 0x930024, 0x930025, 0x930022, 0x930016, 0x930077,
};
float lbl_1_data_544 = 6.0f;
HuVecF lbl_1_data_548[4] = {
    { -300.0f, -1550.0f, 1600.0f }, { -100.0f, -1550.0f, 1600.0f }, { 100.0f, -1550.0f, 1600.0f }, { 300.0f, -1550.0f, 1600.0f },
};
MGT_MOTION lbl_1_data_578[14] = {
    { 0, 0.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 0, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 1, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 2, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 3, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 4, 0.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 6, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 7, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 8, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 9, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 10, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 11, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 12, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 5, 8.0f, HU3D_MOTATTR_LOOP, TRUE, TRUE },
};

/* @@PART1@@ */
void fn_1_6278(OMOBJ *obj, s16 motNo)
{
    MGT_PLAYER *player = obj->data;
    s16 motId;

    if (player->playerNo < 0 || player->playerNo >= 4 || motNo < 0 || motNo >= 14) {
        return;
    }
    if (player->motNo != motNo) {
        motId = lbl_1_data_578[motNo].motId;
        if (motId != -1) {
            if (lbl_1_data_578[motNo].shiftTime <= 1.0f) {
                CharMotionSet(player->charNo, obj->mtnId[motId]);
                Hu3DModelAttrReset(obj->mdlId[0], Hu3DModelMotionAttrGet(obj->mdlId[0]) | HU3D_MOTATTR);
                CharModelAttrSet(player->charNo, lbl_1_data_578[motNo].attr);
            } else {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                CharMotionShiftSet(player->charNo, obj->mtnId[motId], 0.0f, lbl_1_data_578[motNo].shiftTime, lbl_1_data_578[motNo].attr);
            }
            if (lbl_1_data_578[motNo].loopF) {
                Hu3DMotionAttrSet(obj->mtnId[motId], 1);
            } else {
                Hu3DMotionAttrSet(obj->mtnId[motId], 1);
            }
            CharModelVoiceFlagSet(player->charNo, lbl_1_data_578[motNo].voiceF);
        }
        player->motNo = motNo;
        if (player->motNo == 0) {
            player->motNo = 1;
        }
    }
}

void fn_1_64A8(void)
{
    s16 round = fn_1_A42C();
    s16 i;

    for (i = 0; i < 4; i++) {
        if (round == 0) {
            if (MgModeWorkInt[i] == 0) {
                GwPlayerConf[i].grpNo = 0;
            } else if (MgModeWorkInt[i] == 1) {
                GwPlayerConf[i].grpNo = 1;
            } else {
                GwPlayerConf[i].grpNo = 2;
            }
        } else if (round == 1) {
            if (MgModeWorkInt[i] == 2) {
                GwPlayerConf[i].grpNo = 0;
            } else if (MgModeWorkInt[i] == 3) {
                GwPlayerConf[i].grpNo = 1;
            } else {
                GwPlayerConf[i].grpNo = 2;
            }
        } else if (round == 2) {
            if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                GwPlayerConf[i].grpNo = 0;
            } else if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                GwPlayerConf[i].grpNo = 1;
            } else {
                GwPlayerConf[i].grpNo = 2;
            }
        } else {
            if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                GwPlayerConf[i].grpNo = 0;
            } else if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                GwPlayerConf[i].grpNo = 1;
            } else {
                GwPlayerConf[i].grpNo = 2;
            }
        }
    }
}

void fn_1_68A4(HuVecF *dst, HuVecF *start, HuVecF *end, float maxTime, float time)
{
    float timeTbl[4];
    float value[4];

    timeTbl[0] = -1.0f * maxTime;
    timeTbl[1] = 0.0f;
    timeTbl[2] = maxTime;
    timeTbl[3] = 2.0f * maxTime;
    time = maxTime * HuSin(90.0f * (time / maxTime));
    value[0] = start->x;
    value[1] = start->x;
    value[2] = end->x;
    value[3] = end->x;
    dst->x = InterpolateBMLine(value, timeTbl, time);
    value[0] = start->y;
    value[1] = start->y;
    value[2] = end->y;
    value[3] = end->y;
    dst->y = InterpolateBMLine(value, timeTbl, time);
    value[0] = start->z;
    value[1] = start->z;
    value[2] = end->z;
    value[3] = end->z;
    dst->z = InterpolateBMLine(value, timeTbl, time);
}

BOOL fn_1_6A24(void)
{
    s16 round = fn_1_A42C();
    s16 comNum = 0;
    s16 i;
    MGT_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_114[i]->data;
        if (round == 0) {
            if (MgModeWorkInt[i] == 0 && player->comF) {
                comNum++;
            }
            if (MgModeWorkInt[i] == 1 && player->comF) {
                comNum++;
            }
        } else if (round == 1) {
            if (MgModeWorkInt[i] == 2 && player->comF) {
                comNum++;
            }
            if (MgModeWorkInt[i] == 3 && player->comF) {
                comNum++;
            }
        } else if (round == 2) {
            if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1) && player->comF) {
                comNum++;
            }
            if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3) && player->comF) {
                comNum++;
            }
        } else {
            if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1) && player->comF) {
                comNum++;
            }
            if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3) && player->comF) {
                comNum++;
            }
        }
    }
    if (comNum >= 2) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_6D78(void)
{
    s16 round = fn_1_A42C();
    s16 i;
    s16 playerNo1;
    s16 playerNo2;
    MGT_PLAYER *player1;
    MGT_PLAYER *player2;

    for (i = 0; i < 4; i++) {
        if (round == 0) {
            if (MgModeWorkInt[i] == 0) {
                playerNo1 = i;
            } else if (MgModeWorkInt[i] == 1) {
                playerNo2 = i;
            }
        } else if (round == 1) {
            if (MgModeWorkInt[i] == 2) {
                playerNo1 = i;
            } else if (MgModeWorkInt[i] == 3) {
                playerNo2 = i;
            }
        } else if (round == 2) {
            if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                playerNo1 = i;
            } else if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                playerNo2 = i;
            }
        } else {
            if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                playerNo1 = i;
            } else if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                playerNo2 = i;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (!CheckFlag(FLAGNUM(FLAG_GROUP_COMMON, 15))) {
            GwPlayer[i].mgCoinBonus = 0;
        }
    }
    player1 = lbl_1_bss_114[playerNo1]->data;
    player2 = lbl_1_bss_114[playerNo2]->data;
    if (player1->comDif > player2->comDif) {
        round = player1->comDif - player2->comDif;
        if (round == 1) {
            round = 65;
        } else if (round == 2) {
            round = 75;
        } else {
            round = 85;
        }
        if (frandmod(100) < round) {
            round = playerNo1;
        } else {
            round = playerNo2;
        }
    } else if (player2->comDif > player1->comDif) {
        round = player2->comDif - player1->comDif;
        if (round == 1) {
            round = 65;
        } else if (round == 2) {
            round = 75;
        } else {
            round = 85;
        }
        if (frandmod(100) < round) {
            round = playerNo2;
        } else {
            round = playerNo1;
        }
    } else {
        round = 50;
        if (frandmod(100) < round) {
            round = playerNo1;
        } else {
            round = playerNo2;
        }
    }
    if (!CheckFlag(FLAGNUM(FLAG_GROUP_COMMON, 15))) {
        GwPlayer[round].mgCoinBonus = 10;
    }
}

/* @@PART2@@ */
/* 0x71E8 to 0xD544. Data still to define here, before its first user:
 * data_710 (0x50), 760, 790, 7C0, 7F0 (HuVecF[4] each), 820 (HuVecF[2]), 838 (HuVecF). */
/* @@END@@ */
