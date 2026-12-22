/* Message window and its sound effects */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out. */
#define _MATH_H
#include "REL/mgmtournamentdll/mgmtournament.h"
#include "game/audio.h"
#include "game/window.h"

typedef struct MgtMesSe_s {
    u32 mess;
    s16 speed;
    s32 seId;
} MGT_MES_SE;

typedef struct MgtWindow_s {
    HUWINID winId;
    float w;
    float h;
    s32 unkC;
} MGT_WINDOW;

MGT_WINDOW lbl_1_bss_C8;

s32 lbl_1_data_140[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
s32 lbl_1_data_160[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };

void fn_1_199C(HUWINID winId, s16 insertNo)
{
    char mes[2] = "";

    mes[0] = mes[1] = 0;
    HuWinInsertMesSet(winId, (u32)mes, insertNo);
}

void fn_1_19F4(HUWINID winId)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        fn_1_199C(winId, lbl_1_data_140[i]);
    }
}

void fn_1_1A8C(void)
{
    float posY;

    HuWinInit(0);
    lbl_1_bss_C8.w = 528.0f;
    lbl_1_bss_C8.h = 80.0f;
    posY = 16.0f + (440.0f - lbl_1_bss_C8.h);
    lbl_1_bss_C8.winId = HuWinExCreateFrame(-10000.0f, posY, lbl_1_bss_C8.w, lbl_1_bss_C8.h, -1, 3);
    HuWinAttrSet(lbl_1_bss_C8.winId, HUWIN_ATTR_ALIGN_CENTER);
    HuWinCallbackSet(lbl_1_bss_C8.winId, (HUWIN_CALLBACK)fn_1_2D1C);
}

void fn_1_1BA0(void)
{
    HuWinExKill(lbl_1_bss_C8.winId);
    HuWinAllKill();
}

void fn_1_1BD0(void)
{
    s16 mask = 0;
    s16 padBit[4] = { 1, 2, 4, 8 };
    s16 i;

    for (i = 0; i < 4; i++) {
        if (!fn_1_7C00(i)) {
            mask |= padBit[fn_1_7C44(i)];
        }
    }
    HuWinPadMaskSet(lbl_1_bss_C8.winId, mask);
}

void fn_1_1C84(void)
{
    s16 mask = 0;
    s16 padBit[4] = { 1, 2, 4, 8 };
    s16 playerNo1;
    s16 playerNo2;

    fn_1_71E8(&playerNo1, &playerNo2);
    if (!fn_1_7C00(playerNo1)) {
        mask |= padBit[fn_1_7C44(playerNo1)];
    }
    if (!fn_1_7C00(playerNo2)) {
        mask |= padBit[fn_1_7C44(playerNo2)];
    }
    HuWinPadMaskSet(lbl_1_bss_C8.winId, mask);
}

void fn_1_1D54(void)
{
    HuWinComKeyReset();
}

void fn_1_1D74(void)
{
    HuWinExOpen(lbl_1_bss_C8.winId);
    fn_1_5728();
    fn_1_1D54();
    fn_1_1BD0();
    HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(0));
    HuWinMesWait(lbl_1_bss_C8.winId);
    fn_1_1D54();
    HuWinExClose(lbl_1_bss_C8.winId);
    HuPrcSleep(10);
}

void fn_1_1E80(void)
{
    HuWinExOpen(lbl_1_bss_C8.winId);
    fn_1_5728();
    fn_1_1D54();
    fn_1_1BD0();
    HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(1));
    HuWinMesWait(lbl_1_bss_C8.winId);
    fn_1_1D54();
    HuWinExClose(lbl_1_bss_C8.winId);
    HuPrcSleep(10);
}

void fn_1_1F90(void)
{
    s16 round;

    HuWinExOpen(lbl_1_bss_C8.winId);
    fn_1_5728();
    fn_1_1D54();
    fn_1_1BD0();
    round = fn_1_A42C();
    if (round == 0) {
        HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(2));
    } else if (round == 1) {
        HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(8));
    } else if (round == 2) {
        HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(9));
    } else {
        HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(10));
    }
    HuWinMesWait(lbl_1_bss_C8.winId);
    fn_1_1D54();
    HuWinExClose(lbl_1_bss_C8.winId);
    HuPrcSleep(10);
}

s16 fn_1_2128(void)
{
    s16 result = 0;
    s16 mode;

    HuWinExOpen(lbl_1_bss_C8.winId);
    fn_1_5728();
    fn_1_19F4(lbl_1_bss_C8.winId);
    mode = 1;
    while (mode > 0) {
        switch (mode) {
            case 1:
                fn_1_1D54();
                if (fn_1_6A24()) {
                    fn_1_1BD0();
                } else {
                    fn_1_1C84();
                }
                HuWinInsertMesSet(lbl_1_bss_C8.winId, MgDataTbl[MgModeWork[MgModePlayNum]].nameMes, 0);
                HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(3));
                HuWinMesWait(lbl_1_bss_C8.winId);
                mode = 3;
                fn_1_1D54();
                break;
            case 2:
                fn_1_1D54();
                fn_1_1BD0();
                HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(5));
                HuWinMesWait(lbl_1_bss_C8.winId);
                result = HuWinChoiceGet(lbl_1_bss_C8.winId, -1);
                mode = 0;
                if (result == 0) {
                    result = -1;
                } else {
                    mode = 3;
                }
                fn_1_1D54();
                break;
            case 3:
                fn_1_1D54();
                if (fn_1_6A24()) {
                    fn_1_1BD0();
                    HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(14));
                    HuWinMesWait(lbl_1_bss_C8.winId);
                    result = HuWinChoiceGet(lbl_1_bss_C8.winId, -1);
                    mode = 0;
                    if (result == 0) {
                        result = 0;
                    } else if (result == 1) {
                        result = 2;
                    } else {
                        mode = 2;
                    }
                } else {
                    fn_1_1C84();
                    HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(4));
                    HuWinMesWait(lbl_1_bss_C8.winId);
                    result = HuWinChoiceGet(lbl_1_bss_C8.winId, -1);
                    mode = 0;
                    if (result == 0) {
                        result = 0;
                    } else if (result == 1) {
                        mode = 2;
                    } else if (result == 2) {
                        result = 1;
                    } else {
                        mode = 2;
                    }
                }
                fn_1_1D54();
                break;
        }
    }
    HuWinExClose(lbl_1_bss_C8.winId);
    HuPrcSleep(10);
    return result;
}

