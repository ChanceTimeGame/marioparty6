/* The message window and the help line */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out. */
#define _MATH_H
#include "REL/mgmbingodll/mgmbingo.h"
#include "game/audio.h"
#include "game/gamework.h"

#include "messdir_enum.h"

#define MESS(no) MESSNUM(MESS_MGM_BINGO, no)

/* The voice of a line in a message */
typedef struct BingoWinSe_s {
    u32 mess; //0x00
    s16 c; //0x04
    s32 seId; //0x08
} BINGO_WINSE; //size 0xC

BINGO_WIN lbl_1_bss_C8[2];

s32 lbl_1_data_90[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

s32 lbl_1_data_B0[10] = {
    MESSNUM(MESS_MGM_DECATHLON, 55), MESSNUM(MESS_MGM_DECATHLON, 45), MESSNUM(MESS_MGM_DECATHLON, 46), MESSNUM(MESS_MGM_DECATHLON, 47),
    MESSNUM(MESS_MGM_DECATHLON, 48), MESSNUM(MESS_MGM_DECATHLON, 49), MESSNUM(MESS_MGM_DECATHLON, 50), MESSNUM(MESS_MGM_DECATHLON, 51),
    MESSNUM(MESS_MGM_DECATHLON, 52), MESSNUM(MESS_MGM_DECATHLON, 53),
};

char lbl_1_data_D8[3] = "";

s32 lbl_1_data_DC[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };

BINGO_WINSE lbl_1_data_114[33] = {
    { MESS(0), 1, 942 },
    { MESS(0), 2, 944 },
    { MESS(0), 3, -1 },
    { MESS(0), 4, 944 },
    { MESS(1), 1, 942 },
    { MESS(2), 1, -1 },
    { MESS(3), 1, 942 },
    { MESS(3), 2, 944 },
    { MESS(9), 1, 942 },
    { MESS(10), 1, 944 },
    { MESS(11), 1, 944 },
    { MESS(12), 1, 944 },
    { MESS(13), 1, 943 },
    { MESS(14), 1, 944 },
    { MESS(14), 2, 942 },
    { MESS(15), 1, 942 },
    { MESS(16), 1, -1 },
    { MESS(17), 1, 950 },
    { MESS(18), 1, -1 },
    { MESS(19), 1, 942 },
    { MESS(19), 2, -1 },
    { MESS(20), 1, 942 },
    { MESS(21), 1, 944 },
    { MESS(22), 1, 942 },
    { MESS(23), 1, 942 },
    { MESS(24), 1, 942 },
    { MESS(25), 1, 942 },
    { MESS(26), 1, 944 },
    { MESS(27), 1, 942 },
    { MESS(27), 2, 944 },
    { MESS(28), 1, 944 },
    { MESS(28), 2, 944 },
    { MESS(29), 1, -1 },
};

s16 lbl_1_data_2A0 = 64;

void fn_1_14B8(HUWINID winId, s16 insertNo)
{
    char mes[2] = "";

    mes[0] = mes[1] = 0;
    HuWinInsertMesSet(winId, (u32)mes, insertNo);
}

void fn_1_1510(HUWINID winId)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        fn_1_14B8(winId, lbl_1_data_90[i]);
    }
}

char *fn_1_15A8(s16 num)
{
    s16 one;
    s16 ten;
    s16 pos;
    char *mes;

    if (num < 0) {
        num = 0;
    }
    if (num > 99) {
        num = 99;
    }
    one = num % 10;
    num = (num - one) / 10;
    ten = num % 10;
    pos = 0;
    if (ten > 0) {
        mes = HuWinMesPtrGet(lbl_1_data_B0[ten]);
        lbl_1_data_D8[pos] = mes[0];
        pos++;
    }
    mes = HuWinMesPtrGet(lbl_1_data_B0[one]);
    lbl_1_data_D8[pos] = mes[0];
    pos++;
    lbl_1_data_D8[pos] = 0;
    lbl_1_data_D8[2] = 0;
    return lbl_1_data_D8;
}

