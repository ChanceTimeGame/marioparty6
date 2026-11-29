/* @@HEAD@@ */
#include "REL/mdpresultdll.h"
#include "game/armem.h"
/* Retail calls these unprototyped (extsh on s16 arguments) */
#define HuAudFXPanning HuAudFXPanning_proto
#define HuAudFXVolSet HuAudFXVolSet_proto
#define HuAudFXPlayPan HuAudFXPlayPan_proto
#define HuAudFXPlayVolPan HuAudFXPlayVolPan_proto
#include "game/audio.h"
#undef HuAudFXPanning
#undef HuAudFXVolSet
#undef HuAudFXPlayPan
#undef HuAudFXPlayVolPan
void HuAudFXPanning();
s32 HuAudFXVolSet();
int HuAudFXPlayPan();
int HuAudFXPlayVolPan();
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"
#include "stdio.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
HU3D_LIGHTID lbl_1_bss_130E[2];
HUWINID lbl_1_bss_1304[5];
MDPRESULT_CAMERA lbl_1_bss_12BC;
s32 lbl_1_bss_12B0[3];
u32 lbl_1_bss_12A0[4];
s32 lbl_1_bss_129C;
s32 lbl_1_bss_1298;
MDPRESULT_RULE lbl_1_bss_1278;
MDPRESULT_CONF lbl_1_bss_1248[4];
ANIMDATA *lbl_1_bss_11AC[39];
HUSPR_GROUPID lbl_1_bss_11A0[6];
HUSPRID lbl_1_bss_117C[18];
MDPRESULT_SCORE lbl_1_bss_10D4[4];
s16 lbl_1_bss_10CC[4];
HuVecF lbl_1_bss_109C[4];
MDPRESULT_ORBIT lbl_1_bss_F9C[4];
MDPRESULT_PATH lbl_1_bss_D9C[8];
MDPRESULT_BGOBJ lbl_1_bss_ADC[11];
MDPRESULT_COLOR lbl_1_bss_ABC[4];
MDPRESULT_FADE lbl_1_bss_AAC[4];
MDPRESULT_PATH lbl_1_bss_8EC[7];
MDPRESULT_GLITTER lbl_1_bss_8AC[4];
MDPRESULT_81C lbl_1_bss_81C[9];
MDPRESULT_71C lbl_1_bss_71C[4];
MDPRESULT_SPRGRP lbl_1_bss_714;
s16 lbl_1_bss_70C[4];
s16 lbl_1_bss_66C[80];
s16 lbl_1_bss_3D2[333];
s16 lbl_1_bss_21A[220];
s16 lbl_1_bss_62[220];
s16 lbl_1_bss_60;
s32 lbl_1_bss_5C;
s16 lbl_1_bss_5A;
s16 lbl_1_bss_58;
s16 lbl_1_bss_56;
s16 lbl_1_bss_54;
float lbl_1_bss_50;
float lbl_1_bss_4C;
s16 lbl_1_bss_4A;
s16 lbl_1_bss_48;
float lbl_1_bss_44;
u32 lbl_1_bss_40; /* unreferenced; retail .bss has 4 bytes here */
OMOBJ *lbl_1_bss_3C;
OMOBJ *lbl_1_bss_38;
OMOBJ *lbl_1_bss_34;
OMOBJ *lbl_1_bss_30;
OMOBJ *lbl_1_bss_2C;
OMOBJ *lbl_1_bss_28;
OMOBJ *lbl_1_bss_24;
OMOBJ *lbl_1_bss_20;
OMOBJ *lbl_1_bss_1C;
OMOBJ *lbl_1_bss_18;
OMOBJ *lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
OMOBJ *lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

