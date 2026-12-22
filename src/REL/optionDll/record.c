/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/optionDll/option.h"

#ifndef M_PI
#define M_PI 3.141592653589793
#endif

double sin(double x);
double cos(double x);

/* One line of the minigame records */
typedef struct OptRecordData_s {
    s16 mgNo; /* 0x00 -1 ends the table */
    u8 recordNo; /* 0x02 */
    u8 type; /* 0x03 0: a time in frames, 1: a score */
    u32 mess; /* 0x04 */
} OPT_RECORD_DATA; /* size 0x08 */

/* .bss comes out in reverse definition order */
char lbl_1_bss_A08[OPT_WIN_MAX][30]; /* text of each line */
HUWINID lbl_1_bss_9EC[OPT_WIN_MAX][2]; /* a line's name and value */
char lbl_1_bss_9D8[5][4]; /* the numbers inserted in fn_1_B02C */
u32 lbl_1_bss_848[100];

char lbl_1_data_480[] = "";

/* Play counts of the boards and the characters */
void fn_1_4738(void)
{
    char str[8];
    float t;
    float x;
    float y;
    float scale;
    s16 i;
    s16 j;
    s16 num;
    s16 page;
    s16 div;
    HUWINID playWin;
    HUWINID win;
    s16 digit;
    s16 dir;

    page = 0;
    HuSprGrpPosSet(lbl_1_bss_5D4, 288, 200);
    HuSprAttrReset(lbl_1_bss_5D4, 4, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, 5, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, 5, -205, -110);
    HuSprAttrReset(lbl_1_bss_5D4, 6, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, 6, 205, -110);
    for (i = 0; i < 11; i++) {
        HuSprAttrReset(lbl_1_bss_5D4, i + 8, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_5D4, i + 8, 1, 1);
        if (i == 10 && !GWBankFlagGet(2)) {
            HuSprBankSet(lbl_1_bss_5D4, i + 8, 11);
        }
        else {
            HuSprBankSet(lbl_1_bss_5D4, i + 8, i);
        }
        if (i < 6) {
            x = i * 80 - 200;
            y = -30.0f;
            HuSprPosSet(lbl_1_bss_5D4, i + 8, x, y);
        }
        else {
            x = (i - 6) * 80 - 160;
            y = 70.0f;
            HuSprPosSet(lbl_1_bss_5D4, i + 8, x, y);
        }
        num = lbl_1_bss_8.charPlayNum[page][i];
        for (j = 0, div = 100; j < 3; j++, div /= 10) {
            digit = num / div;
            if (digit > 9) {
                digit = 9;
            }
            HuSprAttrReset(lbl_1_bss_5D4, 19 + i * 3 + j, HUSPR_ATTR_DISPOFF);
            HuSprPosSet(lbl_1_bss_5D4, 19 + i * 3 + j, 8.0f + (x - 24.0f) + j * 16, 45.0f + y);
            HuSprBankSet(lbl_1_bss_5D4, 19 + i * 3 + j, digit);
            num -= div * (num / div);
        }
    }
    win = HuWinCreate(-10000, 53, 400, 40, 0);
    HuWinPriSet(win, 10);
    HuWinBGTPLvlSet(win, 0);
    HuWinAttrSet(win, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(win, 0);
    HuWinMesSet(win, page + 0x430044);
    playWin = HuWinCreate(-10000, 95, 400, 40, 0);
    HuWinPriSet(playWin, 10);
    HuWinBGTPLvlSet(playWin, 0);
    HuWinAttrSet(playWin, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(playWin, 0);
    sprintf(str, "%05d", lbl_1_bss_8.boardPlayNum[page]);
    HuWinInsertMesSet(playWin, (u32)str, 0);
    HuWinMesSet(playWin, 0x4A0016);
    HuAudFXPlay(1205);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        HuWinPosSet(win, 288.0f - 200.0f * t, 200.0f - 147.0f * t);
        HuWinScaleSet(win, t, t);
        HuWinPosSet(playWin, 288.0f - 200.0f * t, 200.0f - 105.0f * t);
        HuWinScaleSet(playWin, t, t);
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_6A0, 0x10015);
    HuWinDispOn(lbl_1_bss_6A0);
    while (1) {
        dir = 0;
        if (HuPadBtnDown[0] & PAD_BUTTON_TRIGGER_L) {
            dir = -1;
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_TRIGGER_R) {
            dir = 1;
        }
        if (dir != 0) {
            page += dir;
            if (page == 5 && !GWBankFlagGet(51)) {
                page += dir;
            }
            if (page < 0) {
                page = 6;
                if (page == 5 && !GWBankFlagGet(51)) {
                    page = 4;
                }
            }
            if (page >= 7) {
                page = 0;
            }
            if (dir < 0) {
                HuSprBankSet(lbl_1_bss_5D4, 5, 1);
            }
            else {
                HuSprBankSet(lbl_1_bss_5D4, 6, 1);
            }
            HuAudFXPlay(1207);
            HuPrcSleep(3);
            if (page < 6) {
                for (i = 19; i < 69; i++) {
                    HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
                }
                for (i = 0; i < 11; i++) {
                    if (i < 6) {
                        x = i * 80 - 200;
                        y = -30.0f;
                    }
                    else {
                        x = (i - 6) * 80 - 160;
                        y = 70.0f;
                    }
                    num = lbl_1_bss_8.charPlayNum[page][i];
                    for (j = 0, div = 100; j < 3; j++, div /= 10) {
                        digit = num / div;
                        if (digit > 9) {
                            digit = 9;
                        }
                        HuSprAttrReset(lbl_1_bss_5D4, 19 + i * 3 + j, HUSPR_ATTR_DISPOFF);
                        HuSprPosSet(lbl_1_bss_5D4, 19 + i * 3 + j, 8.0f + (x - 24.0f) + j * 16, 45.0f + y);
                        HuSprBankSet(lbl_1_bss_5D4, 19 + i * 3 + j, digit);
                        num -= div * (num / div);
                    }
                }
                HuWinMesSet(win, page + 0x430044);
                sprintf(str, "%05d", lbl_1_bss_8.boardPlayNum[page]);
            }
            else {
                for (i = 0; i < 11; i++) {
                    if (i < 6) {
                        x = i * 80 - 200;
                        y = -30.0f;
                    }
                    else {
                        x = (i - 6) * 80 - 160;
                        y = 70.0f;
                    }
                    for (j = num = 0; j < 6; j++) {
                        num += lbl_1_bss_8.charPlayNum[j][i];
                    }
                    for (j = 0, div = 1000; j < 4; j++, div /= 10) {
                        digit = num / div;
                        if (digit > 9) {
                            digit = 9;
                        }
                        HuSprAttrReset(lbl_1_bss_5D4, 19 + i * 4 + j, HUSPR_ATTR_DISPOFF);
                        HuSprPosSet(lbl_1_bss_5D4, 19 + i * 4 + j, 8.0f + (x - 32.0f) + j * 16, 45.0f + y);
                        HuSprBankSet(lbl_1_bss_5D4, 19 + i * 4 + j, digit);
                        num -= div * (num / div);
                    }
                }
                HuWinMesSet(win, 0x430033);
                for (j = num = 0; j < 6; j++) {
                    num += lbl_1_bss_8.boardPlayNum[j];
                }
                sprintf(str, "%05d", num);
            }
            HuWinInsertMesSet(playWin, (u32)str, 0);
            HuWinMesSet(playWin, 0x4A0016);
            HuPrcSleep(3);
            HuSprBankSet(lbl_1_bss_5D4, 5, 0);
            HuSprBankSet(lbl_1_bss_5D4, 6, 0);
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(3);
            break;
        }
        HuPrcVSleep();
    }
    HuWinDispOff(lbl_1_bss_6A0);
    HuAudFXPlay(1206);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        scale = 1.0 - t;
        HuSprGrpScaleSet(lbl_1_bss_5D4, scale, scale);
        HuWinPosSet(win, 288.0f - 200.0f * scale, 200.0f - 147.0f * scale);
        HuWinScaleSet(win, scale, scale);
        HuWinPosSet(playWin, 288.0f - 200.0f * scale, 200.0f - 105.0f * scale);
        HuWinScaleSet(playWin, scale, scale);
        HuPrcVSleep();
    }
    HuWinKill(win);
    HuWinKill(playWin);
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1, 1);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288, 240);
}

