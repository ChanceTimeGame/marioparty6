/* The message window */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
#include "REL/mgmdecathlondll/mgmdecathlon.h"
#include "game/audio.h"
#include "game/gamework.h"
#include "string.h"

#include "messdir_enum.h"

#define MESS(no) MESSNUM(MESS_MGM_DECATHLON, no)

/* The voice of a line in a message */
typedef struct DecaWinSe_s {
    u32 mess; //0x00
    s16 c; //0x04
    s32 seId; //0x08
} DECA_WINSE; //size 0xC

/* .bss comes out in reverse definition order */
char lbl_1_bss_24[4][21];
DECA_WIN lbl_1_bss_18;

s32 lbl_1_data_30[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

s32 lbl_1_data_50[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };

u32 lbl_1_data_88[10] = {
    MESS(55), MESS(45), MESS(46), MESS(47), MESS(48), MESS(49), MESS(50), MESS(51), MESS(52), MESS(53),
};

DECA_WINSE lbl_1_data_B0[42] = {
    { MESS(0), 1, 950 },
    { MESS(0), 2, 944 },
    { MESS(1), 1, 944 },
    { MESS(2), 1, 942 },
    { MESS(3), 1, 944 },
    { MESS(4), 1, 944 },
    { MESS(5), 1, 942 },
    { MESS(6), 1, 944 },
    { MESS(7), 1, 944 },
    { MESS(8), 1, -1 },
    { MESS(9), 1, 944 },
    { MESS(10), 1, 942 },
    { MESS(11), 1, 944 },
    { MESS(11), 2, -1 },
    { MESS(12), 1, 942 },
    { MESS(13), 1, 943 },
    { MESS(14), 1, 944 },
    { MESS(15), 1, 944 },
    { MESS(16), 1, 944 },
    { MESS(16), 2, 944 },
    { MESS(17), 1, 944 },
    { MESS(17), 2, 942 },
    { MESS(18), 1, 944 },
    { MESS(19), 1, 943 },
    { MESS(19), 2, 944 },
    { MESS(20), 1, 942 },
    { MESS(21), 1, 942 },
    { MESS(22), 1, 942 },
    { MESS(23), 1, 942 },
    { MESS(24), 1, 942 },
    { MESS(25), 1, 942 },
    { MESS(27), 1, 942 },
    { MESS(28), 1, 944 },
    { MESS(29), 1, 942 },
    { MESS(30), 1, 942 },
    { MESS(31), 1, 942 },
    { MESS(32), 1, 942 },
    { MESS(33), 1, 944 },
    { MESS(58), 1, 944 },
    { MESS(58), 2, -1 },
    { MESS(58), 3, 944 },
    { MESS(58), 4, -1 },
};

s16 lbl_1_data_2A8 = 64;

static inline s32 PlayerScoreGet(s32 playerNo)
{
    return GwPlayer[playerNo].mgScore;
}

#define SCORE_CLAMP(score, max) \
    if (score > max) { \
        score = max; \
    } \
    if (score < 0) { \
        score = 0; \
    }

void fn_1_1D80(HUWINID winId, s16 insertNo)
{
    char mes[2] = "";

    mes[0] = mes[1] = 0;
    HuWinInsertMesSet(winId, (u32)mes, insertNo);
}

void fn_1_1DD8(HUWINID winId)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        fn_1_1D80(winId, lbl_1_data_30[i]);
    }
}

void fn_1_1E70(s16 no)
{
    memset(lbl_1_bss_24[no], 0, 21);
}

/* Appends a message to a player's score line */
void fn_1_1EB0(s16 no, u32 mess)
{
    s16 i;
    char *mes = HuWinMesPtrGet(mess);
    s16 j;

    for (i = 0; i < 20; i++) {
        if (lbl_1_bss_24[no][i] == 0) {
            break;
        }
    }
    for (j = 0; i < 20; i++, j++) {
        if (mes[j] == 0) {
            break;
        }
        lbl_1_bss_24[no][i] = mes[j];
        lbl_1_bss_24[no][i + 1] = 0;
    }
    lbl_1_bss_24[no][20] = 0;
}