void fn_1_1720(void)
{
    HuWinInit(0);
    lbl_1_bss_C8[0].w = 528.0f;
    lbl_1_bss_C8[0].h = 80.0f;
    lbl_1_bss_C8[0].x = -10000.0f;
    lbl_1_bss_C8[0].y = 14.0f + (440.0f - lbl_1_bss_C8[0].h);
    lbl_1_bss_C8[0].winId = HuWinExCreateFrame(lbl_1_bss_C8[0].x, lbl_1_bss_C8[0].y, lbl_1_bss_C8[0].w, lbl_1_bss_C8[0].h, -1, 3);
    HuWinCallbackSet(lbl_1_bss_C8[0].winId, (HUWIN_CALLBACK)fn_1_3A60);
    HuWinAttrSet(lbl_1_bss_C8[0].winId, HUWIN_ATTR_ALIGN_CENTER);
    lbl_1_bss_C8[1].w = 448.0f;
    lbl_1_bss_C8[1].h = 32.0f;
    lbl_1_bss_C8[1].x = -10000.0f;
    lbl_1_bss_C8[1].y = 440.0f - lbl_1_bss_C8[1].h - 26.0f;
    lbl_1_bss_C8[1].winId = HuWinExCreate(lbl_1_bss_C8[1].x, lbl_1_bss_C8[1].y, lbl_1_bss_C8[1].w, lbl_1_bss_C8[1].h, -1);
    HuWinMesSpeedSet(lbl_1_bss_C8[1].winId, 0);
    HuWinBGTPLvlSet(lbl_1_bss_C8[1].winId, 0.0f);
    HuWinAttrSet(lbl_1_bss_C8[1].winId, HUWIN_ATTR_ALIGN_CENTER);
}

void fn_1_1970(void)
{
    HuWinExKill(lbl_1_bss_C8[0].winId);
    HuWinExKill(lbl_1_bss_C8[1].winId);
    HuWinAllKill();
}

/* Only the human players' pads drive the window */
void fn_1_19B0(void)
{
    s16 i;
    s16 mask = 0;
    s16 padMask[4] = { 1, 2, 4, 8 };

    for (i = 0; i < 4; i++) {
        if (fn_1_CF30(i) == 0) {
            mask |= padMask[fn_1_CF74(i)];
        }
    }
    HuWinPadMaskSet(lbl_1_bss_C8[0].winId, mask);
}

void fn_1_1A64(s16 playerNo)
{
    s16 mask = 0;
    s16 padMask[4] = { 1, 2, 4, 8 };

    mask |= padMask[fn_1_CF74(playerNo)];
    HuWinPadMaskSet(lbl_1_bss_C8[0].winId, mask);
}

void fn_1_1AE8(void)
{
    HuWinComKeyReset();
}

void fn_1_1B08(void)
{
    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_109E4();
    fn_1_1AE8();
    fn_1_19B0();
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(0));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
}

void fn_1_1C14(void)
{
    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_109E4();
    fn_1_1AE8();
    fn_1_19B0();
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(1));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
}

void fn_1_1D1C(void)
{
    HuWinExOpen(lbl_1_bss_C8[1].winId);
    HuWinMesSet(lbl_1_bss_C8[1].winId, MESSNUM(1, 2));
    HuWinMesWait(lbl_1_bss_C8[1].winId);
}

void fn_1_1D70(void)
{
    HuWinExClose(lbl_1_bss_C8[1].winId);
    HuPrcSleep(8);
}

/* Asks whether to quit: the choice */
s16 fn_1_1DA4(void)
{
    s16 choice = 0;

    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    fn_1_19B0();
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(2));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    choice = HuWinChoiceGet(lbl_1_bss_C8[0].winId, -1);
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
    return choice;
}

/* Tells how many lines win */
void fn_1_1ED8(void)
{
    u32 mes[5] = { MESS(4), MESS(5), MESS(6), MESS(7), MESS(8) };

    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    fn_1_19B0();
    HuWinInsertMesSet(lbl_1_bss_C8[0].winId, mes[MgGameNo - 1], lbl_1_data_90[0]);
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(3));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    fn_1_19B0();
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(9));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
}

/* Names the players one square from winning */
void fn_1_2114(void)
{
    s16 i;
    s16 num;
    s16 reachNum;
    s16 charNo[4];
    u32 mes[4] = { MESS(22), MESS(23), MESS(24), MESS(25) };
    s16 doubleNum;
    s16 total;

    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_109E4();
    total = 0;
    doubleNum = 0;
    reachNum = 0;
    for (i = 0; i < 4; i++) {
        charNo[i] = -1;
        num = fn_1_8250(i);
        num += fn_1_7AD0(i);
        if (num >= MgGameNo) {
            total++;
            num = fn_1_853C(i);
            num += fn_1_7E6C(i);
            if (num >= MgGameNo) {
                doubleNum++;
            }
            else {
                charNo[i] = fn_1_CEF0(i);
                reachNum++;
            }
        }
    }
    if (reachNum != 0) {
        HuAudFXPlay(1267);
        fn_1_1AE8();
        fn_1_19B0();
        if (doubleNum != 0) {
            HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(28));
        }
        else {
            HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(27));
        }
        HuWinMesWait(lbl_1_bss_C8[0].winId);
        fn_1_1AE8();
        fn_1_19B0();
        for (i = 0, num = 0; i < 4; i++) {
            if (charNo[i] >= 0) {
                HuWinInsertMesSet(lbl_1_bss_C8[0].winId, lbl_1_data_DC[charNo[i]], lbl_1_data_90[num]);
                num++;
            }
        }
        HuWinMesSet(lbl_1_bss_C8[0].winId, mes[reachNum - 1]);
        HuWinMesWait(lbl_1_bss_C8[0].winId);
        fn_1_1AE8();
        fn_1_19B0();
        if (reachNum < 4) {
            HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(29));
            HuWinMesWait(lbl_1_bss_C8[0].winId);
        }
    }
    fn_1_1AE8();
    fn_1_19B0();
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(18));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    fn_1_19B0();
    if (MgModeWorkInt[15] % 5 == 4) {
        HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(19));
        HuWinMesWait(lbl_1_bss_C8[0].winId);
    }
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
}