/* The Miracle Book entries bought so far */
void fn_1_5620(void)
{
    float t;
    float scale;
    float downScale;
    float upScale;
    s16 i;
    s16 j;
    s16 no;
    s16 top;
    HUWINID win;
    s16 dir;
    s16 repeat;
    s16 max;
    s16 time;

    top = 0;
    repeat = 0;
    max = OPT_PRIZE_MAX;
    HuSprGrpPosSet(lbl_1_bss_5D4, 288, 200);
    HuSprAttrReset(lbl_1_bss_5D4, 4, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, 2, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, 2, 5);
    HuSprPosSet(lbl_1_bss_5D4, 2, 0, -90);
    HuSprAttrReset(lbl_1_bss_5D4, 3, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, 3, 7);
    HuSprPosSet(lbl_1_bss_5D4, 3, 0, 130);
    win = HuWinCreate(-10000, 53, 400, 40, 0);
    HuWinPriSet(win, 10);
    HuWinBGTPLvlSet(win, 0);
    HuWinAttrSet(win, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(win, 0);
    HuWinMesSet(win, 0x43002D);
    for (i = 0; i < OPT_WIN_MAX; i++) {
        lbl_1_bss_9EC[i][0] = HuWinCreate(80, i * 27 + 120, 400, 40, 0);
        lbl_1_bss_9EC[i][1] = HuWinCreate(425, i * 27 + 120, 177, 40, 0);
        HuWinMesSet(lbl_1_bss_9EC[i][0], i + 0x50000);
        HuWinMesSet(lbl_1_bss_9EC[i][1], 0x4A0017);
        for (j = 0; j < 2; j++) {
            HuWinPriSet(lbl_1_bss_9EC[i][j], 10);
            HuWinBGTPLvlSet(lbl_1_bss_9EC[i][j], 0);
            HuWinMesSpeedSet(lbl_1_bss_9EC[i][j], 0);
        }
    }
    fn_1_6590(0);
    if (max > OPT_WIN_MAX) {
        HuSprAttrReset(lbl_1_bss_5D4, 3, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_5D4, 3, 1, 1);
    }
    HuSprScaleSet(lbl_1_bss_5D4, 2, 0, 0);
    HuAudFXPlay(1205);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        HuWinPosSet(win, 288.0f - 200.0f * t, 200.0f - 147.0f * t);
        HuWinScaleSet(win, t, t);
        for (j = 0; j < OPT_WIN_MAX; j++) {
            HuWinPosSet(lbl_1_bss_9EC[j][0], 288.0f - 228.0f * t, 200.0f - t * (200.0f - (j * 27 + 120)));
            HuWinScaleSet(lbl_1_bss_9EC[j][0], t, t);
            HuWinPosSet(lbl_1_bss_9EC[j][1], 288.0f - -137.0f * t, 200.0f - t * (200.0f - (j * 27 + 120)));
            HuWinScaleSet(lbl_1_bss_9EC[j][1], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_6A0, 0x10012);
    HuWinDispOn(lbl_1_bss_6A0);
    no = 0;
    fn_1_C3FC(no);
    HuSprScaleSet(lbl_1_bss_5D4, 7, 17, 1);
    fn_1_6504(no + top);
    fn_1_19B8(1);
    while (1) {
        dir = 0;
        if ((HuPadDStkRep[0] & PAD_BUTTON_UP) && top + no > 0) {
            dir = -1;
        }
        if ((HuPadDStkRep[0] & PAD_BUTTON_DOWN) && top + no < max - 1) {
            dir = 1;
        }
        if (!(HuPadDStk[0] & (PAD_BUTTON_UP | PAD_BUTTON_DOWN))) {
            repeat = 0;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            no += dir;
            if (no < 0 || no >= OPT_WIN_MAX) {
                if (no < 0) {
                    no = 0;
                }
                else {
                    no = OPT_WIN_MAX - 1;
                }
                top += dir;
                repeat++;
                if (repeat < 5) {
                    time = 10;
                }
                else {
                    time = 4;
                    repeat = 8;
                }
                upScale = fn_1_F684(lbl_1_bss_5D4, 2);
                downScale = fn_1_F684(lbl_1_bss_5D4, 3);
                for (i = 1; i <= time; i++) {
                    t = (float)i / time;
                    if (dir < 0) {
                        if (top != 0) {
                            scale = 1.0 + 0.3f * HuSin(180.0f * t);
                        }
                        else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, 2, scale, scale);
                        if (top < max - OPT_WIN_MAX && downScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, 3, scale, scale);
                        }
                    }
                    else {
                        if (top < max - OPT_WIN_MAX) {
                            scale = 1.0 + 0.3f * HuSin(180.0f * t);
                        }
                        else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, 3, scale, scale);
                        if (top != 0 && upScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, 2, scale, scale);
                        }
                    }
                    if (i == time / 2) {
                        fn_1_6590(top);
                    }
                    HuPrcVSleep();
                }
            }
            else {
                fn_1_C3FC(no);
            }
            fn_1_6504(no + top);
            fn_1_19B8(1);
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(3);
            break;
        }
        HuPrcVSleep();
    }
    HuSprAttrSet(lbl_1_bss_5D4, 7, HUSPR_ATTR_DISPOFF);
    HuWinDispOff(lbl_1_bss_6A0);
    HuAudFXPlay(1206);
    for (i = 1; i <= 10; i++) {
        t = 1.0f - i / 10.0f;
        HuWinPosSet(win, 288.0f - 200.0f * t, 200.0f - 147.0f * t);
        HuWinScaleSet(win, t, t);
        for (j = 0; j < OPT_WIN_MAX; j++) {
            HuWinPosSet(lbl_1_bss_9EC[j][0], 288.0f - 208.0f * t, 200.0f - t * (200.0f - (j * 27 + 120)));
            HuWinScaleSet(lbl_1_bss_9EC[j][0], t, t);
            HuWinPosSet(lbl_1_bss_9EC[j][1], 288.0f - -22.0f * t, 200.0f - t * (200.0f - (j * 27 + 120)));
            HuWinScaleSet(lbl_1_bss_9EC[j][1], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinKill(win);
    for (i = 0; i < OPT_WIN_MAX; i++) {
        for (j = 0; j < 2; j++) {
            HuWinKill(lbl_1_bss_9EC[i][j]);
        }
    }
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1, 1);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288, 240);
}