void fn_1_1FD4(s16 no)
{
    s16 i;

    for (i = 0; i < 20; i++) {
        if (lbl_1_bss_24[no][i] == 0) {
            break;
        }
    }
    lbl_1_bss_24[no][i] = 12;
    i++;
    for (; i < 20; i++) {
        lbl_1_bss_24[no][i] = 0;
    }
    lbl_1_bss_24[no][20] = 0;
}

char *fn_1_20A4(s16 no)
{
    lbl_1_bss_24[no][20] = 0;
    return lbl_1_bss_24[no];
}

void fn_1_20D8(void)
{
    float posY;

    HuWinInit(0);
    lbl_1_bss_18.w = 528.0f;
    lbl_1_bss_18.h = 80.0f;
    posY = 440.0f - lbl_1_bss_18.h;
    lbl_1_bss_18.winId = HuWinExCreateFrame(-10000.0f, posY, lbl_1_bss_18.w, lbl_1_bss_18.h, -1, 3);
    HuWinCallbackSet(lbl_1_bss_18.winId, (HUWIN_CALLBACK)fn_1_57F4);
    HuWinAttrSet(lbl_1_bss_18.winId, HUWIN_ATTR_ALIGN_CENTER);
}

void fn_1_21DC(void)
{
    HuWinExKill(lbl_1_bss_18.winId);
    HuWinAllKill();
}

/* Only the human players' pads drive the window */
void fn_1_220C(void)
{
    s16 i;
    s16 mask = 0;
    s16 padMask[4] = { 1, 2, 4, 8 };

    for (i = 0; i < 4; i++) {
        if (fn_1_9784(i) == 0) {
            mask |= padMask[fn_1_97BC(i)];
        }
    }
    HuWinPadMaskSet(lbl_1_bss_18.winId, mask);
}

void fn_1_22C0(void)
{
    HuWinComKeyReset();
}

/* The opening talk: 0 go on, -1 quit */
s16 fn_1_22E0(void)
{
    s16 mode = 1;
    s16 choice = 0;

    HuWinExOpen(lbl_1_bss_18.winId);
    fn_1_6E38();
    while (mode > 0) {
        switch (mode) {
            case 1:
                fn_1_22C0();
                fn_1_220C();
                HuWinMesSet(lbl_1_bss_18.winId, MESS(0));
                HuWinMesWait(lbl_1_bss_18.winId);
                choice = HuWinChoiceGet(lbl_1_bss_18.winId, -1);
                if (choice == 0) {
                    mode = 2;
                }
                else if (choice == 1) {
                    mode = 3;
                }
                else {
                    mode = 4;
                }
                break;
            case 2:
                fn_1_22C0();
                fn_1_220C();
                HuWinMesSet(lbl_1_bss_18.winId, MESS(58));
                HuWinMesWait(lbl_1_bss_18.winId);
                mode = 3;
                break;
            case 3:
                fn_1_22C0();
                fn_1_220C();
                HuWinMesSet(lbl_1_bss_18.winId, MESS(1));
                HuWinMesWait(lbl_1_bss_18.winId);
                mode = 0;
                break;
            case 4:
                fn_1_22C0();
                fn_1_220C();
                HuWinMesSet(lbl_1_bss_18.winId, MESS(6));
                HuWinMesWait(lbl_1_bss_18.winId);
                choice = HuWinChoiceGet(lbl_1_bss_18.winId, -1);
                if (choice == 0) {
                    mode = -1;
                }
                else if (choice == 1) {
                    mode = 1;
                }
                else {
                    mode = 1;
                }
                break;
            default:
                mode = 0;
                break;
        }
    }
    HuWinExClose(lbl_1_bss_18.winId);
    for (choice = 0; choice < 10; choice++) {
        HuPrcVSleep();
    }
    return mode;
}

