/* The message window */
#include "REL/mgmrenshodll/mgmrensho.h"
#include "game/audio.h"
#include "game/gamework.h"

#include "messdir_enum.h"

#define MESS(no) MESSNUM(MESS_MGM_RENSHOU, no)

/* The voice of a line in a message */
typedef struct RenshoWinSe_s {
    u32 mess; //0x00
    s16 c; //0x04
    s32 seId; //0x08
} RENSHO_WINSE; //size 0xC

RENSHO_WIN lbl_1_bss_B8;

s32 lbl_1_data_10[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

s32 lbl_1_data_30[10] = {
    MESSNUM(MESS_MGM_DECATHLON, 55), MESSNUM(MESS_MGM_DECATHLON, 45), MESSNUM(MESS_MGM_DECATHLON, 46), MESSNUM(MESS_MGM_DECATHLON, 47),
    MESSNUM(MESS_MGM_DECATHLON, 48), MESSNUM(MESS_MGM_DECATHLON, 49), MESSNUM(MESS_MGM_DECATHLON, 50), MESSNUM(MESS_MGM_DECATHLON, 51),
    MESSNUM(MESS_MGM_DECATHLON, 52), MESSNUM(MESS_MGM_DECATHLON, 53),
};

char lbl_1_data_58[3] = "";

s32 lbl_1_data_5C[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };

RENSHO_WINSE lbl_1_data_94[25] = {
    { MESS(0), 1, 942 },
    { MESS(0), 2, 944 },
    { MESS(0), 3, -1 },
    { MESS(1), 1, 942 },
    { MESS(2), 1, 944 },
    { MESS(3), 1, 944 },
    { MESS(4), 1, -1 },
    { MESS(5), 1, 942 },
    { MESS(6), 1, 944 },
    { MESS(7), 1, 942 },
    { MESS(8), 1, 944 },
    { MESS(8), 2, -1 },
    { MESS(9), 1, 942 },
    { MESS(9), 2, 944 },
    { MESS(10), 1, 942 },
    { MESS(10), 2, -1 },
    { MESS(11), 1, 943 },
    { MESS(12), 1, 942 },
    { MESS(13), 1, 942 },
    { MESS(14), 1, 942 },
    { MESS(15), 1, 942 },
    { MESS(17), 1, 942 },
    { MESS(18), 1, 942 },
    { MESS(18), 2, 942 },
    { MESS(19), 1, 944 },
};

s16 lbl_1_data_1C0 = 64;

void fn_1_1250(HUWINID winId, s16 insertNo)
{
    char mes[2] = "";

    mes[1] = 0;
    mes[0] = 0;
    HuWinInsertMesSet(winId, (u32)mes, insertNo);
}

void fn_1_12A8(HUWINID winId)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        fn_1_1250(winId, lbl_1_data_10[i]);
    }
}

char *fn_1_1340(s16 num)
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
        mes = HuWinMesPtrGet(lbl_1_data_30[ten]);
        lbl_1_data_58[pos] = mes[0];
        pos++;
    }
    mes = HuWinMesPtrGet(lbl_1_data_30[one]);
    lbl_1_data_58[pos] = mes[0];
    pos++;
    lbl_1_data_58[pos] = 0;
    lbl_1_data_58[2] = 0;
    return lbl_1_data_58;
}

void fn_1_14B8(void)
{
    float posY;

    HuWinInit(0);
    lbl_1_bss_B8.w = 528.0f;
    lbl_1_bss_B8.h = 80.0f;
    posY = 14.0f + (440.0f - lbl_1_bss_B8.h);
    lbl_1_bss_B8.winId = HuWinExCreateFrame(-10000.0f, posY, lbl_1_bss_B8.w, lbl_1_bss_B8.h, -1, 3);
    HuWinAttrSet(lbl_1_bss_B8.winId, HUWIN_ATTR_ALIGN_CENTER);
    HuWinCallbackSet(lbl_1_bss_B8.winId, (HUWIN_CALLBACK)fn_1_2B7C);
}

void fn_1_15CC(void)
{
    HuWinExKill(lbl_1_bss_B8.winId);
    HuWinAllKill();
}

/* Only the human players' pads drive the window */
void fn_1_15FC(void)
{
    s16 i;
    s16 mask = 0;
    s16 padMask[4] = { 1, 2, 4, 8 };

    for (i = 0; i < 4; i++) {
        if (fn_1_A05C(i) == 0) {
            mask |= padMask[fn_1_A094(i)];
        }
    }
    HuWinPadMaskSet(lbl_1_bss_B8.winId, mask);
}

void fn_1_16B0(void)
{
    HuWinComKeyReset();
}

