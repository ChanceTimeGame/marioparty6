/* The record windows: decathlon ranking, message list, survival order and minigame list */
/* sprintf is called unprototyped: stdio.h stays out of this file */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/optionDll/option.h"
#include "game/audio.h"

#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);

#define OPTION_MESS(no) MESSNUM(MESS_OPTION_MESS, no)
#define GUIDE_MESS(no) MESSNUM(MESS_SYS_GUIDE, no)

/* @@PART2@@ */
char lbl_1_bss_A08[7][30];
HUWINID lbl_1_bss_9EC[7][2];
char lbl_1_bss_9D8[5][4];
u32 lbl_1_bss_848[OPTION_MG_MAX];

s16 lbl_1_data_4E2[6] = { 0, 1, 2, 3, 6, -1 };

u32 lbl_1_data_4F0[7] = {
    OPTION_MESS(52), OPTION_MESS(53), OPTION_MESS(54), OPTION_MESS(55), OPTION_MESS(56), OPTION_MESS(57), OPTION_MESS(58),
};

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

void fn_1_879C(void)
{
    HuVecF pos;
    HuVecF pos3D;
    s16 i;
    OPTION_DECA *deca;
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
        if (prevScore != deca->score || deca->charNo == -1) {
            rank = i;
        }
        prevScore = deca->score;
        HuSprAttrReset(lbl_1_bss_5D4, i + OPTION_SPR_RANK, HUSPR_ATTR_DISPOFF);
        HuSprPosSet(lbl_1_bss_5D4, i + OPTION_SPR_RANK, x, y - 43.0f);
        HuSprScaleSet(lbl_1_bss_5D4, i + OPTION_SPR_RANK, 1.0f, 1.0f);
        HuSprBankSet(lbl_1_bss_5D4, i + OPTION_SPR_RANK, rank);
        value = deca->score;
        for (j = 0, div = 10000; j < 5; j++, div /= 10) {
            HuSprAttrReset(lbl_1_bss_5D4, (i * 5) + OPTION_SPR_DIGIT + j, HUSPR_ATTR_DISPOFF);
            HuSprPosSet(lbl_1_bss_5D4, (i * 5) + OPTION_SPR_DIGIT + j, x - 40.0f + 8.0f + (j * 16), y + 43.0f);
            digit = value / div;
            if (digit > 9) {
                digit = 9;
            }
            HuSprBankSet(lbl_1_bss_5D4, (i * 5) + OPTION_SPR_DIGIT + j, digit);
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

void fn_1_8CA4(s16 no)
{
    s16 i;
    s16 j;
    s16 div;
    s16 value;
    s16 digit;
    OPTION_DECA *deca;
    s16 charNo;
    s16 rank;
    s16 prevScore;
    float x;
    float y;

    for (i = 0; i < 50; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i + OPTION_SPR_DIGIT, HUSPR_ATTR_DISPOFF);
    }
    deca = &lbl_1_bss_8.deca[no];
    charNo = deca->charNo;
    HuSprAttrReset(lbl_1_bss_5D4, charNo + OPTION_SPR_CHAR, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, charNo + OPTION_SPR_CHAR, -45.0f, -88.0f);
    HuSprScaleSet(lbl_1_bss_5D4, charNo + OPTION_SPR_CHAR, 1.0f, 1.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_RANK, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_RANK, -110.0f, -88.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_RANK, 1.5f, 1.5f);
    /* prevScore is read uninitialised on the first pass */
    for (j = rank = 0; j <= no; j++) {
        if (prevScore != lbl_1_bss_8.deca[j].score || lbl_1_bss_8.deca[j].charNo == -1) {
            rank = j;
        }
        prevScore = lbl_1_bss_8.deca[j].score;
    }
    HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_RANK, rank);
    value = deca->score;
    for (i = 0, div = 10000; i < 5; i++, div /= 10) {
        HuSprAttrReset(lbl_1_bss_5D4, i + OPTION_SPR_TOTAL, HUSPR_ATTR_DISPOFF);
        HuSprPosSet(lbl_1_bss_5D4, i + OPTION_SPR_TOTAL, (i * 26) - 2, -88.0f);
        digit = value / div;
        if (digit > 9) {
            digit = 9;
        }
        HuSprBankSet(lbl_1_bss_5D4, i + OPTION_SPR_TOTAL, digit);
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
        HuSprAttrReset(lbl_1_bss_5D4, j + OPTION_SPR_EVENT, HUSPR_ATTR_DISPOFF);
        HuSprPosSet(lbl_1_bss_5D4, j + OPTION_SPR_EVENT, x, y);
        HuSprBankSet(lbl_1_bss_5D4, j + OPTION_SPR_EVENT, j);
        value = deca->mgScore[j];
        for (i = 0, div = 1000; i < 4; i++, div /= 10) {
            HuSprAttrReset(lbl_1_bss_5D4, (j * 4) + OPTION_SPR_DIGIT + i, HUSPR_ATTR_DISPOFF);
            HuSprPosSet(lbl_1_bss_5D4, (j * 4) + OPTION_SPR_DIGIT + i, x - 32.0f + 8.0f + (i * 16), y + 52.0f);
            digit = value / div;
            if (digit > 9) {
                digit = 9;
            }
            HuSprBankSet(lbl_1_bss_5D4, (j * 4) + OPTION_SPR_DIGIT + i, digit);
            value -= div * (value / div);
        }
    }
    HuWinMesSet(lbl_1_bss_6A0, GUIDE_MESS(20));
    HuWinDispOn(lbl_1_bss_6A0);
    HuWinMesSet(lbl_1_bss_6A2, OPTION_MESS(48));
    HuPrcVSleep();
    while (!(HuPadBtnDown[0] & PAD_BUTTON_B)) {
        HuPrcVSleep();
    }
    HuAudFXPlay(3);
    HuWinDispOff(lbl_1_bss_6A0);
    HuSprAttrSet(lbl_1_bss_5D4, charNo + OPTION_SPR_CHAR, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 5; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i + OPTION_SPR_TOTAL, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 10; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i + OPTION_SPR_EVENT, HUSPR_ATTR_DISPOFF);
    }
}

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
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_BOARD, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_UP, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_UP, 5);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_UP, 0.0f, -90.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, 1.0f, 1.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 7);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 0.0f, 130.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 1.0f, 1.0f);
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
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, 0.0f, 0.0f);
    if (num <= 7) {
        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 0.0f, 0.0f);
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
    HuWinMesSet(lbl_1_bss_6A0, GUIDE_MESS(18));
    HuWinDispOn(lbl_1_bss_6A0);
    sel = 0;
    fn_1_C3FC(sel);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, 11.0f, 1.0f);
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
                upScale = fn_1_F684(lbl_1_bss_5D4, OPTION_SPR_UP);
                downScale = fn_1_F684(lbl_1_bss_5D4, OPTION_SPR_DOWN);
                for (i = 1; i <= 10; i++) {
                    t = i / 10.0f;
                    if (dir < 0) {
                        if (top != 0) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * t));
                        } else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, scale, scale);
                        if (top < num - 7 && downScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, scale, scale);
                        }
                    } else {
                        if (top < num - 7) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * t));
                        } else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, scale, scale);
                        if (top != 0 && upScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, scale, scale);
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
    HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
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
    for (i = 0; i < OPTION_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 240.0f);
}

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
    num = lbl_1_bss_8.renshoMgNum;
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 200.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_BOARD, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_UP, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_UP, 5);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_UP, 0.0f, -36.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, 0.0f, 0.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 7);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 0.0f, 130.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 0.0f, 0.0f);
    titleWin = HuWinCreate(-10000.0f, 53.0f, 400, 40, 0);
    HuWinPriSet(titleWin, 10);
    HuWinBGTPLvlSet(titleWin, 0.0f);
    HuWinAttrSet(titleWin, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(titleWin, 0);
    HuWinMesSet(titleWin, OPTION_MESS(59));
    numWin = HuWinCreate(-10000.0f, 110.0f, 400, 40, 0);
    HuWinPriSet(numWin, 10);
    HuWinBGTPLvlSet(numWin, 0.0f);
    HuWinAttrSet(numWin, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(numWin, 0);
    sprintf(buf, "%d", num);
    HuWinInsertMesSet(numWin, (u32)buf, 0);
    HuWinMesSet(numWin, OPTION_MESS(60));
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
        HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 1.0f, 1.0f);
    }
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, 0.0f, 0.0f);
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
    HuWinMesSet(lbl_1_bss_6A0, GUIDE_MESS(18));
    HuWinDispOn(lbl_1_bss_6A0);
    if (num == 0) {
        while (!(HuPadBtnDown[0] & PAD_BUTTON_B)) {
            HuPrcVSleep();
        }
        HuAudFXPlay(3);
    } else {
        sel = 0;
        fn_1_C3FC(sel + 2);
        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, 16.0f, 1.0f);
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
                    upScale = fn_1_F684(lbl_1_bss_5D4, OPTION_SPR_UP);
                    downScale = fn_1_F684(lbl_1_bss_5D4, OPTION_SPR_DOWN);
                    for (i = 1; i <= time; i++) {
                        t = (float)i / time;
                        if (dir < 0) {
                            if (top != 0) {
                                scale = 1.0 + (0.3f * HuSin(180.0f * t));
                            } else {
                                scale = HuCos(90.0f * t);
                            }
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, scale, scale);
                            if (top < num - 5 && downScale < 0.1f) {
                                scale = HuSin(90.0f * t);
                                HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, scale, scale);
                            }
                        } else {
                            if (top < num - 5) {
                                scale = 1.0 + (0.3f * HuSin(180.0f * t));
                            } else {
                                scale = HuCos(90.0f * t);
                            }
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, scale, scale);
                            if (top != 0 && upScale < 0.1f) {
                                scale = HuSin(90.0f * t);
                                HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, scale, scale);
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
    HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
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
    for (i = 0; i < OPTION_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 240.0f);
}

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
            HuWinMesSet(lbl_1_bss_9EC[i][0], OPTION_MESS(61));
            HuWinMesSet(lbl_1_bss_9EC[i][1], MgDataTbl[lbl_1_bss_8.renshoMg[top + i]].nameMes);
        }
    }
}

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
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_BOARD, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_UP, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_UP, 5);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_UP, 0.0f, -90.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, 1.0f, 1.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_DOWN, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 7);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 0.0f, 130.0f);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 1.0f, 1.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_LEFT, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_LEFT, -205.0f, -110.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_RIGHT, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_RIGHT, 205.0f, -110.0f);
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
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, 0.0f, 0.0f);
    if (num <= 7) {
        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 0.0f, 0.0f);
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
    HuWinMesSet(lbl_1_bss_6A0, GUIDE_MESS(17));
    HuWinDispOn(lbl_1_bss_6A0);
    sel = 0;
    fn_1_C3FC(sel);
    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, 11.0f, 1.0f);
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
                HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_LEFT, 1);
            } else {
                HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_RIGHT, 1);
            }
            for (i = 1; i <= 5; i++) {
                t = i / 5.0f;
                if (top != 0) {
                    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, 1.0f - t, 1.0f - t);
                }
                if (top + 7 < num && fn_1_C324(packFlag, lbl_1_data_4E2[typeNo]) <= 7) {
                    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, 1.0f - t, 1.0f - t);
                } else if (top + 7 >= num && fn_1_C324(packFlag, lbl_1_data_4E2[typeNo]) > 7) {
                    HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, t, t);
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
            HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_LEFT, 0);
            HuSprBankSet(lbl_1_bss_5D4, OPTION_SPR_RIGHT, 0);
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
                upScale = fn_1_F684(lbl_1_bss_5D4, OPTION_SPR_UP);
                downScale = fn_1_F684(lbl_1_bss_5D4, OPTION_SPR_DOWN);
                for (i = 1; i <= time; i++) {
                    t = (float)i / time;
                    if (dir < 0) {
                        if (top != 0) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * t));
                        } else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, scale, scale);
                        if (top < num - 7 && downScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, scale, scale);
                        }
                    } else {
                        if (top < num - 7) {
                            scale = 1.0 + (0.3f * HuSin(180.0f * t));
                        } else {
                            scale = HuCos(90.0f * t);
                        }
                        HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_DOWN, scale, scale);
                        if (top != 0 && upScale < 0.1f) {
                            scale = HuSin(90.0f * t);
                            HuSprScaleSet(lbl_1_bss_5D4, OPTION_SPR_UP, scale, scale);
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
    HuSprAttrSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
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
    for (i = 0; i < OPTION_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 240.0f);
}

s16 fn_1_C324(s16 packFlag, s16 type)
{
    MG_DATA *mg;
    s16 num;
    s16 i;

    mg = MgDataTbl;
    for (i = num = 0; mg->ovl != 0xFFFF; i++, mg++) {
        if ((mg->flag & packFlag) && mg->type == type) {
            if (lbl_1_bss_8.mgF[i] == 0) {
                lbl_1_bss_848[num] = OPTION_MESS(31);
            } else {
                lbl_1_bss_848[num] = mg->nameMes;
            }
            num++;
        }
    }
    return num;
}

void fn_1_C3FC(s16 no)
{
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_CURSOR, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(lbl_1_bss_5D4, OPTION_SPR_CURSOR, 0.0f, (no * 27) - 60);
}