/* Describes a Miracle Book entry */
void fn_1_6504(s16 no)
{
    if (!lbl_1_bss_8.prizeF[no]) {
        HuWinMesSet(lbl_1_bss_6A2, 0x190065);
    }
    else {
        HuWinMesSet(lbl_1_bss_6A2, lbl_1_bss_8.prizeMess[no]);
    }
}

/* Writes the seven lines of the Miracle Book list from entry top */
void fn_1_6590(s16 top)
{
    s16 i;

    for (i = 0; i < OPT_WIN_MAX; i++) {
        if (!lbl_1_bss_8.prizeF[top + i]) {
            HuWinMesSet(lbl_1_bss_9EC[i][0], 0x190032);
            lbl_1_bss_A08[i][0] = 0x0E;
            lbl_1_bss_A08[i][1] = 0x13;
            lbl_1_bss_A08[i][2] = 0x10;
            lbl_1_bss_A08[i][3] = 0xC3;
            lbl_1_bss_A08[i][4] = 0xC3;
            lbl_1_bss_A08[i][5] = 0xC3;
            lbl_1_bss_A08[i][6] = 0;
            HuWinMesSet(lbl_1_bss_9EC[i][1], (u32)lbl_1_bss_A08[i]);
        }
        else {
            HuWinMesSet(lbl_1_bss_9EC[i][0], lbl_1_bss_8.prizeName[top + i]);
            lbl_1_bss_A08[i][0] = 0x0E;
            lbl_1_bss_A08[i][1] = 0x13;
            lbl_1_bss_A08[i][2] = 0x10;
            sprintf(&lbl_1_bss_A08[i][3], "%d", lbl_1_bss_8.prizeNum[top + i]);
            if (lbl_1_bss_A08[i][2] == '0') {
                lbl_1_bss_A08[i][2] = ' ';
                if (lbl_1_bss_A08[i][3] == '0') {
                    lbl_1_bss_A08[i][3] = ' ';
                }
            }
            HuWinMesSet(lbl_1_bss_9EC[i][1], (u32)lbl_1_bss_A08[i]);
        }
    }
}

OPT_RECORD_DATA lbl_1_data_48C[] = {
    { 606, 0, 0, 0x4A0017 },
    { 608, 1, 1, 0x4A0019 },
    { 618, 2, 0, 0x4A0017 },
    { 638, 3, 0, 0x4A0017 },
    { 648, 4, 0, 0x4A0017 },
    { 650, 5, 0, 0x4A0017 },
    { 652, 6, 0, 0x4A0017 },
    { 678, 7, 1, 0x4A0018 },
    { -1, 0, 0, 0x000000 },
};

/* The minigame records */
void fn_1_6898(void)
{
    float t;
    float scale;
    float downScale;
    float upScale;
    s16 i;
    s16 j;
    s16 no;
    HUWINID win;
    s16 top;
    s16 max;
    s16 dir;

    top = 0;
    for (max = 0; lbl_1_data_48C[max].mgNo != -1; max++) {
    }
    HuSprGrpPosSet(lbl_1_bss_5D4, 288, 200);
    HuSprAttrReset(lbl_1_bss_5D4, 4, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, 2, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, 2, 5);
    HuSprPosSet(lbl_1_bss_5D4, 2, 0, -90);
    HuSprAttrReset(lbl_1_bss_5D4, 3, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, 3, 7);
    HuSprPosSet(lbl_1_bss_5D4, 3, 0, 130);
    win = HuWinCreate(-10000, 53, 400, 40, 0);
    HuWinPriSet(win, 10);
    HuWinBGTPLvlSet(win, 0);
    HuWinAttrSet(win, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(win, 0);
    HuWinMesSet(win, 0x43002B);
    for (i = 0; i < OPT_WIN_MAX; i++) {
        lbl_1_bss_9EC[i][0] = HuWinCreate(75, i * 27 + 120, 400, 40, 0);
        lbl_1_bss_9EC[i][1] = HuWinCreate(305, i * 27 + 120, 177, 40, 0);
        HuWinMesSet(lbl_1_bss_9EC[i][0], i + 0x50000);
        HuWinAttrSet(lbl_1_bss_9EC[i][1], 0x1000);
        HuWinMesSet(lbl_1_bss_9EC[i][1], 0x4A0017);
        for (j = 0; j < 2; j++) {
            HuWinPriSet(lbl_1_bss_9EC[i][j], 10);
            HuWinBGTPLvlSet(lbl_1_bss_9EC[i][j], 0);
            HuWinMesSpeedSet(lbl_1_bss_9EC[i][j], 0);
        }
    }
    fn_1_7728(0);
    if (max > OPT_WIN_MAX) {
        HuSprAttrReset(lbl_1_bss_5D4, 3, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_5D4, 3, 1, 1);
    }
    HuSprScaleSet(lbl_1_bss_5D4, 2, 0, 0);
    HuAudFXPlay(1205);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        HuWinPosSet(win, 288.0f - 200.0f * t, 200.0f - 147.0f * t);
        HuWinScaleSet(win, t, t);
        for (j = 0; j < OPT_WIN_MAX; j++) {
            HuWinPosSet(lbl_1_bss_9EC[j][0], 288.0f - 216.0f * t, 200.0f - t * (200.0f - (j * 27 + 120)));
            HuWinScaleSet(lbl_1_bss_9EC[j][0], t, t);
            HuWinPosSet(lbl_1_bss_9EC[j][1], 288.0f - -17.0f * t, 200.0f - t * (200.0f - (j * 27 + 120)));
            HuWinScaleSet(lbl_1_bss_9EC[j][1], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_6A0, 0x10012);
    HuWinDispOn(lbl_1_bss_6A0);
    no = 0;
    fn_1_C3FC(no);
    HuSprScaleSet(lbl_1_bss_5D4, 7, 16.2f, 1);
    while (1) {
        dir = 0;
        if ((HuPadDStkRep[0] & PAD_BUTTON_UP) && top + no > 0) {
            dir = -1;
        }
        if ((HuPadDStkRep[0] & PAD_BUTTON_DOWN) && top + no < max - 1) {
            dir = 1;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            no += dir;
            if (no < 0 || no >= OPT_WIN_MAX) {
                if (no < 0) {
                    no = 0;
                }
                else {
                    no = OPT_WIN_MAX - 1;
                }
                top += dir;
                upScale = fn_1_F684(lbl_1_bss_5D4, 2);
                downScale = fn_1_F684(lbl_1_bss_5D4, 3);
                for (i = 1; i <= 10; i++) {
                    t = i / 10.0f;
                    if (dir < 0) {
                        if (top != 0) {
                            scale = 1.0 + 0.3f * HuSin(180.0f * t);
                        }
                        else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, 2, scale, scale);
                        if (top < max - OPT_WIN_MAX && downScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, 3, scale, scale);
                        }
                    }
                    else {
                        if (top < max - OPT_WIN_MAX) {
                            scale = 1.0 + 0.3f * HuSin(180.0f * t);
                        }
                        else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, 3, scale, scale);
                        if (top != 0 && upScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, 2, scale, scale);
                        }
                    }
                    if (i == 5) {
                        fn_1_7728(top);
                    }
                    HuPrcVSleep();
                }
            }
            else {
                fn_1_C3FC(no);
            }
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(3);
            break;
        }
        HuPrcVSleep();
    }
    HuSprAttrSet(lbl_1_bss_5D4, 7, HUSPR_ATTR_DISPOFF);
    HuWinDispOff(lbl_1_bss_6A0);
    HuAudFXPlay(1206);
    for (i = 1; i <= 10; i++) {
        t = 1.0f - i / 10.0f;
        HuWinPosSet(win, 288.0f - 200.0f * t, 200.0f - 147.0f * t);
        HuWinScaleSet(win, t, t);
        for (j = 0; j < OPT_WIN_MAX; j++) {
            HuWinPosSet(lbl_1_bss_9EC[j][0], 288.0f - 216.0f * t, 200.0f - t * (200.0f - (j * 27 + 120)));
            HuWinScaleSet(lbl_1_bss_9EC[j][0], t, t);
            HuWinPosSet(lbl_1_bss_9EC[j][1], 288.0f - -17.0f * t, 200.0f - t * (200.0f - (j * 27 + 120)));
            HuWinScaleSet(lbl_1_bss_9EC[j][1], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinKill(win);
    for (i = 0; i < OPT_WIN_MAX; i++) {
        for (j = 0; j < 2; j++) {
            HuWinKill(lbl_1_bss_9EC[i][j]);
        }
    }
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1, 1);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288, 240);
}

