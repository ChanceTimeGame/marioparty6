/* @@HEAD@@ */
#define Hu3D2Dto3D Hu3D2Dto3D_proto
#define HuAudSStreamFadeOut HuAudSStreamFadeOut_proto
/* this unit sees fn_1_26CF8 with an int first parameter (extsh of an s16 loop counter at
   the call); effect.c defines it with s16 */
#define fn_1_26CF8 fn_1_26CF8_proto
#include "REL/mdpresultdll.h"
#undef fn_1_26CF8
void fn_1_26CF8(s32 no, HuVecF *pos, float alpha);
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
#undef Hu3D2Dto3D
int Hu3D2Dto3D();
#undef HuAudSStreamFadeOut
int HuAudSStreamFadeOut();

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
MDPRESULT_RECORD lbl_1_bss_3D2;
s16 lbl_1_bss_21A[4][55];
s16 lbl_1_bss_62[4][55];
s16 lbl_1_bss_60;
ANIMDATA *lbl_1_bss_5C;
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
MDPRESULT_RECORDMES lbl_1_data_3B4[6][12] = {
    {
        { 0, 0xE002A }, { 1, 0xE002B }, { 2, 0xE002C }, { 3, 0xE002D },
        { 4, 0xE002E }, { 5, 0xE002F }, { 6, 0xE003D }, { 7, 0xE0031 },
        { 8, 0xE003F }, { 9, 0xE003E }, { 11, 0xE0032 }, { 10, 0xE0033 },
    },
    {
        { 0, 0xE002A }, { 1, 0xE002B }, { 2, 0xE002C }, { 3, 0xE002D },
        { 4, 0xE002E }, { 5, 0xE002F }, { 6, 0xE003D }, { 7, 0xE0031 },
        { 8, 0xE003F }, { 9, 0xE003E }, { 11, 0xE0032 }, { 10, 0xE0033 },
    },
    {
        { 0, 0xE002A }, { 1, 0xE002B }, { 2, 0xE002C }, { 3, 0xE002D },
        { 4, 0xE002E }, { 5, 0xE002F }, { 6, 0xE003D }, { 7, 0xE0031 },
        { 8, 0xE003F }, { 9, 0xE003E }, { 11, 0xE0032 }, { 10, 0xE0033 },
    },
    {
        { 0, 0xE002A }, { 1, 0xE002B }, { 2, 0xE002C }, { 3, 0xE002D },
        { 4, 0xE002E }, { 5, 0xE002F }, { 6, 0xE003D }, { 7, 0xE0031 },
        { 8, 0xE003F }, { 9, 0xE003E }, { 11, 0xE0032 }, { 10, 0xE0033 },
    },
    {
        { 0, 0xE002A }, { 1, 0xE002B }, { 2, 0xE002C }, { 3, 0xE002D },
        { 4, 0xE002E }, { 5, 0xE002F }, { 6, 0xE003D }, { 7, 0xE0031 },
        { 8, 0xE003F }, { 9, 0xE003E }, { 11, 0xE0032 }, { 10, 0xE0033 },
    },
    {
        { 0, 0xE002A }, { 1, 0xE002B }, { 2, 0xE002C }, { 3, 0xE002D },
        { 4, 0xE002E }, { 5, 0xE002F }, { 6, 0xE003D }, { 7, 0xE0031 },
        { 8, 0xE003F }, { 9, 0xE003E }, { 11, 0xE0032 }, { 10, 0xE0033 },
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
void fn_1_3E98(void)
{
    s16 i;
    MDPRESULT_ORBIT *orbit;
    for (i = 0; i < 4; i++) {
        orbit = &lbl_1_bss_F9C[i];
        orbit->scale -= 1.0f;
        if (orbit->scale < -20.0f) {
            orbit->scale = -20.0f;
        }
    }
}

void fn_1_3F20(OMOBJ *obj)
{
    s16 i;
    MDPRESULT_PATH *path;
    HuVecF pos;
    Mtx mtx;
    for (i = 0; i < 4; i++) {
        path = &lbl_1_bss_D9C[i];
        Hu3DModelObjMtxGet(lbl_1_bss_4->mdlId[0], "gN00m1-itemhook_R", mtx);
        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        fn_1_26CF8(i, &pos, 0.0f);
        path = &lbl_1_bss_D9C[i + 4];
        Hu3DModelObjMtxGet(lbl_1_bss_8->mdlId[0], "gN01m1-itemhook_R", mtx);
        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        fn_1_26CF8((s16)(i + 4), &pos, 0.0f);
    }
    if (++obj->work[1] > 30) {
        for (i = 0; i < 4; i++) {
            path = &lbl_1_bss_D9C[i];
            Hu3DModelObjMtxGet(lbl_1_bss_4->mdlId[0], "gN00m1-itemhook_R", mtx);
            path->pos[0].x = mtx[0][3];
            path->pos[0].y = mtx[1][3];
            path->pos[0].z = mtx[2][3];
            path = &lbl_1_bss_D9C[i + 4];
            Hu3DModelObjMtxGet(lbl_1_bss_8->mdlId[0], "gN01m1-itemhook_R", mtx);
            path->pos[0].x = mtx[0][3];
            path->pos[0].y = mtx[1][3];
            path->pos[0].z = mtx[2][3];
        }
        obj->objFunc = fn_1_3894;
    }
}

void fn_1_4124(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    GXColor color[2] = { { 0xFF, 0x72, 0x2E, 0x00 }, { 0x6D, 0xCF, 0xF6, 0x00 } };
    s16 i;
    MDPRESULT_PATH *path;
    HuVecF pos;
    Mtx mtx;
    obj->work[0] = 0;
    obj->work[1] = 0;
    for (i = 0; i < 4; i++) {
        path = (MDPRESULT_PATH *)&lbl_1_bss_F9C[i];
        lbl_1_bss_F9C[i].angle[0] = 0.0f;
        lbl_1_bss_F9C[i].angle[1] = 180.0f;
        lbl_1_bss_F9C[i].wave = 75.0f;
        path->pos[2].x = 5.0f;
        path->pos[2].y = 0.0f;
        Hu3DModelObjMtxGet(lbl_1_bss_4->mdlId[0], "gN00m1-itemhook_R", mtx);
        Hu3DModelPosGet(lbl_1_bss_4->mdlId[0], &path->pos[0]);
        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        fn_1_2668C(i, 50, &pos, 20.0f, &color[0]);
        Hu3DModelPosGet(lbl_1_bss_8->mdlId[0], &path->pos[1]);
        Hu3DModelObjMtxGet(lbl_1_bss_8->mdlId[0], "gN01m1-itemhook_R", mtx);
        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        fn_1_2668C(i + 4, 50, &pos, 20.0f, &color[1]);
    }
    for (i = 0; i < 4; i++) {
        path = &lbl_1_bss_D9C[i];
        Hu3DModelPosGet(lbl_1_bss_4->mdlId[0], &path->pos[0]);
        Hu3DModelPosGet(lbl_1_bss_C->mdlId[i], &path->pos[1]);
        Hu3DModelPosGet(lbl_1_bss_C->mdlId[i], &path->pos[2]);
        path->pos[0].x -= 50.0f;
        path->pos[0].y = 100.0f;
        path->pos[1].x = 0.0f;
        path->pos[1].y = 200.0f;
        path->pos[1].z = 500.0f;
        path->pos[2].y = 100.0f;
        path->time = 0.0f;
        path->maxTime = 30.0f;
        path = &lbl_1_bss_D9C[i + 4];
        Hu3DModelPosGet(lbl_1_bss_8->mdlId[0], &path->pos[0]);
        Hu3DModelPosGet(lbl_1_bss_C->mdlId[i], &path->pos[1]);
        Hu3DModelPosGet(lbl_1_bss_C->mdlId[i], &path->pos[2]);
        path->pos[0].x -= 50.0f;
        path->pos[0].y = 100.0f;
        path->pos[1].x = 0.0f;
        path->pos[1].y = 200.0f;
        path->pos[1].z = 500.0f;
        path->pos[2].y = 100.0f;
        path->time = 0.0f;
        path->maxTime = 30.0f;
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelLayerSet(lbl_1_bss_C->mdlId[i], 2);
    }
    Hu3DModelLayerSet(lbl_1_bss_4->mdlId[0], 2);
    Hu3DModelLayerSet(lbl_1_bss_8->mdlId[0], 2);
    Hu3DMotionShiftSet(lbl_1_bss_4->mdlId[0], lbl_1_bss_4->mtnId[2], 0.0f, 10.0f, 0);
    Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[0], lbl_1_bss_8->mtnId[2], 0.0f, 10.0f, 0);
    obj->objFunc = fn_1_3F20;
}

void fn_1_4694(OMOBJ *obj)
{
    s16 i;
    MDPRESULT_CONF *conf;
    omSetStatBit(obj, 0x100);
    for (i = 0, conf = &lbl_1_bss_1248[i]; i < 4; i++, conf++) {
        obj->mdlId[i] = CharModelCreate(conf->charNo, 2);
        obj->mtnId[i] = CharMotionCreate(conf->charNo, DATANUM(DATA_mariomot, 0));
        obj->mtnId[i + 4] = CharMotionCreate(conf->charNo, DATANUM(DATA_mariomot, 0xB));
        obj->mtnId[i + 8] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(conf->charNo + DATANUM(DATA_mdpresult, 0x10), HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i + 12] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(conf->charNo + DATANUM(DATA_mdpresult, 0x1B), HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i + 16] = CharMotionCreate(conf->charNo, DATANUM(DATA_mariomot, 0x22));
        obj->mtnId[i + 20] = CharMotionCreate(conf->charNo, DATANUM(DATA_mariomot, 0x24));
        obj->mtnId[i + 24] = CharMotionCreate(conf->charNo, DATANUM(DATA_mariomot, 0x25));
        obj->mtnId[i + 28] = CharMotionCreate(conf->charNo, DATANUM(DATA_mariomot, 0x29));
        obj->mtnId[i + 32] = CharMotionCreate(conf->charNo, DATANUM(DATA_mariomot, 0x57));
        obj->mtnId[i + 36] = CharMotionCreate(conf->charNo, DATANUM(DATA_mariomot, 0x7));
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    }
    if (lbl_1_bss_1278.tagF == 0) {
        for (i = 0; i < 4; i++) {
            Hu3DModelPosSetV(obj->mdlId[i], &lbl_1_data_0[i + 8]);
        }
    } else {
        for (i = 0; i < 4; i++) {
            Hu3DModelPosSetV(obj->mdlId[i], &lbl_1_data_0[i + 12]);
        }
    }
    obj->objFunc = NULL;
}

void fn_1_49C8(OMOBJ *obj)
{
    s16 i;
    s16 j;
    if (obj) {
        CharModelKill(-1);
        for (i = 0; i < 4; i++) {
            Hu3DMotionKill(obj->mtnId[i + 8]);
            Hu3DMotionKill(obj->mtnId[i + 12]);
            obj->mdlId[i] = HU3D_MODELID_NONE;
            for (j = 0; j < 8; j++) { }
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_4A9C(OMOBJ *obj)
{
    Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
    if (obj->work[3]++ > 30) {
        obj->objFunc = NULL;
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_4B44(void)
{
    OMOBJ *obj = lbl_1_bss_4;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 10.0f, 0);
    obj->work[3] = 0;
    obj->objFunc = fn_1_4A9C;
}

void fn_1_4BB8(OMOBJ *obj)
{
    Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
    if (obj->work[3]++ > 30) {
        obj->objFunc = NULL;
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_4C60(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 10.0f, 0);
    obj->work[3] = 0;
    obj->objFunc = fn_1_4BB8;
}

void fn_1_4CD4(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mdpresult, 0x26));
    for (i = 0; i < 5; i++) {
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[0], i + DATANUM(DATA_mdpresult, 0x27));
    }
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(obj->mdlId[0]);
    Hu3DModelPosSet(obj->mdlId[0], -325.0f, 0.0f, 100.0f);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, 15.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 1.25f, 1.25f, 1.25f);
    obj->objFunc = NULL;
}

void fn_1_4E68(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 2; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_4EF0(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mdpresult, 0x2C));
    obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mdpresult, 0x2D));
    for (i = 0; i < 5; i++) {
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[0], i + DATANUM(DATA_mdpresult, 0x2E));
    }
    Hu3DModelHookSet(obj->mdlId[0], "gN01m1-itemhook_R", obj->mdlId[1]);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(obj->mdlId[0]);
    Hu3DModelPosSet(obj->mdlId[0], 325.0f, 0.0f, 100.0f);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, -15.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 1.25f, 1.25f, 1.25f);
    obj->objFunc = NULL;
}