/* The menu before a minigame: 0 play, 1 (third choice), -1 quit */
s16 fn_1_26EC(void)
{
    s16 result = 0;
    s16 mode;

    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_109E4();
    fn_1_1510(lbl_1_bss_C8[0].winId);
    mode = 1;
    while (mode > 0) {
        switch (mode) {
            case 1:
                fn_1_1AE8();
                fn_1_19B0();
                HuWinInsertMesSet(lbl_1_bss_C8[0].winId, MgDataTbl[MgModeWork[MgModePlayNum]].nameMes, lbl_1_data_90[0]);
                HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(10));
                HuWinMesWait(lbl_1_bss_C8[0].winId);
                fn_1_1AE8();
                mode = 3;
                break;
            case 2:
                fn_1_1AE8();
                fn_1_19B0();
                HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(2));
                HuWinMesWait(lbl_1_bss_C8[0].winId);
                result = HuWinChoiceGet(lbl_1_bss_C8[0].winId, -1);
                mode = 0;
                if (result == 0) {
                    result = -1;
                }
                else {
                    mode = 3;
                }
                fn_1_1AE8();
                break;
            case 3:
                fn_1_1AE8();
                fn_1_19B0();
                HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(11));
                HuWinMesWait(lbl_1_bss_C8[0].winId);
                result = HuWinChoiceGet(lbl_1_bss_C8[0].winId, -1);
                mode = 0;
                if (result == 0) {
                    result = 0;
                }
                else if (result == 1) {
                    mode = 2;
                }
                else if (result == 2) {
                    result = 1;
                }
                else {
                    mode = 2;
                }
                fn_1_1AE8();
                break;
        }
    }
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
    return result;
}

void fn_1_2B10(void)
{
    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_109E4();
    fn_1_1AE8();
    fn_1_19B0();
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(14));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
}

/* Names the winner. Retail: playerNo is unset when no player scored */
void fn_1_2C20(void)
{
    s16 i;
    s16 playerNo;
    s16 charNo = 0;

    for (i = 0; i < 4; i++) {
        if (MgModeScore[i] > 0) {
            playerNo = i;
        }
    }
    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_109E4();
    fn_1_1AE8();
    fn_1_19B0();
    charNo = fn_1_CEF0(playerNo);
    HuWinInsertMesSet(lbl_1_bss_C8[0].winId, lbl_1_data_DC[charNo], lbl_1_data_90[0]);
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(15));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
}

/* Hands the choice of a square to the winner */
void fn_1_2DB4(void)
{
    s16 i;
    s16 playerNo;
    s16 charNo = 0;
    s16 num = 0;

    for (i = 0; i < 4; i++) {
        if (MgModeScore[i] > 0) {
            num++;
            playerNo = i;
        }
    }
    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_109E4();
    if (num == 1) {
        fn_1_1AE8();
        if (fn_1_CF30(playerNo) != 0) {
            fn_1_1A64(playerNo);
            HuWinComKeyWait(PAD_BUTTON_A, PAD_BUTTON_A, PAD_BUTTON_A, PAD_BUTTON_A, 16);
        }
        else {
            fn_1_1A64(playerNo);
        }
        charNo = fn_1_CEF0(playerNo);
        HuWinInsertMesSet(lbl_1_bss_C8[0].winId, lbl_1_data_DC[charNo], lbl_1_data_90[0]);
        HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(12));
        HuWinMesWait(lbl_1_bss_C8[0].winId);
    }
    else {
        fn_1_1AE8();
        fn_1_19B0();
        HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(13));
        HuWinMesWait(lbl_1_bss_C8[0].winId);
    }
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
}