/* Announces the event's number */
void fn_1_2704(void)
{
    s16 i = 0;
    u32 mes[10] = {
        MESS(45), MESS(46), MESS(47), MESS(48), MESS(49), MESS(50), MESS(51), MESS(52), MESS(53), MESS(54),
    };

    HuWinExOpen(lbl_1_bss_18.winId);
    fn_1_6E38();
    fn_1_22C0();
    fn_1_220C();
    if (MgModePlayNum + 1 < 10) {
        HuWinInsertMesSet(lbl_1_bss_18.winId, mes[MgModePlayNum], 0);
        HuWinMesSet(lbl_1_bss_18.winId, MESS(2));
    }
    else {
        HuWinMesSet(lbl_1_bss_18.winId, MESS(4));
    }
    HuWinMesWait(lbl_1_bss_18.winId);
    HuWinExClose(lbl_1_bss_18.winId);
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
    }
}

/* The menu before an event: 0 play, 1 (third choice), -1 quit */
s16 fn_1_28E8(void)
{
    s16 result = 0;
    s16 mode;

    HuWinExOpen(lbl_1_bss_18.winId);
    fn_1_6E38();
    fn_1_1DD8(lbl_1_bss_18.winId);
    fn_1_22C0();
    fn_1_220C();
    fn_1_2CF0(lbl_1_bss_18.winId, MgModePlayNum);
    HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_CD0[MgModePlayNum].mgData->nameMes, 5);
    HuWinMesSet(lbl_1_bss_18.winId, MESS(3));
    HuWinMesWait(lbl_1_bss_18.winId);
    mode = 1;
    while (mode > 0) {
        switch (mode) {
            case 1:
                fn_1_22C0();
                fn_1_220C();
                HuWinMesSet(lbl_1_bss_18.winId, MESS(5));
                HuWinMesWait(lbl_1_bss_18.winId);
                result = HuWinChoiceGet(lbl_1_bss_18.winId, -1);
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
                break;
            case 2:
                fn_1_22C0();
                fn_1_220C();
                HuWinMesSet(lbl_1_bss_18.winId, MESS(6));
                HuWinMesWait(lbl_1_bss_18.winId);
                result = HuWinChoiceGet(lbl_1_bss_18.winId, -1);
                mode = 0;
                if (result == 0) {
                    result = -1;
                }
                else {
                    mode = 1;
                }
                break;
        }
    }
    HuWinExClose(lbl_1_bss_18.winId);
    HuPrcSleep(10);
    return result;
}

/* Inserts an event's record: points, a time, a distance or a count */
void fn_1_2CF0(HUWINID winId, s16 mgNo)
{
    s32 score;
    s16 i;
    s32 digit;

    if (mgNo == 1) {
        score = GwCommon.decaMgRecord[mgNo];
        SCORE_CLAMP(score, 9999);
        HuWinInsertMesSet(winId, lbl_1_data_88[0], lbl_1_data_30[3]);
        for (i = 0; i < 4 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            HuWinInsertMesSet(winId, lbl_1_data_88[digit], lbl_1_data_30[3 - i]);
        }
        HuWinInsertMesSet(winId, MESS(35), lbl_1_data_30[4]);
    }
    else if (mgNo == 2 || mgNo == 7) {
        score = GwCommon.decaMgRecord[mgNo];
        SCORE_CLAMP(score, 5999);
        score = (score - score % 60) / 60;
        HuWinInsertMesSet(winId, lbl_1_data_88[0], lbl_1_data_30[0]);
        HuWinInsertMesSet(winId, lbl_1_data_88[0], lbl_1_data_30[1]);
        for (i = 0; i < 2 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            HuWinInsertMesSet(winId, lbl_1_data_88[digit], lbl_1_data_30[1 - i]);
        }
        HuWinInsertMesSet(winId, MESS(34), lbl_1_data_30[2]);
        score = GwCommon.decaMgRecord[mgNo];
        SCORE_CLAMP(score, 5999);
        score = score % 60;
        score = 100.0f * ((1.0f / 60.0f) * score);
        HuWinInsertMesSet(winId, lbl_1_data_88[0], lbl_1_data_30[3]);
        HuWinInsertMesSet(winId, lbl_1_data_88[0], lbl_1_data_30[4]);
        for (i = 0; i < 2 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            HuWinInsertMesSet(winId, lbl_1_data_88[digit], lbl_1_data_30[4 - i]);
        }
    }
    else if (mgNo == 3) {
        score = GwCommon.decaMgRecord[mgNo];
        SCORE_CLAMP(score, 9999);
        HuWinInsertMesSet(winId, lbl_1_data_88[0], lbl_1_data_30[3]);
        for (i = 0; i < 4 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            HuWinInsertMesSet(winId, lbl_1_data_88[digit], lbl_1_data_30[3 - i]);
        }
        HuWinInsertMesSet(winId, MESS(37), lbl_1_data_30[4]);
    }
    else {
        score = GwCommon.decaMgRecord[mgNo];
        SCORE_CLAMP(score, 9999);
        HuWinInsertMesSet(winId, lbl_1_data_88[0], lbl_1_data_30[3]);
        for (i = 0; i < 4 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            HuWinInsertMesSet(winId, lbl_1_data_88[digit], lbl_1_data_30[3 - i]);
        }
        HuWinInsertMesSet(winId, MESS(36), lbl_1_data_30[4]);
    }
}