HuVecF lbl_1_data_0[16] = {
    { -270.0f, 0.0f, -200.0f },
    { -90.0f, 0.0f, -200.0f },
    { 90.0f, 0.0f, -200.0f },
    { 270.0f, 0.0f, -200.0f },
    { -180.0f, 0.0f, -200.0f },
    { 180.0f, 0.0f, -200.0f },
    { -180.0f, 0.0f, -200.0f },
    { 180.0f, 0.0f, -200.0f },
    { -270.0f, 65.0f, -200.0f },
    { -90.0f, 65.0f, -200.0f },
    { 90.0f, 65.0f, -200.0f },
    { 270.0f, 65.0f, -200.0f },
    { -250.0f, 65.0f, -200.0f },
    { -110.0f, 65.0f, -200.0f },
    { 110.0f, 65.0f, -200.0f },
    { 250.0f, 65.0f, -200.0f },
};
s32 lbl_1_data_C0[39] = {
    DATANUM(DATA_mdpresult, 82), DATANUM(DATA_mdpresult, 83), DATANUM(DATA_mdpresult, 84), DATANUM(DATA_mdpresult, 85),
    DATANUM(DATA_mdpresult, 86), DATANUM(DATA_mdpresult, 87), DATANUM(DATA_mdpresult, 88), DATANUM(DATA_mdpresult, 89),
    DATANUM(DATA_mdpresult, 90), DATANUM(DATA_mdpresult, 91), DATANUM(DATA_mdpresult, 76), DATANUM(DATA_mdpresult, 77),
    DATANUM(DATA_mdpresult, 78), DATANUM(DATA_mdpresult, 99), DATANUM(DATA_mdpresult, 100), DATANUM(DATA_mdpresult, 97),
    DATANUM(DATA_mdpresult, 98), DATANUM(DATA_mdpresult, 111), DATANUM(DATA_mdpresult, 105), DATANUM(DATA_mdpresult, 106),
    DATANUM(DATA_mdpresult, 107), DATANUM(DATA_mdpresult, 108), DATANUM(DATA_mdpresult, 110), DATANUM(DATA_mdpresult, 109),
    DATANUM(DATA_mdpresult, 112), DATANUM(DATA_mdpresult, 113), DATANUM(DATA_mdpresult, 114), DATANUM(DATA_mdpresult, 115),
    DATANUM(DATA_mdpresult, 101), DATANUM(DATA_mdpresult, 92), DATANUM(DATA_mdpresult, 93), DATANUM(DATA_mdpresult, 94),
    DATANUM(DATA_mdpresult, 95), DATANUM(DATA_mdpresult, 102), DATANUM(DATA_mdpresult, 103), DATANUM(DATA_mdpresult, 104),
    DATANUM(DATA_mdpresult, 74), DATANUM(DATA_mdpresult, 75), DATANUM(DATA_mdpresult, 117),
};
s16 lbl_1_data_15C[6] = { 3, 3, 3, 3, 5, 1 };
MDPRESULT_SPRDATA lbl_1_data_168[18] = {
    { 0, 0, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 0, 1, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 0, 2, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 0, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 1, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 2, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 0, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 1, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 2, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 3, 0, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 3, 1, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 3, 2, 0, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 4, 0, 36, 0, 0, 288.0f, 90.0f, 1.0f, 1.0f, 0.0f },
    { 4, 1, 29, 0, 0, 288.0f, 410.0f, 1.0f, 1.0f, 0.0f },
    { 4, 2, 31, 5, 0, 138.0f, 320.0f, -1.0f, 1.0f, 0.0f },
    { 4, 3, 31, 5, 0, 438.0f, 320.0f, 1.0f, 1.0f, 0.0f },
    { 4, 4, 37, 0, 0, 288.0f, 90.0f, 1.0f, 1.0f, 0.0f },
    { 5, 0, 38, 0, 0, 288.0f, 240.0f, 10.0f, 10.0f, 0.0f },
};
s16 lbl_1_data_3A8[6] = { 12, 12, 12, 12, 12, 10 };
s16 lbl_1_data_3B4[6][12][4] = {
    {
        { 0, 0, 14, 42 }, { 1, 0, 14, 43 }, { 2, 0, 14, 44 }, { 3, 0, 14, 45 },
        { 4, 0, 14, 46 }, { 5, 0, 14, 47 }, { 6, 0, 14, 61 }, { 7, 0, 14, 49 },
        { 8, 0, 14, 63 }, { 9, 0, 14, 62 }, { 11, 0, 14, 50 }, { 10, 0, 14, 51 },
    },
    {
        { 0, 0, 14, 42 }, { 1, 0, 14, 43 }, { 2, 0, 14, 44 }, { 3, 0, 14, 45 },
        { 4, 0, 14, 46 }, { 5, 0, 14, 47 }, { 6, 0, 14, 61 }, { 7, 0, 14, 49 },
        { 8, 0, 14, 63 }, { 9, 0, 14, 62 }, { 11, 0, 14, 50 }, { 10, 0, 14, 51 },
    },
    {
        { 0, 0, 14, 42 }, { 1, 0, 14, 43 }, { 2, 0, 14, 44 }, { 3, 0, 14, 45 },
        { 4, 0, 14, 46 }, { 5, 0, 14, 47 }, { 6, 0, 14, 61 }, { 7, 0, 14, 49 },
        { 8, 0, 14, 63 }, { 9, 0, 14, 62 }, { 11, 0, 14, 50 }, { 10, 0, 14, 51 },
    },
    {
        { 0, 0, 14, 42 }, { 1, 0, 14, 43 }, { 2, 0, 14, 44 }, { 3, 0, 14, 45 },
        { 4, 0, 14, 46 }, { 5, 0, 14, 47 }, { 6, 0, 14, 61 }, { 7, 0, 14, 49 },
        { 8, 0, 14, 63 }, { 9, 0, 14, 62 }, { 11, 0, 14, 50 }, { 10, 0, 14, 51 },
    },
    {
        { 0, 0, 14, 42 }, { 1, 0, 14, 43 }, { 2, 0, 14, 44 }, { 3, 0, 14, 45 },
        { 4, 0, 14, 46 }, { 5, 0, 14, 47 }, { 6, 0, 14, 61 }, { 7, 0, 14, 49 },
        { 8, 0, 14, 63 }, { 9, 0, 14, 62 }, { 11, 0, 14, 50 }, { 10, 0, 14, 51 },
    },
    {
        { 0, 0, 14, 42 }, { 1, 0, 14, 43 }, { 2, 0, 14, 44 }, { 3, 0, 14, 45 },
        { 4, 0, 14, 46 }, { 5, 0, 14, 47 }, { 6, 0, 14, 61 }, { 7, 0, 14, 49 },
        { 8, 0, 14, 63 }, { 9, 0, 14, 62 }, { 11, 0, 14, 50 }, { 10, 0, 14, 51 },
    },
};
s32 lbl_1_data_5F4[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
s32 lbl_1_data_620 = -1;

/* .data placement: lbl_1_data_646/_64C are defined in PART1 after MdPResultWinCallback (its
   string is lbl_1_data_624). Every later .data item (strings, lbl_1_data_684, _754.., _75C,
   _76C) is defined by the part whose function first uses it. */

/* @@PART1@@ */
void MdPResultCharSePlay(s16 charNo, s16 type)
{
    s16 seTbl[2][11] = {
        { 0x389, 0x387, 0x393, 0x39B, 0x397, 0x381, 0x399, 0x383, 0x396, 0x38F, 0x385 },
        { 0x38A, 0x388, 0x394, 0x39C, 0x398, 0x382, 0x39A, 0x384, 0x395, 0x390, 0x386 }
    };
    if (charNo < 0 || charNo > 11) {
        return;
    }
    HuAudFXPlay(seTbl[type][charNo]);
}

void MdPResultWinCallback(HUWINID winId, u32 mess, s16 no)
{
    s32 messTbl[2] = { 0xE0000, -1 };
    s32 seTbl[16] = {
        0x3B5, 0x3B6, 0x3B7, 0x3B8, 0x3B9, 0x3BA, 0x3BB, -1,
        0x3AD, 0x3AE, 0x3AF, 0x3B0, 0x3B1, 0x3B2, 0x3B3, -1
    };
    s16 i;
    no--;
    OSReport("# ========== win callback :: %d\n", no);
    if (lbl_1_data_620 != mess) {
        lbl_1_data_620 = mess;
        for (i = 0;; i++) {
            if (messTbl[i] == -1) {
                HuAudFXPlay(seTbl[no]);
                break;
            }
            if (mess == messTbl[i]) {
                if (no >= 8) {
                    HuAudFXPlayPan(seTbl[no], 80);
                } else {
                    HuAudFXPlayPan(seTbl[no], 48);
                }
                break;
            }
        }
    }
}

s16 lbl_1_data_646[2] = { -1, -1 };
s32 lbl_1_data_64C[2] = { -1, -1 };

u32 MdPResultPairMesGet(s16 a, s16 b)
{
    s8 pairTbl[55][2] = {
        { 0, 1 }, { 0, 2 }, { 0, 3 }, { 0, 4 }, { 0, 5 }, { 0, 6 }, { 0, 7 }, { 0, 8 }, { 0, 9 }, { 0, 10 },
        { 1, 2 }, { 1, 3 }, { 1, 4 }, { 1, 5 }, { 1, 6 }, { 1, 7 }, { 1, 8 }, { 1, 9 }, { 1, 10 },
        { 2, 3 }, { 2, 4 }, { 2, 5 }, { 2, 6 }, { 2, 7 }, { 2, 8 }, { 2, 9 }, { 2, 10 },
        { 3, 4 }, { 3, 5 }, { 3, 6 }, { 3, 7 }, { 3, 8 }, { 3, 9 }, { 3, 10 },
        { 4, 5 }, { 4, 6 }, { 4, 7 }, { 4, 8 }, { 4, 9 }, { 4, 10 },
        { 5, 6 }, { 5, 7 }, { 5, 8 }, { 5, 9 }, { 5, 10 },
        { 6, 7 }, { 6, 8 }, { 6, 9 }, { 6, 10 },
        { 7, 8 }, { 7, 9 }, { 7, 10 },
        { 8, 9 }, { 8, 10 },
        { 9, 10 }
    };
    s8 i;
    for (i = 0; i < 55; i++) {
        if (a == pairTbl[i][0] && b == pairTbl[i][1]) {
            break;
        }
        if (a == pairTbl[i][1] && b == pairTbl[i][0]) {
            break;
        }
    }
    if (i == 55) {
        return 0x30037;
    }
    return i + 0x30000;
}

void MdPResultScoreInit(void)
{
    MDPRESULT_RULE *rule = &lbl_1_bss_1278;
    s16 order[4];
    s16 i;
    s16 num0;
    s16 num1;
    MDPRESULT_CONF *conf;
    rule->boardNo = GwSystem.boardNo;
    rule->turnMax = GwSystem.turnMax;
    rule->bonusStarF = GwSystem.bonusStarF;
    rule->tagF = GwSystem.tagF;
    if (rule->tagF == 1) {
        num0 = num1 = 0;
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].team == 0) {
                order[num0++] = i;
            } else {
                order[2 + num1++] = i;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            order[i] = i;
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_10CC[i] = order[i];
    }
    for (i = 0, conf = lbl_1_bss_1248; i < 4; i++, conf++) {
        conf->playerNo = order[i];
        conf->grpNo = GwPlayerConf[conf->playerNo].grpNo;
        conf->comF = GwPlayerConf[conf->playerNo].type;
        conf->comDif = GwPlayerConf[conf->playerNo].comDif;
        conf->charNo = GwPlayerConf[conf->playerNo].charNo;
        conf->padNo = GwPlayerConf[conf->playerNo].padNo;
    }
    rule->charMes[0] = lbl_1_data_5F4[lbl_1_bss_1248[0].charNo];
    rule->charMes[1] = lbl_1_data_5F4[lbl_1_bss_1248[1].charNo];
    rule->charMes[2] = lbl_1_data_5F4[lbl_1_bss_1248[2].charNo];
    rule->charMes[3] = lbl_1_data_5F4[lbl_1_bss_1248[3].charNo];
    rule->pairMes[0] = MdPResultPairMesGet(lbl_1_bss_1248[0].charNo, lbl_1_bss_1248[1].charNo);
    rule->pairMes[1] = MdPResultPairMesGet(lbl_1_bss_1248[2].charNo, lbl_1_bss_1248[3].charNo);
    if (rule->tagF == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_10D4[i].playerNo = i;
            lbl_1_bss_10D4[i].teamNo = 0;
            lbl_1_bss_10D4[i].no = i;
            lbl_1_bss_10D4[i].star = GwPlayer[order[i]].star;
            lbl_1_bss_10D4[i].handicap = GwPlayer[order[i]].handicap;
            lbl_1_bss_10D4[i].coin = GwPlayer[order[i]].coin;
            lbl_1_bss_10D4[i].coinTotalMg = GwPlayer[order[i]].coinTotalMg;
            lbl_1_bss_10D4[i].capsuleUseNum = GwPlayer[order[i]].capsuleUseNum;
            lbl_1_bss_10D4[i].hatenaMasuNum = GwPlayer[order[i]].hatenaMasuNum;
            lbl_1_bss_10D4[i].star2 = GwPlayer[order[i]].star;
            lbl_1_bss_10D4[i].coin2 = GwPlayer[order[i]].coin;
            lbl_1_bss_10D4[i].coinTotalMg2 = GwPlayer[order[i]].coinTotalMg;
            lbl_1_bss_10D4[i].capsuleUseNum2 = GwPlayer[order[i]].capsuleUseNum;
            lbl_1_bss_10D4[i].plusMasuNum = GwPlayer[order[i]].plusMasuNum;
            lbl_1_bss_10D4[i].minusMasuNum = GwPlayer[order[i]].minusMasuNum;
            lbl_1_bss_10D4[i].capsuleMasuNum = GwPlayer[order[i]].capsuleMasuNum;
            lbl_1_bss_10D4[i].hatenaMasuNum2 = GwPlayer[order[i]].hatenaMasuNum;
            lbl_1_bss_10D4[i].kettouMasuNum = GwPlayer[order[i]].kettouMasuNum;
            lbl_1_bss_10D4[i].miracleMasuNum = GwPlayer[order[i]].miracleMasuNum;
            lbl_1_bss_10D4[i].koopaMasuNum = GwPlayer[order[i]].koopaMasuNum;
            lbl_1_bss_10D4[i].donkeyMasuNum = GwPlayer[order[i]].donkeyMasuNum;
        }
    } else {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_10D4[i].star = 0;
            lbl_1_bss_10D4[i].handicap = 0;
        }
        for (i = 0; i < 2; i++) {
            lbl_1_bss_10D4[i].playerNo = order[i * 2];
            lbl_1_bss_10D4[i].teamNo = i;
            lbl_1_bss_10D4[i].no = i;
            lbl_1_bss_10D4[i].star = GwPlayer[order[i * 2]].star + GwPlayer[order[i * 2 + 1]].star;
            lbl_1_bss_10D4[i].handicap = GwPlayer[order[i * 2]].handicap + GwPlayer[order[i * 2 + 1]].handicap;
            lbl_1_bss_10D4[i].coin = GwPlayer[order[i * 2]].coin + GwPlayer[order[i * 2 + 1]].coin;
            lbl_1_bss_10D4[i].coinTotalMg = GwPlayer[order[i * 2]].coinTotalMg + GwPlayer[order[i * 2 + 1]].coinTotalMg;
            lbl_1_bss_10D4[i].capsuleUseNum = GwPlayer[order[i * 2]].capsuleUseNum + GwPlayer[order[i * 2 + 1]].capsuleUseNum;
            lbl_1_bss_10D4[i].hatenaMasuNum = GwPlayer[order[i * 2]].hatenaMasuNum + GwPlayer[order[i * 2 + 1]].hatenaMasuNum;
            lbl_1_bss_10D4[i].star2 = GwPlayer[order[i * 2]].star + GwPlayer[order[i * 2 + 1]].star;
            lbl_1_bss_10D4[i].coin2 = GwPlayer[order[i * 2]].coin + GwPlayer[order[i * 2 + 1]].coin;
            lbl_1_bss_10D4[i].coinTotalMg2 = GwPlayer[order[i * 2]].coinTotalMg + GwPlayer[order[i * 2 + 1]].coinTotalMg;
            lbl_1_bss_10D4[i].capsuleUseNum2 = GwPlayer[order[i * 2]].capsuleUseNum + GwPlayer[order[i * 2 + 1]].capsuleUseNum;
            lbl_1_bss_10D4[i].plusMasuNum = GwPlayer[order[i * 2]].plusMasuNum + GwPlayer[order[i * 2 + 1]].plusMasuNum;
            lbl_1_bss_10D4[i].minusMasuNum = GwPlayer[order[i * 2]].minusMasuNum + GwPlayer[order[i * 2 + 1]].minusMasuNum;
            lbl_1_bss_10D4[i].capsuleMasuNum = GwPlayer[order[i * 2]].capsuleMasuNum + GwPlayer[order[i * 2 + 1]].capsuleMasuNum;
            lbl_1_bss_10D4[i].hatenaMasuNum2 = GwPlayer[order[i * 2]].hatenaMasuNum + GwPlayer[order[i * 2 + 1]].hatenaMasuNum;
            lbl_1_bss_10D4[i].kettouMasuNum = GwPlayer[order[i * 2]].kettouMasuNum + GwPlayer[order[i * 2 + 1]].kettouMasuNum;
            lbl_1_bss_10D4[i].miracleMasuNum = GwPlayer[order[i * 2]].miracleMasuNum + GwPlayer[order[i * 2 + 1]].miracleMasuNum;
            lbl_1_bss_10D4[i].koopaMasuNum = GwPlayer[order[i * 2]].koopaMasuNum + GwPlayer[order[i * 2 + 1]].koopaMasuNum;
            lbl_1_bss_10D4[i].donkeyMasuNum = GwPlayer[order[i * 2]].donkeyMasuNum + GwPlayer[order[i * 2 + 1]].donkeyMasuNum;
        }
    }
}