void fn_1_3074(void)
{
    HuWinExOpen(lbl_1_bss_C8[1].winId);
    HuWinMesSet(lbl_1_bss_C8[1].winId, MESSNUM(1, 12));
    HuWinMesWait(lbl_1_bss_C8[1].winId);
}

void fn_1_30C8(void)
{
    HuWinExOpen(lbl_1_bss_C8[1].winId);
    HuWinMesSet(lbl_1_bss_C8[1].winId, MESSNUM(1, 13));
    HuWinMesWait(lbl_1_bss_C8[1].winId);
}

void fn_1_311C(s16 playerNo)
{
    fn_1_1AE8();
    if (fn_1_CF30(playerNo) != 0) {
        fn_1_1A64(playerNo);
        HuWinComKeyWait(PAD_BUTTON_A, PAD_BUTTON_A, PAD_BUTTON_A, PAD_BUTTON_A, 16);
    }
    else {
        fn_1_1A64(playerNo);
    }
    HuWinExOpen(lbl_1_bss_C8[0].winId);
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(16));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
    fn_1_3074();
}

void fn_1_32CC(s16 playerNo)
{
    fn_1_1AE8();
    if (fn_1_CF30(playerNo) != 0) {
        fn_1_1A64(playerNo);
        HuWinComKeyWait(PAD_BUTTON_A, PAD_BUTTON_A, PAD_BUTTON_A, PAD_BUTTON_A, 16);
    }
    else {
        fn_1_1A64(playerNo);
    }
    HuWinExOpen(lbl_1_bss_C8[0].winId);
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(17));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
    fn_1_3074();
}

void fn_1_347C(void)
{
    HuWinExClose(lbl_1_bss_C8[1].winId);
    HuPrcSleep(8);
}

/* Names the players with enough lines */
void fn_1_34B0(void)
{
    s16 i;
    s16 num;
    s16 charNo[4];
    s16 j;

    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_109E4();
    fn_1_1AE8();
    fn_1_19B0();
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(20));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    fn_1_19B0();
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(21));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    fn_1_19B0();
    for (i = 0, num = 0, j = 0; i < 4; i++) {
        if (MgModeWorkInt[i] >= MgGameNo) {
            num++;
            charNo[j] = fn_1_CEF0(i);
            j++;
        }
    }
    for (i = 0; i < num; i++) {
        HuWinInsertMesSet(lbl_1_bss_C8[0].winId, lbl_1_data_DC[charNo[i]], lbl_1_data_90[i]);
    }
    if (num <= 1) {
        HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(22));
    }
    else if (num <= 2) {
        HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(23));
    }
    else if (num <= 3) {
        HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(24));
    }
    else {
        HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(25));
    }
    for (i = 0; i < 4; i++) {
        if (MgModeWorkInt[i] >= MgGameNo && fn_1_CF30(i) == 0) {
            omVibrate(i, 20, 20, 0);
        }
    }
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(10);
}

/* Asks whether to go on: TRUE for the first choice */
s16 fn_1_38E4(void)
{
    s16 result = 0;
    s16 choice;

    HuWinExOpen(lbl_1_bss_C8[0].winId);
    fn_1_1AE8();
    fn_1_19B0();
    HuWinAttrSet(lbl_1_bss_C8[0].winId, HUWIN_ATTR_NOCANCEL);
    HuWinMesSet(lbl_1_bss_C8[0].winId, MESS(26));
    HuWinMesWait(lbl_1_bss_C8[0].winId);
    choice = HuWinChoiceGet(lbl_1_bss_C8[0].winId, -1);
    HuWinAttrReset(lbl_1_bss_C8[0].winId, HUWIN_ATTR_NOCANCEL);
    if (choice != 0) {
        result = 0;
    }
    else {
        result = 1;
    }
    fn_1_1AE8();
    HuWinExClose(lbl_1_bss_C8[0].winId);
    HuPrcSleep(8);
    return result;
}

void fn_1_3A60(HUWINID winId, u32 mess, s16 c)
{
    s16 i;

    for (i = 0; i < 33; i++) {
        if (mess == lbl_1_data_114[i].mess && c == lbl_1_data_114[i].c && lbl_1_data_114[i].seId >= 0) {
            HuAudFXPlayPan(lbl_1_data_114[i].seId, lbl_1_data_2A0);
            fn_1_109E4();
        }
    }
}

void fn_1_3B3C(s16 pan)
{
    if (pan < 32) {
        pan = 32;
    }
    if (pan > 96) {
        pan = 96;
    }
    lbl_1_data_2A0 = pan;
}