/* The scores of the event just played, and its new record holder */
void fn_1_337C(void)
{
    s16 i;
    s16 no;
    s32 record;
    s32 score;
    HUWIN *winP = &winData[lbl_1_bss_18.winId];

    HuWinExOpen(lbl_1_bss_18.winId);
    fn_1_6E38();
    fn_1_22C0();
    fn_1_220C();
    HuWinAttrReset(lbl_1_bss_18.winId, HUWIN_ATTR_ALIGN_CENTER);
    winP->tabW = 252;
    fn_1_3878(lbl_1_bss_18.winId, MgModePlayNum, 0, TRUE);
    fn_1_3878(lbl_1_bss_18.winId, MgModePlayNum, 1, FALSE);
    fn_1_3878(lbl_1_bss_18.winId, MgModePlayNum, 2, TRUE);
    fn_1_3878(lbl_1_bss_18.winId, MgModePlayNum, 3, FALSE);
    HuWinMesSet(lbl_1_bss_18.winId, MESS(8));
    HuWinMesWait(lbl_1_bss_18.winId);
    winP->tabW = 24;
    HuWinAttrSet(lbl_1_bss_18.winId, HUWIN_ATTR_ALIGN_CENTER);
    if (MgModePlayNum < 10) {
        fn_1_22C0();
        fn_1_220C();
        HuWinMesSet(lbl_1_bss_18.winId, MESS(9));
        HuWinMesWait(lbl_1_bss_18.winId);
    }
    else {
        record = GwCommon.decaMgRecord[MgModePlayNum - 1];
        no = -1;
        for (i = 0; i < 4; i++) {
            score = PlayerScoreGet(i);
            if (fn_1_50E4(MgModePlayNum, record, score)) {
                record = score;
                no = i;
            }
        }
        if (no >= 0) {
            fn_1_22C0();
            fn_1_220C();
            no = fn_1_9744(no);
            HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[no], lbl_1_data_30[0]);
            HuWinMesSet(lbl_1_bss_18.winId, MESS(26));
            HuWinMesWait(lbl_1_bss_18.winId);
        }
        fn_1_22C0();
        fn_1_220C();
        HuWinMesSet(lbl_1_bss_18.winId, MESS(10));
        HuWinMesWait(lbl_1_bss_18.winId);
    }
    HuWinExClose(lbl_1_bss_18.winId);
    HuPrcSleep(10);
}

