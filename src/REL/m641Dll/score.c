#include "REL/m641Dll/m641.h"

u8 lbl_1_data_480[2][4] = {
    { 255, 0, 30, 0 },
    { 0, 50, 250, 0 },
};
HuVecF lbl_1_data_488[3] = {
    { 48.0f, 60.0f, 0.0f },
    { 48.0f, 262.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};

/* CodeWarrior emits .bss in reverse definition order. */
M641SCORE lbl_1_bss_7C8[2];
s16 lbl_1_bss_7C0[4];

void fn_1_13D10(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        lbl_1_bss_7C8[i].value = 0;
        lbl_1_bss_7C8[i].boxId = MgScoreBoxCreate(64, 40);
        MgScoreBoxColorSet(lbl_1_bss_7C8[i].boxId, lbl_1_data_480[i][0], lbl_1_data_480[i][1], lbl_1_data_480[i][2]);
        MgScoreBoxTPLvlSet(lbl_1_bss_7C8[i].boxId, 0.8f);
        MgScoreBoxPosSet(lbl_1_bss_7C8[i].boxId, lbl_1_data_488[i].x, lbl_1_data_488[i].y);
        MgScoreBoxDispSet(lbl_1_bss_7C8[i].boxId, FALSE);
        lbl_1_bss_7C8[i].score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
        MgScoreMaxDigitSet(lbl_1_bss_7C8[i].score, 2);
        MgScoreDispOff(lbl_1_bss_7C8[i].score);
        MgScorePosSet(lbl_1_bss_7C8[i].score, lbl_1_data_488[i].x - 10.0f, lbl_1_data_488[i].y);
        MgScoreColorSet(lbl_1_bss_7C8[i].score, 255, 216, 21);
        MgScorePriSet(lbl_1_bss_7C8[i].score, 10);
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_7C0[i] = 0;
    }
}

void fn_1_13FC4(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        MgScoreBoxDispSet(lbl_1_bss_7C8[i].boxId, TRUE);
        MgScoreDispOn(lbl_1_bss_7C8[i].score);
    }
}

void fn_1_1403C(s16 grpNo, s16 playerNo, s32 value)
{
    if (grpNo >= 0 && grpNo < 2) {
        lbl_1_bss_7C8[grpNo].value += value;
        lbl_1_bss_7C0[playerNo] += value;
        if (lbl_1_bss_7C8[grpNo].value > 99) {
            lbl_1_bss_7C8[grpNo].value = 99;
        }
        if (lbl_1_bss_7C8[grpNo].value < 0) {
            lbl_1_bss_7C8[grpNo].value = 0;
        }
    }
}

void fn_1_14118(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        MgScoreValueSet(lbl_1_bss_7C8[i].score, lbl_1_bss_7C8[i].value);
    }
}

s16 fn_1_14188(s16 grpNo)
{
    return lbl_1_bss_7C8[grpNo].value;
}

s16 fn_1_141A4(s16 playerNo)
{
    return lbl_1_bss_7C0[playerNo];
}

/* the winning team, or -1 for a draw */
s16 fn_1_141C0(void)
{
    if (lbl_1_bss_7C8[0].value > lbl_1_bss_7C8[1].value) {
        return 0;
    }
    if (lbl_1_bss_7C8[0].value < lbl_1_bss_7C8[1].value) {
        return 1;
    }
    return -1;
}