void MdPResultCameraJump(MDPRESULT_CAMERA *camera)
{
    memcpy(&camera->center, &camera->centerEnd, sizeof(HuVecF));
    memcpy(&camera->rot, &camera->rotEnd, sizeof(HuVecF));
    camera->zoom = camera->zoomEnd;
}

void MdPResultCameraStop(MDPRESULT_CAMERA *camera)
{
    memcpy(&camera->centerEnd, &camera->center, sizeof(HuVecF));
    memcpy(&camera->rotEnd, &camera->rot, sizeof(HuVecF));
    camera->zoomEnd = camera->zoom;
}

void MdPResultCameraSmooth(MDPRESULT_CAMERA *camera, float speed)
{
    fn_1_1FB50(&camera->center, &camera->centerEnd, speed);
    fn_1_1FB50(&camera->rot, &camera->rotEnd, speed);
    camera->zoom = fn_1_1F8BC(camera->zoom, camera->zoomEnd, speed);
}

void MdPResultCameraFuncSet(MDPRESULT_CAMERA_FUNC func)
{
    MDPRESULT_CAMERA *camera = &lbl_1_bss_12BC;
    camera->func = func;
}

void MdPResultCameraFuncCall(OMOBJ *obj, MDPRESULT_CAMERA *camera)
{
    if (camera->func) {
        camera->func(obj, camera);
    }
}