/* Builds a player's score line and inserts it */
void fn_1_3878(HUWINID winId, s16 mgNo, s16 playerNo, s16 newLineF)
{
    s32 score;
    s16 i;
    s32 digit;
    s32 num;
    u32 mes[8];

    for (i = 0; i < 8; i++) {
        mes[i] = -1;
    }
    mgNo--;
    if (mgNo == 1) {
        score = PlayerScoreGet(playerNo);
        SCORE_CLAMP(score, 9999);
        mes[3] = lbl_1_data_88[0];
        for (i = 0; i < 4 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            mes[3 - i] = lbl_1_data_88[digit];
        }
        mes[4] = MESS(35);
    }
    else if (mgNo == 2 || mgNo == 7) {
        score = PlayerScoreGet(playerNo);
        SCORE_CLAMP(score, 5999);
        score = (score - score % 60) / 60;
        mes[0] = lbl_1_data_88[0];
        mes[1] = lbl_1_data_88[0];
        for (i = 0; i < 2 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            mes[1 - i] = lbl_1_data_88[digit];
        }
        mes[2] = MESS(34);
        score = PlayerScoreGet(playerNo);
        SCORE_CLAMP(score, 5999);
        score = score % 60;
        score = 100.0f * ((1.0f / 60.0f) * score);
        mes[3] = lbl_1_data_88[0];
        mes[4] = lbl_1_data_88[0];
        for (i = 0; i < 2 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            mes[4 - i] = lbl_1_data_88[digit];
        }
        if (mes[0] == lbl_1_data_88[0] && mes[1] == lbl_1_data_88[0] && mes[3] == lbl_1_data_88[0] && mes[4] == lbl_1_data_88[0]) {
            mes[0] = MESS(56);
            mes[1] = MESS(56);
            mes[3] = MESS(56);
            mes[4] = MESS(56);
        }
    }
    else if (mgNo == 3) {
        score = PlayerScoreGet(playerNo);
        SCORE_CLAMP(score, 9999);
        mes[3] = lbl_1_data_88[0];
        for (i = 0; i < 4 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            mes[3 - i] = lbl_1_data_88[digit];
        }
        mes[4] = MESS(37);
    }
    else {
        score = PlayerScoreGet(playerNo);
        SCORE_CLAMP(score, 9999);
        num = score;
        mes[3] = lbl_1_data_88[0];
        for (i = 0; i < 4 && score > 0; i++) {
            digit = score % 10;
            score = (score - digit) / 10;
            mes[3 - i] = lbl_1_data_88[digit];
        }
        if (num == 1) {
            mes[4] = MESS(59);
        }
        else {
            mes[4] = MESS(36);
        }
    }
    fn_1_1E70(playerNo);
    for (i = 0; i < 8; i++) {
        if (mes[i] != -1) {
            fn_1_1EB0(playerNo, mes[i]);
        }
    }
    if (newLineF) {
        fn_1_1FD4(playerNo);
    }
    HuWinInsertMesSet(winId, (u32)fn_1_20A4(playerNo), lbl_1_data_30[playerNo]);
}