/* Writes the seven lines of the minigame records from entry top */
void fn_1_7728(s16 top)
{
    s16 i;
    OPT_RECORD_DATA *recordP;
    u32 record;
    s16 time;

    recordP = &lbl_1_data_48C[top];
    for (i = 0; i < OPT_WIN_MAX; i++, recordP++) {
        if (!lbl_1_bss_8.mgUnlock[recordP->mgNo - 601]) {
            HuWinMesSet(lbl_1_bss_9EC[i][0], 0x43001F);
            HuWinMesSet(lbl_1_bss_9EC[i][1], 0x43004A);
        }
        else {
            HuWinMesSet(lbl_1_bss_9EC[i][0], MgDataTbl[recordP->mgNo - 601].nameMes);
            record = GWRecordGet(recordP->recordNo);
            switch (recordP->type) {
                case 0:
                    time = record / 3600;
                    sprintf(lbl_1_bss_A08[i], "%2d", time);
                    record -= time * 3600;
                    HuWinInsertMesSet(lbl_1_bss_9EC[i][1], (u32)lbl_1_bss_A08[i], 0);
                    time = record / 60;
                    sprintf(&lbl_1_bss_A08[i][10], "%02d", time);
                    record -= time * 60;
                    HuWinInsertMesSet(lbl_1_bss_9EC[i][1], (u32)&lbl_1_bss_A08[i][10], 1);
                    record = (100.0f / 60.0f) * record;
                    sprintf(&lbl_1_bss_A08[i][20], "%02d", record);
                    HuWinInsertMesSet(lbl_1_bss_9EC[i][1], (u32)&lbl_1_bss_A08[i][20], 2);
                    break;
                case 1:
                    sprintf(lbl_1_bss_A08[i], "%8d", record);
                    HuWinInsertMesSet(lbl_1_bss_9EC[i][1], (u32)lbl_1_bss_A08[i], 0);
                    break;
            }
            HuWinMesSet(lbl_1_bss_9EC[i][1], recordP->mess);
        }
    }
}

/* The Decathlon ranking */
void fn_1_7A74(void)
{
    HuVecF pos2D;
    HuVecF pos;
    float t;
    float rotY;
    float x;
    float y;
    float speed;
    s16 j;
    s16 i;
    s16 no;
    HUWINID win;
    s16 dirX;
    s16 dirY;
    OPT_DECA *decaP;

    HuSprGrpPosSet(lbl_1_bss_5D4, 288, 200);
    HuSprAttrReset(lbl_1_bss_5D4, 4, HUSPR_ATTR_DISPOFF);
    fn_1_879C();
    win = HuWinCreate(-10000, 53, 400, 40, 0);
    HuWinPriSet(win, 10);
    HuWinBGTPLvlSet(win, 0);
    HuWinAttrSet(win, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(win, 0);
    HuWinMesSet(win, 0x43002C);
    HuAudFXPlay(1205);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        HuWinPosSet(win, 288.0f - 200.0f * t, 200.0f - 147.0f * t);
        HuWinScaleSet(win, t, t);
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        for (j = 0; j < 10; j++) {
            if (j < 5) {
                x = j * 90 - 180;
                y = -40.0f;
            }
            else {
                x = (j - 5) * 90 - 180;
                y = 80.0f;
            }
            pos2D.x = 288.0f + x * t;
            pos2D.y = 240.0f + y * t - 40.0f;
            pos2D.z = 1200.0f;
            Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos);
            Hu3DModelPosSetV(lbl_1_bss_66E[j + 14], &pos);
            Hu3DModelScaleSet(lbl_1_bss_66E[j + 14], t, t, 0.5 * t);
        }
        fn_1_85E4(0, t);
        HuPrcVSleep();
    }
    no = 0;
    HuSprScaleSet(lbl_1_bss_5D4, no + 8, 1.2f, 1.2f);
    HuWinMesSet(lbl_1_bss_6A0, 0x10002);
    HuWinDispOn(lbl_1_bss_6A0);
    HuWinMesSet(lbl_1_bss_6A2, 0x430030);
    rotY = speed = 0.0f;
    while (1) {
        dirX = dirY = 0;
        if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            dirX = 1;
        }
        else if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            dirX = -1;
        }
        else if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
            dirY = -5;
        }
        else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
            dirY = 5;
        }
        if (no + dirX + dirY < 0 || no + dirX + dirY >= 10) {
            dirX = dirY = 0;
        }
        if (dirX != 0 || dirY != 0) {
            HuAudFXPlay(0);
            rotY = 0.0f;
            Hu3DModelRotSet(lbl_1_bss_66E[no + 14], 0, 0, 0);
            HuSprScaleSet(lbl_1_bss_5D4, no + 8, 1, 1);
            no += dirX + dirY;
            HuSprScaleSet(lbl_1_bss_5D4, no + 8, 1.2f, 1.2f);
            fn_1_85E4(no, 1);
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_A) {
            decaP = &lbl_1_bss_8.deca[no];
            if (decaP->charNo != -1) {
                HuAudFXPlay(1);
                rotY = 0.0f;
                Hu3DModelRotSet(lbl_1_bss_66E[no + 14], 0, 0, 0);
                for (i = 0; i < 10; i++) {
                    HuSprAttrSet(lbl_1_bss_5D4, i + 8, HUSPR_ATTR_DISPOFF);
                    HuSprAttrSet(lbl_1_bss_5D4, i + 69, HUSPR_ATTR_DISPOFF);
                    for (j = 0; j < 5; j++) {
                        HuSprAttrSet(lbl_1_bss_5D4, 19 + i * 5 + j, HUSPR_ATTR_DISPOFF);
                    }
                }
                for (j = 0; j < 10; j++) {
                    Hu3DModelScaleSet(lbl_1_bss_66E[j + 14], 0, 0, 0);
                }
                Hu3DModelScaleSet(lbl_1_bss_66E[24], 0, 0, 0);
                fn_1_8CA4(no);
                fn_1_879C();
                fn_1_85E4(no, 1);
                HuPrcVSleep();
                HuWinMesSet(lbl_1_bss_6A0, 0x10002);
                HuWinMesSet(lbl_1_bss_6A2, 0x430030);
                HuWinDispOn(lbl_1_bss_6A0);
            }
            else {
                HuAudFXPlay(4);
            }
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(3);
            break;
        }
        rotY += speed;
        if (rotY > 360.0f) {
            rotY -= 360.0f;
        }
        speed += 0.05f;
        if (speed > 3.0f) {
            speed = 3.0f;
        }
        Hu3DModelRotSet(lbl_1_bss_66E[no + 14], 0, rotY, 0);
        HuPrcVSleep();
    }
    HuWinDispOff(lbl_1_bss_6A0);
    HuAudFXPlay(1206);
    for (i = 1; i <= 10; i++) {
        t = 1.0f - i / 10.0f;
        HuWinPosSet(win, 288.0f - 200.0f * t, 200.0f - 147.0f * t);
        HuWinScaleSet(win, t, t);
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        for (j = 0; j < 10; j++) {
            if (j < 5) {
                x = j * 90 - 180;
                y = -40.0f;
            }
            else {
                x = (j - 5) * 90 - 180;
                y = 80.0f;
            }
            pos2D.x = 288.0f + x * t;
            pos2D.y = 240.0f + y * t - 40.0f;
            pos2D.z = 1200.0f;
            Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos);
            Hu3DModelPosSetV(lbl_1_bss_66E[j + 14], &pos);
            Hu3DModelScaleSet(lbl_1_bss_66E[j + 14], t, t, 0.5 * t);
        }
        fn_1_85E4(no, t);
        HuPrcVSleep();
    }
    HuWinKill(win);
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1, 1);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288, 240);
}