void MdPResultCameraUnk42Set(s16 value)
{
    MDPRESULT_CAMERA *camera = &lbl_1_bss_12BC;
    camera->unk42 = value;
}

void MdPResultCameraUpdate(OMOBJ *obj)
{
    MDPRESULT_CAMERA *camera = &lbl_1_bss_12BC;
    MdPResultCameraFuncCall(obj, camera);
    Center.x = camera->center.x;
    Center.y = camera->center.y;
    Center.z = camera->center.z;
    CRot.x = camera->rot.x;
    CRot.y = camera->rot.y;
    CRot.z = camera->rot.z;
    CZoom = camera->zoom;
    omOutView(obj);
}

void MdPResultCameraInit(MDPRESULT_CAMERA_FUNC func)
{
    MDPRESULT_CAMERA *camera = &lbl_1_bss_12BC;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 30.0f, 10.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    memset(camera, 0, sizeof(MDPRESULT_CAMERA));
    camera->func = func;
    camera->center.x = 0.0f;
    camera->center.y = 65.0f;
    camera->center.z = -800.0f;
    camera->rot.x = -7.25f;
    camera->rot.y = 0.0f;
    camera->rot.z = 0.0f;
    camera->zoom = 2650.0f;
    camera->obj = omAddObjEx(lbl_1_bss_0, 0x100, 0, 0, -1, MdPResultCameraUpdate);
}