/* A remark on the standings between two events; TRUE after the last one */
s16 fn_1_4130(void)
{
    s16 i;
    s16 value;
    s16 no;
    s16 num;
    s16 result = FALSE;
    s32 record;
    s32 score;
    s16 playerNo[4];
    s16 rank[4];
    s16 rankOld[4];

    fn_1_E058(playerNo, rank);
    fn_1_D484(rankOld);
    if (MgModePlayNum >= 10) {
        result = TRUE;
    }
    else {
        HuWinExOpen(lbl_1_bss_18.winId);
        fn_1_6E38();
        fn_1_22C0();
        fn_1_220C();
        record = GwCommon.decaMgRecord[MgModePlayNum - 1];
        no = -1;
        for (i = 0; i < 4; i++) {
            score = PlayerScoreGet(playerNo[i]);
            if (fn_1_50E4(MgModePlayNum, record, score)) {
                record = score;
                no = i;
            }
        }
        if (no >= 0) {
            if (rank[no] <= 0) {
                value = fn_1_9744(playerNo[no]);
                HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[value], lbl_1_data_30[0]);
                HuWinMesSet(lbl_1_bss_18.winId, MESS(20));
                HuWinMesWait(lbl_1_bss_18.winId);
                goto end;
            }
            if (rank[no] > 0) {
                value = fn_1_9744(playerNo[no]);
                HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[value], lbl_1_data_30[0]);
                HuWinMesSet(lbl_1_bss_18.winId, MESS(21));
                HuWinMesWait(lbl_1_bss_18.winId);
                goto end;
            }
        }
        if (MgModePlayNum >= 3) {
            value = MgModeScore[playerNo[0]];
            if (value <= 500) {
                if (MgModeWorkInt[15] == 11) {
                    goto cheer;
                }
                HuWinMesSet(lbl_1_bss_18.winId, MESS(19));
                HuWinMesWait(lbl_1_bss_18.winId);
                MgModeWorkInt[15] = 11;
                goto end;
            }
        }
        if (MgModePlayNum <= 5) {
            for (i = 0; i < 4; i++) {
                if (rankOld[i] == rank[i]) {
                    break;
                }
            }
            if (i >= 4) {
                if (MgModeWorkInt[15] == 1) {
                    goto cheer;
                }
                HuWinMesSet(lbl_1_bss_18.winId, MESS(22));
                HuWinMesWait(lbl_1_bss_18.winId);
                MgModeWorkInt[15] = 1;
                goto end;
            }
        }
        if (MgModePlayNum >= 6) {
            for (i = 0; i < 4; i++) {
                if (rankOld[i] == rank[i]) {
                    break;
                }
            }
            if (i >= 4) {
                if (MgModeWorkInt[15] == 2) {
                    goto cheer;
                }
                HuWinMesSet(lbl_1_bss_18.winId, MESS(23));
                HuWinMesWait(lbl_1_bss_18.winId);
                MgModeWorkInt[15] = 2;
                goto end;
            }
        }
        if (MgModePlayNum >= 4 && MgModePlayNum <= 7) {
            for (i = 0; i < 4; i++) {
                if (rankOld[i] > rank[i] && rankOld[i] - rank[i] >= 2) {
                    if (MgModeWorkInt[15] == 3) {
                        goto cheer;
                    }
                    value = fn_1_9744(playerNo[i]);
                    HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[value], lbl_1_data_30[0]);
                    HuWinMesSet(lbl_1_bss_18.winId, MESS(24));
                    HuWinMesWait(lbl_1_bss_18.winId);
                    MgModeWorkInt[15] = 3;
                    goto end;
                }
            }
        }
        if (MgModePlayNum >= 8 && MgModePlayNum <= 9) {
            for (i = 0; i < 4; i++) {
                if (rankOld[i] > rank[i] && rankOld[i] - rank[i] >= 2) {
                    if (MgModeWorkInt[15] == 4) {
                        goto cheer;
                    }
                    value = fn_1_9744(playerNo[i]);
                    HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[value], lbl_1_data_30[0]);
                    HuWinMesSet(lbl_1_bss_18.winId, MESS(25));
                    HuWinMesWait(lbl_1_bss_18.winId);
                    MgModeWorkInt[15] = 4;
                    goto end;
                }
            }
        }
        value = MgModeScore[playerNo[0]] - MgModeScore[playerNo[1]];
        if (value >= 1000) {
            if (MgModeWorkInt[15] == 5) {
                goto cheer;
            }
            value = fn_1_9744(playerNo[0]);
            HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[value], lbl_1_data_30[0]);
            HuWinMesSet(lbl_1_bss_18.winId, MESS(11));
            HuWinMesWait(lbl_1_bss_18.winId);
            MgModeWorkInt[15] = 5;
            goto end;
        }
        value = MgModeScore[playerNo[0]] - MgModeScore[playerNo[3]];
        if (value < 100) {
            if (MgModeWorkInt[15] == 6) {
                goto cheer;
            }
            HuWinMesSet(lbl_1_bss_18.winId, MESS(12));
            HuWinMesWait(lbl_1_bss_18.winId);
            MgModeWorkInt[15] = 6;
            goto end;
        }
        value = MgModeScore[playerNo[2]] - MgModeScore[playerNo[3]];
        if (value >= 500) {
            if (MgModeWorkInt[15] == 7) {
                goto cheer;
            }
            value = fn_1_9744(playerNo[3]);
            HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[value], lbl_1_data_30[0]);
            HuWinMesSet(lbl_1_bss_18.winId, MESS(13));
            HuWinMesWait(lbl_1_bss_18.winId);
            MgModeWorkInt[15] = 7;
            goto end;
        }
        value = MgModeScore[playerNo[0]] - MgModeScore[playerNo[3]];
        if (value < 500) {
            if (MgModeWorkInt[15] == 8) {
                goto cheer;
            }
            if (frandmod(2)) {
                HuWinMesSet(lbl_1_bss_18.winId, MESS(14));
            }
            else {
                HuWinMesSet(lbl_1_bss_18.winId, MESS(15));
            }
            HuWinMesWait(lbl_1_bss_18.winId);
            MgModeWorkInt[15] = 8;
            goto end;
        }
        value = MgModeScore[playerNo[0]] - MgModeScore[playerNo[3]];
        if (value >= 1000) {
            if (MgModeWorkInt[15] == 9) {
                goto cheer;
            }
            HuWinMesSet(lbl_1_bss_18.winId, MESS(16));
            HuWinMesWait(lbl_1_bss_18.winId);
            MgModeWorkInt[15] = 9;
            goto end;
        }
        value = num = 0;
        for (i = 0; i < 4; i++) {
            if (rank[i] == 0) {
                value++;
            }
            if (rank[i] == 1) {
                num++;
            }
        }
        if ((value == 1 && num == 1) || value == 2) {
            if (MgModeScore[playerNo[0]] - MgModeScore[playerNo[1]] < 100) {
                if (MgModeWorkInt[15] == 10) {
                    goto cheer;
                }
                value = fn_1_9744(playerNo[0]);
                num = fn_1_9744(playerNo[1]);
                HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[value], lbl_1_data_30[0]);
                HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[num], lbl_1_data_30[1]);
                HuWinMesSet(lbl_1_bss_18.winId, MESS(18));
                HuWinMesWait(lbl_1_bss_18.winId);
                MgModeWorkInt[15] = 10;
                goto end;
            }
        }
        if (MgModePlayNum <= 2) {
            value = MgModeScore[playerNo[0]];
            if (value <= 500) {
                if (MgModeWorkInt[15] == 11) {
                    goto cheer;
                }
                HuWinMesSet(lbl_1_bss_18.winId, MESS(19));
                HuWinMesWait(lbl_1_bss_18.winId);
                MgModeWorkInt[15] = 11;
                goto end;
            }
        }
    cheer:
        value = fn_1_9744(frandmod(4));
        HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[value], lbl_1_data_30[0]);
        value = frandmod(70);
        if (value < 10) {
            HuWinInsertMesSet(lbl_1_bss_18.winId, MESS(38), lbl_1_data_30[1]);
        }
        else if (value < 20) {
            HuWinInsertMesSet(lbl_1_bss_18.winId, MESS(39), lbl_1_data_30[1]);
        }
        else if (value < 30) {
            HuWinInsertMesSet(lbl_1_bss_18.winId, MESS(40), lbl_1_data_30[1]);
        }
        else if (value < 40) {
            HuWinInsertMesSet(lbl_1_bss_18.winId, MESS(41), lbl_1_data_30[1]);
        }
        else if (value < 50) {
            HuWinInsertMesSet(lbl_1_bss_18.winId, MESS(42), lbl_1_data_30[1]);
        }
        else if (value < 60) {
            HuWinInsertMesSet(lbl_1_bss_18.winId, MESS(43), lbl_1_data_30[1]);
        }
        else {
            HuWinInsertMesSet(lbl_1_bss_18.winId, MESS(44), lbl_1_data_30[1]);
        }
        HuWinMesSet(lbl_1_bss_18.winId, MESS(17));
        HuWinMesWait(lbl_1_bss_18.winId);
        MgModeWorkInt[15] = 0;
    end:
        fn_1_22C0();
        fn_1_220C();
        HuWinMesSet(lbl_1_bss_18.winId, MESS(7));
        HuWinMesWait(lbl_1_bss_18.winId);
        HuWinExClose(lbl_1_bss_18.winId);
        result = FALSE;
    }
    HuPrcSleep(10);
    return result;
}