s16 lbl_1_data_4E2[6] = { 0, 1, 2, 3, 6, -1 };

u32 lbl_1_data_4F0[7] = {
    OPT_MESS(52), OPT_MESS(53), OPT_MESS(54), OPT_MESS(55), OPT_MESS(56), OPT_MESS(57), OPT_MESS(58),
};

/* Places the enlarged ranking panel, t from 0 to 1 */
void fn_1_85E4(s16 no, float t)
{
    HuVecF pos;
    HuVecF pos3D;
    float scale;

    if (no < 5) {
        pos.x = (no * 90) - 180;
        pos.y = -40.0f;
    } else {
        pos.x = ((no - 5) * 90) - 180;
        pos.y = 80.0f;
    }
    pos.x = 288.0f + (pos.x * t) - (40.0f * t);
    pos.y = 240.0f + (pos.y * t) - 40.0f - (40.0f * t);
    pos.z = 1100.0f;
    Hu3D2Dto3D(&pos, HU3D_CAM1, &pos3D);
    Hu3DModelPosSetV(lbl_1_bss_66E[24], &pos3D);
    scale = 0.3f * t;
    Hu3DModelScaleSet(lbl_1_bss_66E[24], scale, scale, scale);
}

/* Lays out the ten entries of the Decathlon ranking */
void fn_1_879C(void)
{
    HuVecF pos;
    HuVecF pos3D;
    s16 i;
    OPT_DECA *deca;
    s16 j;
    s16 div;
    s16 value;
    s16 digit;
    s16 rank;
    s16 prevScore;
    float x;
    float y;

    deca = &lbl_1_bss_8.deca[0];
    prevScore = -1;
    for (i = rank = 0; i < 10; i++, deca++) {
        if (i < 5) {
            x = (i * 90) - 180;
            y = -40.0f;
        } else {
            x = ((i - 5) * 90) - 180;
            y = 80.0f;
        }
        pos.x = 288.0f + x;
        pos.y = 240.0f + y - 40.0f;
        pos.z = 1200.0f;
        Hu3D2Dto3D(&pos, HU3D_CAM1, &pos3D);
        Hu3DModelPosSetV(lbl_1_bss_66E[i + 14], &pos3D);
        Hu3DModelScaleSet(lbl_1_bss_66E[i + 14], 1.0f, 1.0f, 1.0f);
        Hu3DModelRotSet(lbl_1_bss_66E[i + 14], 0.0f, 0.0f, 0.0f);
        if (deca->charNo != -1) {
            fn_1_F410(lbl_1_bss_66E[i + 14], deca->charNo + 25, 0, deca->charNo + 25, 2);
        } else {
            fn_1_F410(lbl_1_bss_66E[i + 14], 36, 0, 36, 0);
        }
        if (prevScore != deca->finalScore || deca->charNo == -1) {
            rank = i;
        }
        prevScore = deca->finalScore;
        HuSprAttrReset(lbl_1_bss_5D4, i + OPT_SPR_RANK, HUSPR_ATTR_DISPOFF);
        HuSprPosSet(lbl_1_bss_5D4, i + OPT_SPR_RANK, x, y - 43.0f);
        HuSprScaleSet(lbl_1_bss_5D4, i + OPT_SPR_RANK, 1.0f, 1.0f);
        HuSprBankSet(lbl_1_bss_5D4, i + OPT_SPR_RANK, rank);
        value = deca->finalScore;
        for (j = 0, div = 10000; j < 5; j++, div /= 10) {
            HuSprAttrReset(lbl_1_bss_5D4, (i * 5) + OPT_SPR_DIGIT + j, HUSPR_ATTR_DISPOFF);
            HuSprPosSet(lbl_1_bss_5D4, (i * 5) + OPT_SPR_DIGIT + j, x - 40.0f + 8.0f + (j * 16), y + 43.0f);
            digit = value / div;
            if (digit > 9) {
                digit = 9;
            }
            HuSprBankSet(lbl_1_bss_5D4, (i * 5) + OPT_SPR_DIGIT + j, digit);
            value -= div * (value / div);
        }
    }
    pos.x = 78.0f;
    pos.y = 130.0f;
    pos.z = 1100.0f;
    Hu3D2Dto3D(&pos, HU3D_CAM1, &pos3D);
    Hu3DModelPosSetV(lbl_1_bss_66E[24], &pos3D);
    Hu3DModelScaleSet(lbl_1_bss_66E[24], 0.3f, 0.3f, 0.3f);
}