void MdPResultCameraKill(void)
{
    MDPRESULT_CAMERA *camera = &lbl_1_bss_12BC;
    Hu3DCameraKill(HU3D_CAM0);
    if (camera->obj) {
        omDelObjEx(lbl_1_bss_0, camera->obj);
    }
    camera->obj = NULL;
}

void MdPResultLightInit(void)
{
    HuVecF pos[2] = { { 0.0f, 1.0f, 1.0f }, { -1.0f, 1.0f, -1.0f } };
    HuVecF dir[2] = { { 0.0f, -1.0f, -1.0f }, { 1.0f, -1.0f, -1.0f } };
    GXColor color = { 255, 255, 255, 128 };
    lbl_1_bss_130E[0] = Hu3DGLightCreateV(&pos[0], &dir[0], &color);
    Hu3DGLightInfinitytSet(lbl_1_bss_130E[0]);
    Hu3DGLightStaticSet(lbl_1_bss_130E[0], TRUE);
    lbl_1_bss_130E[1] = Hu3DGLightCreateV(&pos[1], &dir[1], &color);
    Hu3DGLightInfinitytSet(lbl_1_bss_130E[1]);
    Hu3DGLightStaticSet(lbl_1_bss_130E[1], TRUE);
}

void MdPResultLightKill(void)
{
    Hu3DGLightKill(lbl_1_bss_130E[0]);
    Hu3DGLightKill(lbl_1_bss_130E[1]);
}

void MdPResultWinOpen(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOn(lbl_1_bss_1304[winNo]);
    } else {
        HuWinExOpen(lbl_1_bss_1304[winNo]);
    }
}

void MdPResultWinClose(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOff(lbl_1_bss_1304[winNo]);
    } else {
        HuWinExClose(lbl_1_bss_1304[winNo]);
    }
}

void MdPResultWinWait(s16 winNo)
{
    HuWinMesWait(lbl_1_bss_1304[winNo]);
}

s16 MdPResultWinChoiceGet(s16 winNo, s16 noCancel)
{
    if (noCancel) {
        HuWinAttrSet(lbl_1_bss_1304[winNo], HUWIN_ATTR_NOCANCEL);
    } else {
        HuWinAttrReset(lbl_1_bss_1304[winNo], HUWIN_ATTR_NOCANCEL);
    }
    return HuWinChoiceGet(lbl_1_bss_1304[winNo], -1);
}