/* Whether a score beats the record: times count down, the rest up */
s16 fn_1_50E4(s16 mgNo, s32 score1, s32 score2)
{
    mgNo--;
    if (mgNo == 2 || mgNo == 7) {
        if (score1 > score2 && score2 > 0) {
            return TRUE;
        }
    }
    else if (score1 < score2) {
        return TRUE;
    }
    return FALSE;
}

/* The final result: the best total and its winners */
void fn_1_5130(void)
{
    s16 i;
    s16 no;
    s16 max;
    s16 num;
    u32 mes[4] = { MESS(29), MESS(30), MESS(31), MESS(32) };
    s16 charNo[4];

    max = MgModeScore[0];
    for (i = 0; i < 4; i++) {
        if (max < MgModeScore[i]) {
            max = MgModeScore[i];
        }
    }
    for (i = 0; i < 4; i++) {
        charNo[i] = -1;
        if (max <= MgModeScore[i]) {
            charNo[i] = GwPlayerConf[i].charNo;
        }
    }
    HuWinExOpen(lbl_1_bss_18.winId);
    fn_1_6E38();
    fn_1_22C0();
    fn_1_220C();
    fn_1_22C0();
    fn_1_220C();
    fn_1_1DD8(lbl_1_bss_18.winId);
    HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_88[0], lbl_1_data_30[4]);
    num = max;
    for (i = 0; i < 5 && num > 0; i++) {
        no = num % 10;
        HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_88[no], lbl_1_data_30[4 - i]);
        num /= 10;
    }
    HuWinMesSet(lbl_1_bss_18.winId, MESS(28));
    HuWinMesWait(lbl_1_bss_18.winId);
    fn_1_22C0();
    fn_1_220C();
    for (i = 0, no = 0; i < 4; i++) {
        if (charNo[i] >= 0) {
            HuWinInsertMesSet(lbl_1_bss_18.winId, lbl_1_data_50[charNo[i]], lbl_1_data_30[no]);
            no++;
        }
    }
    no--;
    HuWinMesSet(lbl_1_bss_18.winId, mes[no]);
    HuWinMesWait(lbl_1_bss_18.winId);
    HuAudSStreamFadeOut(lbl_1_data_C70, 200);
    HuWinExClose(lbl_1_bss_18.winId);
    HuPrcSleep(10);
}