/* One entry of the Decathlon ranking: its ten events */
void fn_1_8CA4(s16 no)
{
    s16 i;
    s16 j;
    s16 div;
    s16 value;
    s16 digit;
    OPT_DECA *deca;
    s16 charNo;
    s16 rank;
    s16 prevScore;
    float x;
    float y;

    for (i = 0; i < 50; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i + OPT_SPR_DIGIT, HUSPR_ATTR_DISPOFF);
    }
    deca = &lbl_1_bss_8.deca[no];
    charNo = deca->charNo;
    HuSprAttrReset(lbl_1_bss_5D4, charNo + OPT_SPR_CHAR, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, charNo + OPT_SPR_CHAR, -45.0f, -88.0f);
    HuSprScaleSet(lbl_1_bss_5D4, charNo + OPT_SPR_CHAR, 1.0f, 1.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_RANK, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_RANK, -110.0f, -88.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_RANK, 1.5f, 1.5f);
    /* prevScore is read uninitialised on the first pass */
    for (j = rank = 0; j <= no; j++) {
        if (prevScore != lbl_1_bss_8.deca[j].finalScore || lbl_1_bss_8.deca[j].charNo == -1) {
            rank = j;
        }
        prevScore = lbl_1_bss_8.deca[j].finalScore;
    }
    HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_RANK, rank);
    value = deca->finalScore;
    for (i = 0, div = 10000; i < 5; i++, div /= 10) {
        HuSprAttrReset(lbl_1_bss_5D4, i + OPT_SPR_TOTAL, HUSPR_ATTR_DISPOFF);
        HuSprPosSet(lbl_1_bss_5D4, i + OPT_SPR_TOTAL, (i * 26) - 2, -88.0f);
        digit = value / div;
        if (digit > 9) {
            digit = 9;
        }
        HuSprBankSet(lbl_1_bss_5D4, i + OPT_SPR_TOTAL, digit);
        value -= div * (value / div);
    }
    for (j = 0; j < 10; j++) {
        if (j < 5) {
            x = (j * 90) - 180;
            y = -25.0f;
        } else {
            x = ((j - 5) * 90) - 180;
            y = 85.0f;
        }
        HuSprAttrReset(lbl_1_bss_5D4, j + OPT_SPR_EVENT, HUSPR_ATTR_DISPOFF);
        HuSprPosSet(lbl_1_bss_5D4, j + OPT_SPR_EVENT, x, y);
        HuSprBankSet(lbl_1_bss_5D4, j + OPT_SPR_EVENT, j);
        value = deca->mgScore[j];
        for (i = 0, div = 1000; i < 4; i++, div /= 10) {
            HuSprAttrReset(lbl_1_bss_5D4, (j * 4) + OPT_SPR_DIGIT + i, HUSPR_ATTR_DISPOFF);
            HuSprPosSet(lbl_1_bss_5D4, (j * 4) + OPT_SPR_DIGIT + i, x - 32.0f + 8.0f + (i * 16), y + 52.0f);
            digit = value / div;
            if (digit > 9) {
                digit = 9;
            }
            HuSprBankSet(lbl_1_bss_5D4, (j * 4) + OPT_SPR_DIGIT + i, digit);
            value -= div * (value / div);
        }
    }
    HuWinMesSet(lbl_1_bss_6A0, OPT_GUIDE_MESS(20));
    HuWinDispOn(lbl_1_bss_6A0);
    HuWinMesSet(lbl_1_bss_6A2, OPT_MESS(48));
    HuPrcVSleep();
    while (!(HuPadBtnDown[0] & PAD_BUTTON_B)) {
        HuPrcVSleep();
    }
    HuAudFXPlay(3);
    HuWinDispOff(lbl_1_bss_6A0);
    HuSprAttrSet(lbl_1_bss_5D4, charNo + OPT_SPR_CHAR, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 5; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i + OPT_SPR_TOTAL, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 10; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i + OPT_SPR_EVENT, HUSPR_ATTR_DISPOFF);
    }
}