void MdPResultWinMesSet(s16 winNo, s32 mess, s16 speed)
{
    HuWinAttrSet(lbl_1_bss_1304[winNo], HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSet(lbl_1_bss_1304[winNo], mess);
    HuWinMesSpeedSet(lbl_1_bss_1304[winNo], speed);
    if (lbl_1_data_620 != mess) {
        lbl_1_data_620 = -1;
    }
}

void MdPResultWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo)
{
    HuWinHomeClear(lbl_1_bss_1304[winNo]);
    HuWinInsertMesSet(lbl_1_bss_1304[winNo], mess, insertNo);
}

void MdPResultWinInit(void)
{
    s16 i;
    HuWinInit(1);
    lbl_1_bss_1304[0] = HuWinExCreateFrame(16.0f, 337.0f, 544, 42, -1, 0);
    HuWinDispOff(lbl_1_bss_1304[0]);
    HuWinBGTPLvlSet(lbl_1_bss_1304[0], 0.0f);
    HuWinPriSet(lbl_1_bss_1304[0], 0);
    lbl_1_bss_1304[1] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 0);
    HuWinDispOff(lbl_1_bss_1304[1]);
    HuWinBGTPLvlSet(lbl_1_bss_1304[1], 0.9f);
    HuWinPriSet(lbl_1_bss_1304[1], 0);
    lbl_1_bss_1304[2] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 3);
    HuWinDispOff(lbl_1_bss_1304[2]);
    HuWinBGTPLvlSet(lbl_1_bss_1304[2], 0.9f);
    lbl_1_bss_1304[3] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 4);
    HuWinDispOff(lbl_1_bss_1304[3]);
    HuWinBGTPLvlSet(lbl_1_bss_1304[3], 0.9f);
    lbl_1_bss_1304[4] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 5);
    HuWinDispOff(lbl_1_bss_1304[4]);
    HuWinBGTPLvlSet(lbl_1_bss_1304[4], 0.9f);
    for (i = 0; i < 5; i++) {
        winData[lbl_1_bss_1304[i]].padMask = HUWIN_PLAYER_1;
        HuWinCallbackSet(lbl_1_bss_1304[i], (HUWIN_CALLBACK)MdPResultWinCallback);
    }
}

void MdPResultWinKill(void)
{
    s16 i;
    for (i = 0; i < 5; i++) {
        HuWinExKill(lbl_1_bss_1304[i]);
    }
    HuWinAllKill();
}

void MdPResultMainWinOpen(s16 winNo)
{
    if (lbl_1_data_646[0] != -1 && lbl_1_data_646[0] != winNo) {
        MdPResultWinClose(lbl_1_data_646[0]);
    }
    if (lbl_1_data_646[0] == -1 || lbl_1_data_646[0] != winNo) {
        lbl_1_data_646[0] = winNo;
        lbl_1_data_64C[0] = -1;
        MdPResultWinOpen(lbl_1_data_646[0]);
    }
}

void MdPResultMainWinClose(void)
{
    if (lbl_1_data_646[0] != -1) {
        MdPResultWinClose(lbl_1_data_646[0]);
    }
    lbl_1_data_646[0] = -1;
    lbl_1_data_64C[0] = -1;
}

void MdPResultMainWinWait(void)
{
    if (lbl_1_data_646[0] != -1) {
        MdPResultWinWait(lbl_1_data_646[0]);
    }
}

s16 MdPResultMainWinChoiceGet(s16 noCancel)
{
    if (lbl_1_data_646[0] != -1) {
        return MdPResultWinChoiceGet(lbl_1_data_646[0], noCancel);
    }
    return 0;
}

void MdPResultMainWinMesSet(s16 winNo, s32 mess, s16 speed)
{
    MdPResultMainWinOpen(winNo);
    if (lbl_1_data_64C[0] != mess) {
        lbl_1_data_64C[0] = mess;
        MdPResultWinMesSet(lbl_1_data_646[0], lbl_1_data_64C[0], speed);
    }
}

void MdPResultMainWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo)
{
    MdPResultMainWinOpen(winNo);
    MdPResultWinInsertMesSet(lbl_1_data_646[0], mess, insertNo);
}

void MdPResultHelpWinMesSet(s32 mess, s16 lowF)
{
    if (lbl_1_data_646[1] == -1) {
        lbl_1_data_646[1] = 0;
        lbl_1_data_64C[1] = -1;
        MdPResultWinOpen(lbl_1_data_646[1]);
    }
    if (lowF == 0) {
        HuWinPosSet(lbl_1_bss_1304[0], 16.0f, 337.0f);
    } else {
        HuWinPosSet(lbl_1_bss_1304[0], 16.0f, 412.0f);
    }
    if (lbl_1_data_64C[1] != mess) {
        lbl_1_data_64C[1] = mess;
        MdPResultWinMesSet(lbl_1_data_646[1], lbl_1_data_64C[1], 0);
    }
}

void MdPResultHelpWinClose(void)
{
    if (lbl_1_data_646[1] != -1) {
        MdPResultWinClose(lbl_1_data_646[1]);
    }
    lbl_1_data_646[1] = -1;
    lbl_1_data_64C[1] = -1;
}