/* Asks whether to go on: TRUE for the first choice */
s16 fn_1_567C(void)
{
    s16 result = 0;
    s16 choice;

    HuWinExOpen(lbl_1_bss_18.winId);
    fn_1_22C0();
    fn_1_220C();
    HuWinAttrSet(lbl_1_bss_18.winId, HUWIN_ATTR_NOCANCEL);
    HuWinMesSet(lbl_1_bss_18.winId, MESS(33));
    HuWinMesWait(lbl_1_bss_18.winId);
    choice = HuWinChoiceGet(lbl_1_bss_18.winId, -1);
    HuWinAttrReset(lbl_1_bss_18.winId, HUWIN_ATTR_NOCANCEL);
    if (choice != 0) {
        result = 0;
    }
    else {
        result = 1;
    }
    HuWinExClose(lbl_1_bss_18.winId);
    HuPrcSleep(10);
    return result;
}

void fn_1_57F4(HUWINID winId, u32 mess, s16 c)
{
    s16 i;

    for (i = 0; i < 42; i++) {
        if (mess == lbl_1_data_B0[i].mess && c == lbl_1_data_B0[i].c && lbl_1_data_B0[i].seId >= 0) {
            HuAudFXPlayPan(lbl_1_data_B0[i].seId, lbl_1_data_2A8);
            fn_1_6E38();
        }
    }
}

void fn_1_58D0(s16 pan)
{
    if (pan < 32) {
        pan = 32;
    }
    if (pan > 96) {
        pan = 96;
    }
    lbl_1_data_2A8 = pan;
}