void fn_1_16D0(void)
{
    HuWinExOpen(lbl_1_bss_B8.winId);
    fn_1_7D7C();
    fn_1_16B0();
    fn_1_15FC();
    HuWinMesSet(lbl_1_bss_B8.winId, MESS(0));
    HuWinMesWait(lbl_1_bss_B8.winId);
    fn_1_16B0();
    HuWinExClose(lbl_1_bss_B8.winId);
    HuPrcSleep(8);
}

void fn_1_17DC(void)
{
    s16 charNo = fn_1_A01C(fn_1_A00C());

    HuWinExOpen(lbl_1_bss_B8.winId);
    fn_1_7D7C();
    fn_1_16B0();
    fn_1_15FC();
    HuWinInsertMesSet(lbl_1_bss_B8.winId, lbl_1_data_5C[charNo], lbl_1_data_10[0]);
    HuWinMesSet(lbl_1_bss_B8.winId, MESS(3));
    HuWinMesWait(lbl_1_bss_B8.winId);
    fn_1_16B0();
    HuWinExClose(lbl_1_bss_B8.winId);
    HuPrcSleep(8);
}

void fn_1_1938(void)
{
    HuWinExOpen(lbl_1_bss_B8.winId);
    fn_1_7D7C();
    fn_1_16B0();
    fn_1_15FC();
    if (MgModePlayNum != 0) {
        HuWinMesSet(lbl_1_bss_B8.winId, MESS(17));
    }
    else {
        HuWinMesSet(lbl_1_bss_B8.winId, MESS(4));
    }
    HuWinMesWait(lbl_1_bss_B8.winId);
    fn_1_16B0();
    HuWinExClose(lbl_1_bss_B8.winId);
    HuPrcSleep(8);
}

/* The menu before a minigame: 0 play, 1 (third choice), -1 quit */
s16 fn_1_1A78(void)
{
    s16 result = 0;
    s16 mode;

    HuWinExOpen(lbl_1_bss_B8.winId);
    fn_1_7D7C();
    fn_1_12A8(lbl_1_bss_B8.winId);
    mode = 1;
    while (mode > 0) {
        switch (mode) {
            case 1:
                fn_1_16B0();
                fn_1_15FC();
                HuWinInsertMesSet(lbl_1_bss_B8.winId, MgDataTbl[MgModeWork[MgModePlayNum]].nameMes, lbl_1_data_10[0]);
                HuWinMesSet(lbl_1_bss_B8.winId, MESS(5));
                HuWinMesWait(lbl_1_bss_B8.winId);
                mode = 3;
                fn_1_16B0();
                break;
            case 2:
                fn_1_16B0();
                fn_1_15FC();
                HuWinMesSet(lbl_1_bss_B8.winId, MESS(2));
                HuWinMesWait(lbl_1_bss_B8.winId);
                result = HuWinChoiceGet(lbl_1_bss_B8.winId, -1);
                mode = 0;
                if (result == 0) {
                    result = -1;
                }
                else {
                    mode = 3;
                }
                fn_1_16B0();
                break;
            case 3:
                fn_1_16B0();
                fn_1_15FC();
                HuWinMesSet(lbl_1_bss_B8.winId, MESS(6));
                HuWinMesWait(lbl_1_bss_B8.winId);
                result = HuWinChoiceGet(lbl_1_bss_B8.winId, -1);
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
                fn_1_16B0();
                break;
        }
    }
    HuWinExClose(lbl_1_bss_B8.winId);
    HuPrcSleep(8);
    return result;
}

void fn_1_1E9C(void)
{
    s16 charNo = fn_1_A01C(fn_1_A00C());

    HuWinExOpen(lbl_1_bss_B8.winId);
    fn_1_7D7C();
    fn_1_16B0();
    fn_1_15FC();
    if (MgModeWorkInt[0] != 0) {
        HuWinInsertMesSet(lbl_1_bss_B8.winId, lbl_1_data_5C[charNo], lbl_1_data_10[0]);
        HuWinMesSet(lbl_1_bss_B8.winId, MESS(7));
        HuWinMesWait(lbl_1_bss_B8.winId);
    }
    else {
        HuWinMesSet(lbl_1_bss_B8.winId, MESS(11));
        HuWinMesWait(lbl_1_bss_B8.winId);
    }
    fn_1_16B0();
    HuWinExClose(lbl_1_bss_B8.winId);
    HuPrcSleep(8);
}