void fn_1_50C0(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        Hu3DModelHookReset(obj->mdlId[1]);
        for (i = 0; i < 2; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        Hu3DModelKill(obj->mdlId[1]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_5160(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 2; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(i + DATANUM(DATA_mdpresult, 0));
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowMapSet(obj->mdlId[i]);
    }
    Hu3DModelPosSet(obj->mdlId[1], 0.0f, -600.0f, 0.0f);
    obj->work[1] = Hu3DTexScrollCreate(obj->mdlId[1], "bg03");
    obj->objFunc = NULL;
}

void fn_1_52C4(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        Hu3DTexScrollKill(obj->work[1]);
        for (i = 0; i < 2; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_5360(OMOBJ *obj)
{
    HuVecF pos[3] = { { -16.0f, -115.0f, -724.0f }, { -490.0f, 84.0f, -514.0f }, { 452.0f, 176.0f, -514.0f } };
    s16 i;
    MDPRESULT_BGOBJ *work;
    for (i = 0; i < 3; i++) {
        work = &lbl_1_bss_ADC[i];
        Hu3DModelPosSetV(obj->mdlId[i], &pos[i]);
        work->dir = 0;
        work->time = 0.0f;
        work->maxTime = frandmod(180) + 240;
    }
}

void fn_1_5484(OMOBJ *obj)
{
    s16 i;
    MDPRESULT_BGOBJ *work;
    HuVecF pos;
    i = 0;
    work = lbl_1_bss_ADC;
    Hu3DModelPosGet(obj->mdlId[i], &pos);
    pos.y = fn_1_1FE74(-115.0f, 100.0f, work->time, 180.0f);
    Hu3DModelPosSetV(obj->mdlId[i], &pos);
    if ((work->time += 1.0f) > work->maxTime) {
        work->time = 0.0f;
        work->maxTime = frandmod(180) + 240;
    }
    i = 2;
    Hu3DModelRotGet(obj->mdlId[i], &pos);
    pos.z += 1.0f;
    if (pos.z >= 360.0f) {
        pos.z -= 360.0f;
    }
    Hu3DModelRotSetV(obj->mdlId[i], &pos);
    i = 1;
    Hu3DModelRotGet(obj->mdlId[i], &pos);
    pos.z -= 1.0f;
    if (pos.z <= 0.0f) {
        pos.z += 360.0f;
    }
    Hu3DModelRotSetV(obj->mdlId[i], &pos);
}

void fn_1_5690(OMOBJ *obj)
{
    s16 i;
    HuVecF vec;
    for (i = 0; i < 5; i++) {
        vec.y = vec.z = vec.x = 0.1f * (frandmod(2) + 8);
        Hu3DModelScaleSetV(obj->mdlId[i + 3], &vec);
        vec.x = frandmod(2000) - 1000;
        vec.y = frandmod(1000) + 1000;
        if (i == 2 || i == 3) {
            vec.z = -1000 - frandmod(750);
        } else {
            vec.z = -1000 - frandmod(250);
        }
        Hu3DModelPosSetV(obj->mdlId[i + 3], &vec);
    }
    lbl_1_bss_44 = 0.0f;
}

void fn_1_5860(OMOBJ *obj)
{
    s16 i;
    HuVecF vec;
    for (i = 0; i < 5; i++) {
        Hu3DModelPosGet(obj->mdlId[i + 3], &vec);
        vec.y += lbl_1_bss_44;
        if (vec.y < -1000.0f) {
            vec.y = vec.z = vec.x = 0.1f * (frandmod(2) + 8);
            Hu3DModelScaleSetV(obj->mdlId[i + 3], &vec);
            vec.x = frandmod(2000) - 1000;
            vec.y = rand8() + 1000;
            if (i == 2 || i == 3) {
                vec.z = -1500 - frandmod(250);
            } else {
                vec.z = -1000 - frandmod(250);
            }
        }
        Hu3DModelPosSetV(obj->mdlId[i + 3], &vec);
    }
}

void fn_1_5A60(float speed)
{
    lbl_1_bss_44 = speed;
}

void fn_1_5A70(OMOBJ *obj, s16 no)
{
    MDPRESULT_BGOBJ *work = &lbl_1_bss_ADC[no + 8];
    work->dir = rand8() % 2;
    work->rotSpeed.x = 0.2f * (frandmod(10) - 5);
    work->rotSpeed.y = 0.2f * (frandmod(10) - 5);
    work->rotSpeed.z = 0.2f * (frandmod(10) - 5);
    if (work->dir == 0) {
        Hu3DModelPosSet(obj->mdlId[no + 8], -1000.0f, frandmod(200) + 400, -1250 - no * 200);
        work->vel.x = frandmod(3) + 1;
        work->vel.y = 0.01f * (frandmod(10) - 5);
        work->vel.z = 0.0f;
    } else {
        Hu3DModelPosSet(obj->mdlId[no + 8], 1000.0f, frandmod(200) + 400, -1250 - no * 200);
        work->vel.x = -(frandmod(3) + 1);
        work->vel.y = 0.1f * (frandmod(10) - 5);
        work->vel.z = 0.0f;
    }
    work->limitX = 1500.0f + frandmod(1000);
}

void fn_1_5E18(OMOBJ *obj)
{
    s16 i;
    for (i = 0; i < 3; i++) {
        fn_1_5A70(obj, i);
        Hu3DModelPosSet(obj->mdlId[i + 8], frandmod(100) - 500, frandmod(200) + 400, -1250 - i * 200);
    }
}

void fn_1_6290(OMOBJ *obj)
{
    s16 i;
    MDPRESULT_BGOBJ *work;
    HuVecF pos;
    for (i = 0; i < 3; i++) {
        work = &lbl_1_bss_ADC[i + 8];
        Hu3DModelPosGet(obj->mdlId[i + 8], &pos);
        pos.x += work->vel.x;
        pos.y += work->vel.y + lbl_1_bss_44;
        pos.z += work->vel.z;
        Hu3DModelPosSetV(obj->mdlId[i + 8], &pos);
        if (work->dir == 0) {
            if (pos.x > work->limitX) {
                fn_1_5A70(obj, i);
                if (i == 1) {
                    Hu3DMotionShiftSet(obj->mdlId[9], obj->mtnId[rand8() % 3], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
                } else if (i == 2) {
                    Hu3DMotionShiftSet(obj->mdlId[10], obj->mtnId[(rand8() % 3) + 3], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
                }
            }
        } else if (pos.x < -work->limitX) {
            fn_1_5A70(obj, i);
            if (i == 1) {
                Hu3DMotionShiftSet(obj->mdlId[9], obj->mtnId[rand8() % 3], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            } else if (i == 2) {
                Hu3DMotionShiftSet(obj->mdlId[10], obj->mtnId[(rand8() % 3) + 3], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            }
        }
        Hu3DModelRotGet(obj->mdlId[i + 8], &pos);
        pos.x += work->rotSpeed.x;
        pos.y += work->rotSpeed.y;
        pos.z += work->rotSpeed.z;
        Hu3DModelRotSetV(obj->mdlId[i + 8], &pos);
    }
}

void fn_1_6C7C(OMOBJ *obj)
{
    if (obj->work[0] == 0) {
        fn_1_6290(obj);
    }
}

void fn_1_6CB8(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    i = 1;
    obj->mdlId[i] = Hu3DModelCreateData(DATANUM(DATA_mdpresult, 0xF));
    obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
    Hu3DModelPosSet(obj->mdlId[i], 0.0f, 50.0f, 100.0f);
    Hu3DModelLayerSet(obj->mdlId[i], 1);
    Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    for (i = 0; i < 3; i++) {
        obj->mdlId[i + 2] = Hu3DModelCreateData(i + DATANUM(DATA_mdpresult, 2));
        obj->mtnId[i + 2] = Hu3DMotionIDGet(obj->mdlId[i + 2]);
        Hu3DModelLayerSet(obj->mdlId[i + 2], 1);
        if (i == 0) {
            Hu3DMotionShiftSet(obj->mdlId[i + 2], obj->mtnId[i + 2], 0.0f, 0.0f, 0);
        } else {
            Hu3DMotionShiftSet(obj->mdlId[i + 2], obj->mtnId[i + 2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        }
    }
    for (i = 0; i < 3; i++) {
        obj->mdlId[i + 8] = Hu3DModelCreateData(i + DATANUM(DATA_mdpresult, 5));
        Hu3DModelScaleSet(obj->mdlId[i + 8], 0.5f, 0.5f, 0.5f);
        Hu3DModelLayerSet(obj->mdlId[i + 8], 1);
    }
    fn_1_5E18(obj);
    for (i = 0; i < 3; i++) {
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[9], i + DATANUM(DATA_mdpresult, 8));
        obj->mtnId[i + 3] = Hu3DJointMotionData(obj->mdlId[10], i + DATANUM(DATA_mdpresult, 0xB));
        Hu3DMotionShiftSet(obj->mdlId[9], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(obj->mdlId[10], obj->mtnId[3], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    }
    obj->work[0] = 0;
    obj->objFunc = fn_1_6C7C;
}

void fn_1_7518(OMOBJ *obj)
{
    if (obj) {
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_7560(s16 arg0, u8 arg1)
{
    OMOBJ *obj = lbl_1_bss_28;
    obj->work[0] = arg0;
    obj->work[1] = arg1;
}
/* @@PART3@@ */
void fn_1_7590(OMOBJ *obj)
{
    s16 colorNo;
    HU3D_MODEL *modelP = NULL;
    HSF_DATA *hsf = NULL;
    HSF_MATERIAL *mat = NULL;
    HuVecF pos;
    u8 colorTbl[7][4] = {
        { 0xFF, 0x5A, 0x5A, 0x00 },
        { 0xFF, 0x5A, 0xFF, 0x00 },
        { 0x64, 0x5A, 0xFF, 0x00 },
        { 0x5A, 0xFF, 0xFF, 0x00 },
        { 0x5A, 0xFF, 0x5A, 0x00 },
        { 0xFF, 0xFF, 0x5A, 0x00 },
        { 0xFF, 0xB4, 0x5A, 0x00 },
    };
    s16 i;
    s16 j;

    switch (obj->work[0]) {
        case 0:
            for (i = 0; i < 4; i++) {
                lbl_1_bss_ABC[i].target[0] = 255;
                lbl_1_bss_ABC[i].target[1] = 255;
                lbl_1_bss_ABC[i].target[2] = 0;
                lbl_1_bss_ABC[i].target[3] = rand8() % 255;
            }
            obj->work[2] = 30;
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                if (++lbl_1_bss_AAC[i].timer > 12) {
                    lbl_1_bss_AAC[i].timer = 0;
                    lbl_1_bss_AAC[i].colorNo = rand8() % 7;
                }
            }
            for (i = 0; i < 4; i++) {
                colorNo = lbl_1_bss_AAC[i].colorNo;
                lbl_1_bss_ABC[i].target[0] = colorTbl[colorNo][0];
                lbl_1_bss_ABC[i].target[1] = colorTbl[colorNo][1];
                lbl_1_bss_ABC[i].target[2] = colorTbl[colorNo][2];
                lbl_1_bss_ABC[i].target[3] = rand8() % 255;
            }
            obj->work[2] = 2;
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                if (!(obj->work[1] & (1 << i))) {
                    lbl_1_bss_ABC[i].target[0] = 255;
                    lbl_1_bss_ABC[i].target[1] = 255;
                    lbl_1_bss_ABC[i].target[2] = 0;
                    lbl_1_bss_ABC[i].target[3] = 1;
                }
                else {
                    lbl_1_bss_ABC[i].target[0] = 255;
                    lbl_1_bss_ABC[i].target[1] = 255;
                    lbl_1_bss_ABC[i].target[2] = 255;
                    lbl_1_bss_ABC[i].target[3] = 255;
                }
            }
            obj->work[2] = 4;
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                lbl_1_bss_ABC[i].target[0] = 255;
                lbl_1_bss_ABC[i].target[1] = 255;
                lbl_1_bss_ABC[i].target[2] = 0;
                lbl_1_bss_ABC[i].target[3] = 1;
            }
            obj->work[2] = 8;
            break;
    }
    for (i = 0; i < 4; i++) {
        modelP = &Hu3DData[obj->mdlId[i]];
        hsf = modelP->hsf;
        mat = hsf->material;
        lbl_1_bss_ABC[i].cur[0] = fn_1_1F8BC(lbl_1_bss_ABC[i].cur[0], lbl_1_bss_ABC[i].target[0], obj->work[2]);
        lbl_1_bss_ABC[i].cur[1] = fn_1_1F8BC(lbl_1_bss_ABC[i].cur[1], lbl_1_bss_ABC[i].target[1], obj->work[2]);
        lbl_1_bss_ABC[i].cur[2] = fn_1_1F8BC(lbl_1_bss_ABC[i].cur[2], lbl_1_bss_ABC[i].target[2], obj->work[2]);
        lbl_1_bss_ABC[i].cur[3] = fn_1_1F8BC(lbl_1_bss_ABC[i].cur[3], lbl_1_bss_ABC[i].target[3], obj->work[2]);
        for (j = 0; j < hsf->materialNum; j++, mat++) {
            if (j == 2 || j == 3 || j == 5) {
                mat->litColor[0] = lbl_1_bss_ABC[i].cur[0];
                mat->litColor[1] = lbl_1_bss_ABC[i].cur[1];
                mat->litColor[2] = lbl_1_bss_ABC[i].cur[2];
                mat->color[0] = lbl_1_bss_ABC[i].cur[0];
                mat->color[1] = lbl_1_bss_ABC[i].cur[1];
                mat->color[2] = lbl_1_bss_ABC[i].cur[2];
                mat->shadowColor[0] = lbl_1_bss_ABC[i].cur[0];
                mat->shadowColor[1] = lbl_1_bss_ABC[i].cur[1];
                mat->shadowColor[2] = lbl_1_bss_ABC[i].cur[2];
                if (j == 3 || j == 5) {
                    mat->invAlpha = lbl_1_bss_ABC[i].cur[3];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        if (lbl_1_bss_1278.tagF == 0) {
            pos.x = lbl_1_data_0[i + 8].x;
        }
        else {
            pos.x = lbl_1_data_0[i + 12].x;
        }
        pos.y += 140.0f;
        pos.z = 0.0f;
        if (lbl_1_bss_1278.tagF == 0) {
            fn_1_25DB0(i, &pos, lbl_1_bss_ABC[i].cur[3] / 255.0f);
        }
        else if (i == 0 || i == 1) {
            fn_1_25DB0(i, &pos, lbl_1_bss_ABC[0].cur[3] / 255.0f);
        }
        else {
            fn_1_25DB0(i, &pos, lbl_1_bss_ABC[1].cur[3] / 255.0f);
        }
    }
}

void fn_1_8184(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 4; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdpresult + 0xE, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    if (lbl_1_bss_1278.tagF == 0) {
        for (i = 0; i < 4; i++) {
            Hu3DModelPosSetV(obj->mdlId[i], &lbl_1_data_0[i]);
            Hu3DModelScaleSet(obj->mdlId[i], 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        }
    }
    else {
        for (i = 0; i < 2; i++) {
            Hu3DModelPosSetV(obj->mdlId[i], &lbl_1_data_0[i + 4]);
            Hu3DModelScaleSet(obj->mdlId[i], 2.0f, 1.0f, 2.0f);
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        }
    }
    obj->objFunc = fn_1_7590;
}

void fn_1_83E0(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 4; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_8470(OMOBJ *obj)
{
    s16 ofsTbl[3] = { -20, 0, 20 };
    HuVecF pos;
    HuVecF pos2d;
    s16 i;
    s16 j;
    s16 type;
    s16 num;
    s16 mode;

    if (lbl_1_bss_1278.tagF == 0) {
        type = 0;
        num = 4;
        mode = obj->work[3];
    }
    else {
        type = 1;
        num = 2;
        mode = obj->work[3];
    }
    switch (obj->work[2]) {
        case 0:
            for (i = 0; i < num; i++) {
                Hu3DModelPosGet(obj->mdlId[i + mode * 4], &pos);
                pos.y = fn_1_1FC94(0.0f, 325.0f, obj->work[0], obj->work[1]);
                Hu3DModelPosSetV(obj->mdlId[i + mode * 4], &pos);
                Hu3DModelRotGet(obj->mdlId[i + mode * 4], &pos);
                pos.y = fn_1_1FC94(-1080.0f, 0.0f, obj->work[0], obj->work[1]);
                Hu3DModelRotSetV(obj->mdlId[i + mode * 4], &pos);
                if (mode == 0) {
                    pos.x = pos.y = pos.z = fn_1_1FC94(0.0f, 1.0f, obj->work[0], obj->work[1]);
                }
                else {
                    pos.x = pos.y = pos.z = fn_1_1FC94(0.0f, 0.9f, obj->work[0], obj->work[1]);
                }
                Hu3DModelScaleSetV(obj->mdlId[i + mode * 4], &pos);
            }
            if (++obj->work[0] > obj->work[1]) {
                obj->work[0] = 0;
                obj->work[1] = 10;
                obj->work[2] = 1;
                for (i = 0; i < num; i++) {
                    fn_1_25FF4(i);
                    Hu3DModelPosGet(obj->mdlId[i + mode * 4], &pos);
                    Hu3D3Dto2D(&pos, 1, &pos2d);
                    HuSprGrpPosSet(lbl_1_bss_11A0[i], pos2d.x, pos2d.y);
                }
            }
            break;
        case 1:
            for (i = 0; i < num; i++) {
                Hu3DModelPosGet(obj->mdlId[i + mode * 4], &pos);
                pos.x = fn_1_1FC94(lbl_1_data_0[i + type * 4].x, lbl_1_data_0[i + type * 4].x, obj->work[0], obj->work[1]);
                pos.y = fn_1_1FC94(325.0f, 345.0f, obj->work[0], obj->work[1]);
                Hu3DModelPosSetV(obj->mdlId[i + mode * 4], &pos);
                for (j = 0; j < 3; j++) {
                    pos.x = fn_1_1FC94(0.0f, ofsTbl[j], obj->work[0], obj->work[1]);
                    pos.y = fn_1_1FC94(0.0f, 30.0f, obj->work[0], obj->work[1]);
                    HuSprPosSet(lbl_1_bss_11A0[i], j, pos.x, pos.y);
                }
            }
            if (++obj->work[0] > obj->work[1]) {
                obj->objFunc = NULL;
            }
            break;
    }
    for (i = 0; i < num; i++) {
        Hu3DModelPosGet(obj->mdlId[i + mode * 4], &pos);
        fn_1_26070(i, -1, &pos, -1.0f, NULL);
    }
}

void fn_1_8B70(s16 mode)
{
    s16 grpNoA[4];
    s16 grpNoB[4];
    HuVecF pos;
    OMOBJ *obj = lbl_1_bss_18;
    s16 i;
    s16 j;
    s16 type;
    s16 num;

    if (lbl_1_bss_1278.tagF == 0) {
        type = 0;
        num = 4;
    }
    else {
        type = 1;
        num = 2;
    }
    for (i = 0; i < num; i++) {
        grpNoA[i] = lbl_1_bss_10D4[i].star;
        grpNoB[i] = lbl_1_bss_10D4[i].coin;
    }
    obj->work[0] = 0;
    obj->work[1] = 50;
    obj->work[2] = 0;
    obj->work[3] = mode;
    for (i = 0; i < num; i++) {
        Hu3DModelPosSet(obj->mdlId[i + mode * 4], lbl_1_data_0[i + type * 4].x, 0.0f, lbl_1_data_0[i + type * 4].z - 20.0f);
        Hu3DModelScaleSet(obj->mdlId[i + mode * 4], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(obj->mdlId[i + mode * 4], HU3D_ATTR_DISPOFF);
        {
            GXColor color = { 255, 255, 255, 0 };
            Hu3DModelPosGet(obj->mdlId[i + mode * 4], &pos);
            fn_1_25E6C(i, 1, &pos, 50.0f, &color);
        }
        for (j = 0; j < 3; j++) {
            HuSprPosSet(lbl_1_bss_11A0[i], j, 0.0f, 0.0f);
        }
        HuSprGrpPosSet(lbl_1_bss_11A0[i], 0.0f, -1000.0f);
        HuSprGrpScaleSet(lbl_1_bss_11A0[i], 1.0f, 1.0f);
        fn_1_20188(lbl_1_bss_11A0[i], 4);
        if (mode == 0) {
            fn_1_20208(lbl_1_bss_11A0[i], 0, grpNoA[i]);
        }
        else {
            fn_1_20208(lbl_1_bss_11A0[i], 0, grpNoB[i]);
        }
    }
    obj->objFunc = fn_1_8470;
}
void fn_1_8F28(OMOBJ *obj)
{
    s16 ofsTbl[3] = { -20, 0, 20 };
    HuVecF pos;
    HuVecF pos2;
    s16 i;
    s16 j;
    s16 type;
    s16 num;
    s16 mode;

    if (lbl_1_bss_1278.tagF == 0) {
        type = 0;
        num = 4;
        mode = obj->work[3];
    }
    else {
        type = 1;
        num = 2;
        mode = obj->work[3];
    }
    switch (obj->work[2]) {
        case 0:
            for (i = 0; i < num; i++) {
                Hu3DModelPosGet(obj->mdlId[i + mode * 4], &pos);
                pos.x = fn_1_1FD7C(lbl_1_data_0[i + type * 4].x, lbl_1_data_0[i + type * 4].x, obj->work[0], obj->work[1]);
                pos.y = fn_1_1FC94(345.0f, 325.0f, obj->work[0], obj->work[1]);
                Hu3DModelPosSetV(obj->mdlId[i + mode * 4], &pos);
                for (j = 0; j < 3; j++) {
                    pos.x = fn_1_1FD7C(ofsTbl[j], 0.0f, obj->work[0], obj->work[1]);
                    pos.y = fn_1_1FD7C(30.0f, 0.0f, obj->work[0], obj->work[1]);
                    HuSprPosSet(lbl_1_bss_11A0[i], j, pos.x, pos.y);
                }
            }
            if (++obj->work[0] > obj->work[1]) {
                obj->work[0] = 0;
                obj->work[1] = 50;
                obj->work[2] = 1;
                for (i = 0; i < num; i++) {
                    GXColor color = { 255, 255, 255, 0 };
                    Hu3DModelPosGet(obj->mdlId[i + mode * 4], &pos2);
                    fn_1_25E6C(i, 1, &pos2, 50.0f, &color);
                }
                for (i = 0; i < num; i++) {
                    fn_1_20108(lbl_1_bss_11A0[i], 4);
                }
            }
            break;
        case 1:
            for (i = 0; i < num; i++) {
                Hu3DModelPosGet(obj->mdlId[i + mode * 4], &pos);
                pos.y = fn_1_1FD7C(325.0f, 750.0f, obj->work[0], obj->work[1]);
                Hu3DModelPosSetV(obj->mdlId[i + mode * 4], &pos);
                Hu3DModelRotGet(obj->mdlId[i + mode * 4], &pos);
                pos.y = fn_1_1FD7C(0.0f, 1080.0f, obj->work[0], obj->work[1]);
                Hu3DModelRotSetV(obj->mdlId[i + mode * 4], &pos);
            }
            if (++obj->work[0] > obj->work[1]) {
                obj->objFunc = NULL;
                for (i = 0; i < num; i++) {
                    Hu3DModelAttrSet(obj->mdlId[i + mode * 4], HU3D_ATTR_DISPOFF);
                    fn_1_25FF4(i);
                }
            }
            break;
    }
    for (i = 0; i < num; i++) {
        Hu3DModelPosGet(obj->mdlId[i + mode * 4], &pos);
        fn_1_26070(i, -1, &pos, -1.0f, NULL);
    }
}

void fn_1_95A4(void)
{
    OMOBJ *obj = lbl_1_bss_18;
    obj->work[0] = 0;
    obj->work[1] = 10;
    obj->work[2] = 0;
    obj->objFunc = fn_1_8F28;
}

void fn_1_95E8(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 4; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdpresult + 0x51, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 3);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        obj->mdlId[i + 4] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdpresult + 0x50, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i + 4] = Hu3DMotionIDGet(obj->mdlId[i + 4]);
        Hu3DModelLayerSet(obj->mdlId[i + 4], 3);
        Hu3DMotionShiftSet(obj->mdlId[i + 4], obj->mtnId[i + 4], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i + 4], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        HuSprGrpDrawNoSet(lbl_1_bss_11A0[i], 0x40);
        fn_1_20108(lbl_1_bss_11A0[i], 4);
    }
    obj->objFunc = NULL;
}

void fn_1_9850(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 8; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_98E0(void)
{
    OMOBJ *obj = lbl_1_bss_1C;
    do {
        HuPrcVSleep();
    } while (obj->objFunc != NULL);
}

void fn_1_9924(OMOBJ *obj)
{
    MDPRESULT_PATH *path = &lbl_1_bss_8EC[obj->work[3]];
    HuVecF pos;
    HuVecF pos2;
    MDPRESULT_PATH *star;
    s16 i;

    switch (path->mode) {
        case 0:
            fn_1_1F948(&pos, &path->pos[0], &path->pos[1], &path->pos[2], fn_1_1F878(0.0f, 1.0f, path->time, path->maxTime));
            Hu3DModelPosSetV(obj->mdlId[obj->work[3]], &pos);
            Hu3DModelRotSet(obj->mdlId[obj->work[3]], 0.0f, fn_1_1F878(path->rotY, 1080.0f, path->time, path->maxTime), 0.0f);
            if ((path->time += 1.0f) > path->maxTime) {
                path->mode = 1;
                path->time = 0.0f;
                path->maxTime = 60.0f;
                if (obj->work[2] == 0) {
                    obj->objFunc = NULL;
                }
            }
            break;
        case 1:
            if ((path->time += 1.0f) > path->maxTime) {
                path->mode = 2;
                path->time = 0.0f;
                path->maxTime = 150.0f;
                for (i = 0, star = &lbl_1_bss_8EC[3]; i < 4; i++, star++) {
                    if (star->mode != 0) {
                        Hu3DModelPosGet(obj->mdlId[obj->work[3]], &pos);
                        Hu3DModelPosSetV(obj->mdlId[i + 3], &pos);
                        Hu3DModelScaleSet(obj->mdlId[i + 3], 0.5f, 0.5f, 0.5f);
                        Hu3DModelAttrReset(obj->mdlId[i + 3], HU3D_ATTR_DISPOFF);
                        {
                            GXColor color = { 255, 255, 255, 0 };
                            Hu3DModelPosGet(obj->mdlId[i + 3], &pos2);
                            fn_1_25E6C(i, 1, &pos2, 50.0f, &color);
                        }
                        fn_1_1F868(&star->pos[0], pos.x, pos.y, pos.z - 25.0f);
                    }
                }
            }
            break;
        case 2:
            for (i = 0, star = &lbl_1_bss_8EC[3]; i < 4; i++, star++) {
                if (star->mode != 0) {
                    fn_1_1F948(&pos, &star->pos[0], &star->pos[1], &star->pos[2], fn_1_1FC94(0.0f, 1.0f, star->time, star->maxTime - 30.0f));
                    Hu3DModelPosSetV(obj->mdlId[i + 3], &pos);
                    Hu3DModelRotGet(obj->mdlId[i + 3], &pos);
                    pos.y = fn_1_1F878(0.0f, 1440.0f, star->time, star->maxTime - 40.0f);
                    Hu3DModelRotSetV(obj->mdlId[i + 3], &pos);
                    Hu3DModelPosGet(obj->mdlId[i + 3], &pos);
                    fn_1_26070(i, -1, &pos, -1.0f, NULL);
                    if (star->time > star->maxTime - 20.0f) {
                        pos.x = pos.y = pos.z = fn_1_1FC94(0.5f, 0.0f, star->time - (star->maxTime - 20.0f), 20.0f);
                        Hu3DModelScaleSetV(obj->mdlId[i + 3], &pos);
                    }
                    if ((star->time += 1.0f) > star->maxTime) {
                        Hu3DModelAttrSet(obj->mdlId[i + 3], HU3D_ATTR_DISPOFF);
                        fn_1_25FF4(i);
                    }
                }
            }
            if ((path->time += 1.0f) > path->maxTime) {
                obj->objFunc = NULL;
            }
            break;
    }
    Hu3DModelPosGet(obj->mdlId[obj->work[3]], &pos);
    fn_1_26070(obj->work[3] + 4, -1, &pos, -1.0f, NULL);
}

void fn_1_9EBC(s16 count, u8 mask)
{
    HuVecF rot;
    OMOBJ *obj = lbl_1_bss_1C;
    MDPRESULT_PATH *path = &lbl_1_bss_8EC[obj->work[3]];
    s16 num = 4;
    float x = 0.0f;
    s16 i;

    if (lbl_1_bss_1278.tagF != 0) {
        num = 2;
    }
    path->mode = 0;
    path->time = 0.0f;
    path->maxTime = 60.0f;
    for (i = 0; i < num; i++) {
        if (mask & (1 << i)) {
            if (lbl_1_bss_1278.tagF == 0) {
                x += lbl_1_data_0[i].x;
            }
            else {
                x += lbl_1_data_0[i + 4].x;
            }
        }
    }
    if (count != 0) {
        x /= count;
    }
    if (count != 0 && count != num) {
        obj->work[2] = 1;
    }
    else {
        obj->work[2] = 0;
    }
    Hu3DModelPosGet(obj->mdlId[obj->work[3]], &path->pos[0]);
    fn_1_1F868(&path->pos[1], x, 2000.0f, -300.0f);
    fn_1_1F868(&path->pos[2], x, 400.0f, -300.0f);
    Hu3DModelRotGet(obj->mdlId[obj->work[3]], &rot);
    path->rotY = rot.y;
    if (obj->work[2] != 0) {
        for (i = 0, path = &lbl_1_bss_8EC[3]; i < num; i++, path++) {
            if (mask & (1 << i)) {
                path->mode = 1;
                path->time = 0.0f;
                path->maxTime = 120.0f;
                if (lbl_1_bss_1278.tagF == 0) {
                    Hu3DModelPosGet(obj->mdlId[obj->work[3]], &path->pos[0]);
                    fn_1_1F868(&path->pos[1], lbl_1_data_0[i].x, 800.0f, -200.0f);
                    fn_1_1F868(&path->pos[2], lbl_1_data_0[i].x, 150.0f, -100.0f);
                }
                else {
                    Hu3DModelPosGet(obj->mdlId[obj->work[3]], &path->pos[0]);
                    fn_1_1F868(&path->pos[1], lbl_1_data_0[i + 4].x, 800.0f, -250.0f);
                    fn_1_1F868(&path->pos[2], lbl_1_data_0[i + 4].x, 150.0f, -150.0f);
                }
            }
        }
    }
    HuAudFXStop(lbl_1_bss_1298);
    HuAudFXPlay(0x495);
    obj->objFunc = fn_1_9924;
}

void fn_1_A2B4(OMOBJ *obj)
{
    MDPRESULT_PATH *path = &lbl_1_bss_8EC[obj->work[3]];
    HuVecF pos;
    HuVecF target;
    HuVecF pos2;
    float t;
    float size = -1.0f;

    switch (path->mode) {
        case 0:
            t = fn_1_1FC94(0.0f, 1.0f, path->time, path->maxTime);
            size = 150.0f * t;
            fn_1_1F948(&pos, &path->pos[0], &path->pos[1], &path->pos[2], t);
            Hu3DModelPosSetV(obj->mdlId[obj->work[3]], &pos);
            Hu3DModelScaleSet(obj->mdlId[obj->work[3]], 1.5f * t, 1.5f * t, 1.5f * t);
            if ((path->time += 1.0f) > path->maxTime) {
                path->mode = 1;
                path->time = 0.0f;
                path->maxTime = 60.0f;
            }
            break;
        case 1:
            t = fn_1_1FC94(0.0f, 30.0f, path->time, path->maxTime);
            size = -1.0f;
            if ((path->time += 1.0f) > path->maxTime) {
                path->time = 0.0f;
                path->maxTime = 60.0f;
            }
            if (++obj->work[0] > 20) {
                obj->work[0] = 0;
                path->targetX = lbl_1_data_0[rand8() % 4].x;
            }
            Hu3DModelPosGet(obj->mdlId[obj->work[3]], &pos);
            target.x = path->targetX;
            target.y = 400.0f + t;
            target.z = -300.0f;
            fn_1_1FB50(&pos, &target, 30.0f);
            Hu3DModelPosSetV(obj->mdlId[obj->work[3]], &pos);
            Hu3DModelRotGet(obj->mdlId[obj->work[3]], &pos);
            pos.y -= 20.0f;
            if (pos.y > 360.0f) {
                pos.y -= 360.0f;
            }
            Hu3DModelRotSetV(obj->mdlId[obj->work[3]], &pos);
            break;
    }
    Hu3DModelPosGet(obj->mdlId[obj->work[3]], &pos2);
    fn_1_26070(obj->work[3] + 4, -1, &pos2, size, NULL);
}

void fn_1_A624(s16 no)
{
    OMOBJ *obj = lbl_1_bss_1C;
    MDPRESULT_PATH *path = &lbl_1_bss_8EC[no];

    obj->work[0] = 0;
    obj->work[3] = no;
    path->mode = 0;
    path->time = 0.0f;
    path->maxTime = 60.0f;
    fn_1_1F868(&path->pos[0], 0.0f, 400.0f, -900.0f);
    fn_1_1F868(&path->pos[1], 0.0f, 400.0f, -600.0f);
    fn_1_1F868(&path->pos[2], 0.0f, 400.0f, -300.0f);
    Hu3DModelScaleSet(obj->mdlId[obj->work[3]], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(obj->mdlId[obj->work[3]], HU3D_ATTR_DISPOFF);
    {
        GXColor colorTbl[3] = { { 255, 0, 0, 0 }, { 0, 0, 255, 0 }, { 0, 255, 0, 0 } };
        HuVecF pos;
        Hu3DModelPosGet(obj->mdlId[obj->work[3]], &pos);
        fn_1_25E6C(obj->work[3] + 4, 2, &pos, 1.0f, &colorTbl[obj->work[3]]);
    }
    lbl_1_bss_1298 = HuAudFXPlay(0x494);
    obj->objFunc = fn_1_A2B4;
}

void fn_1_A85C(OMOBJ *obj)
{
    MDPRESULT_PATH *path = &lbl_1_bss_8EC[obj->work[3]];
    HuVecF pos;

    fn_1_1F948(&pos, &path->pos[0], &path->pos[1], &path->pos[2], fn_1_1FC94(0.0f, 1.0f, path->time, path->maxTime));
    Hu3DModelPosSetV(obj->mdlId[obj->work[3]], &pos);
    if ((path->time += 1.0f) > path->maxTime) {
        Hu3DModelAttrSet(obj->mdlId[obj->work[3]], HU3D_ATTR_DISPOFF);
        obj->objFunc = NULL;
        fn_1_25FF4(obj->work[3] + 4);
    }
    Hu3DModelPosGet(obj->mdlId[obj->work[3]], &pos);
    fn_1_26070(obj->work[3] + 4, -1, &pos, -1.0f, NULL);
}

void fn_1_A984(void)
{
    OMOBJ *obj = lbl_1_bss_1C;
    MDPRESULT_PATH *path = &lbl_1_bss_8EC[obj->work[3]];

    path->mode = 0;
    path->time = 0.0f;
    path->maxTime = 60.0f;
    Hu3DModelPosGet(obj->mdlId[obj->work[3]], &path->pos[0]);
    fn_1_1F868(&path->pos[1], 0.0f, 0.0f, 600.0f);
    fn_1_1F868(&path->pos[2], 0.0f, 500.0f, 1000.0f);
    HuAudFXPlay(0x496);
    obj->objFunc = fn_1_A85C;
}

void fn_1_AA7C(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 3; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdpresult + i + 0x3A, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(obj->mdlId[i], 1.5f, 1.5f, 1.5f);
    }
    for (i = 0; i < 4; i++) {
        obj->mdlId[i + 3] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdpresult + 0x3D, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i + 3] = Hu3DMotionIDGet(obj->mdlId[i + 3]);
        Hu3DModelLayerSet(obj->mdlId[i + 3], 1);
        Hu3DMotionShiftSet(obj->mdlId[i + 3], obj->mtnId[i + 3], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i + 3], HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(obj->mdlId[i + 3], 0.5f, 0.5f, 0.5f);
    }
    obj->objFunc = NULL;
}

void fn_1_AD04(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 7; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_AD94(s16 no, s16 num)
{
    OMOBJ *obj = lbl_1_bss_24;
    HuVecF posTbl[2] = { { -180.0f, 350.0f, 0.0f }, { 180.0f, 350.0f, 0.0f } };
    s16 tens;
    s16 ones;

    num += 2;
    tens = num / 10;
    ones = num % 10;
    if (tens >= 1) {
        Hu3DModelPosSet(obj->mdlId[no * 11 + 10], posTbl[no].x - 55.0f, posTbl[no].y, posTbl[no].z);
        Hu3DModelAttrReset(obj->mdlId[no * 11 + 10], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(obj->mdlId[ones + no * 11], 55.0f + posTbl[no].x, posTbl[no].y, posTbl[no].z);
        Hu3DModelAttrReset(obj->mdlId[ones + no * 11], HU3D_ATTR_DISPOFF);
    }
    else {
        Hu3DModelPosSet(obj->mdlId[ones + no * 11], posTbl[no].x, posTbl[no].y, posTbl[no].z);
        Hu3DModelAttrReset(obj->mdlId[ones + no * 11], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_AFF4(void)
{
    OMOBJ *obj = lbl_1_bss_24;
    s16 i;
    for (i = 0; i < 22; i++) {
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
}
/* @@PART4@@ */
void fn_1_B05C(OMOBJ *obj)
{
    s16 i;
    s16 j;
    omSetStatBit(obj, 0x100);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 11; i++) {
            if (i == 10) {
                obj->mdlId[i + j * 11] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdpresult | 0x41, HU_MEMNUM_OVL, HEAP_MODEL));
            }
            else {
                obj->mdlId[i + j * 11] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdpresult + i + 0x40, HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DModelAttrSet(obj->mdlId[i + j * 11], HU3D_ATTR_DISPOFF);
        }
    }
    obj->objFunc = NULL;
}

void fn_1_B178(OMOBJ *obj)
{
    s16 i;
    s16 j;
    if (obj) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 11; i++) {
                Hu3DModelKill(obj->mdlId[i + j * 11]);
            }
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_B220(void)
{
    s16 i;
    s16 no;
    s16 order[9];
    s16 tbl[9];
    for (i = 0; i < 9; i++) {
        tbl[i] = i;
    }
    for (i = 0; i < 9; i++) {
        no = rand8() % (9 - i);
        order[i] = tbl[no];
        tbl[no] = tbl[8 - i];
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_8AC[i].no = order[i];
        OSReport("%d, ", lbl_1_bss_8AC[i].no);
    }
    OSReport("\n");
    if (lbl_1_bss_1278.tagF == 1 && lbl_1_bss_8AC[0].no + lbl_1_bss_8AC[1].no == lbl_1_bss_8AC[2].no + lbl_1_bss_8AC[3].no) {
        if (rand8() % 2 == 0) {
            lbl_1_bss_8AC[0].no = 7;
            lbl_1_bss_8AC[1].no = 8;
            lbl_1_bss_8AC[2].no = 5;
            lbl_1_bss_8AC[3].no = 4;
        }
        else {
            lbl_1_bss_8AC[0].no = 4;
            lbl_1_bss_8AC[1].no = 6;
            lbl_1_bss_8AC[2].no = 5;
            lbl_1_bss_8AC[3].no = 8;
        }
    }
}

void fn_1_B454(OMOBJ *obj, s16 no, HuVecF *pos)
{
    no--;
    lbl_1_bss_81C[no].mode = 1;
    lbl_1_bss_81C[no].time = 0.0f;
    lbl_1_bss_81C[no].maxTime = 30.0f;
    Hu3DModelPosSetV(obj->mdlId[no + 4], pos);
}

void fn_1_B510(OMOBJ *obj)
{
    HU3D_MODEL *modelP = NULL;
    HSF_DATA *hsf = NULL;
    HSF_OBJECT *object = NULL;
    s16 i;
    s16 j;
    s16 k;
    MDPRESULT_VTX *src;
    HuVecF *dst;
    float t;
    float rot;
    Mtx mtxB;
    Mtx mtxA;
    HuVecF posB;
    HuVecF posA;
    HuVecF pos;
    for (i = 0; i < 9; i++) {
        if (lbl_1_bss_81C[i].mode != 1) {
            continue;
        }
        modelP = &Hu3DData[obj->mdlId[i + 4]];
        hsf = modelP->hsf;
        object = hsf->object;
        Hu3DModelAttrReset(obj->mdlId[i + 4], HU3D_ATTR_DISPOFF);
        t = fn_1_1FC94(0.0f, 1.0f, lbl_1_bss_81C[i].time, lbl_1_bss_81C[i].maxTime);
        rot = 450.0f * t;
        if (rot > 360.0f) {
            rot = 360.0f;
        }
        PSMTXRotRad(mtxA, 'y', 0.017453292f * rot);
        rot = (450.0f * t) - 90.0f;
        if (rot < 0.0f) {
            rot = 0.0f;
        }
        PSMTXRotRad(mtxB, 'y', 0.017453292f * rot);
        t = fn_1_1FE74(350.0f, 500.0f, lbl_1_bss_81C[i].time, lbl_1_bss_81C[i].maxTime);
        Hu3DModelPosGet(obj->mdlId[i + 4], &pos);
        pos.y = t;
        Hu3DModelPosSetV(obj->mdlId[i + 4], &pos);
        if ((lbl_1_bss_81C[i].time += 1.0f) > lbl_1_bss_81C[i].maxTime) {
            lbl_1_bss_81C[i].mode = 0;
        }
        for (j = 0; j < hsf->objectNum; j++) {
            if (object->type == 2) {
                src = lbl_1_bss_81C[i].vtx;
                dst = object->mesh.vertex->data;
                for (k = 0; k < object->mesh.vertex->count; k++, dst++, src++) {
                    PSMTXMultVec(mtxB, &src->pos, &posB);
                    PSMTXMultVec(mtxA, &src->pos, &posA);
                    dst->x = posB.x + (src->weight * (posA.x - posB.x));
                    dst->y = posB.y + (src->weight * (posA.y - posB.y));
                    dst->z = posB.z + (src->weight * (posA.z - posB.z));
                }
                DCStoreRangeNoSync(object->mesh.vertex->data, object->mesh.vertex->count * sizeof(HuVecF));
                break;
            }
        }
    }
}

void fn_1_B8E8(OMOBJ *obj)
{
    HU3D_MODEL *modelP = NULL;
    HSF_DATA *hsf = NULL;
    HSF_OBJECT *object = NULL;
    s16 i;
    s16 j;
    s16 k;
    s16 size;
    HuVecF *src;
    MDPRESULT_VTX *buf;
    MDPRESULT_VTX *dst;
    float min;
    float max;
    float range;
    for (i = 0; i < 9; i++) {
        modelP = &Hu3DData[obj->mdlId[i + 4]];
        hsf = modelP->hsf;
        object = hsf->object;
        min = 9999.0f;
        max = 0.0f;
        for (j = 0; j < hsf->objectNum; j++) {
            if (object->type == 2) {
                size = object->mesh.vertex->count * sizeof(MDPRESULT_VTX);
                src = object->mesh.vertex->data;
                for (k = 0; k < object->mesh.vertex->count; k++, src++) {
                    if (src->y > max) {
                        max = src->y;
                    }
                    if (src->y < min) {
                        min = src->y;
                    }
                }
                range = max - min;
                buf = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
                dst = buf;
                src = object->mesh.vertex->data;
                for (k = 0; k < object->mesh.vertex->count; k++, src++, dst++) {
                    dst->pos = *src;
                    dst->weight = (src->y - min) / range;
                }
                lbl_1_bss_81C[i].vtx = buf;
                break;
            }
        }
    }
    fn_1_B220();
}

void fn_1_BACC(void)
{
    s16 i;
    for (i = 0; i < 9; i++) {
        if (lbl_1_bss_81C[i].vtx) {
            HuMemDirectFree(lbl_1_bss_81C[i].vtx);
        }
        lbl_1_bss_81C[i].vtx = NULL;
    }
}
void fn_1_BB60(OMOBJ *obj)
{
    MDPRESULT_GLITTER *work;
    s16 i;
    MDPRESULT_CONF *player;
    float t;
    HuVecF pos;
    for (i = 0, work = lbl_1_bss_8AC, player = lbl_1_bss_1248; i < 4; i++, work++, player++) {
        switch (work->active) {
            case 1:
                Hu3DModelPosGet(lbl_1_bss_C->mdlId[i], &pos);
                pos.y = 325.0f;
                Hu3DModelPosSet(obj->mdlId[i], pos.x, pos.y, pos.z);
                if (0.0f == work->time) {
                    fn_1_26164(i, &pos);
                }
                t = fn_1_1FC94(0.0f, 1.0f, work->time, work->maxTime);
                Hu3DModelScaleSet(obj->mdlId[i], t, t, t);
                Hu3DModelTPLvlSet(obj->mdlId[i], t);
                Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
                if ((work->time += 1.0f) > work->maxTime) {
                    HuAudFXPlay(1007);
                    lbl_1_bss_12A0[i] = HuAudFXPlay(1005);
                    work->active = 2;
                    work->time = 0.0f;
                    work->maxTime = (rand8() % 120) + 60;
                }
                break;
            case 2:
                if ((player->comF == 0 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A)) || (player->comF != 0 && (work->time += 1.0f) > work->maxTime)) {
                    work->active = 3;
                    work->time = 0.0f;
                    work->maxTime = 27.0f;
                    MdPResultPlayerMotionSet(i, 1, 0.0f, 0);
                }
                break;
            case 3:
                if ((work->time += 1.0f) > work->maxTime) {
                    HuAudFXStop(lbl_1_bss_12A0[i]);
                    HuAudFXPlay(1008);
                    work->active = 4;
                    work->time = 0.0f;
                    work->maxTime = 15.0f;
                    Hu3DModelPosGet(obj->mdlId[i], &pos);
                    Hu3DMotionSpeedSet(obj->mdlId[i], 0.0f);
                    Hu3DMotionTimeSet(obj->mdlId[i], 0.5f + lbl_1_bss_8AC[i].no);
                    fn_1_B454(obj, lbl_1_bss_8AC[i].no + 1, &pos);
                }
                break;
            case 4:
                t = fn_1_1FE74(0.0f, 1.0f, work->time, work->maxTime);
                Hu3DModelPosGet(obj->mdlId[i], &pos);
                pos.y = 325.0f + (50.0f * t);
                Hu3DModelPosSetV(obj->mdlId[i], &pos);
                pos.x = 1.0f + t;
                pos.y = 1.0f - (0.5f * t);
                pos.z = 1.0f + t;
                Hu3DModelScaleSetV(obj->mdlId[i], &pos);
                if ((work->time += 1.0f) > work->maxTime) {
                    work->active = 5;
                    work->time = 0.0f;
                    work->maxTime = 10.0f;
                }
                break;
            case 5:
                Hu3DModelTPLvlSet(obj->mdlId[i], fn_1_1FC94(1.0f, 0.0f, work->time, work->maxTime));
                if ((work->time += 1.0f) > work->maxTime) {
                    work->active = 6;
                    Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
                    MdPResultPlayerMotionSet(i, 0, 15.0f, HU3D_MOTATTR_LOOP);
                }
                break;
        }
    }
    fn_1_B510(obj);
}

void fn_1_C23C(u8 mask)
{
    MDPRESULT_GLITTER *work;
    OMOBJ *obj = lbl_1_bss_20;
    s16 i;
    for (i = 0, work = lbl_1_bss_8AC; i < 4; i++, work++) {
        if (mask & (1 << i)) {
            work->active = 1;
            work->time = 0.0f;
            work->maxTime = 10.0f;
            Hu3DMotionSpeedSet(obj->mdlId[i], 1.0f);
            Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        }
    }
    obj->objFunc = fn_1_BB60;
}

void fn_1_C358(void)
{
    s16 i;
    OMOBJ *obj = lbl_1_bss_20;
    s16 j;
    OMOBJ *obj2;
    for (i = 0; i < 13; i++) {
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    obj2 = lbl_1_bss_24;
    for (j = 0; j < 22; j++) {
        Hu3DModelAttrSet(obj2->mdlId[j], HU3D_ATTR_DISPOFF);
    }
    obj->objFunc = NULL;
}
void fn_1_C414(void)
{
    s16 i;
    s16 j;
    float t;
    HuVecF pos;
    HU3D_MODELID mdlId[4];
    mdlId[0] = lbl_1_bss_20->mdlId[lbl_1_bss_8AC[0].no + 4];
    mdlId[1] = lbl_1_bss_20->mdlId[lbl_1_bss_8AC[1].no + 4];
    mdlId[2] = lbl_1_bss_20->mdlId[lbl_1_bss_8AC[2].no + 4];
    mdlId[3] = lbl_1_bss_20->mdlId[lbl_1_bss_8AC[3].no + 4];
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
        t = fn_1_1F878(1.0f, 0.0f, i, 30.0f);
        for (j = 0; j < 4; j++) {
            Hu3DModelTPLvlSet(mdlId[j], t);
            if (j % 2 == 0) {
                Hu3DModelPosGet(mdlId[j], &pos);
                pos.x += 2.0f;
                Hu3DModelPosSetV(mdlId[j], &pos);
            }
            else {
                Hu3DModelPosGet(mdlId[j], &pos);
                pos.x -= 2.0f;
                Hu3DModelPosSetV(mdlId[j], &pos);
            }
            Hu3DModelRotGet(mdlId[j], &pos);
            pos.y += 12.0f;
            Hu3DModelRotSetV(mdlId[j], &pos);
        }
    }
    fn_1_AD94(0, lbl_1_bss_8AC[0].no + lbl_1_bss_8AC[1].no);
    fn_1_AD94(1, lbl_1_bss_8AC[2].no + lbl_1_bss_8AC[3].no);
    HuPrcSleep(60);
}
s16 fn_1_C9A0(void)
{
    s16 i;
    MDPRESULT_GLITTER *work;
    s16 winner;
    s16 maxNo;
    maxNo = 0;
    winner = 0;
    do {
        HuPrcVSleep();
        for (i = 0, work = lbl_1_bss_8AC; i < 4; i++, work++) {
            if (work->active != 0 && work->active != 6) {
                break;
            }
        }
    } while (i != 4);
    HuPrcSleep(60);
    if (lbl_1_bss_1278.tagF == 1) {
        fn_1_C414();
        if (lbl_1_bss_8AC[0].no + lbl_1_bss_8AC[1].no > lbl_1_bss_8AC[2].no + lbl_1_bss_8AC[3].no) {
            winner = 0;
        }
        else {
            winner = 2;
        }
    }
    else {
        for (i = 0, work = lbl_1_bss_8AC; i < 4; i++, work++) {
            if (work->active == 6 && maxNo < work->no) {
                maxNo = work->no;
                winner = i;
            }
        }
    }
    return winner;
}

void fn_1_CAEC(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 4; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdpresult | 0x3F, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 9; i++) {
        obj->mdlId[i + 4] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdpresult + i + 0x41, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i + 4] = Hu3DMotionIDGet(obj->mdlId[i + 4]);
        Hu3DModelLayerSet(obj->mdlId[i + 4], 1);
        Hu3DMotionSpeedSet(obj->mdlId[i + 4], 0.0f);
        Hu3DMotionTimeSet(obj->mdlId[i + 4], 0.5f);
        Hu3DModelAttrSet(obj->mdlId[i + 4], HU3D_ATTR_DISPOFF);
    }
    fn_1_B8E8(obj);
    obj->objFunc = NULL;
}

void fn_1_CD04(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        fn_1_BACC();
        for (i = 0; i < 13; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_CE0C(OMOBJ *obj)
{
    obj->objFunc = NULL;
}

void fn_1_CE18(OMOBJ *obj)
{
    if (obj) {
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_CE60(void)
{
    Hu3DModelAttrSet(lbl_1_bss_14->mdlId[1], HU3D_ATTR_DISPOFF);
    fn_1_26F74();
}
void fn_1_CE9C(void)
{
    OMOBJ *obj;
    s16 i;
    MDPRESULT_ORBIT *work;
    s16 j;
    HuVecF pos;
    obj = lbl_1_bss_10;
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    pos.y -= 50.0f;
    if (pos.y < -2000.0f) {
        Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
        pos.y = -2000.0f;
    }
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    Hu3DTexScrollPosMoveSet(obj->work[1], 0.0f, -0.04f, 0.0f);
    obj = lbl_1_bss_14;
    obj->work[0] = 1;
    for (i = 2; i < 5; i++) {
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        pos.y -= 50.0f;
        if (pos.y < -2000.0f) {
            Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            pos.y = -2000.0f;
        }
        Hu3DModelPosSetV(obj->mdlId[i], &pos);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelPosGet(obj->mdlId[i + 8], &pos);
        pos.y -= 50.0f;
        if (pos.y < -2000.0f) {
            Hu3DModelAttrSet(obj->mdlId[i + 8], HU3D_ATTR_DISPOFF);
            pos.y = -2000.0f;
        }
        Hu3DModelPosSetV(obj->mdlId[i + 8], &pos);
    }
    obj = lbl_1_bss_28;
    for (i = 0; i < 4; i++) {
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        pos.y -= 50.0f;
        if (pos.y < -2000.0f) {
            Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            pos.y = -2000.0f;
        }
        Hu3DModelPosSetV(obj->mdlId[i], &pos);
    }
    obj = lbl_1_bss_4;
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    pos.y -= 50.0f;
    if (pos.y < -2000.0f) {
        pos.y = -2000.0f;
    }
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    obj = lbl_1_bss_8;
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    pos.y -= 50.0f;
    if (pos.y < -2000.0f) {
        pos.y = -2000.0f;
    }
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    fn_1_26EAC(-50.0f);
    MdPResultBgSpeedSet(-50.0f);
    for (j = 0; j < 4; j++) {
        work = &lbl_1_bss_F9C[j];
        work->scale -= 1.0f;
        if (work->scale < -20.0f) {
            work->scale = -20.0f;
        }
    }
    fn_1_25D0C(-40.0f);
    MdPResultCameraUnk42Set(6);
}

void fn_1_D30C(float time)
{
    OMOBJ *obj = lbl_1_bss_10;
    float rate = 1.0f - time;
    fn_1_26EAC(-50.0f * rate);
    Hu3DTexScrollPosMoveSet(obj->work[1], 0.0f, -0.04f * rate, 0.0f);
    MdPResultBgSpeedSet(-50.0f * rate);
    fn_1_25D0C(-40.0f * rate);
    MdPResultCameraUnk42Set(6.0f * rate);
}

void fn_1_D40C(void)
{
    OMOBJ *obj = lbl_1_bss_10;
    Hu3DTexScrollPosMoveSet(obj->work[1], 0.0f, 0.0f, 0.0f);
    fn_1_26EAC(0.0f);
    fn_1_25D0C(0.0f);
}
s16 lbl_1_data_684[4] = { 0 };

void fn_1_D48C(OMOBJ *obj)
{
    s16 i;
    MDPRESULT_71C *work;
    HuVecF pos;
    HuVecF target;
    float angleTbl[8] = { 270.0f, 0.0f, 180.0f, 90.0f, 270.0f, 270.0f, 90.0f, 90.0f };
    switch (obj->work[2]) {
        case 0:
            if (++obj->work[0] > obj->work[1]) {
                for (i = 0; i < 4; i++) {
                    MdPResultPlayerMotionSet(i, 2, 0.0f, 0);
                }
                obj->work[0] = 0;
                obj->work[1] = 10;
                obj->work[2] = 1;
            }
            break;
        case 1:
            if (++obj->work[0] > obj->work[1]) {
                obj->work[0] = 0;
                obj->work[1] = 0;
                obj->work[2] = 2;
            }
            break;
        case 2:
            fn_1_CE9C();
            for (i = 0, work = lbl_1_bss_71C; i < 4; i++, work++) {
                if (work->mode == 0) {
                    Hu3DModelPosGet(lbl_1_bss_C->mdlId[i], &pos);
                    target.x = 400.0 * sin(M_PI * (obj->work[0] + angleTbl[i + (lbl_1_bss_1278.tagF * 4)]) / 180.0);
                    target.y = 125.0f + fn_1_1FF48(0.0f, 25.0f, work->time2, work->maxTime2);
                    target.z = (1000.0 * cos(M_PI * (obj->work[0] + angleTbl[i + (lbl_1_bss_1278.tagF * 4)]) / 180.0)) - 500.0;
                    if (lbl_1_bss_1278.tagF != 0) {
                        if (i % 2 == 0) {
                            target.x -= 70.0f;
                        }
                        else {
                            target.x += 70.0f;
                        }
                    }
                    fn_1_1FB50(&pos, &target, 30.0f);
                    Hu3DModelPosSetV(lbl_1_bss_C->mdlId[i], &pos);
                    if (lbl_1_data_684[i] % 2 == 0) {
                        pos.y = fn_1_1F878(0.0f, lbl_1_data_684[i] * 360, work->time2, work->maxTime2);
                        Hu3DModelRotSet(lbl_1_bss_C->mdlId[i], 0.0f, pos.y, 0.0f);
                    }
                    else {
                        pos.y = fn_1_1F878(0.0f, lbl_1_data_684[i] * 360, work->time2, work->maxTime2);
                        Hu3DModelRotSet(lbl_1_bss_C->mdlId[i], 0.0f, pos.y, 0.0f);
                    }
                    if ((work->time2 += 1.0f) > work->maxTime2) {
                        work->time2 = 0.0f;
                        work->maxTime2 = 240.0f;
                        lbl_1_data_684[i] = (rand8() % 4) + 1;
                    }
                    if (!work->unk30 && (work->time += 1.0f) > work->maxTime) {
                        work->time2 = 0.0f;
                        work->maxTime2 = 30.0f;
                        work->mode = 1;
                        MdPResultPlayerMotionSet(i, 4, 5.0f, HU3D_MOTATTR_LOOP);
                    }
                }
                else {
                    if ((work->time2 += 1.0f) > work->maxTime2) {
                        Hu3DModelPosGet(lbl_1_bss_C->mdlId[i], &pos);
                        pos.y -= 20.0f;
                        if (pos.y < -2000.0f) {
                            MdPResultPlayerMotionSet(i, 0, 5.0f, HU3D_MOTATTR_LOOP);
                            pos.y = -2000.0f;
                        }
                        Hu3DModelPosSetV(lbl_1_bss_C->mdlId[i], &pos);
                    }
                }
            }
            if (++obj->work[0] > 360.0f) {
                obj->work[0] -= 360;
                obj->work[1] = 0;
            }
            break;
    }
}
void fn_1_DC38(s16 winner)
{
    OMOBJ *obj = lbl_1_bss_2C;
    s16 i;
    MDPRESULT_71C *workB;
    MDPRESULT_71C *workA;
    s16 timeTbl[4] = { 120, 380, 180, 120 };
    obj->work[0] = 0;
    obj->work[1] = 90;
    obj->work[2] = 0;
    obj->work[3] = 0;
    if (lbl_1_bss_1278.tagF == 0) {
        for (i = 0; i < 4; i++) {
            workA = &lbl_1_bss_71C[i];
            if (i == winner) {
                workA->unk30 = 1.0f;
            }
            else {
                workA->unk30 = 0.0f;
            }
            workA->mode = 0;
            workA->time = 0.0f;
            workA->maxTime = timeTbl[lbl_1_bss_10D4[i].no];
            workA->time2 = 0.0f;
            workA->maxTime2 = 120.0f;
        }
    }
    else {
        for (i = 0; i < 2; i++) {
            workA = &lbl_1_bss_71C[i * 2];
            workB = &lbl_1_bss_71C[(i * 2) + 1];
            if (i == winner) {
                workA->unk30 = workB->unk30 = 1.0f;
            }
            else {
                workA->unk30 = workB->unk30 = 0.0f;
            }
            workA->mode = workB->mode = 0;
            workA->time = workB->time = 0.0f;
            workA->maxTime = workB->maxTime = 380.0f;
            workA->time2 = 0.0f;
            workA->maxTime2 = 120.0f;
            workB->time2 = 0.0f;
            workB->maxTime2 = 120.0f;
        }
    }
    fn_1_4124();
    HuAudFXPlay(1183);
    HuAudFXPlay(1184);
    obj->objFunc = fn_1_D48C;
}
void fn_1_DED4(OMOBJ *obj)
{
    s16 i;
    MDPRESULT_71C *work;
    float t;
    HuVecF pos;
    for (i = 0, work = lbl_1_bss_71C; i < 4; i++, work++) {
        if (work->mode == 0) {
            continue;
        }
        pos.x = fn_1_1FD7C(work->start.x, work->end.x, work->time, work->maxTime);
        pos.y = fn_1_1FD7C(work->start.y, work->end.y, work->time, work->maxTime);
        pos.z = fn_1_1FD7C(work->start.z, work->end.z, work->time, work->maxTime);
        Hu3DModelPosSetV(lbl_1_bss_C->mdlId[i], &pos);
        pos.y = fn_1_1FD7C(work->unk34, -2160.0f, work->time, work->maxTime);
        Hu3DModelRotSet(lbl_1_bss_C->mdlId[i], 0.0f, pos.y, 0.0f);
        if ((work->time += 1.0f) > work->maxTime) {
            HuAudFXStop(lbl_1_bss_129C);
            Hu3DModelScaleSet(lbl_1_bss_C->mdlId[i], 1.0f, 1.0f, 0.1f);
            MdPResultPlayerMotionSet(i, 7, 10.0f, 0);
            work->mode = 0;
            obj->objFunc = NULL;
        }
    }
    for (i = 0, work = lbl_1_bss_71C; i < 4; i++, work++) {
        if (work->mode != 0) {
            break;
        }
    }
    t = fn_1_1F878(0.0f, 1.0f, obj->work[0], 180.0f);
    fn_1_D30C(t);
    if (++obj->work[0] > 180) {
        fn_1_D40C();
        for (i = 0; i < 4; i++) {
            fn_1_26BE4(i);
            fn_1_26BE4(i + 4);
            lbl_1_bss_C->objFunc = NULL;
        }
        fn_1_1F868(&pos, 0.0f, 250.0f, 750.0f);
        for (i = 0; i < 2; i++) {
            fn_1_26164(i, &pos);
        }
        fn_1_1F868(&pos, 0.0f, 100.0f, 0.0f);
        fn_1_26EB0(&pos);
        Hu3DModelAttrReset(lbl_1_bss_14->mdlId[1], HU3D_ATTR_DISPOFF);
        fn_1_20188(lbl_1_bss_11A0[4], 4);
        if (lbl_1_bss_1278.tagF == 0) {
            HuSprAttrReset(lbl_1_bss_11A0[4], 0, 4);
            HuSprAttrSet(lbl_1_bss_11A0[4], 4, 4);
        }
        else {
            HuSprAttrReset(lbl_1_bss_11A0[4], 4, 4);
            HuSprAttrSet(lbl_1_bss_11A0[4], 0, 4);
        }
        obj->objFunc = NULL;
    }
}
void fn_1_E658(s16 no)
{
    s16 i;
    MDPRESULT_71C *workA;
    MDPRESULT_71C *workB;
    OMOBJ *obj = lbl_1_bss_2C;
    float heightTbl[11] = { 150.0f, 150.0f, 150.0f, 150.0f, 150.0f, 150.0f, 150.0f, 175.0f, 150.0f, 160.0f, 175.0f };
    HuVecF rot;
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    for (i = 0, workA = lbl_1_bss_71C; i < 4; i++, workA++) {
        workA->mode = 0;
    }
    if (lbl_1_bss_1278.tagF == 0) {
        workA = &lbl_1_bss_71C[no];
        workA->mode = 1;
        workA->time = 0.0f;
        workA->maxTime = 180.0f;
        Hu3DModelPosGet(lbl_1_bss_C->mdlId[no], &workA->start);
        fn_1_1F868(&workA->end, 0.0f, heightTbl[lbl_1_bss_1248[no].charNo], 800.0f);
        Hu3DModelRotGet(lbl_1_bss_C->mdlId[no], &rot);
        workA->unk34 = rot.y;
    }
    else {
        workA = &lbl_1_bss_71C[no * 2];
        workB = &lbl_1_bss_71C[(no * 2) + 1];
        workA->mode = workB->mode = 1;
        workA->time = workB->time = 0.0f;
        workA->maxTime = workB->maxTime = 180.0f;
        Hu3DModelPosGet(lbl_1_bss_C->mdlId[no * 2], &workA->start);
        fn_1_1F868(&workA->end, -40.0f, heightTbl[lbl_1_bss_1248[no * 2].charNo], 800.0f);
        Hu3DModelRotGet(lbl_1_bss_C->mdlId[no * 2], &rot);
        workA->unk34 = rot.y;
        Hu3DModelPosGet(lbl_1_bss_C->mdlId[(no * 2) + 1], &workB->start);
        fn_1_1F868(&workB->end, 40.0f, heightTbl[lbl_1_bss_1248[(no * 2) + 1].charNo], 760.0f);
        Hu3DModelRotGet(lbl_1_bss_C->mdlId[(no * 2) + 1], &rot);
        workB->unk34 = rot.y;
    }
    obj->objFunc = fn_1_DED4;
}
/* @@PART5@@ */
/* other parts' functions part 5 calls that the header lacks (part 1 to add) */
void fn_1_4694(OMOBJ *obj);
void fn_1_4A9C(OMOBJ *obj);
void fn_1_4CD4(OMOBJ *obj);
void fn_1_4EF0(OMOBJ *obj);
void fn_1_5160(OMOBJ *obj);
void fn_1_6CB8(OMOBJ *obj);
void fn_1_8184(OMOBJ *obj);
void fn_1_8B70(s16 no);
void fn_1_8F28(OMOBJ *obj);
void fn_1_95E8(OMOBJ *obj);
void fn_1_9EBC(s16 winNum, u8 winMask);
void fn_1_A624(s16 no);
void fn_1_A85C(OMOBJ *obj);
void fn_1_AA7C(OMOBJ *obj);
void fn_1_B05C(OMOBJ *obj);
void fn_1_CAEC(OMOBJ *obj);
void fn_1_CE0C(OMOBJ *obj);
void fn_1_1AD68(OMOBJ *obj);
void fn_1_1E358(OMOBJ *obj);
void fn_1_1F308(void);
void fn_1_252F8(void);
void fn_1_25B90(void);
void fn_1_1018C(OMOBJ *obj, MDPRESULT_CAMERA *camera);
void fn_1_E9E8(void)
{
    fn_1_49C8(lbl_1_bss_C);
    fn_1_4E68(lbl_1_bss_4);
    fn_1_50C0(lbl_1_bss_8);
    fn_1_52C4(lbl_1_bss_10);
    fn_1_7518(lbl_1_bss_14);
    fn_1_83E0(lbl_1_bss_28);
    fn_1_9850(lbl_1_bss_18);
    fn_1_AD04(lbl_1_bss_1C);
    fn_1_CD04(lbl_1_bss_20);
    fn_1_B178(lbl_1_bss_24);
    fn_1_CE18(lbl_1_bss_2C);
    fn_1_3304(lbl_1_bss_30);
    lbl_1_bss_34->objFunc = NULL;
    lbl_1_bss_38->objFunc = NULL;
    lbl_1_bss_3C->objFunc = NULL;
    fn_1_25B90();
    fn_1_2208();
    fn_1_1C34();
    fn_1_1AA4();
}

void fn_1_F0A4(OMOBJ *obj)
{
    if (!WipeCheck()) {
        fn_1_E9E8();
        omOvlReturnEx(1, 1);
    }
}

void fn_1_F0E0(OMOBJ *obj)
{
    if (omSysExitReq) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = fn_1_F0A4;
    }
}

void fn_1_F138(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        HuWinDispOff(lbl_1_bss_1304[i]);
    }
    HuSprPriSet(lbl_1_bss_11A0[5], 0, 5500);
    fn_1_20188(lbl_1_bss_11A0[5], HUSPR_ATTR_DISPOFF);
    HuPrcSleep(5);
}

void fn_1_F1C4(void)
{
    s16 i;
    s16 num;
    s16 total;
    fn_1_17B10();
    fn_1_E9E8();
    OSReport("----------- mpKill()\n");
    total = 0;
    for (i = 0; i < 4; i++) {
        num = lbl_1_bss_10D4[i].star - lbl_1_bss_10D4[i].handicap;
        if (num < 0) {
            num = 0;
        }
        OSReport("starbank add :: num(%d), star(%d), handi(%d)\n", num, lbl_1_bss_10D4[i].star, lbl_1_bss_10D4[i].handicap);
        total += num;
    }
    OSReport("starbank :: %d\n", total);
    OSReport("mapno :: %d\n", lbl_1_bss_1278.boardNo);
    GWBoardPlayNumAdd(lbl_1_bss_1278.boardNo, 1);
    if (lbl_1_bss_1278.tagF == 0) {
        OSReport("battle!!\n");
        for (i = 0; i < 4; i++) {
            OSReport("%d ) %d-%d\n", i, lbl_1_bss_1248[i].charNo, lbl_1_bss_10D4[i].rank);
            if (lbl_1_bss_10D4[i].rank == 0 && lbl_1_bss_1248[i].comF == 0) {
                GWCharPlayNumInc(lbl_1_bss_1248[i].charNo, lbl_1_bss_1278.boardNo);
            }
        }
    } else {
        OSReport("tag!!\n");
        for (i = 0; i < 2; i++) {
            OSReport("%d ) %d,%d-%d\n", i, lbl_1_bss_1248[i * 2].charNo, lbl_1_bss_1248[(i * 2) + 1].charNo, lbl_1_bss_10D4[i].rank);
            if (lbl_1_bss_10D4[i].rank == 0) {
                if (lbl_1_bss_1248[i * 2].comF == 0) {
                    GWCharPlayNumInc(lbl_1_bss_1248[i * 2].charNo, lbl_1_bss_1278.boardNo);
                }
                if (lbl_1_bss_1248[(i * 2) + 1].comF == 0) {
                    GWCharPlayNumInc(lbl_1_bss_1248[(i * 2) + 1].charNo, lbl_1_bss_1278.boardNo);
                }
            }
        }
    }
    GWBankStarAdd(total);
    SLSaveBoardEndExec();
    omOvlReturnEx(1, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_F548(void)
{
    lbl_1_bss_0 = omInitObjMan(27, 0x2000);
    omGameSysInit(lbl_1_bss_0);
    fn_1_1930(fn_1_1018C);
    fn_1_1B00();
    fn_1_1F54();
    fn_1_2BF0();
    fn_1_3CC();
    fn_1_2CA8();
    fn_1_252F8();
    fn_1_1F308();
    lbl_1_bss_C = omAddObjEx(lbl_1_bss_0, 0x1000, 4, 80, -1, fn_1_4694);
    lbl_1_bss_4 = omAddObjEx(lbl_1_bss_0, 0x1000, 2, 8, -1, fn_1_4CD4);
    lbl_1_bss_8 = omAddObjEx(lbl_1_bss_0, 0x1000, 2, 8, -1, fn_1_4EF0);
    lbl_1_bss_10 = omAddObjEx(lbl_1_bss_0, 0x1000, 2, 2, -1, fn_1_5160);
    lbl_1_bss_14 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, fn_1_6CB8);
    lbl_1_bss_28 = omAddObjEx(lbl_1_bss_0, 0x1000, 4, 4, -1, fn_1_8184);
    lbl_1_bss_18 = omAddObjEx(lbl_1_bss_0, 0x1000, 8, 8, -1, fn_1_95E8);
    lbl_1_bss_1C = omAddObjEx(lbl_1_bss_0, 0x1000, 8, 8, -1, fn_1_AA7C);
    lbl_1_bss_20 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, fn_1_CAEC);
    lbl_1_bss_24 = omAddObjEx(lbl_1_bss_0, 0x1000, 32, 0, -1, fn_1_B05C);
    lbl_1_bss_2C = omAddObjEx(lbl_1_bss_0, 0x1000, 0, 0, -1, fn_1_CE0C);
    lbl_1_bss_30 = omAddObjEx(lbl_1_bss_0, 0x1000, 1, 1, -1, fn_1_31F8);
    lbl_1_bss_34 = omAddObjEx(lbl_1_bss_0, 0x1000, 0, 0, -1, fn_1_17DCC);
    lbl_1_bss_38 = omAddObjEx(lbl_1_bss_0, 0x1000, 3, 3, -1, fn_1_1AD68);
    lbl_1_bss_3C = omAddObjEx(lbl_1_bss_0, 0x1000, 0, 0, -1, fn_1_1E358);
    HuPrcChildCreate(fn_1_F1C4, 0x3000, 0x3000, 0, lbl_1_bss_0);
}

void fn_1_10098(void)
{
    HuDataDirCloseAll();
}

void ObjectSetup(void)
{
    OSReport("\n-----===== MARIO PARTY 6 :: PARTY RESULT =====-----\n\n");
    HuDataDirCloseAll();
    fn_1_F548();
}

int _prolog(void) {
    const VoidFunc* ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc* dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void fn_1_1018C(OMOBJ *obj, MDPRESULT_CAMERA *camera)
{
    camera->centerEnd.x = 0.0f;
    camera->centerEnd.y = 65.0f;
    camera->centerEnd.z = -800.0f;
    camera->rotEnd.x = -7.25f;
    camera->rotEnd.y = 0.0f;
    camera->rotEnd.z = 0.0f;
    camera->zoomEnd = 2150.0f;
    fn_1_1764(camera, 15.0f);
}

void fn_1_10270(OMOBJ *obj, MDPRESULT_CAMERA *camera)
{
    camera->center.x = 0.0f;
    camera->center.y = 65.0f;
    camera->center.z = -800.0f;
    camera->rot.x = -7.25f;
    camera->rot.y = 0.0f;
    camera->rot.z = 0.0f;
    camera->zoom = 2150.0f;
}

s32 fn_1_102E4(void)
{
    fn_1_4B44();
    fn_1_4C60();
    fn_1_258C(4, 0xE0000, 1);
    fn_1_246C();
    return 1;
}

s32 fn_1_105CC(void)
{
    fn_1_4B44();
    fn_1_258C(3, 0xE0001, 1);
    fn_1_246C();
    HuAudFXPlay(0x490);
    fn_1_8B70(0);
    HuPrcSleep(60);
    fn_1_4B44();
    fn_1_258C(3, 0xE0002, 1);
    fn_1_246C();
    fn_1_95A4();
    HuPrcSleep(10);
    HuAudFXPlay(0x491);
    HuPrcSleep(50);
    return 1;
}

s32 fn_1_10B34(void)
{
    fn_1_4C60();
    fn_1_258C(2, 0xE0003, 1);
    fn_1_246C();
    HuAudFXPlay(0x492);
    fn_1_8B70(1);
    HuPrcSleep(60);
    fn_1_4C60();
    fn_1_258C(2, 0xE0004, 1);
    fn_1_246C();
    fn_1_95A4();
    HuPrcSleep(10);
    HuAudFXPlay(0x493);
    HuPrcSleep(50);
    return 1;
}

s16 fn_1_1109C(s16 bonusNo, u8 *winMask)
{
    s16 i;
    s16 max = 0;
    s16 num;
    s16 winNum = 0;
    s16 score[4];
    if (lbl_1_bss_1278.tagF == 0) {
        num = 4;
    } else {
        num = 2;
    }
    for (i = 0; i < num; i++) {
        score[i] = lbl_1_bss_10D4[i].bonus[bonusNo];
    }
    *winMask = 0;
    for (i = 0, max = 0; i < num; i++) {
        if (max <= score[i]) {
            max = score[i];
        }
    }
    for (i = 0; i < num; i++) {
        if (max == score[i]) {
            winNum++;
            *winMask |= 1 << i;
        }
    }
    if (max == 0) {
        winNum = 0;
        *winMask = 0;
    }
    return winNum;
}

void fn_1_11208(s16 bonusNo)
{
    u32 mesTbl[16][3] = {
        { 0xE0005, 0xE0037, 0xE0013 },
        { 0xE0006, 0xE0006, 0xE0006 },
        { 0xE0007, 0xE0038, 0xE0014 },
        { 0xE0008, 0xE0008, 0xE0008 },
        { 0xE0009, 0xE0039, 0xE0015 },
        { 0xE000A, 0xE000A, 0xE000A },
        { 0xE000B, 0xE000B, 0xE000B },
        { 0xE000C, 0xE000D, 0xE000C },
        { 0xE000E, 0xE003A, 0xE0016 },
        { 0xE000C, 0xE000D, 0xE000C },
        { 0xE001D, 0xE003B, 0xE0025 },
        { 0xE001E, 0xE001E, 0xE001E },
        { 0xE001F, 0xE001F, 0xE001F },
        { 0xE0020, 0xE0021, 0xE0020 },
        { 0xE0022, 0xE003C, 0xE0026 },
        { 0xE0020, 0xE0021, 0xE0020 },
    };
    s16 i;
    s16 winNo;
    u8 winNum;
    s16 insertNo;
    u8 winMask;
    winNo = 3;
    if (bonusNo == 1) {
        winNo = 2;
    }
    if (winNo == 3) {
        fn_1_4B44();
    } else {
        fn_1_4C60();
    }
    fn_1_258C(winNo, mesTbl[lbl_1_bss_1278.tagF * 10][bonusNo], 1);
    fn_1_246C();
    winNum = fn_1_1109C(bonusNo, &winMask);
    fn_1_A624(bonusNo);
    HuPrcSleep(60);
    fn_1_7560(1, 0);
    HuPrcSleep(180);
    if (lbl_1_bss_1278.tagF == 0) {
        switch (winNum) {
            case 2:
                if (winNo == 3) {
                    fn_1_4B44();
                } else {
                    fn_1_4C60();
                }
                fn_1_258C(winNo, mesTbl[2][bonusNo], 1);
                fn_1_246C();
                break;
            case 3:
                if (winNo == 3) {
                    fn_1_4B44();
                } else {
                    fn_1_4C60();
                }
                fn_1_258C(winNo, mesTbl[4][bonusNo], 1);
                fn_1_246C();
                break;
        }
        fn_1_9EBC(winNum, winMask);
        fn_1_7560(3, 0);
        HuPrcSleep(60);
        if (winNum == 0 || winNum == 4) {
            HuAudFXPlay(0x498);
        } else {
            HuAudFXPlay(0x497);
        }
        fn_1_7560(2, winMask);
        for (i = 0; i < 4; i++) {
            if ((winMask & (1 << i)) == 0) {
                fn_1_3364(i, 6, 15.0f, 0);
            } else if (winNum == 4) {
                fn_1_3364(i, 6, 15.0f, 0);
            } else {
                fn_1_3364(i, 5, 15.0f, 0);
            }
        }
        fn_1_378C();
        for (i = 0, insertNo = 0; i < 4; i++) {
            if (winMask & (1 << i)) {
                if (winNum == 1 || winNum == 2 || winNum == 3) {
                    fn_1_27A4(4, lbl_1_bss_1278.charMes[i], (s16)insertNo++);
                } else {
                    fn_1_27A4(winNo, lbl_1_bss_1278.charMes[i], (s16)insertNo++);
                }
            }
        }
        switch (winNum) {
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_4->mdlId[0], lbl_1_bss_4->mtnId[4], 0.0f, 10.0f, 0);
                Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[0], lbl_1_bss_8->mtnId[4], 0.0f, 10.0f, 0);
                fn_1_258C(4, mesTbl[1][bonusNo], 1);
                fn_1_246C();
                break;
            case 0:
                if (winNo == 3) {
                    fn_1_4B44();
                } else {
                    fn_1_4C60();
                }
                fn_1_258C(winNo, mesTbl[8][bonusNo], 1);
                fn_1_246C();
                fn_1_258C(winNo, mesTbl[9][bonusNo], 1);
                fn_1_246C();
                break;
            case 2:
                Hu3DMotionShiftSet(lbl_1_bss_4->mdlId[0], lbl_1_bss_4->mtnId[4], 0.0f, 10.0f, 0);
                Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[0], lbl_1_bss_8->mtnId[4], 0.0f, 10.0f, 0);
                fn_1_258C(4, mesTbl[3][bonusNo], 1);
                fn_1_246C();
                break;
            case 3:
                Hu3DMotionShiftSet(lbl_1_bss_4->mdlId[0], lbl_1_bss_4->mtnId[4], 0.0f, 10.0f, 0);
                Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[0], lbl_1_bss_8->mtnId[4], 0.0f, 10.0f, 0);
                fn_1_258C(4, mesTbl[5][bonusNo], 1);
                fn_1_246C();
                break;
            case 4:
                if (winNo == 3) {
                    fn_1_4B44();
                } else {
                    fn_1_4C60();
                }
                fn_1_258C(winNo, mesTbl[6][bonusNo], 1);
                fn_1_246C();
                fn_1_258C(winNo, mesTbl[7][bonusNo], 1);
                fn_1_246C();
                break;
        }
        if (winNum != 0 && winNum != 4) {
            for (i = 0; i < 4; i++) {
                if (winMask & (1 << i)) {
                    lbl_1_bss_10D4[i].star++;
                }
            }
        }
    } else {
        fn_1_7560(3, 0);
        fn_1_9EBC(winNum, winMask);
        HuPrcSleep(60);
        if (winNum == 0 || winNum == 2) {
            HuAudFXPlay(0x498);
        } else {
            HuAudFXPlay(0x497);
        }
        fn_1_7560(2, winMask);
        if (winNum == 2 || winNum == 0) {
            fn_1_3364(0, 6, 15.0f, 0);
            fn_1_3364(1, 6, 15.0f, 0);
            fn_1_3364(2, 6, 15.0f, 0);
            fn_1_3364(3, 6, 15.0f, 0);
        } else if (winMask & 1) {
            fn_1_3364(0, 5, 15.0f, 0);
            fn_1_3364(1, 5, 15.0f, 0);
            fn_1_3364(2, 6, 15.0f, 0);
            fn_1_3364(3, 6, 15.0f, 0);
        } else {
            fn_1_3364(0, 6, 15.0f, 0);
            fn_1_3364(1, 6, 15.0f, 0);
            fn_1_3364(2, 5, 15.0f, 0);
            fn_1_3364(3, 5, 15.0f, 0);
        }
        fn_1_378C();
        if (winNum == 1) {
            if (winMask & 1) {
                fn_1_27A4(4, lbl_1_bss_1278.charMes[0], 0);
                fn_1_27A4(4, lbl_1_bss_1278.charMes[1], 1);
                fn_1_27A4(4, lbl_1_bss_1278.pairMes[0], 2);
            } else {
                fn_1_27A4(4, lbl_1_bss_1278.charMes[2], 0);
                fn_1_27A4(4, lbl_1_bss_1278.charMes[3], 1);
                fn_1_27A4(4, lbl_1_bss_1278.pairMes[1], 2);
            }
        } else if (winMask & 1) {
            fn_1_27A4(winNo, lbl_1_bss_1278.charMes[0], 0);
            fn_1_27A4(winNo, lbl_1_bss_1278.charMes[1], 1);
            fn_1_27A4(winNo, lbl_1_bss_1278.pairMes[0], 2);
        } else {
            fn_1_27A4(winNo, lbl_1_bss_1278.charMes[2], 0);
            fn_1_27A4(winNo, lbl_1_bss_1278.charMes[3], 1);
            fn_1_27A4(winNo, lbl_1_bss_1278.pairMes[1], 2);
        }
        switch (winNum) {
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_4->mdlId[0], lbl_1_bss_4->mtnId[4], 0.0f, 10.0f, 0);
                Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[0], lbl_1_bss_8->mtnId[4], 0.0f, 10.0f, 0);
                fn_1_258C(4, mesTbl[11][bonusNo], 1);
                fn_1_246C();
                break;
            case 0:
                if (winNo == 3) {
                    fn_1_4B44();
                } else {
                    fn_1_4C60();
                }
                fn_1_258C(winNo, mesTbl[14][bonusNo], 1);
                fn_1_246C();
                fn_1_258C(winNo, mesTbl[15][bonusNo], 1);
                fn_1_246C();
                break;
            case 2:
                if (winNo == 3) {
                    fn_1_4B44();
                } else {
                    fn_1_4C60();
                }
                fn_1_258C(winNo, mesTbl[12][bonusNo], 1);
                fn_1_246C();
                fn_1_258C(winNo, mesTbl[13][bonusNo], 1);
                fn_1_246C();
                break;
        }
        if (winNum == 1) {
            for (i = 0; i < 2; i++) {
                if (winMask & (1 << i)) {
                    lbl_1_bss_10D4[i].star++;
                }
            }
        }
    }
    Hu3DMotionShiftSet(lbl_1_bss_4->mdlId[0], lbl_1_bss_4->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
    Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[0], lbl_1_bss_8->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
    fn_1_98E0();
    fn_1_7560(0, 0);
    fn_1_A984();
    fn_1_37EC();
}

/* @@PART6@@ */

s32 fn_1_1295C(void)
{
    OMOBJ *work = lbl_1_bss_8;
    Hu3DMotionShiftSet(work->mdlId[0], work->mtnId[1], 0.0f, 10.0f, 0);
    work->work[3] = 0;
    work->objFunc = fn_1_4BB8;
    fn_1_258C(2, 0xE0017, 1);
    fn_1_246C();
    fn_1_23C0();
    return 1;
}

s16 fn_1_12C80(u8 *mask)
{
    u8 bits = 0;
    s16 num = 4;
    s16 count = 0;
    s16 i;
    if (lbl_1_bss_1278.tagF == 1) {
        num = 2;
    }
    for (i = 0; i < num; i++) {
        if (lbl_1_bss_10D4[i].no == 0) {
            count++;
        }
    }
    if (count == 1) {
        return 0;
    }
    for (i = 0; i < num; i++) {
        if (lbl_1_bss_10D4[i].no == 0) {
            bits |= 1 << i;
        }
    }
    *mask = bits;
    return 1;
}

s32 fn_1_12D7C(u8 mask)
{
    s16 winner = 0;
    s16 i;
    HuPrcSleep(120);
    lbl_1_bss_12B0[0] = HuAudSStreamPlay(34);
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_258C(2, 0xE0018, 1);
        fn_1_246C();
        fn_1_258C(2, 0xE0019, 1);
        fn_1_246C();
        fn_1_295C(0x10003, 0);
        fn_1_C23C(mask);
        winner = fn_1_C9A0();
        fn_1_2B44();
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_10D4[i].no == 0) {
                if (i == winner) {
                    MdPResultPlayerMotionShift(i, i + 20, 0);
                    lbl_1_bss_10D4[i].no = 0;
                } else {
                    MdPResultPlayerMotionShift(i, i + 24, 0);
                    lbl_1_bss_10D4[i].no = 1;
                }
            }
        }
        fn_1_27A4(2, lbl_1_bss_1278.charMes[winner], 0);
        fn_1_378C();
        fn_1_258C(2, 0xE001A, 1);
        fn_1_246C();
    } else {
        fn_1_258C(2, 0xE0027, 1);
        fn_1_246C();
        fn_1_258C(2, 0xE0019, 1);
        fn_1_246C();
        fn_1_295C(0x10003, 0);
        fn_1_C23C(0xF);
        winner = fn_1_C9A0();
        fn_1_2B44();
        if (winner == 0) {
            lbl_1_bss_10D4[0].no = 0;
            lbl_1_bss_10D4[1].no = 1;
            MdPResultPlayerMotionShift(0, 20, 0);
            MdPResultPlayerMotionShift(1, 21, 0);
            MdPResultPlayerMotionShift(2, 26, 0);
            MdPResultPlayerMotionShift(3, 27, 0);
            fn_1_27A4(2, lbl_1_bss_1278.charMes[0], 0);
            fn_1_27A4(2, lbl_1_bss_1278.charMes[1], 1);
            fn_1_27A4(2, lbl_1_bss_1278.pairMes[0], 2);
        } else {
            lbl_1_bss_10D4[0].no = 1;
            lbl_1_bss_10D4[1].no = 0;
            MdPResultPlayerMotionShift(0, 24, 0);
            MdPResultPlayerMotionShift(1, 25, 0);
            MdPResultPlayerMotionShift(2, 22, 0);
            MdPResultPlayerMotionShift(3, 23, 0);
            fn_1_27A4(2, lbl_1_bss_1278.charMes[2], 0);
            fn_1_27A4(2, lbl_1_bss_1278.charMes[3], 1);
            fn_1_27A4(2, lbl_1_bss_1278.pairMes[1], 2);
        }
        fn_1_378C();
        fn_1_258C(2, 0xE0028, 1);
        fn_1_246C();
    }
    fn_1_C358();
    fn_1_258C(2, 0xE001B, 1);
    fn_1_246C();
    fn_1_37EC();
    HuAudSStreamFadeOut(lbl_1_bss_12B0[0], 1000);
    return 1;
}

/* @@PART7@@ */
s32 fn_1_15378(void)
{
    s16 i;
    s16 idx = 0;
    s16 num;

    num = 4;
    if (lbl_1_bss_1278.tagF == 1) {
        num = 2;
    }
    for (i = 0; i < num; i++) {
        if (lbl_1_bss_10D4[i].no == 0) {
            idx = i;
            break;
        }
    }
    MdPResultMainWinClose();
    fn_1_DC38(idx);
    HuPrcSleep(90);
    lbl_1_bss_12B0[2] = HuAudSStreamPlay(35);
    HuPrcSleep(510);
    if (lbl_1_bss_1278.tagF == 0) {
        MdPResultMainWinInsertMesSet(4, lbl_1_bss_1278.charMes[idx], 0);
        MdPResultMainWinMesSet(4, 0xE001C, 1);
        MdPResultMainWinWait();
    } else {
        if (idx == 0) {
            MdPResultMainWinInsertMesSet(4, lbl_1_bss_1278.charMes[0], 0);
            MdPResultMainWinInsertMesSet(4, lbl_1_bss_1278.charMes[1], 1);
            MdPResultMainWinInsertMesSet(4, lbl_1_bss_1278.pairMes[0], 2);
        } else {
            MdPResultMainWinInsertMesSet(4, lbl_1_bss_1278.charMes[2], 0);
            MdPResultMainWinInsertMesSet(4, lbl_1_bss_1278.charMes[3], 1);
            MdPResultMainWinInsertMesSet(4, lbl_1_bss_1278.pairMes[1], 2);
        }
        MdPResultMainWinMesSet(4, 0xE0029, 1);
        MdPResultMainWinWait();
    }
    MdPResultMainWinClose();
    HuAudSStreamFadeOut(lbl_1_bss_12B0[2], 1000);
    HuPrcSleep(60);
    lbl_1_bss_12B0[1] = HuAudSStreamPlay(36);
    lbl_1_bss_129C = HuAudFXPlay(1178);
    fn_1_E658(idx);
    return 1;
}

void fn_1_1648C(void)
{
    s32 order[4] = { 0, 1, 2, 3 };
    s32 i;
    s32 j;
    s32 temp;

    if (lbl_1_bss_1278.tagF == 0) {
        for (i = 0; i < 4; i++) {
            for (j = i; j < 4; j++) {
                if (lbl_1_bss_10D4[order[j]].star >= lbl_1_bss_10D4[order[i]].star) {
                    temp = order[i];
                    order[i] = order[j];
                    order[j] = temp;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            for (j = i; j < 4; j++) {
                if (lbl_1_bss_10D4[order[j]].star == lbl_1_bss_10D4[order[i]].star
                    && lbl_1_bss_10D4[order[j]].coin >= lbl_1_bss_10D4[order[i]].coin) {
                    temp = order[i];
                    order[i] = order[j];
                    order[j] = temp;
                }
            }
        }
        j = 0;
        lbl_1_bss_10D4[order[0]].no = j;
        for (i = 1; i < 4; i++) {
            j++;
            lbl_1_bss_10D4[order[i]].no = j;
            if (lbl_1_bss_10D4[order[i]].star == lbl_1_bss_10D4[order[i - 1]].star
                && lbl_1_bss_10D4[order[i]].coin == lbl_1_bss_10D4[order[i - 1]].coin) {
                lbl_1_bss_10D4[order[i]].no = lbl_1_bss_10D4[order[i - 1]].no;
            }
        }
        for (i = 0; i < 4; i++) {
            OSReport("%d\n", lbl_1_bss_10D4[i].no);
        }
    } else {
        if (lbl_1_bss_10D4[0].star == lbl_1_bss_10D4[1].star) {
            if (lbl_1_bss_10D4[0].coin == lbl_1_bss_10D4[1].coin) {
                lbl_1_bss_10D4[0].no = lbl_1_bss_10D4[1].no = 0;
            } else if (lbl_1_bss_10D4[0].coin > lbl_1_bss_10D4[1].coin) {
                lbl_1_bss_10D4[0].no = 0;
                lbl_1_bss_10D4[1].no = 1;
            } else if (lbl_1_bss_10D4[0].coin < lbl_1_bss_10D4[1].coin) {
                lbl_1_bss_10D4[0].no = 1;
                lbl_1_bss_10D4[1].no = 0;
            }
        } else if (lbl_1_bss_10D4[0].star > lbl_1_bss_10D4[1].star) {
            lbl_1_bss_10D4[0].no = 0;
            lbl_1_bss_10D4[1].no = 1;
        } else {
            lbl_1_bss_10D4[0].no = 1;
            lbl_1_bss_10D4[1].no = 0;
        }
        for (i = 0; i < 2; i++) {
            OSReport("%d\n", lbl_1_bss_10D4[i].no);
        }
    }
}

void fn_1_169A4(void)
{
    u8 mask = 0;

    fn_1_4B44();
    fn_1_4C60();
    MdPResultMainWinMesSet(4, 0xE0000, 1);
    MdPResultMainWinWait();
    fn_1_105CC();
    fn_1_10B34();
    if (lbl_1_bss_1278.bonusStarF != 0) {
        fn_1_11208(0);
        fn_1_11208(1);
        fn_1_11208(2);
    }
    fn_1_4C60();
    MdPResultMainWinMesSet(2, 0xE0017, 1);
    MdPResultMainWinWait();
    MdPResultMainWinClose();
    fn_1_1648C();
    HuAudSStreamFadeOut(lbl_1_bss_12B0[0], 1000);
    if (fn_1_12C80(&mask)) {
        fn_1_12D7C(mask);
    }
    fn_1_15378();
}

s32 fn_1_170DC(void)
{
    s16 i;

    HuPrcSleep(5);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrReset(lbl_1_bss_C->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(lbl_1_bss_4->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_8->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(lbl_1_bss_4->mdlId[0]);
    Hu3DModelShadowSet(lbl_1_bss_8->mdlId[0]);
    lbl_1_bss_12B0[0] = HuAudSStreamPlay(34);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
    WipeWait();
    return 1;
}

s32 fn_1_171EC(void)
{
    HuAudSStreamFadeOut(lbl_1_bss_12B0[1], 1000);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
    WipeWait();
    return 1;
}

void fn_1_17248(void)
{
    s16 mode = 0;
    s16 i;

    do {
        HuPrcVSleep();
        switch (mode) {
            case 0:
                HuPrcSleep(10);
                WipeCreate(WIPE_MODE_OUT, 0x81, 60);
                WipeWait();
                MdPResultHelpWinClose();
                MdPResultCameraFuncSet(fn_1_10270);
                HuPrcSleep(10);
                for (i = 0; i < 4; i++) {
                    fn_1_26BE4(i);
                    fn_1_26BE4(i + 4);
                    Hu3DModelScaleSet(lbl_1_bss_C->mdlId[i], 1.0f, 1.0f, 1.0f);
                    MdPResultPlayerMotionSet(i, 0, 0.0f, HU3D_MOTATTR_LOOP);
                }
                Hu3DModelAttrSet(lbl_1_bss_14->mdlId[1], HU3D_ATTR_DISPOFF);
                fn_1_26F74();
                fn_1_20108(lbl_1_bss_11A0[4], 4);
                Hu3DMotionShiftSet(lbl_1_bss_4->mdlId[0], lbl_1_bss_4->mtnId[3], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[0], lbl_1_bss_8->mtnId[3], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
                HuWinDispOff(lbl_1_bss_1304[1]);
                lbl_1_data_646[0] = -1;
                lbl_1_bss_C->objFunc = NULL;
                fn_1_17CF4();
                fn_1_1AAF8();
                fn_1_1E258();
                HuPrcSleep(10);
                WipeCreate(WIPE_MODE_IN, 0x81, 60);
                WipeWait();
                HuPrcSleep(10);
                MdPResultHelpWinMesSet(0x10000, 1);
                do {
                    HuPrcVSleep();
                } while (!(HuPadBtnDown[0] & PAD_BUTTON_A));
                HuAudFXPlay(2);
                mode = 1;
                break;
            case 1:
                HuPrcSleep(10);
                WipeCreate(WIPE_MODE_OUT, 0x81, 60);
                WipeWait();
                MdPResultHelpWinClose();
                MdPResultCameraFuncSet(fn_1_10270);
                HuPrcSleep(10);
                for (i = 0; i < 4; i++) {
                    MdPResultPlayerMotionSet(i, 0, 0.0f, HU3D_MOTATTR_LOOP);
                }
                Hu3DModelAttrSet(lbl_1_bss_14->mdlId[1], HU3D_ATTR_DISPOFF);
                fn_1_26F74();
                fn_1_20108(lbl_1_bss_11A0[4], 4);
                HuWinDispOn(lbl_1_bss_1304[1]);
                lbl_1_data_646[0] = 1;
                fn_1_17CF4();
                fn_1_1AB5C();
                fn_1_1E204();
                HuPrcSleep(10);
                WipeCreate(WIPE_MODE_IN, 0x81, 60);
                WipeWait();
                HuPrcSleep(10);
                MdPResultHelpWinMesSet(0x10008, 0);
                while (1) {
                    HuPrcVSleep();
                    if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                        lbl_1_bss_34->objFunc = NULL;
                        lbl_1_bss_38->objFunc = NULL;
                        lbl_1_bss_3C->objFunc = NULL;
                        HuAudFXPlay(2);
                        mode = 3;
                        break;
                    }
                    if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                        HuAudFXPlay(3);
                        mode = 0;
                        break;
                    }
                }
                break;
        }
    } while (mode != 3);
}

void fn_1_17B10(void)
{
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    HuVecF rot = { 0.0f, 0.0f, 0.0f };
    GXColor color = { 0, 0, 255, 0 };

    fn_1_170DC();
    fn_1_169A4();
    HuPrcSleep(600);
    do {
        HuPrcVSleep();
    } while (!(HuPadBtnDown[0] & PAD_BUTTON_A));
    HuAudFXPlay(2);
    fn_1_17248();
    fn_1_171EC();
}

void fn_1_17CF4(void)
{
    MDPRESULT_SPRGRP *sprGrp = &lbl_1_bss_714;
    s16 bank1 = lbl_1_bss_1278.boardNo;
    s16 bank2 = (lbl_1_bss_1278.turnMax - 10) / 5;
    fn_1_20188(sprGrp->grpId, 4);
    HuSprBankSet(sprGrp->grpId, 1, bank1);
    HuSprBankSet(sprGrp->grpId, 2, bank2);
}

void fn_1_17D94(void)
{
    MDPRESULT_SPRGRP *sprGrp = &lbl_1_bss_714;
    fn_1_20108(sprGrp->grpId, 4);
}

void fn_1_17DCC(OMOBJ *obj)
{
    MDPRESULT_SPRGRP *sprGrp = &lbl_1_bss_714;
    s16 i;
    sprGrp->grpId = HuSprGrpCreate(3);
    sprGrp->sprId[0] = HuSprCreate(lbl_1_bss_11AC[10], 0, 0);
    sprGrp->sprId[1] = HuSprCreate(lbl_1_bss_11AC[11], 0, 0);
    sprGrp->sprId[2] = HuSprCreate(lbl_1_bss_11AC[12], 0, 0);
    for (i = 0; i < 3; i++) {
        HuSprGrpMemberSet(sprGrp->grpId, i, sprGrp->sprId[i]);
    }
    HuSprPosSet(sprGrp->grpId, 0, 286.0f, 50.0f);
    HuSprPosSet(sprGrp->grpId, 1, 84.0f, 50.0f);
    HuSprPosSet(sprGrp->grpId, 2, 492.0f, 50.0f);
    HuSprDrawNoSet(sprGrp->grpId, 0, 64);
    HuSprDrawNoSet(sprGrp->grpId, 1, 64);
    HuSprDrawNoSet(sprGrp->grpId, 2, 64);
    fn_1_17D94();
    obj->objFunc = NULL;
}
/* @@PART8@@ */
void fn_1_1BAF4(void);

void fn_1_17F60(void)
{
    MDPRESULT_SPRGRP *p = &lbl_1_bss_714;
}

void fn_1_17F78(OMOBJ *obj)
{
    s16 i;
    s16 *p;
    s16 j;
    HuVecF rot;

    lbl_1_bss_48++;
    if (lbl_1_bss_48 == 300) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_70C[i] == 0) {
                MdPResultPlayerMotionSet(i, 0, 15.0f, HU3D_MOTATTR_LOOP);
            }
        }
    } else if (lbl_1_bss_48 == 500) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_70C[i] == 0) {
                MdPResultPlayerMotionSet(i, 9, 0.0f, HU3D_MOTATTR_NONE);
            }
        }
        lbl_1_bss_48 = 0;
    }
    for (i = 0, p = lbl_1_bss_66C; i < 4; i++, p += 20) {
        for (j = 0; j < 2; j++) {
            Hu3DModelRotGet(p[j + 1], &rot);
            rot.y -= 1.0f;
            if (rot.y < 0.0f) {
                rot.y += 360.0f;
            }
            Hu3DModelRotSetV(p[j + 1], &rot);
        }
    }
}

void fn_1_181C0(void)
{
    HuVecF pos[4] = { { 288.0f, 164.0f, 1000.0f }, { 104.0f, 353.0f, 1000.0f }, { 288.0f, 353.0f, 1000.0f }, { 472.0f, 353.0f, 1000.0f } };
    HuVecF ofs[4][4] = {
        { { -55.0f, 54.0f, 0.0f }, { 56.0f, -65.0f, 0.0f }, { 10.0f, 50.0f, 0.0f }, { 10.0f, 22.0f, 0.0f } },
        { { -44.0f, 54.0f, 0.0f }, { 44.0f, -52.0f, 0.0f }, { 8.0f, 40.0f, 0.0f }, { 8.0f, 17.0f, 0.0f } },
        { { -44.0f, 54.0f, 0.0f }, { 44.0f, -52.0f, 0.0f }, { 8.0f, 40.0f, 0.0f }, { 8.0f, 17.0f, 0.0f } },
        { { -44.0f, 54.0f, 0.0f }, { 44.0f, -52.0f, 0.0f }, { 8.0f, 40.0f, 0.0f }, { 8.0f, 17.0f, 0.0f } },
    };
    float scale[4][4] = {
        { 0.8f, 0.5f, 0.3f, 0.4f },
        { 0.6f, 0.4f, 0.24f, 0.32f },
        { 0.4f, 0.4f, 0.24f, 0.32f },
        { 0.2f, 0.4f, 0.24f, 0.32f },
    };
    HuVecF hostOfs[2] = { { 94.0f, 284.0f, 1000.0f }, { 482.0f, 284.0f, 1000.0f } };
    s16 order[4];
    s16 rank[4];
    s16 playerNo[4];
    s16 coin[4];
    s16 star[4];
    s16 i;
    s16 *p;
    s16 num;
    s16 j;
    s16 count;

    count = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_10D4[j].rank) {
                order[count++] = j;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        playerNo[i] = lbl_1_bss_10D4[order[i]].playerNo;
        rank[i] = lbl_1_bss_10D4[order[i]].rank;
        coin[i] = lbl_1_bss_10D4[order[i]].star;
        if (coin[i] >= 999) {
            coin[i] = 999;
        }
        star[i] = lbl_1_bss_10D4[order[i]].coin;
        if (star[i] >= 999) {
            star[i] = 999;
        }
        if (i == 0) {
            lbl_1_bss_70C[order[i]] = 1;
            MdPResultPlayerMotionSet(order[i], 8, 0.0f, HU3D_MOTATTR_LOOP);
        } else {
            lbl_1_bss_70C[order[i]] = 0;
            MdPResultPlayerMotionSet(order[i], 9, 0.0f, HU3D_MOTATTR_NONE);
        }
    }
    for (i = 0, p = lbl_1_bss_66C; i < 4; i++, p += 20) {
        HuSprGrpPosSet(p[3], pos[i].x, pos[i].y);
        if (i != 0) {
            HuSprGrpScaleSet(p[3], 0.8f, 0.8f);
        }
        if (i == 0) {
            Hu3DModelAttrReset(p[0], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelAttrReset(p[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(p[2], HU3D_ATTR_DISPOFF);
        fn_1_20188(p[3], HUSPR_ATTR_DISPOFF);
        if (i != 0) {
            for (j = 11; j < 14; j++) {
                HuSprAttrSet(p[3], j, HUSPR_ATTR_DISPOFF);
            }
        }
        fn_1_2001C(p[0], &pos[i], &ofs[i][1]);
        Hu3DModelScaleSet(p[0], scale[i][1], scale[i][1], scale[i][1]);
        fn_1_2001C(p[1], &pos[i], &ofs[i][2]);
        Hu3DModelScaleSet(p[1], scale[i][2], scale[i][2], scale[i][2]);
        fn_1_2001C(p[2], &pos[i], &ofs[i][3]);
        Hu3DModelScaleSet(p[2], scale[i][3], scale[i][3], scale[i][3]);
        fn_1_2001C(lbl_1_bss_C->mdlId[playerNo[i]], &pos[i], &ofs[i][0]);
        Hu3DModelScaleSet(lbl_1_bss_C->mdlId[playerNo[i]], scale[rank[i]][0], scale[rank[i]][0], scale[rank[i]][0]);
        Hu3DModelLayerSet(lbl_1_bss_C->mdlId[playerNo[i]], 3);
        num = coin[i] / 100;
        HuSprBankSet(p[3], 0, num);
        if (num == 0) {
            HuSprBankSet(p[3], 0, 10);
        }
        num = (coin[i] - num * 100) / 10;
        HuSprBankSet(p[3], 1, num);
        if (num == 0 && coin[i] / 100 == 0) {
            HuSprAttrSet(p[3], 1, HUSPR_ATTR_DISPOFF);
        }
        num = coin[i] % 10;
        HuSprBankSet(p[3], 2, num);
        num = star[i] / 100;
        HuSprBankSet(p[3], 3, num);
        if (num == 0) {
            HuSprBankSet(p[3], 3, 10);
        }
        num = (star[i] - num * 100) / 10;
        HuSprBankSet(p[3], 4, num);
        if (num == 0 && star[i] / 100 == 0) {
            HuSprAttrSet(p[3], 4, HUSPR_ATTR_DISPOFF);
        }
        num = star[i] % 10;
        HuSprBankSet(p[3], 5, num);
        HuSprBankSet(p[3], 6, rank[i]);
        for (j = 0; j < 4; j++) {
            if (j != rank[i]) {
                HuSprAttrSet(p[3], j + 7, HUSPR_ATTR_DISPOFF);
            }
        }
    }
    fn_1_2001C(lbl_1_bss_4->mdlId[0], NULL, &hostOfs[0]);
    Hu3DModelScaleSet(lbl_1_bss_4->mdlId[0], 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_4->mdlId[0], 3);
    fn_1_2001C(lbl_1_bss_8->mdlId[0], NULL, &hostOfs[1]);
    Hu3DModelScaleSet(lbl_1_bss_8->mdlId[0], 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_8->mdlId[0], 3);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrReset(lbl_1_bss_C->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(lbl_1_bss_C->mdlId[i], 0.0f, 0.0f, 0.0f);
    }
    Hu3DModelAttrReset(lbl_1_bss_4->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_8->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelShadowReset(lbl_1_bss_4->mdlId[0]);
    Hu3DModelShadowReset(lbl_1_bss_8->mdlId[0]);
}

void fn_1_18E14(void)
{
    s16 i;
    s16 *p;

    for (i = 0, p = lbl_1_bss_66C; i < 4; i++, p += 20) {
        Hu3DModelAttrSet(p[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(p[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(p[2], HU3D_ATTR_DISPOFF);
        fn_1_20108(p[3], HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_C->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(lbl_1_bss_4->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_8->mdlId[0], HU3D_ATTR_DISPOFF);
}

void fn_1_18F08(OMOBJ *obj)
{
    MDPRESULT_PANELSPR sprData[14] = {
        { 0, 10, 10, 40.0f, 22.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 0, 60.0f, 22.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 0, 80.0f, 22.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 10, 40.0f, 50.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 0, 60.0f, 50.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 0, 80.0f, 50.0f, 1.0f, 1.0f, 0.0f },
        { 1, 10, 0, 56.0f, -30.0f, 1.0f, 1.0f, 0.0f },
        { 2, 40, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
        { 3, 40, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
        { 4, 40, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
        { 5, 40, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
        { 29, 20, 0, 0.0f, 74.0f, 0.7f, 0.7f, 0.0f },
        { 31, 30, 0, -90.0f, 20.0f, -0.7f, 0.6f, 0.0f },
        { 31, 30, 0, 90.0f, 20.0f, 0.7f, 0.6f, 0.0f },
    };
    s16 *p;
    s16 j;
    s16 i;

    for (i = 0, p = lbl_1_bss_66C; i < 4; i++, p += 20) {
        p[0] = Hu3DModelLink(obj->mdlId[0]);
        Hu3DModelLayerSet(p[0], 3);
        Hu3DMotionShiftSet(p[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        p[1] = Hu3DModelLink(obj->mdlId[1]);
        Hu3DModelLayerSet(p[1], 3);
        Hu3DMotionShiftSet(p[1], obj->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        p[2] = Hu3DModelLink(obj->mdlId[2]);
        Hu3DModelLayerSet(p[2], 3);
        Hu3DMotionShiftSet(p[2], obj->mtnId[2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        p[3] = HuSprGrpCreate(14);
        for (j = 0; j < 14; j++) {
            if (sprData[j].animNo != -1) {
                (p + 4)[j] = HuSprCreate(lbl_1_bss_11AC[sprData[j].animNo], sprData[j].prio, sprData[j].bank);
                HuSprGrpMemberSet(p[3], j, (p + 4)[j]);
                HuSprPosSet(p[3], j, sprData[j].x, sprData[j].y);
                HuSprScaleSet(p[3], j, sprData[j].scaleX, sprData[j].scaleY);
                HuSprZRotSet(p[3], j, sprData[j].zRot);
            }
        }
        HuSprDrawNoSet(p[3], 7, 64);
        HuSprDrawNoSet(p[3], 8, 64);
        HuSprDrawNoSet(p[3], 9, 64);
        HuSprDrawNoSet(p[3], 10, 64);
        HuSprDrawNoSet(p[3], 11, 64);
        HuSprDrawNoSet(p[3], 12, 64);
        HuSprDrawNoSet(p[3], 13, 64);
    }
}

void fn_1_1922C(OMOBJ *obj)
{
    s16 i;
    s16 *p;
    s16 j;

    for (i = 0, p = lbl_1_bss_66C; i < 4; i++, p += 20) {
        for (j = 0; j < 3; j++) {
            Hu3DModelKill(obj->mdlId[j]);
        }
    }
}

void fn_1_192BC(OMOBJ *obj)
{
    s16 i;
    s16 *p;
    s16 j;
    HuVecF rot;

    lbl_1_bss_48++;
    if (lbl_1_bss_48 == 300) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_70C[i] == 0) {
                MdPResultPlayerMotionSet(i, 0, 15.0f, HU3D_MOTATTR_LOOP);
            }
        }
    } else if (lbl_1_bss_48 == 500) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_70C[i] == 0) {
                MdPResultPlayerMotionSet(i, 9, 0.0f, HU3D_MOTATTR_NONE);
            }
        }
        lbl_1_bss_48 = 0;
    }
    for (i = 0, p = lbl_1_bss_66C; i < 2; i++, p += 20) {
        for (j = 0; j < 2; j++) {
            Hu3DModelRotGet(p[j + 1], &rot);
            rot.y -= 1.0f;
            if (rot.y < 0.0f) {
                rot.y += 360.0f;
            }
            Hu3DModelRotSetV(p[j + 1], &rot);
        }
    }
}

void fn_1_19504(void)
{
    HuVecF pos[2] = { { 288.0f, 164.0f, 1000.0f }, { 288.0f, 338.0f, 1000.0f } };
    HuVecF ofs[2][5] = {
        { { -102.0f, 42.0f, 0.0f }, { -2.0f, 42.0f, 0.0f }, { 138.0f, -63.0f, 0.0f }, { 92.0f, 58.0f, 0.0f }, { 92.0f, 30.0f, 0.0f } },
        { { -102.0f, 42.0f, 0.0f }, { -2.0f, 42.0f, 0.0f }, { 124.0f, -56.0f, 0.0f }, { 82.0f, 52.0f, 0.0f }, { 82.0f, 27.0f, 0.0f } },
    };
    float scale[2][4] = { { 0.8f, 0.5f, 0.3f, 0.4f }, { 0.6f, 0.45f, 0.27f, 0.36f } };
    HuVecF hostOfs[2] = { { 60.0f, 380.0f, 1000.0f }, { 516.0f, 380.0f, 1000.0f } };
    u32 mes[2];
    s16 playerNo[2][2];
    s16 order[2];
    s16 teamNo[2];
    s16 star[2];
    s16 coin[2];
    s16 i;
    s16 *p;
    s16 num;
    s16 j;
    s16 count;

    count = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            if (i == lbl_1_bss_10D4[j].rank) {
                order[count++] = j;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        playerNo[i][0] = order[i] * 2;
        playerNo[i][1] = order[i] * 2 + 1;
        teamNo[i] = lbl_1_bss_10D4[order[i]].teamNo;
        mes[i] = lbl_1_bss_1278.pairMes[order[i]];
        star[i] = lbl_1_bss_10D4[order[i]].star;
        if (star[i] >= 999) {
            star[i] = 999;
        }
        coin[i] = lbl_1_bss_10D4[order[i]].coin;
        if (coin[i] >= 999) {
            coin[i] = 999;
        }
        if (i == 0) {
            MdPResultPlayerMotionSet(order[i] * 2, 8, 0.0f, HU3D_MOTATTR_LOOP);
            MdPResultPlayerMotionSet(order[i] * 2 + 1, 8, 0.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_70C[order[i] * 2] = 1;
            lbl_1_bss_70C[order[i] * 2 + 1] = 1;
        } else {
            MdPResultPlayerMotionSet(order[i] * 2, 9, 0.0f, HU3D_MOTATTR_NONE);
            MdPResultPlayerMotionSet(order[i] * 2 + 1, 9, 0.0f, HU3D_MOTATTR_NONE);
            lbl_1_bss_70C[order[i] * 2] = 0;
            lbl_1_bss_70C[order[i] * 2 + 1] = 0;
        }
    }
    for (i = 0, p = lbl_1_bss_66C; i < 2; i++, p += 20) {
        HuSprGrpPosSet(p[3], pos[i].x, pos[i].y);
        HuSprGrpPosSet(p[16], pos[i].x, pos[i].y);
        if (i == 1) {
            HuSprGrpScaleSet(p[3], 0.9f, 0.9f);
        }
        if (i == 0) {
            Hu3DModelAttrReset(p[0], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelAttrReset(p[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(p[2], HU3D_ATTR_DISPOFF);
        fn_1_20188(p[3], HUSPR_ATTR_DISPOFF);
        fn_1_20188(p[16], HUSPR_ATTR_DISPOFF);
        if (i == 1) {
            for (j = 9; j < 12; j++) {
                HuSprAttrSet(p[3], j, HUSPR_ATTR_DISPOFF);
            }
        }
        fn_1_2001C(p[0], &pos[i], &ofs[i][2]);
        Hu3DModelScaleSet(p[0], scale[i][1], scale[i][1], scale[i][1]);
        fn_1_2001C(p[1], &pos[i], &ofs[i][3]);
        Hu3DModelScaleSet(p[1], scale[i][2], scale[i][2], scale[i][2]);
        fn_1_2001C(p[2], &pos[i], &ofs[i][4]);
        Hu3DModelScaleSet(p[2], scale[i][3], scale[i][3], scale[i][3]);
        fn_1_2001C(lbl_1_bss_C->mdlId[playerNo[i][0]], &pos[i], &ofs[i][0]);
        fn_1_2001C(lbl_1_bss_C->mdlId[playerNo[i][1]], &pos[i], &ofs[i][1]);
        Hu3DModelScaleSet(lbl_1_bss_C->mdlId[playerNo[i][0]], scale[i][0], scale[i][0], scale[i][0]);
        Hu3DModelScaleSet(lbl_1_bss_C->mdlId[playerNo[i][1]], scale[i][0], scale[i][0], scale[i][0]);
        Hu3DModelLayerSet(lbl_1_bss_C->mdlId[playerNo[i][0]], 3);
        Hu3DModelLayerSet(lbl_1_bss_C->mdlId[playerNo[i][1]], 3);
        num = star[i] / 100;
        HuSprBankSet(p[3], 0, num);
        if (num == 0) {
            HuSprBankSet(p[3], 0, 10);
        }
        num = (star[i] - num * 100) / 10;
        HuSprBankSet(p[3], 1, num);
        if (num == 0 && star[i] / 100 == 0) {
            HuSprAttrSet(p[3], 1, HUSPR_ATTR_DISPOFF);
        }
        num = star[i] % 10;
        HuSprBankSet(p[3], 2, num);
        num = coin[i] / 100;
        HuSprBankSet(p[3], 3, num);
        if (num == 0) {
            HuSprBankSet(p[3], 3, 10);
        }
        num = (coin[i] - num * 100) / 10;
        HuSprBankSet(p[3], 4, num);
        if (num == 0 && coin[i] / 100 == 0) {
            HuSprAttrSet(p[3], 4, HUSPR_ATTR_DISPOFF);
        }
        num = coin[i] % 10;
        HuSprBankSet(p[3], 5, num);
        HuSprBankSet(p[3], 6, i);
        HuSprAttrSet(p[3], 8 - teamNo[i], HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(p[16], 1 - teamNo[i], HUSPR_ATTR_DISPOFF);
        HuWinPosSet(p[19], 20.0f + (pos[i].x - 72.0f - 124.0f), 6.0f + (34.0f + pos[i].y));
        HuWinDispOn(p[19]);
        HuWinMesSet(p[19], mes[i]);
        HuWinMesSpeedSet(p[19], 0);
    }
    fn_1_2001C(lbl_1_bss_4->mdlId[0], NULL, &hostOfs[0]);
    Hu3DModelScaleSet(lbl_1_bss_4->mdlId[0], 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_4->mdlId[0], 3);
    fn_1_2001C(lbl_1_bss_8->mdlId[0], NULL, &hostOfs[1]);
    Hu3DModelScaleSet(lbl_1_bss_8->mdlId[0], 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_8->mdlId[0], 3);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrReset(lbl_1_bss_C->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(lbl_1_bss_C->mdlId[i], 0.0f, 0.0f, 0.0f);
    }
    Hu3DModelAttrReset(lbl_1_bss_4->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_8->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelShadowReset(lbl_1_bss_4->mdlId[0]);
    Hu3DModelShadowReset(lbl_1_bss_8->mdlId[0]);
}

void fn_1_1A468(void)
{
    s16 i;
    s16 *p;

    for (i = 0, p = lbl_1_bss_66C; i < 2; i++, p += 20) {
        Hu3DModelAttrSet(p[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(p[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(p[2], HU3D_ATTR_DISPOFF);
        fn_1_20108(p[3], HUSPR_ATTR_DISPOFF);
        fn_1_20108(p[16], HUSPR_ATTR_DISPOFF);
        HuWinDispOff(p[19]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_C->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(lbl_1_bss_4->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_8->mdlId[0], HU3D_ATTR_DISPOFF);
}

void fn_1_1A570(OMOBJ *obj)
{
    MDPRESULT_PANELSPR sprData[14] = {
        { 0, 10, 10, 122.0f, 30.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 0, 142.0f, 30.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 0, 162.0f, 30.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 10, 122.0f, 58.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 0, 142.0f, 58.0f, 1.0f, 1.0f, 0.0f },
        { 0, 10, 0, 162.0f, 58.0f, 1.0f, 1.0f, 0.0f },
        { 1, 10, 0, 138.0f, -28.0f, 1.0f, 1.0f, 0.0f },
        { 6, 40, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
        { 7, 40, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
        { 30, 20, 0, -149.0f, -39.0f, 1.0f, 1.0f, -45.0f },
        { 32, 30, 0, -140.0f, -22.0f, 1.0f, 1.0f, 180.0f },
        { 32, 30, 0, 140.0f, 22.0f, 1.0f, 1.0f, 0.0f },
        { 8, 10, 0, -52.0f, 34.0f, 1.0f, 1.0f, 0.0f },
        { 9, 10, 0, -52.0f, 34.0f, 1.0f, 1.0f, 0.0f },
    };
    s16 *p;
    s16 j;
    s16 k;
    s16 i;

    for (i = 0, p = lbl_1_bss_66C; i < 2; i++, p += 20) {
        p[0] = Hu3DModelLink(obj->mdlId[0]);
        Hu3DModelLayerSet(p[0], 3);
        Hu3DMotionShiftSet(p[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        p[1] = Hu3DModelLink(obj->mdlId[1]);
        Hu3DModelLayerSet(p[1], 3);
        Hu3DMotionShiftSet(p[1], obj->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        p[2] = Hu3DModelLink(obj->mdlId[2]);
        Hu3DModelLayerSet(p[2], 3);
        Hu3DMotionShiftSet(p[2], obj->mtnId[2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        p[19] = HuWinExCreateFrame(0.0f, 0.0f, 240, 42, -1, 0);
        HuWinDispOff(p[19]);
        HuWinBGTPLvlSet(p[19], 0.0f);
        HuWinPriSet(p[19], 0);
        HuWinAttrSet(p[19], 0x800);
        p[3] = HuSprGrpCreate(12);
        for (j = 0; j < 12; j++) {
            if (sprData[j].animNo != -1) {
                (p + 4)[j] = HuSprCreate(lbl_1_bss_11AC[sprData[j].animNo], sprData[j].prio, sprData[j].bank);
                HuSprGrpMemberSet(p[3], j, (p + 4)[j]);
                HuSprPosSet(p[3], j, sprData[j].x, sprData[j].y);
                HuSprScaleSet(p[3], j, sprData[j].scaleX, sprData[j].scaleY);
                HuSprZRotSet(p[3], j, sprData[j].zRot);
            }
        }
        HuSprDrawNoSet(p[3], 7, 64);
        HuSprDrawNoSet(p[3], 8, 64);
        HuSprDrawNoSet(p[3], 9, 64);
        HuSprDrawNoSet(p[3], 10, 64);
        HuSprDrawNoSet(p[3], 11, 64);
        p[16] = HuSprGrpCreate(2);
        for (j = 12, k = 0; j < 14; j++, k++) {
            if (sprData[j].animNo != -1) {
                (p + 17)[k] = HuSprCreate(lbl_1_bss_11AC[sprData[j].animNo], sprData[j].prio, sprData[j].bank);
                HuSprGrpMemberSet(p[16], k, (p + 17)[k]);
                HuSprPosSet(p[16], k, sprData[j].x, sprData[j].y);
                HuSprScaleSet(p[16], k, sprData[j].scaleX, sprData[j].scaleY);
                HuSprZRotSet(p[16], k, sprData[j].zRot);
            }
        }
    }
}

void fn_1_1AA10(OMOBJ *obj)
{
    s16 j;
    s16 i;
    s16 *p;

    for (i = 0, p = lbl_1_bss_66C; i < 2; i++, p += 20) {
        HuWinExKill(p[19]);
        for (j = 0; j < 3; j++) {
            Hu3DModelKill(obj->mdlId[j]);
        }
    }
}

void fn_1_1AAA8(OMOBJ *obj)
{
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_17F78(obj);
    } else {
        fn_1_192BC(obj);
    }
}

void fn_1_1AAF8(void)
{
    lbl_1_bss_48 = 0;
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_181C0();
    } else {
        fn_1_19504();
    }
    lbl_1_bss_38->objFunc = fn_1_1AAA8;
}

void fn_1_1AB5C(void)
{
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_18E14();
    } else {
        fn_1_1A468();
    }
    lbl_1_bss_38->objFunc = NULL;
}

void fn_1_1AD68(OMOBJ *obj)
{
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mdpresult, 79));
    obj->mtnId[0] = Hu3DMotionIDGet(obj->mdlId[0]);
    obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mdpresult, 80));
    obj->mtnId[1] = Hu3DMotionIDGet(obj->mdlId[1]);
    obj->mdlId[2] = Hu3DModelCreateData(DATANUM(DATA_mdpresult, 81));
    obj->mtnId[2] = Hu3DMotionIDGet(obj->mdlId[2]);
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_18F08(obj);
    } else {
        fn_1_1A570(obj);
    }
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(obj->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(obj->mdlId[2], HU3D_ATTR_DISPOFF);
    fn_1_1AB5C();
    obj->objFunc = NULL;
}

void fn_1_1B064(OMOBJ *obj)
{
    s16 i;

    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_1922C(obj);
    } else {
        fn_1_1AA10(obj);
    }
    for (i = 0; i < 3; i++) {
        Hu3DMotionKill(obj->mtnId[i]);
        Hu3DModelKill(obj->mdlId[i]);
    }
}

float lbl_1_data_754 = 162.0f;

void fn_1_1B194(OMOBJ *obj)
{
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;

    if (obj->work[0]++ > 10) {
        if (work->page == 0 && (HuPadDStkRep[0] & PAD_BUTTON_LEFT)) {
            work->cursor--;
            obj->work[0] = 0;
            if (work->cursor < 0) {
                work->cursor = 0;
                work->scroll--;
                if (work->scroll < 0) {
                    work->scroll = 0;
                    obj->work[0] = 20;
                }
            }
            if (obj->work[0] == 0) {
                HuAudFXPlay(0);
            }
        } else if (work->page == 0 && (HuPadDStkRep[0] & PAD_BUTTON_RIGHT)) {
            work->cursor++;
            obj->work[0] = 0;
            if (work->cursor > 4) {
                work->cursor = 4;
                work->scroll++;
                if (work->scroll > lbl_1_data_3A8[lbl_1_bss_1278.boardNo] - 5) {
                    work->scroll = lbl_1_data_3A8[lbl_1_bss_1278.boardNo] - 5;
                    obj->work[0] = 20;
                }
            }
            if (obj->work[0] == 0) {
                HuAudFXPlay(0);
            }
        } else if (work->page != 0 && (HuPadDStkRep[0] & PAD_BUTTON_UP)) {
            HuAudFXPlay(0);
            work->graphNo--;
            if (work->graphNo < 0) {
                work->graphNo = 3;
            }
            MdPResultCursorPosSet(work->graphNo);
            obj->work[0] = 0;
        } else if (work->page != 0 && (HuPadDStkRep[0] & PAD_BUTTON_DOWN)) {
            HuAudFXPlay(0);
            work->graphNo++;
            if (work->graphNo > 3) {
                work->graphNo = 0;
            }
            MdPResultCursorPosSet(work->graphNo);
            obj->work[0] = 0;
        } else if (HuPadBtnDown[0] & PAD_TRIGGER_R) {
            HuAudFXPlay(0);
            work->page++;
            work->page = work->page % 3;
            fn_1_1BAF4();
            obj->work[0] = 0;
        }
    }
    if (work->page == 0) {
        MdPResultWinMesSet(1, lbl_1_data_3B4[lbl_1_bss_1278.boardNo][work->cursor + work->scroll].mess, 0);
    } else if (work->page == 1) {
        MdPResultMainWinInsertMesSet(1, lbl_1_bss_1278.charMes[work->graphNo], 0);
        MdPResultWinMesSet(1, 0xE0034, 0);
    } else if (work->page == 2) {
        MdPResultMainWinInsertMesSet(1, lbl_1_bss_1278.charMes[work->graphNo], 0);
        MdPResultWinMesSet(1, 0xE0035, 0);
    }
    lbl_1_data_754 = fn_1_1F8BC(lbl_1_data_754, work->cursor * 76 + 162, 3.0f);
    lbl_1_bss_4C = fn_1_1F8BC(lbl_1_bss_4C, -(work->scroll * 76), 3.0f);
    HuSprPosSet(work->grpA, 4, lbl_1_data_754, 231.0f);
    HuSprGrpPosSet(work->grpB, lbl_1_bss_4C, -15.0f);
}
/* @@PART9@@ */
void fn_1_1BAF4(void)
{
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;
    s16 i;
    s16 j;
    s16 ruleNo;
    s16 value[4][15];

    fn_1_1C050();
    fn_1_20188(work->grpA, 4);
    fn_1_20188(work->grpB, 4);
    ruleNo = lbl_1_bss_1278.boardNo;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_10D4[i].star2 = lbl_1_bss_10D4[i].star;
        for (j = 0; j < lbl_1_data_3A8[ruleNo]; j++) {
            value[i][j] = (&lbl_1_bss_10D4[i].star2)[j];
            if (value[i][j] >= 999) {
                value[i][j] = 999;
            }
            fn_1_2035C(work->grpB, j * 3 + i * 15 * 3, value[i][j]);
        }
    }
    for (j = 0; j < lbl_1_data_3A8[ruleNo]; j++) {
        HuSprBankSet(work->grpB, j + 240, lbl_1_data_3B4[ruleNo][j].bank);
    }
    for (i = 0; i < 4; i++) {
        HuSprBankSet(work->grpA, i + 5, lbl_1_bss_1248[i].charNo);
    }
    if (work->page == 0) {
        MdPResultCursorDispOff();
    } else if (work->page == 1) {
        fn_1_20188(work->grpC, 4);
        HuSprAttrSet(work->grpA, 4, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpA, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpA, 3, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpC, 0, HUSPR_ATTR_DISPOFF);
        fn_1_1F7FC();
        MdPResultCursorDispOn(work->graphNo);
    } else if (work->page == 2) {
        fn_1_20188(work->grpC, 4);
        HuSprAttrSet(work->grpA, 4, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpA, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpA, 3, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpC, 1, HUSPR_ATTR_DISPOFF);
        fn_1_1F7FC();
        MdPResultCursorDispOn(work->graphNo);
    }
}

void fn_1_1C050(void)
{
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;

    fn_1_20108(work->grpA, 4);
    fn_1_20108(work->grpB, 4);
    fn_1_20108(work->grpC, 4);
    fn_1_1F834();
    MdPResultCursorDispOff();
}
void fn_1_1C0C8(OMOBJ *obj)
{
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;
    MDPRESULT_RECORDSPR sprData[17] = {
        { 13, 90, 0, 288.0f, 240.0f, 1.0f, 1.0f, 0.0f },
        { 14, 60, 0, 315.0f, 231.0f, 1.0f, 1.0f, 0.0f },
        { 15, 50, 0, 111.0f, 245.0f, 1.0f, 1.0f, 0.0f },
        { 15, 50, 1, 517.0f, 245.0f, 1.0f, 1.0f, 0.0f },
        { 16, 10, 0, 314.0f, 231.0f, 1.0f, 1.0f, 0.0f },
        { 17, 50, 0, 83.0f, 179.0f, 1.0f, 1.0f, 0.0f },
        { 17, 50, 0, 62.0f, 227.0f, 1.0f, 1.0f, 0.0f },
        { 17, 50, 0, 62.0f, 281.0f, 1.0f, 1.0f, 0.0f },
        { 17, 50, 0, 83.0f, 329.0f, 1.0f, 1.0f, 0.0f },
        { 18, 80, 0, 288.0f, 179.0f, 27.0f, 1.0f, 0.0f },
        { 19, 80, 0, 288.0f, 229.0f, 27.0f, 1.0f, 0.0f },
        { 20, 80, 0, 288.0f, 279.0f, 27.0f, 1.0f, 0.0f },
        { 21, 80, 0, 288.0f, 329.0f, 27.0f, 1.0f, 0.0f },
        { -1, 0, 0, 346.0f, 168.0f, 1.2f, 1.0f, 0.0f },
        { -1, 0, 0, 802.0f, 168.0f, 1.3f, 1.0f, 180.0f },
        { -1, 0, 0, 346.0f, 294.0f, 1.2f, 1.0f, 0.0f },
        { -1, 0, 0, 802.0f, 294.0f, 1.3f, 1.0f, 180.0f },
    };
    s16 i;
    s16 j;
    s16 col;
    s16 row;

    work->grpA = HuSprGrpCreate(13);
    work->grpB = HuSprGrpCreate(344);
    work->grpC = HuSprGrpCreate(37);
    for (i = 0; i < 13; i++) {
        if (sprData[i].animNo != -1) {
            work->sprA[i] = HuSprCreate(lbl_1_bss_11AC[sprData[i].animNo], sprData[i].prio, sprData[i].bank);
            HuSprGrpMemberSet(work->grpA, i, work->sprA[i]);
            HuSprPosSet(work->grpA, i, sprData[i].x, sprData[i].y);
            HuSprScaleSet(work->grpA, i, sprData[i].scaleX, sprData[i].scaleY);
            HuSprZRotSet(work->grpA, i, sprData[i].zRot);
        }
    }
    col = row = 0;
    for (i = 0, j = 0; i < 180; i++, j++) {
        if (j % 45 < 36) {
            work->sprB[i] = HuSprCreate(lbl_1_bss_11AC[0], 65, 0);
            HuSprGrpMemberSet(work->grpB, i, work->sprB[i]);
            if (j != 0 && j % 3 == 0) {
                col++;
            }
            if (j != 0 && j % 45 == 0) {
                row++;
                col = 0;
            }
            HuSprPosSet(work->grpB, i, j % 3 * 20 + 142 + col * 76, row * 50 + 179);
        }
    }
    col = row = 0;
    for (i = 180, j = 0; i < 240; i++, j++) {
        work->sprB[i] = HuSprCreate(lbl_1_bss_11AC[26], 70, 0);
        HuSprGrpMemberSet(work->grpB, i, work->sprB[i]);
        if (j != 0) {
            col++;
        }
        if (j != 0 && j % 15 == 0) {
            row++;
            col = 0;
        }
        HuSprPosSet(work->grpB, i, col * 76 + 162, row * 50 + 179);
    }
    col = row = 0;
    for (i = 240, j = 0; i < 255; i++, j++) {
        work->sprB[i] = HuSprCreate(lbl_1_bss_11AC[24], 65, 0);
        HuSprGrpMemberSet(work->grpB, i, work->sprB[i]);
        if (j != 0) {
            col++;
        }
        HuSprPosSet(work->grpB, i, col * 76 + 162, 134.0f);
    }
    for (i = 255, j = 13; i < 259; i++, j++) {
        work->sprB[i] = HuSprCreate(lbl_1_bss_11AC[28], 95, 0);
        HuSprGrpMemberSet(work->grpB, i, work->sprB[i]);
        HuSprPosSet(work->grpB, i, sprData[j].x, sprData[j].y);
        HuSprScaleSet(work->grpB, i, sprData[j].scaleX, sprData[j].scaleY);
        HuSprZRotSet(work->grpB, i, sprData[j].zRot);
    }
    work->sprC[0] = HuSprCreate(lbl_1_bss_11AC[34], 60, 0);
    HuSprGrpMemberSet(work->grpC, 0, work->sprC[0]);
    HuSprPosSet(work->grpC, 0, 315.0f, 231.0f);
    work->sprC[1] = HuSprCreate(lbl_1_bss_11AC[35], 60, 0);
    HuSprGrpMemberSet(work->grpC, 1, work->sprC[1]);
    HuSprPosSet(work->grpC, 1, 315.0f, 231.0f);
    col = row = 0;
    for (i = 2, j = 0; i < 37; i++, j++) {
        work->sprC[i] = HuSprCreate(lbl_1_bss_11AC[33], 61, 0);
        HuSprGrpMemberSet(work->grpC, i, work->sprC[i]);
        if (j != 0) {
            col++;
        }
        if (j != 0 && j % 7 == 0) {
            row++;
            col = 0;
        }
        HuSprPosSet(work->grpC, i, col * 54 + 153, row * 50 + 131);
    }
    HuSprGrpPosSet(work->grpA, 0.0f, -15.0f);
    HuSprGrpPosSet(work->grpB, 0.0f, -15.0f);
    HuSprGrpPosSet(work->grpC, 0.0f, -15.0f);
    HuSprGrpDrawNoSet(work->grpA, 64);
    HuSprGrpDrawNoSet(work->grpB, 64);
    HuSprGrpDrawNoSet(work->grpC, 64);
    HuSprGrpScissorSet(work->grpB, 138, 90, 425, 300);
    work->cursor = 0;
    work->scroll = 0;
    work->graphNo = 0;
    work->page = 0;
}

void fn_1_1C9A0(void)
{
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;
}

float lbl_1_data_758 = 162.0f;

void fn_1_1C9B8(OMOBJ *obj)
{
    MDPRESULT_RECORD *work;
    u32 mess;

    work = &lbl_1_bss_3D2;
    if (obj->work[0]++ > 10) {
        if (work->page == 0 && (HuPadDStkRep[0] & PAD_BUTTON_LEFT)) {
            work->cursor--;
            obj->work[0] = 0;
            if (work->cursor < 0) {
                work->cursor = 0;
                work->scroll--;
                if (work->scroll < 0) {
                    work->scroll = 0;
                    obj->work[0] = 20;
                }
            }
            if (obj->work[0] == 0) {
                HuAudFXPlay(0);
            }
        } else if (work->page == 0 && (HuPadDStkRep[0] & PAD_BUTTON_RIGHT)) {
            work->cursor++;
            obj->work[0] = 0;
            if (work->cursor > 4) {
                work->cursor = 4;
                work->scroll++;
                if (work->scroll > lbl_1_data_3A8[lbl_1_bss_1278.boardNo] - 5) {
                    work->scroll = lbl_1_data_3A8[lbl_1_bss_1278.boardNo] - 5;
                    obj->work[0] = 20;
                }
            }
            if (obj->work[0] == 0) {
                HuAudFXPlay(0);
            }
        } else if (work->page != 0 && (HuPadDStkRep[0] & PAD_BUTTON_UP)) {
            HuAudFXPlay(0);
            work->graphNo--;
            if (work->graphNo < 0) {
                work->graphNo = 1;
            }
            MdPResultCursorPosSet(work->graphNo);
            obj->work[0] = 0;
        } else if (work->page != 0 && (HuPadDStkRep[0] & PAD_BUTTON_DOWN)) {
            HuAudFXPlay(0);
            work->graphNo++;
            if (work->graphNo > 1) {
                work->graphNo = 0;
            }
            MdPResultCursorPosSet(work->graphNo);
            obj->work[0] = 0;
        } else if (HuPadBtnDown[0] & PAD_TRIGGER_R) {
            HuAudFXPlay(0);
            work->page++;
            work->page = work->page % 3;
            fn_1_1D318();
            obj->work[0] = 0;
        }
    }
    if (work->page == 0) {
        mess = lbl_1_data_3B4[lbl_1_bss_1278.boardNo][work->cursor + work->scroll].mess;
        MdPResultWinMesSet(1, mess, 0);
    } else if (work->page == 1) {
        mess = lbl_1_bss_1278.pairMes[work->graphNo];
        fn_1_2264(1);
        fn_1_1EE4(lbl_1_data_646[0], mess, 0);
        MdPResultWinMesSet(1, 0xE0040, 0);
    } else if (work->page == 2) {
        mess = lbl_1_bss_1278.pairMes[work->graphNo];
        fn_1_2264(1);
        fn_1_1EE4(lbl_1_data_646[0], mess, 0);
        MdPResultWinMesSet(1, 0xE0041, 0);
    }
    lbl_1_data_758 = fn_1_1F8BC(lbl_1_data_758, work->cursor * 76 + 162, 3.0f);
    lbl_1_bss_50 = fn_1_1F8BC(lbl_1_bss_50, -(work->scroll * 76), 3.0f);
    HuSprPosSet(work->grpA, 4, lbl_1_data_758, 231.0f);
    HuSprGrpPosSet(work->grpB, lbl_1_bss_50, -15.0f);
}

void fn_1_1D318(void)
{
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;
    s16 i;
    s16 j;
    s16 ruleNo;
    s16 value[4][15];

    fn_1_1D874();
    fn_1_20188(work->grpA, 4);
    fn_1_20188(work->grpB, 4);
    ruleNo = lbl_1_bss_1278.boardNo;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_10D4[i].star2 = lbl_1_bss_10D4[i].star;
        for (j = 0; j < lbl_1_data_3A8[ruleNo]; j++) {
            value[i][j] = (&lbl_1_bss_10D4[i].star2)[j];
            if (value[i][j] >= 999) {
                value[i][j] = 999;
            }
            fn_1_2035C(work->grpB, j * 3 + i * 15 * 3, value[i][j]);
        }
    }
    for (j = 0; j < lbl_1_data_3A8[ruleNo]; j++) {
        HuSprBankSet(work->grpB, j + 240, lbl_1_data_3B4[ruleNo][j].bank);
    }
    for (i = 0; i < 4; i++) {
        HuSprBankSet(work->grpA, i + 5, lbl_1_bss_1248[i].charNo);
    }
    if (work->page == 0) {
        MdPResultCursorDispOff();
    } else if (work->page == 1) {
        fn_1_20188(work->grpC, 4);
        HuSprAttrSet(work->grpA, 4, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpA, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpA, 3, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpC, 0, HUSPR_ATTR_DISPOFF);
        fn_1_1F7FC();
        MdPResultCursorDispOn(work->graphNo);
    } else if (work->page == 2) {
        fn_1_20188(work->grpC, 4);
        HuSprAttrSet(work->grpA, 4, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpA, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpA, 3, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(work->grpC, 1, HUSPR_ATTR_DISPOFF);
        fn_1_1F7FC();
        MdPResultCursorDispOn(work->graphNo);
    }
}

void fn_1_1D874(void)
{
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;

    fn_1_20108(work->grpA, 4);
    fn_1_20108(work->grpB, 4);
    fn_1_20108(work->grpC, 4);
    fn_1_1F834();
    MdPResultCursorDispOff();
}

void fn_1_1D8EC(OMOBJ *obj)
{
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;
    MDPRESULT_RECORDSPR sprData[15] = {
        { 13, 90, 0, 288.0f, 240.0f, 1.0f, 1.0f, 0.0f },
        { 14, 60, 0, 315.0f, 231.0f, 1.0f, 1.0f, 0.0f },
        { 15, 50, 0, 111.0f, 245.0f, 1.0f, 1.0f, 0.0f },
        { 15, 50, 1, 517.0f, 245.0f, 1.0f, 1.0f, 0.0f },
        { 16, 10, 0, 314.0f, 231.0f, 1.0f, 1.0f, 0.0f },
        { 17, 50, 0, 83.0f, 179.0f, 1.0f, 1.0f, 0.0f },
        { 17, 50, 0, 62.0f, 227.0f, 1.0f, 1.0f, 0.0f },
        { 17, 50, 0, 62.0f, 281.0f, 1.0f, 1.0f, 0.0f },
        { 17, 50, 0, 83.0f, 329.0f, 1.0f, 1.0f, 0.0f },
        { 22, 80, 0, 288.0f, 204.0f, 27.0f, 1.0f, 0.0f },
        { 23, 80, 0, 288.0f, 304.0f, 27.0f, 1.0f, 0.0f },
        { -1, 0, 0, 346.0f, 168.0f, 1.2f, 1.0f, 0.0f },
        { -1, 0, 0, 802.0f, 168.0f, 1.3f, 1.0f, 180.0f },
        { -1, 0, 0, 346.0f, 294.0f, 1.2f, 1.0f, 0.0f },
        { -1, 0, 0, 802.0f, 294.0f, 1.3f, 1.0f, 180.0f },
    };
    s16 i;
    s16 j;
    s16 col;
    s16 row;

    work->grpA = HuSprGrpCreate(11);
    work->grpB = HuSprGrpCreate(344);
    work->grpC = HuSprGrpCreate(37);
    for (i = 0; i < 11; i++) {
        if (sprData[i].animNo != -1) {
            work->sprA[i] = HuSprCreate(lbl_1_bss_11AC[sprData[i].animNo], sprData[i].prio, sprData[i].bank);
            HuSprGrpMemberSet(work->grpA, i, work->sprA[i]);
            HuSprPosSet(work->grpA, i, sprData[i].x, sprData[i].y);
            HuSprScaleSet(work->grpA, i, sprData[i].scaleX, sprData[i].scaleY);
            HuSprZRotSet(work->grpA, i, sprData[i].zRot);
        }
    }
    col = row = 0;
    for (i = 0, j = 0; i < 90; i++, j++) {
        work->sprB[i] = HuSprCreate(lbl_1_bss_11AC[0], 65, 0);
        HuSprGrpMemberSet(work->grpB, i, work->sprB[i]);
        if (j != 0 && j % 3 == 0) {
            col++;
        }
        if (j != 0 && j % 45 == 0) {
            row++;
            col = 0;
        }
        HuSprPosSet(work->grpB, i, j % 3 * 20 + 142 + col * 76, row * 100 + 204);
    }
    col = row = 0;
    for (i = 180, j = 0; i < 210; i++, j++) {
        work->sprB[i] = HuSprCreate(lbl_1_bss_11AC[27], 70, 0);
        HuSprGrpMemberSet(work->grpB, i, work->sprB[i]);
        if (j != 0) {
            col++;
        }
        if (j != 0 && j % 15 == 0) {
            row++;
            col = 0;
        }
        HuSprPosSet(work->grpB, i, col * 76 + 162, row * 100 + 204);
    }
    col = row = 0;
    for (i = 240, j = 0; i < 255; i++, j++) {
        work->sprB[i] = HuSprCreate(lbl_1_bss_11AC[24], 65, 0);
        HuSprGrpMemberSet(work->grpB, i, work->sprB[i]);
        if (j != 0) {
            col++;
        }
        HuSprPosSet(work->grpB, i, col * 76 + 162, 134.0f);
    }
    for (i = 255, j = 11; i < 259; i++, j++) {
        work->sprB[i] = HuSprCreate(lbl_1_bss_11AC[28], 95, 0);
        HuSprGrpMemberSet(work->grpB, i, work->sprB[i]);
        HuSprPosSet(work->grpB, i, sprData[j].x, sprData[j].y);
        HuSprScaleSet(work->grpB, i, sprData[j].scaleX, sprData[j].scaleY);
        HuSprZRotSet(work->grpB, i, sprData[j].zRot);
    }
    work->sprC[0] = HuSprCreate(lbl_1_bss_11AC[34], 60, 0);
    HuSprGrpMemberSet(work->grpC, 0, work->sprC[0]);
    HuSprPosSet(work->grpC, 0, 315.0f, 231.0f);
    work->sprC[1] = HuSprCreate(lbl_1_bss_11AC[35], 60, 0);
    HuSprGrpMemberSet(work->grpC, 1, work->sprC[1]);
    HuSprPosSet(work->grpC, 1, 315.0f, 231.0f);
    col = row = 0;
    for (i = 2, j = 0; i < 37; i++, j++) {
        work->sprC[i] = HuSprCreate(lbl_1_bss_11AC[33], 61, 0);
        HuSprGrpMemberSet(work->grpC, i, work->sprC[i]);
        if (j != 0) {
            col++;
        }
        if (j != 0 && j % 7 == 0) {
            row++;
            col = 0;
        }
        HuSprPosSet(work->grpC, i, col * 54 + 153, row * 50 + 131);
    }
    HuSprGrpPosSet(work->grpA, 0.0f, -15.0f);
    HuSprGrpPosSet(work->grpB, 0.0f, -15.0f);
    HuSprGrpPosSet(work->grpC, 0.0f, -15.0f);
    HuSprGrpDrawNoSet(work->grpA, 64);
    HuSprGrpDrawNoSet(work->grpB, 64);
    HuSprGrpDrawNoSet(work->grpC, 64);
    HuSprGrpScissorSet(work->grpB, 138, 90, 425, 300);
    work->cursor = 0;
    work->scroll = 0;
    work->graphNo = 0;
    work->page = 0;
}

void fn_1_1E19C(void)
{
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;
}

void fn_1_1E1B4(OMOBJ *obj)
{
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_1B194(obj);
    } else {
        fn_1_1C9B8(obj);
    }
}

void fn_1_1E204(void)
{
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_1BAF4();
    } else {
        fn_1_1D318();
    }
    lbl_1_bss_3C->objFunc = fn_1_1E1B4;
}

void fn_1_1E258(void)
{
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_1C050();
    } else {
        fn_1_1D874();
    }
    lbl_1_bss_3C->objFunc = NULL;
}

void fn_1_1E358(OMOBJ *obj)
{
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_1C0C8(obj);
    } else {
        fn_1_1D8EC(obj);
    }
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_1C050();
    } else {
        fn_1_1D874();
    }
    lbl_1_bss_3C->objFunc = NULL;
    obj->objFunc = NULL;
}

void fn_1_1E47C(void)
{
    if (lbl_1_bss_1278.tagF == 0) {
        fn_1_1C9A0();
    } else {
        fn_1_1E19C();
    }
}

s32 fn_1_1E4B8(HuVec2f *posA, HuVec2f *dirA, HuVec2f *posB, HuVec2f *dirB, HuVec2f *out)
{
    float slopeA;
    float cross;
    float slopeB;
    float ofsA;
    float absCross;
    float ofsB;

    cross = dirB->x * dirA->y - dirB->y * dirA->x;
    if (cross < 0.0f) {
        absCross = -cross;
    } else {
        absCross = cross;
    }
    if (absCross < 0.001f) {
        out->x = posA->x;
        out->y = posA->y;
        return;
    }
    slopeA = dirA->y / dirA->x;
    slopeB = dirB->y / dirB->x;
    ofsA = posA->y - slopeA * posA->x;
    ofsB = posB->y - slopeB * posB->x;
    out->x = -((ofsA - ofsB) / (slopeA - slopeB));
    out->y = ofsA + slopeA * out->x;
    return 1;
}

GXColor lbl_1_data_75C[4] = {
    { 0xE9, 0x50, 0x92, 0xFF },
    { 0x70, 0xD4, 0xDD, 0xFF },
    { 0xF4, 0x9C, 0x2A, 0xFF },
    { 0x26, 0xD8, 0x50, 0xFF },
};

void fn_1_1E5E8(HUSPRITE *sp)
{
    s16 i;
    s16 j;
    s16 turnNum;
    s16 playerNum = 0;
    MDPRESULT_RECORD *work = &lbl_1_bss_3D2;
    u8 alpha;
    float scale;
    HuVecF dir;
    Mtx mtx;
    HuVecF pos[55];
    HuVecF ofs[55][2];

    PSMTXScale(mtx, sp->scale.x, sp->scale.y, 1.0f);
    mtxTransCat(mtx, sp->pos.x, sp->pos.y, 0.0f);
    PSMTXConcat(*sp->groupMtx, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    HuSprTexLoad(lbl_1_bss_5C, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    turnNum = lbl_1_bss_1278.turnMax;
    if (lbl_1_bss_1278.bonusStarF == 1 && work->page == 1) {
        turnNum++;
    }
    lbl_1_bss_54 = work->graphNo;
    if (lbl_1_bss_1278.tagF == 1) {
        playerNum = 2;
    } else {
        playerNum = 4;
    }
    scale = 0.0f;
    for (i = 0; i < playerNum; i++) {
        for (j = 0; j <= turnNum; j++) {
            if (work->page == 1) {
                if (scale < lbl_1_bss_62[i][j]) {
                    scale = lbl_1_bss_62[i][j];
                }
            } else {
                if (scale < lbl_1_bss_21A[i][j]) {
                    scale = lbl_1_bss_21A[i][j];
                }
            }
        }
    }
    scale = 225.0f / scale;
    for (i = 0; i < playerNum; i++) {
        for (j = 0; j <= turnNum; j++) {
            pos[j].x = j * (370.0f / turnNum);
            if (work->page == 1) {
                pos[j].y = -lbl_1_bss_62[i][j];
                pos[j].y *= scale;
                lbl_1_bss_56 = 1;
            } else {
                pos[j].y = -lbl_1_bss_21A[i][j];
                pos[j].y *= scale;
                lbl_1_bss_58 = 1;
            }
            pos[j].z = 0.0f;
        }
        for (j = 0; j <= turnNum; j++) {
            if (j < turnNum) {
                dir.x = pos[j + 1].x - pos[j].x;
                dir.y = pos[j + 1].y - pos[j].y;
                dir.z = 0.0f;
                PSVECNormalize(&dir, &dir);
            }
            ofs[j][0].x = 3.0f * -dir.y;
            ofs[j][0].y = 3.0f * dir.x;
            ofs[j][1].x = 3.0f * dir.y;
            ofs[j][1].y = 3.0f * -dir.x;
        }
        alpha = 32;
        if (i == lbl_1_bss_54) {
            alpha = 255;
        }
        for (j = 0; j < turnNum; j++) {
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            dir.x = pos[j].x + ofs[j][0].x;
            dir.y = pos[j].y + ofs[j][0].y;
            GXPosition3f32(dir.x, dir.y, 0.0f);
            GXColor4u8(lbl_1_data_75C[i].r, lbl_1_data_75C[i].g, lbl_1_data_75C[i].b, alpha);
            GXTexCoord2f32(0.0f, 1.0f);
            dir.x = pos[j].x + ofs[j][1].x;
            dir.y = pos[j].y + ofs[j][1].y;
            GXPosition3f32(dir.x, dir.y, 0.0f);
            GXColor4u8(lbl_1_data_75C[i].r, lbl_1_data_75C[i].g, lbl_1_data_75C[i].b, alpha);
            GXTexCoord2f32(0.0f, 0.0f);
            dir.x = pos[j + 1].x + ofs[j][1].x;
            dir.y = pos[j + 1].y + ofs[j][1].y;
            GXPosition3f32(dir.x, dir.y, 0.0f);
            GXColor4u8(lbl_1_data_75C[i].r, lbl_1_data_75C[i].g, lbl_1_data_75C[i].b, alpha);
            GXTexCoord2f32(1.0f, 0.0f);
            dir.x = pos[j + 1].x + ofs[j][0].x;
            dir.y = pos[j + 1].y + ofs[j][0].y;
            GXPosition3f32(dir.x, dir.y, 0.0f);
            GXColor4u8(lbl_1_data_75C[i].r, lbl_1_data_75C[i].g, lbl_1_data_75C[i].b, alpha);
            GXTexCoord2f32(1.0f, 1.0f);
        }
    }
}

void fn_1_1F308(void)
{
    HUSPRID sprId;

    lbl_1_bss_60 = HuSprGrpCreate(2);
    sprId = HuSprFuncCreate(fn_1_1E5E8, 0);
    lbl_1_bss_5C = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mdpresult, 0x74), HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprGrpMemberSet(lbl_1_bss_60, 0, sprId);
    HuSprPosSet(lbl_1_bss_60, 0, 130.0f, 335.0f);
    HuSprAttrSet(lbl_1_bss_60, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1F3D4(void)
{
    s16 i;
    s16 j;

    if (lbl_1_bss_1278.tagF == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j <= lbl_1_bss_1278.turnMax; j++) {
                lbl_1_bss_62[i][j] = ((u16 *)GwPlayer[i].starGraph)[j];
                lbl_1_bss_21A[i][j] = ((u16 *)GwPlayer[i].coinGraph)[j];
            }
            lbl_1_bss_62[i][0] = lbl_1_bss_10D4[i].handicap;
            lbl_1_bss_21A[i][0] = 10;
            if (lbl_1_bss_1278.bonusStarF == 1) {
                lbl_1_bss_62[i][j] = lbl_1_bss_10D4[i].star;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            OSReport("================ %d,%d\n", lbl_1_bss_10CC[i * 2], lbl_1_bss_10CC[i * 2 + 1]);
            for (j = 0; j <= lbl_1_bss_1278.turnMax; j++) {
                lbl_1_bss_62[i][j] = ((u16 *)GwPlayer[lbl_1_bss_10CC[i * 2]].starGraph)[j] + ((u16 *)GwPlayer[lbl_1_bss_10CC[i * 2 + 1]].starGraph)[j];
                lbl_1_bss_21A[i][j] = ((u16 *)GwPlayer[lbl_1_bss_10CC[i * 2]].coinGraph)[j] + ((u16 *)GwPlayer[lbl_1_bss_10CC[i * 2 + 1]].coinGraph)[j];
            }
            lbl_1_bss_62[i][0] = lbl_1_bss_10D4[i].handicap;
            lbl_1_bss_21A[i][0] = 20;
            if (lbl_1_bss_1278.bonusStarF == 1) {
                lbl_1_bss_62[i][j] = lbl_1_bss_10D4[i].star;
            }
        }
    }
}

void fn_1_1F7FC(void)
{
    fn_1_1F3D4();
    HuSprAttrReset(lbl_1_bss_60, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1F834(void)
{
    HuSprAttrSet(lbl_1_bss_60, 0, HUSPR_ATTR_DISPOFF);
}
/* @@END@@ */