void MdPResultShadowInit(void)
{
    HuVecF pos = { 0.0f, 3000.0f, 600.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
}

void MdPResultShadowKill(void)
{
}

void MdPResultSprInit(void)
{
    MDPRESULT_SPRDATA *sprData;
    s16 i;
    for (i = 0; i < 39; i++) {
        lbl_1_bss_11AC[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_C0[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_11A0[i] = HuSprGrpCreate(lbl_1_data_15C[i]);
    }
    for (i = 0, sprData = lbl_1_data_168; i < 18; i++, sprData++) {
        lbl_1_bss_117C[i] = HuSprCreate(lbl_1_bss_11AC[sprData->animNo], sprData->prio + 6000, sprData->bank);
        HuSprGrpMemberSet(lbl_1_bss_11A0[sprData->grpNo], sprData->memberNo, lbl_1_bss_117C[i]);
        HuSprPosSet(lbl_1_bss_11A0[sprData->grpNo], sprData->memberNo, sprData->posX, sprData->posY);
        HuSprScaleSet(lbl_1_bss_11A0[sprData->grpNo], sprData->memberNo, sprData->scaleX, sprData->scaleY);
        HuSprZRotSet(lbl_1_bss_11A0[sprData->grpNo], sprData->memberNo, sprData->zRot);
    }
    for (i = 0; i < 6; i++) {
        fn_1_20108(lbl_1_bss_11A0[i], HUSPR_ATTR_DISPOFF);
    }
    HuSprExecLayerSet(64, 2);
}

void MdPResultSprKill(void)
{
}

void MdPResultCursorPosSet(s16 no)
{
    HuVecF pos;
    HuVecF posTbl[8] = {
        { 53.0f, 129.0f, 1500.0f },
        { 32.0f, 177.0f, 1500.0f },
        { 32.0f, 231.0f, 1500.0f },
        { 53.0f, 279.0f, 1500.0f },
        { 32.0f, 177.0f, 1500.0f },
        { 32.0f, 231.0f, 1500.0f },
        { 32.0f, 202.0f, 1500.0f },
        { 53.0f, 250.0f, 1500.0f }
    };
    Hu3D2Dto3D(&posTbl[no + lbl_1_bss_1278.tagF * 4], HU3D_CAM0, &pos);
    lbl_1_bss_109C[0].x = pos.x;
    lbl_1_bss_109C[0].y = pos.y;
    lbl_1_bss_109C[0].z = pos.z;
}

void MdPResultCursorDispOn(s16 no)
{
    OMOBJ *obj = lbl_1_bss_30;
    HuVecF pos;
    HuVecF posTbl[8] = {
        { 53.0f, 129.0f, 1500.0f },
        { 32.0f, 177.0f, 1500.0f },
        { 32.0f, 231.0f, 1500.0f },
        { 53.0f, 279.0f, 1500.0f },
        { 32.0f, 177.0f, 1500.0f },
        { 32.0f, 231.0f, 1500.0f },
        { 32.0f, 202.0f, 1500.0f },
        { 53.0f, 250.0f, 1500.0f }
    };
    fn_1_2001C(obj->mdlId[0], &posTbl[no + lbl_1_bss_1278.tagF * 4], NULL);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 0.4f, 0.4f, 0.4f);
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    lbl_1_bss_109C[0].x = pos.x;
    lbl_1_bss_109C[0].y = pos.y;
    lbl_1_bss_109C[0].z = pos.z;
    Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
}

void MdPResultCursorDispOff(void)
{
    OMOBJ *obj = lbl_1_bss_30;
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
}

void MdPResultCursorUpdate(OMOBJ *obj)
{
    HuVecF vec;
    Hu3DModelPosGet(obj->mdlId[0], &vec);
    fn_1_1FB50(&vec, &lbl_1_bss_109C[0], 3.0f);
    Hu3DModelPosSetV(obj->mdlId[0], &vec);
    Hu3DModelRotGet(obj->mdlId[0], &vec);
    vec.z = fn_1_1F8BC(vec.z, 0.0f, 3.0f);
    Hu3DModelRotSetV(obj->mdlId[0], &vec);
    Hu3DModelScaleGet(obj->mdlId[0], &vec);
    vec.x = vec.y = vec.z = fn_1_1F8BC(vec.x, 0.4f, 3.0f);
    Hu3DModelScaleSetV(obj->mdlId[0], &vec);
}

void MdPResultCursorInit(OMOBJ *obj)
{
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mdpresult, 96));
    obj->mtnId[0] = Hu3DMotionIDGet(obj->mdlId[0]);
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(obj->mdlId[0], 0.5f, 0.5f, 0.5f);
    MdPResultCursorDispOff();
    obj->objFunc = MdPResultCursorUpdate;
}