void fn_1_2038(void)
{
    fn_1_16B0();
    fn_1_15FC();
    if (MgModePlayNum == 10) {
        HuWinExOpen(lbl_1_bss_B8.winId);
        fn_1_7D7C();
        HuWinMesSet(lbl_1_bss_B8.winId, MESS(8));
        HuWinMesWait(lbl_1_bss_B8.winId);
        HuWinExClose(lbl_1_bss_B8.winId);
    }
    if (MgModePlayNum == 50) {
        HuWinExOpen(lbl_1_bss_B8.winId);
        fn_1_7D7C();
        HuWinMesSet(lbl_1_bss_B8.winId, MESS(9));
        HuWinMesWait(lbl_1_bss_B8.winId);
        HuWinExClose(lbl_1_bss_B8.winId);
    }
    if (MgModePlayNum == 90) {
        HuWinExOpen(lbl_1_bss_B8.winId);
        fn_1_7D7C();
        HuWinMesSet(lbl_1_bss_B8.winId, MESS(10));
        HuWinMesWait(lbl_1_bss_B8.winId);
        HuWinExClose(lbl_1_bss_B8.winId);
    }
    fn_1_16B0();
    HuPrcSleep(8);
}

/* The result: all cleared, or how many wins and whether that is a record */
void fn_1_221C(void)
{
    s16 charNo = fn_1_A01C(fn_1_A00C());

    HuWinExOpen(lbl_1_bss_B8.winId);
    fn_1_7D7C();
    fn_1_16B0();
    fn_1_15FC();
    if (MgModePlayNum >= MgGameNo && MgModeWorkInt[0] != 0) {
        HuWinInsertMesSet(lbl_1_bss_B8.winId, lbl_1_data_5C[charNo], lbl_1_data_10[0]);
        HuWinMesSet(lbl_1_bss_B8.winId, MESS(18));
        HuWinMesWait(lbl_1_bss_B8.winId);
        HuAudSStreamAllFadeOut(1000);
    }
    else {
        fn_1_12A8(lbl_1_bss_B8.winId);
        if (MgModePlayNum - 1 == 0) {
            HuWinMesSet(lbl_1_bss_B8.winId, MESS(14));
            HuWinMesWait(lbl_1_bss_B8.winId);
        }
        else if (MgModePlayNum - 1 == 1) {
            HuWinMesSet(lbl_1_bss_B8.winId, MESS(16));
            HuWinMesWait(lbl_1_bss_B8.winId);
        }
        else if (GwCommon.renshoMgRecordNum == 0) {
            HuWinInsertMesSet(lbl_1_bss_B8.winId, (u32)fn_1_1340(MgModePlayNum - 1), lbl_1_data_10[0]);
            HuWinMesSet(lbl_1_bss_B8.winId, MESS(15));
            HuWinMesWait(lbl_1_bss_B8.winId);
        }
        else if (GwCommon.renshoMgRecordNum < MgModePlayNum - 1) {
            HuWinInsertMesSet(lbl_1_bss_B8.winId, (u32)fn_1_1340(MgModePlayNum - 1), lbl_1_data_10[0]);
            HuWinMesSet(lbl_1_bss_B8.winId, MESS(12));
            HuWinMesWait(lbl_1_bss_B8.winId);
        }
        else {
            HuWinInsertMesSet(lbl_1_bss_B8.winId, (u32)fn_1_1340(MgModePlayNum - 1), lbl_1_data_10[0]);
            HuWinMesSet(lbl_1_bss_B8.winId, MESS(13));
            HuWinMesWait(lbl_1_bss_B8.winId);
        }
    }
    fn_1_16B0();
    HuWinExClose(lbl_1_bss_B8.winId);
    HuPrcSleep(10);
}

/* Asks whether to go on: TRUE for the first choice */
s16 fn_1_2A00(void)
{
    s16 result = 0;
    s16 choice;

    HuWinExOpen(lbl_1_bss_B8.winId);
    fn_1_16B0();
    fn_1_15FC();
    HuWinAttrSet(lbl_1_bss_B8.winId, HUWIN_ATTR_NOCANCEL);
    HuWinMesSet(lbl_1_bss_B8.winId, MESS(19));
    HuWinMesWait(lbl_1_bss_B8.winId);
    choice = HuWinChoiceGet(lbl_1_bss_B8.winId, -1);
    HuWinAttrReset(lbl_1_bss_B8.winId, HUWIN_ATTR_NOCANCEL);
    if (choice != 0) {
        result = 0;
    }
    else {
        result = 1;
    }
    fn_1_16B0();
    HuWinExClose(lbl_1_bss_B8.winId);
    HuPrcSleep(8);
    return result;
}

void fn_1_2B7C(HUWINID winId, u32 mess, s16 c)
{
    s16 i;

    for (i = 0; i < 25; i++) {
        if (mess == lbl_1_data_94[i].mess && c == lbl_1_data_94[i].c && lbl_1_data_94[i].seId >= 0) {
            HuAudFXPlayPan(lbl_1_data_94[i].seId, lbl_1_data_1C0);
            fn_1_7D7C();
        }
    }
}

void fn_1_2C58(s16 pan)
{
    if (pan < 32) {
        pan = 32;
    }
    if (pan > 96) {
        pan = 96;
    }
    lbl_1_data_1C0 = pan;
}