/* A scrolling list of messages; nothing calls it */
void fn_1_930C(u32 *mess, s16 num, u32 titleMess)
{
    int itemWin[7];
    s16 i;
    s16 j;
    s16 sel;
    HUWINID titleWin;
    s16 top;
    s16 dir;
    float t;
    float scale;
    float upScale;
    float downScale;

    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 200.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_BOARD, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_UP, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_UP, 5);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_UP, 0.0f, -90.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, 1.0f, 1.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_DOWN, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 7);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 0.0f, 130.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 1.0f, 1.0f);
    titleWin = HuWinCreate(-10000.0f, 53.0f, 400, 40, 0);
    HuWinPriSet(titleWin, 10);
    HuWinBGTPLvlSet(titleWin, 0.0f);
    HuWinAttrSet(titleWin, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(titleWin, 0);
    HuWinMesSet(titleWin, titleMess);
    for (i = 0; i < 7; i++) {
        itemWin[i] = HuWinCreate(-10000.0f, (i * 27) + 120, 400, 40, 0);
        HuWinAttrSet(itemWin[i], HUWIN_ATTR_ALIGN_CENTER);
        HuWinMesSet(itemWin[i], mess[i]);
        HuWinPriSet(itemWin[i], 10);
        HuWinBGTPLvlSet(itemWin[i], 0.0f);
        HuWinMesSpeedSet(itemWin[i], 0);
    }
    top = 0;
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, 0.0f, 0.0f);
    if (num <= 7) {
        HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 0.0f, 0.0f);
    }
    HuAudFXPlay(1205);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        for (j = 0; j < 7; j++) {
            HuWinPosSet(itemWin[j], 288.0f - (200.0f * t), 200.0f - (t * (200.0f - ((j * 27) + 120))));
            HuWinScaleSet(itemWin[j], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_6A0, OPT_GUIDE_MESS(18));
    HuWinDispOn(lbl_1_bss_6A0);
    sel = 0;
    fn_1_C3FC(sel);
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_CURSOR, 11.0f, 1.0f);
    while (TRUE) {
        dir = 0;
        if ((HuPadDStkRep[0] & PAD_BUTTON_UP) && top + sel > 0) {
            dir = -1;
        }
        if ((HuPadDStkRep[0] & PAD_BUTTON_DOWN) && top + sel < num - 1) {
            dir = 1;
        }
        if (dir != 0) {
            sel += dir;
            if (sel < 0 || sel >= 7) {
                if (sel < 0) {
                    sel = 0;
                } else {
                    sel = 6;
                }
                top += dir;
                upScale = fn_1_F684(lbl_1_bss_5D4, OPT_SPR_UP);
                downScale = fn_1_F684(lbl_1_bss_5D4, OPT_SPR_DOWN);
                for (i = 1; i <= 10; i++) {
                    t = i / 10.0f;
                    if (dir < 0) {
                        if (top != 0) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * t));
                        } else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, scale, scale);
                        if (top < num - 7 && downScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, scale, scale);
                        }
                    } else {
                        if (top < num - 7) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * t));
                        } else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, scale, scale);
                        if (top != 0 && upScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, scale, scale);
                        }
                    }
                    if (i == 5) {
                        for (j = 0; j < 7; j++) {
                            HuWinMesSet(itemWin[j], mess[top + j]);
                        }
                    }
                    HuPrcVSleep();
                }
            } else {
                fn_1_C3FC(sel);
            }
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(3);
            break;
        }
        HuPrcVSleep();
    }
    HuSprAttrSet(lbl_1_bss_5D4, OPT_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    HuWinDispOff(lbl_1_bss_6A0);
    HuAudFXPlay(1206);
    for (i = 1; i <= 10; i++) {
        t = 1.0f - (i / 10.0f);
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        for (j = 0; j < 7; j++) {
            HuWinPosSet(itemWin[j], 288.0f - (200.0f * t), 200.0f - (t * (200.0f - ((j * 27) + 120))));
            HuWinScaleSet(itemWin[j], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinKill(titleWin);
    for (i = 0; i < 7; i++) {
        HuWinKill(itemWin[i]);
    }
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 240.0f);
}

/* The minigames of the best Endurance Alley run, in order */
void fn_1_9F74(void)
{
    char buf[8];
    s16 i;
    s16 j;
    s16 sel;
    HUWINID titleWin;
    HUWINID numWin;
    s16 top;
    s16 num;
    s16 dir;
    s16 repeat;
    s16 time;
    float t;
    float scale;
    float downScale;
    float upScale;

    top = 0;
    repeat = 0;
    num = lbl_1_bss_8.renshoNum;
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 200.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_BOARD, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_UP, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_UP, 5);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_UP, 0.0f, -36.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, 0.0f, 0.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_DOWN, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 7);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 0.0f, 130.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 0.0f, 0.0f);
    titleWin = HuWinCreate(-10000.0f, 53.0f, 400, 40, 0);
    HuWinPriSet(titleWin, 10);
    HuWinBGTPLvlSet(titleWin, 0.0f);
    HuWinAttrSet(titleWin, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(titleWin, 0);
    HuWinMesSet(titleWin, OPT_MESS(59));
    numWin = HuWinCreate(-10000.0f, 110.0f, 400, 40, 0);
    HuWinPriSet(numWin, 10);
    HuWinBGTPLvlSet(numWin, 0.0f);
    HuWinAttrSet(numWin, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(numWin, 0);
    sprintf(buf, "%d", num);
    HuWinInsertMesSet(numWin, (u32)buf, 0);
    HuWinMesSet(numWin, OPT_MESS(60));
    for (i = 0; i < 5; i++) {
        lbl_1_bss_9EC[i][0] = HuWinCreate(75.0f, (i * 27) + 174, 180, 40, 0);
        lbl_1_bss_9EC[i][1] = HuWinCreate(228.0f, (i * 27) + 174, 400, 40, 0);
        HuWinMesSet(lbl_1_bss_9EC[i][0], MESSNUM(MESS_MG_NAME, 0) + i);
        HuWinMesSet(lbl_1_bss_9EC[i][1], MESSNUM(MESS_SAF_TEST, 23));
        for (j = 0; j < 2; j++) {
            HuWinPriSet(lbl_1_bss_9EC[i][j], 10);
            HuWinBGTPLvlSet(lbl_1_bss_9EC[i][j], 0.0f);
            HuWinMesSpeedSet(lbl_1_bss_9EC[i][j], 0);
        }
    }
    fn_1_B02C(0, num);
    if (num > 5) {
        HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_DOWN, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 1.0f, 1.0f);
    }
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, 0.0f, 0.0f);
    HuAudFXPlay(1205);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        HuWinPosSet(numWin, 288.0f - (200.0f * t), 200.0f - (90.0f * t));
        HuWinScaleSet(numWin, t, t);
        for (j = 0; j < 5; j++) {
            HuWinPosSet(lbl_1_bss_9EC[j][0], 288.0f - (213.0f * t), 200.0f - (t * (200.0f - ((j * 27) + 174))));
            HuWinScaleSet(lbl_1_bss_9EC[j][0], t, t);
            HuWinPosSet(lbl_1_bss_9EC[j][1], 288.0f - (60.0f * t), 200.0f - (t * (200.0f - ((j * 27) + 174))));
            HuWinScaleSet(lbl_1_bss_9EC[j][1], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_6A0, OPT_GUIDE_MESS(18));
    HuWinDispOn(lbl_1_bss_6A0);
    if (num == 0) {
        while (!(HuPadBtnDown[0] & PAD_BUTTON_B)) {
            HuPrcVSleep();
        }
        HuAudFXPlay(3);
    } else {
        sel = 0;
        fn_1_C3FC(sel + 2);
        HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_CURSOR, 16.0f, 1.0f);
        while (TRUE) {
            dir = 0;
            if ((HuPadDStkRep[0] & PAD_BUTTON_UP) && top + sel > 0) {
                dir = -1;
            }
            if ((HuPadDStkRep[0] & PAD_BUTTON_DOWN) && top + sel < num - 1) {
                dir = 1;
            }
            if (!(HuPadDStk[0] & (PAD_BUTTON_UP | PAD_BUTTON_DOWN))) {
                repeat = 0;
            }
            if (dir != 0) {
                HuAudFXPlay(0);
                sel += dir;
                if (sel < 0 || sel >= 5) {
                    if (sel < 0) {
                        sel = 0;
                    } else {
                        sel = 4;
                    }
                    top += dir;
                    repeat++;
                    if (repeat < 5) {
                        time = 10;
                    } else {
                        time = 4;
                        repeat = 8;
                    }
                    upScale = fn_1_F684(lbl_1_bss_5D4, OPT_SPR_UP);
                    downScale = fn_1_F684(lbl_1_bss_5D4, OPT_SPR_DOWN);
                    for (i = 1; i <= time; i++) {
                        t = (float)i / time;
                        if (dir < 0) {
                            if (top != 0) {
                                scale = 1.0 + (0.3f * HuSin(180.0f * t));
                            } else {
                                scale = HuCos(90.0f * t);
                            }
                            HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, scale, scale);
                            if (top < num - 5 && downScale < 0.1f) {
                                scale = HuSin(90.0f * t);
                                HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, scale, scale);
                            }
                        } else {
                            if (top < num - 5) {
                                scale = 1.0 + (0.3f * HuSin(180.0f * t));
                            } else {
                                scale = HuCos(90.0f * t);
                            }
                            HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, scale, scale);
                            if (top != 0 && upScale < 0.1f) {
                                scale = HuSin(90.0f * t);
                                HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, scale, scale);
                            }
                        }
                        if (i == time / 2) {
                            fn_1_B02C(top, num);
                        }
                        HuPrcVSleep();
                    }
                } else {
                    fn_1_C3FC(sel + 2);
                    repeat = 0;
                }
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                HuAudFXPlay(3);
                break;
            }
            HuPrcVSleep();
        }
    }
    HuSprAttrSet(lbl_1_bss_5D4, OPT_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    HuWinDispOff(lbl_1_bss_6A0);
    HuAudFXPlay(1206);
    for (i = 1; i <= 10; i++) {
        t = 1.0f - (i / 10.0f);
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        HuWinPosSet(numWin, 288.0f - (200.0f * t), 200.0f - (90.0f * t));
        HuWinScaleSet(numWin, t, t);
        for (j = 0; j < 5; j++) {
            HuWinPosSet(lbl_1_bss_9EC[j][0], 288.0f - (213.0f * t), 200.0f - (t * (200.0f - ((j * 27) + 174))));
            HuWinScaleSet(lbl_1_bss_9EC[j][0], t, t);
            HuWinPosSet(lbl_1_bss_9EC[j][1], 288.0f - (60.0f * t), 200.0f - (t * (200.0f - ((j * 27) + 174))));
            HuWinScaleSet(lbl_1_bss_9EC[j][1], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinKill(titleWin);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 2; j++) {
            HuWinKill(lbl_1_bss_9EC[i][j]);
        }
    }
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 240.0f);
}

/* Writes the five lines of that list from entry top */
void fn_1_B02C(s16 top, s16 num)
{
    s16 i;

    for (i = 0; i < 5; i++) {
        if (top + i >= num) {
            HuWinHomeClear(lbl_1_bss_9EC[i][0]);
            HuWinHomeClear(lbl_1_bss_9EC[i][1]);
        } else {
            sprintf(lbl_1_bss_9D8[i], "%d", top + i + 1);
            HuWinInsertMesSet(lbl_1_bss_9EC[i][0], (u32)lbl_1_bss_9D8[i], 0);
            HuWinMesSet(lbl_1_bss_9EC[i][0], OPT_MESS(61));
            HuWinMesSet(lbl_1_bss_9EC[i][1], MgDataTbl[lbl_1_bss_8.rensho[top + i]].nameMes);
        }
    }
}