void MdPResultCursorKill(OMOBJ *obj)
{
    if (obj) {
        Hu3DMotionKill(obj->mtnId[0]);
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void MdPResultPlayerMotionSet(s16 playerNo, s16 motNo, float shift, u32 attr)
{
    OMOBJ *obj = lbl_1_bss_C;
    if (motNo == 7) {
        CharMotionVoiceOnSet(lbl_1_bss_1248[playerNo].charNo, 41, FALSE);
        if (lbl_1_bss_1278.tagF == 0) {
            MdPResultCharSePlay(lbl_1_bss_1248[playerNo].charNo, 0);
        } else {
            MdPResultCharSePlay(lbl_1_bss_1248[playerNo].charNo, 1);
        }
    }
    Hu3DMotionShiftSet(obj->mdlId[playerNo], obj->mtnId[playerNo + motNo * 4], 0.0f, shift, attr);
    if (motNo == 8) {
        Hu3DMotionShiftStartEndSet(obj->mdlId[playerNo], 30.0f, 90.0f);
    }
}

/* retail inlines it at every call; the out-of-line body is stripped from the REL */
static void MdPResultPlayerMotionShift(s16 playerNo, s32 motNo, u32 attr)
{
    OMOBJ *obj = lbl_1_bss_C;
    Hu3DMotionShiftSet(obj->mdlId[playerNo], obj->mtnId[motNo], 0.0f, 15.0f, attr);
}

void MdPResultPlayerMotionEndWait(OMOBJ *obj)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        if (obj->work[i] == 0 && Hu3DMotionEndCheck(obj->mdlId[i])) {
            MdPResultPlayerMotionSet(i, 0, 15.0f, HU3D_MOTATTR_LOOP);
            obj->work[i] = 1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (obj->work[i] == 0) {
            break;
        }
    }
    if (i == 4) {
        obj->objFunc = NULL;
    }
}

void MdPResultPlayerMotionEndStart(void)
{
    s16 i;
    OMOBJ *obj = lbl_1_bss_C;
    for (i = 0; i < 4; i++) {
        obj->work[i] = 0;
    }
    obj->objFunc = MdPResultPlayerMotionEndWait;
}

void MdPResultPlayerMotionIdle(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    s16 i;
    for (i = 0; i < 4; i++) {
        MdPResultPlayerMotionSet(i, 0, 15.0f, HU3D_MOTATTR_LOOP);
    }
    obj->objFunc = NULL;
}

void MdPResultGlitterUpdate(OMOBJ *obj)
{
    MDPRESULT_PATH *path;
    MDPRESULT_PATH *orbit;
    HuVecF pos;
    s16 i;
    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            path = &lbl_1_bss_D9C[i];
            fn_1_1F948(&pos, &path->pos[0], &path->pos[1], &path->pos[2], fn_1_1F878(0.0f, 1.0f, path->time, path->maxTime));
            fn_1_26CF8(i, &pos, 0.0f);
            if ((path->time += 1.0f) > path->maxTime) {
                obj->work[0] = 1;
            }
            path = &lbl_1_bss_D9C[i + 4];
            fn_1_1F948(&pos, &path->pos[0], &path->pos[1], &path->pos[2], fn_1_1F878(0.0f, 1.0f, path->time, path->maxTime));
            fn_1_26CF8((s16)(i + 4), &pos, 0.0f);
            if ((path->time += 1.0f) > path->maxTime) {
                obj->work[0] = 1;
            }
        }
    } else if (obj->work[0] == 1) {
        for (i = 0; i < 4; i++) {
            orbit = &lbl_1_bss_F9C[i];
            path = &lbl_1_bss_D9C[i];
            orbit->orbitPos[0].x = path->pos[2].x;
            orbit->orbitPos[0].y = path->pos[2].y;
            orbit->orbitPos[0].z = path->pos[2].z;
            orbit = &lbl_1_bss_F9C[i];
            path = &lbl_1_bss_D9C[i + 4];
            orbit->orbitPos[1].x = path->pos[2].x;
            orbit->orbitPos[1].y = path->pos[2].y;
            orbit->orbitPos[1].z = path->pos[2].z;
        }
        obj->work[0] = 2;
    } else {
        for (i = 0; i < 4; i++) {
            path = &lbl_1_bss_F9C[i];
            Hu3DModelPosGet(obj->mdlId[i], &pos);
            pos.x += 80.0 * HuSin(path->angle[0]);
            pos.y += 80.0f + fn_1_1FF48(0.0f, 80.0f, path->wave, 100.0f);
            pos.z += 80.0 * HuCos(path->angle[0]);
            path->orbitPos[0].x = fn_1_1F8BC(path->orbitPos[0].x, pos.x, path->speed);
            path->orbitPos[0].y = fn_1_1F8BC(path->orbitPos[0].y, pos.y, path->speed);
            path->orbitPos[0].z = fn_1_1F8BC(path->orbitPos[0].z, pos.z, path->speed);
            fn_1_26CF8(i, &path->orbitPos[0], path->scale);
            path->angle[0] += 10.0f;
            if (path->angle[0] > 360.0f) {
                path->angle[0] -= 360.0f;
            }
            Hu3DModelPosGet(obj->mdlId[i], &pos);
            pos.x += 100.0 * HuSin(path->angle[1]);
            pos.y += 80.0f + fn_1_1FF48(0.0f, 80.0f, path->wave, 100.0f);
            pos.z += 100.0 * HuCos(path->angle[1]);
            path->orbitPos[1].x = fn_1_1F8BC(path->orbitPos[1].x, pos.x, path->speed);
            path->orbitPos[1].y = fn_1_1F8BC(path->orbitPos[1].y, pos.y, path->speed);
            path->orbitPos[1].z = fn_1_1F8BC(path->orbitPos[1].z, pos.z, path->speed);
            fn_1_26CF8((s16)(i + 4), &path->orbitPos[1], path->scale);
            path->angle[1] += 10.0f;
            if (path->angle[1] > 360.0f) {
                path->angle[1] -= 360.0f;
            }
            path->wave += 1.0f;
            if (path->wave > 100.0f) {
                path->wave -= 100.0f;
            }
            path->speed -= 1.0f;
            if (path->speed < 2.0f) {
                path->speed = 2.0f;
            }
        }
    }
}

/* @@PART2@@ */
/* @@PART3@@ */
/* @@PART4@@ */
/* @@PART5@@ */
/* @@PART6@@ */
/* @@PART7@@ */
/* @@PART8@@ */
/* @@PART9@@ */
/* @@END@@ */