void fn_1_2728(s16 playerNo)
{
    s16 charNo;

    HuWinExOpen(lbl_1_bss_C8.winId);
    fn_1_5728();
    if (fn_1_6A24()) {
        fn_1_1D54();
        HuWinPadMaskSet(lbl_1_bss_C8.winId, 1);
        HuWinComKeyWait(PAD_BUTTON_A, 0, 0, 0, 16);
        HuWinComKeyWait(PAD_BUTTON_A, 0, 0, 0, 16);
    } else {
        fn_1_1D54();
        fn_1_1C84();
    }
    if (playerNo >= 0 && playerNo < 4) {
        charNo = fn_1_7BC0(playerNo);
        HuWinInsertMesSet(lbl_1_bss_C8.winId, lbl_1_data_160[charNo], lbl_1_data_140[0]);
        HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(6));
        HuWinMesWait(lbl_1_bss_C8.winId);
    } else {
        HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(7));
        HuWinMesWait(lbl_1_bss_C8.winId);
    }
    fn_1_1D54();
    HuWinExClose(lbl_1_bss_C8.winId);
    HuPrcSleep(10);
}

void fn_1_2948(void)
{
    s16 charNo;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (MgModeWorkInt[i + 4] == 0) {
            charNo = fn_1_7BC0(i);
        }
    }
    HuWinExOpen(lbl_1_bss_C8.winId);
    fn_1_5728();
    fn_1_1D54();
    fn_1_1BD0();
    HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(11));
    HuWinMesWait(lbl_1_bss_C8.winId);
    fn_1_1D54();
    fn_1_1BD0();
    HuWinInsertMesSet(lbl_1_bss_C8.winId, lbl_1_data_160[charNo], lbl_1_data_140[0]);
    HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(12));
    HuWinMesWait(lbl_1_bss_C8.winId);
    HuAudSStreamFadeOut(lbl_1_data_848, 200);
    fn_1_1D54();
    HuWinExClose(lbl_1_bss_C8.winId);
    HuPrcSleep(10);
}

s16 fn_1_2BA0(void)
{
    s16 result = 0;
    s16 choice;

    HuWinExOpen(lbl_1_bss_C8.winId);
    fn_1_1D54();
    fn_1_1BD0();
    HuWinAttrSet(lbl_1_bss_C8.winId, HUWIN_ATTR_NOCANCEL);
    HuWinMesSet(lbl_1_bss_C8.winId, MGT_MES(13));
    HuWinMesWait(lbl_1_bss_C8.winId);
    choice = HuWinChoiceGet(lbl_1_bss_C8.winId, -1);
    HuWinAttrReset(lbl_1_bss_C8.winId, HUWIN_ATTR_NOCANCEL);
    if (choice != 0) {
        result = 0;
    } else {
        result = 1;
    }
    fn_1_1D54();
    HuWinExClose(lbl_1_bss_C8.winId);
    HuPrcSleep(10);
    return result;
}

MGT_MES_SE lbl_1_data_198[18] = {
    { MGT_MES(0), 1, 0x3AE },
    { MGT_MES(0), 2, -1 },
    { MGT_MES(0), 3, 0x3B0 },
    { MGT_MES(0), 4, 0x3AE },
    { MGT_MES(1), 1, 0x3AE },
    { MGT_MES(2), 1, 0x3B0 },
    { MGT_MES(3), 1, 0x3AE },
    { MGT_MES(4), 1, 0x3B0 },
    { MGT_MES(5), 1, -1 },
    { MGT_MES(6), 1, 0x3AE },
    { MGT_MES(7), 1, 0x3AF },
    { MGT_MES(8), 1, 0x3B0 },
    { MGT_MES(9), 1, 0x3B0 },
    { MGT_MES(10), 1, 0x3AE },
    { MGT_MES(11), 1, 0x3B0 },
    { MGT_MES(12), 1, 0x3AE },
    { MGT_MES(13), 1, 0x3B0 },
    { MGT_MES(14), 1, 0x3B0 },
};
s16 lbl_1_data_270 = 64;

void fn_1_2D1C(HUWINID winId, u32 mess, s16 speed)
{
    s16 i;

    for (i = 0; i < 18; i++) {
        if (mess == lbl_1_data_198[i].mess && speed == lbl_1_data_198[i].speed && lbl_1_data_198[i].seId >= 0) {
            HuAudFXPlayPan(lbl_1_data_198[i].seId, lbl_1_data_270);
            fn_1_5728();
        }
    }
}

void fn_1_2DF8(s16 pan)
{
    if (pan < 32) {
        pan = 32;
    }
    if (pan > 96) {
        pan = 96;
    }
    lbl_1_data_270 = pan;
}