/* The list of minigames, one page for each type */
void fn_1_B1A0(s16 packFlag, s16 type)
{
    int itemWin[7];
    s16 i;
    s16 j;
    s16 top;
    s16 sel;
    s16 typeNo;
    s16 dir;
    HUWINID titleWin;
    s16 num;
    s16 repeat;
    s16 typeNum;
    s16 time;
    float t;
    float scale;
    float upScale;
    float downScale;

    repeat = 0;
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 200.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_BOARD, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_UP, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_UP, 5);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_UP, 0.0f, -90.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, 1.0f, 1.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_DOWN, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 7);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 0.0f, 130.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 1.0f, 1.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_LEFT, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_LEFT, -205.0f, -110.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_RIGHT, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_RIGHT, 205.0f, -110.0f);
    for (i = typeNum = typeNo = 0; lbl_1_data_4E2[i] != -1; i++, typeNum++) {
        if (type == lbl_1_data_4E2[i]) {
            typeNo = i;
        }
    }
    num = fn_1_C324(packFlag, lbl_1_data_4E2[typeNo]);
    titleWin = HuWinCreate(-10000.0f, 53.0f, 400, 40, 0);
    HuWinPriSet(titleWin, 10);
    HuWinBGTPLvlSet(titleWin, 0.0f);
    HuWinAttrSet(titleWin, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(titleWin, 0);
    HuWinMesSet(titleWin, lbl_1_data_4F0[typeNo]);
    for (i = 0; i < 7; i++) {
        itemWin[i] = HuWinCreate(-10000.0f, (i * 27) + 120, 400, 40, 0);
        HuWinAttrSet(itemWin[i], HUWIN_ATTR_ALIGN_CENTER);
        HuWinMesSet(itemWin[i], lbl_1_bss_848[i]);
        HuWinPriSet(itemWin[i], 10);
        HuWinBGTPLvlSet(itemWin[i], 0.0f);
        HuWinMesSpeedSet(itemWin[i], 0);
        if (i >= num) {
            HuWinDispOff(itemWin[i]);
        }
    }
    top = 0;
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, 0.0f, 0.0f);
    if (num <= 7) {
        HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 0.0f, 0.0f);
    }
    HuAudFXPlay(1205);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        for (j = 0; j < 7; j++) {
            HuWinPosSet(itemWin[j], 288.0f - (200.0f * t), 200.0f - (t * (200.0f - ((j * 27) + 120))));
            HuWinScaleSet(itemWin[j], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_6A0, OPT_GUIDE_MESS(17));
    HuWinDispOn(lbl_1_bss_6A0);
    sel = 0;
    fn_1_C3FC(sel);
    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_CURSOR, 11.0f, 1.0f);
    while (TRUE) {
        dir = 0;
        if (HuPadBtnDown[0] & PAD_BUTTON_TRIGGER_L) {
            dir = -1;
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_TRIGGER_R) {
            dir = 1;
        }
        if (dir != 0) {
            typeNo += dir;
            if (typeNo < 0) {
                typeNo = typeNum - 1;
            }
            if (typeNo >= typeNum) {
                typeNo = 0;
            }
            HuAudFXPlay(1207);
            if (dir < 0) {
                HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_LEFT, 1);
            } else {
                HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_RIGHT, 1);
            }
            for (i = 1; i <= 5; i++) {
                t = i / 5.0f;
                if (top != 0) {
                    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, 1.0f - t, 1.0f - t);
                }
                if (top + 7 < num && fn_1_C324(packFlag, lbl_1_data_4E2[typeNo]) <= 7) {
                    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, 1.0f - t, 1.0f - t);
                } else if (top + 7 >= num && fn_1_C324(packFlag, lbl_1_data_4E2[typeNo]) > 7) {
                    HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, t, t);
                }
                HuPrcVSleep();
            }
            num = fn_1_C324(packFlag, lbl_1_data_4E2[typeNo]);
            HuWinMesSet(titleWin, lbl_1_data_4F0[typeNo]);
            sel = top = 0;
            for (j = 0; j < 7; j++) {
                if (j >= num) {
                    HuWinDispOff(itemWin[j]);
                } else {
                    HuWinDispOn(itemWin[j]);
                    HuWinMesSet(itemWin[j], lbl_1_bss_848[top + j]);
                }
            }
            fn_1_C3FC(sel);
            HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_LEFT, 0);
            HuSprBankSet(lbl_1_bss_5D4, OPT_SPR_RIGHT, 0);
        }
        dir = 0;
        if ((HuPadDStkRep[0] & PAD_BUTTON_UP) && top + sel > 0) {
            dir = -1;
        }
        if ((HuPadDStkRep[0] & PAD_BUTTON_DOWN) && top + sel < num - 1) {
            dir = 1;
        }
        if (!(HuPadDStk[0] & (PAD_BUTTON_UP | PAD_BUTTON_DOWN))) {
            repeat = 0;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            sel += dir;
            repeat++;
            if (repeat < 5) {
                time = 10;
            } else {
                time = 4;
                repeat = 8;
            }
            if (sel < 0 || sel >= 7) {
                if (sel < 0) {
                    sel = 0;
                } else {
                    sel = 6;
                }
                top += dir;
                upScale = fn_1_F684(lbl_1_bss_5D4, OPT_SPR_UP);
                downScale = fn_1_F684(lbl_1_bss_5D4, OPT_SPR_DOWN);
                for (i = 1; i <= time; i++) {
                    t = (float)i / time;
                    if (dir < 0) {
                        if (top != 0) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * t));
                        } else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, scale, scale);
                        if (top < num - 7 && downScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, scale, scale);
                        }
                    } else {
                        if (top < num - 7) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * t));
                        } else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_DOWN, scale, scale);
                        if (top != 0 && upScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, OPT_SPR_UP, scale, scale);
                        }
                    }
                    if (i == time / 2) {
                        for (j = 0; j < 7; j++) {
                            HuWinMesSet(itemWin[j], lbl_1_bss_848[top + j]);
                        }
                    }
                    HuPrcVSleep();
                }
            } else {
                fn_1_C3FC(sel);
                repeat = 0;
            }
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(3);
            break;
        }
        HuPrcVSleep();
    }
    HuSprAttrSet(lbl_1_bss_5D4, OPT_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    HuWinDispOff(lbl_1_bss_6A0);
    HuAudFXPlay(1206);
    for (i = 1; i <= 10; i++) {
        t = 1.0f - (i / 10.0f);
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        for (j = 0; j < 7; j++) {
            HuWinPosSet(itemWin[j], 288.0f - (200.0f * t), 200.0f - (t * (200.0f - ((j * 27) + 120))));
            HuWinScaleSet(itemWin[j], t, t);
        }
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuPrcVSleep();
    }
    HuWinKill(titleWin);
    for (i = 0; i < 7; i++) {
        HuWinKill(itemWin[i]);
    }
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 240.0f);
}

/* Collects the names of a type's minigames, returns their number */
s16 fn_1_C324(s16 packFlag, s16 type)
{
    MG_DATA *mg;
    s16 num;
    s16 i;

    mg = MgDataTbl;
    for (i = num = 0; mg->ovl != 0xFFFF; i++, mg++) {
        if ((mg->flag & packFlag) && mg->type == type) {
            if (lbl_1_bss_8.mgUnlock[i] == 0) {
                lbl_1_bss_848[num] = OPT_MESS(31);
            } else {
                lbl_1_bss_848[num] = mg->nameMes;
            }
            num++;
        }
    }
    return num;
}

/* Puts the cursor on a line */
void fn_1_C3FC(s16 no)
{
    HuSprAttrReset(lbl_1_bss_5D4, OPT_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPT_SPR_CURSOR, 0.0f, (no * 27) - 60);
}
