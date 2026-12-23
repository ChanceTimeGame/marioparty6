/* The message window, the key help windows and the players' names */
#include "REL/mgmbattledll/mgmbattle.h"
#include "game/audio.h"
#include "game/gamework.h"

#include "messdir_enum.h"

#define MESS(no) MESSNUM(MESS_MGM_KATINUKI, no)

/* .bss comes out in reverse definition order */
BATTLE_WIN lbl_1_bss_D8[3];
BATTLE_WIN lbl_1_bss_A8[4];

s32 lbl_1_data_0[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };

BATTLE_WINSE lbl_1_data_38[38] = {
    { MESS(0), 1, 942 },
    { MESS(0), 2, 944 },
    { MESS(0), 3, 944 },
    { MESS(0), 4, 944 },
    { MESS(1), 1, 944 },
    { MESS(2), 1, -1 },
    { MESS(3), 1, -1 },
    { MESS(4), 1, -1 },
    { MESS(5), 1, 944 },
    { MESS(6), 1, 942 },
    { MESS(7), 1, -1 },
    { MESS(8), 1, -1 },
    { MESS(9), 1, -1 },
    { MESS(10), 1, 942 },
    { MESS(10), 2, -1 },
    { MESS(10), 3, 944 },
    { MESS(11), 1, -1 },
    { MESS(12), 1, -1 },
    { MESS(13), 1, -1 },
    { MESS(14), 1, 944 },
    { MESS(15), 1, 942 },
    { MESS(16), 1, 942 },
    { MESS(17), 1, 942 },
    { MESS(18), 1, 942 },
    { MESS(19), 1, 943 },
    { MESS(20), 1, 942 },
    { MESS(21), 1, 942 },
    { MESS(22), 1, 944 },
    { MESS(23), 1, 944 },
    { MESS(24), 1, 942 },
    { MESS(25), 1, 942 },
    { MESS(26), 1, 942 },
    { MESS(27), 1, 944 },
    { MESS(28), 1, 944 },
    { MESS(28), 2, -1 },
    { MESS(28), 3, 942 },
    { MESS(29), 1, 944 },
    { MESS(30), 1, 942 },
};

s16 lbl_1_data_200 = 64;

void fn_1_E9C(void)
{
    s16 i;
    float posY;

    HuWinInit(0);
    lbl_1_bss_D8[0].w = 528.0f;
    lbl_1_bss_D8[0].h = 80.0f;
    posY = 440.0f - lbl_1_bss_D8[0].h;
    lbl_1_bss_D8[0].winId = HuWinExCreateFrame(-10000.0f, posY, lbl_1_bss_D8[0].w, lbl_1_bss_D8[0].h, -1, 3);
    HuWinAttrSet(lbl_1_bss_D8[0].winId, HUWIN_ATTR_ALIGN_CENTER);
    HuWinCallbackSet(lbl_1_bss_D8[0].winId, (HUWIN_CALLBACK)fn_1_3070);
    lbl_1_bss_D8[1].w = 448.0f;
    lbl_1_bss_D8[1].h = 32.0f;
    posY = 440.0f - lbl_1_bss_D8[0].h - lbl_1_bss_D8[1].h;
    lbl_1_bss_D8[1].winId = HuWinExCreate(-10000.0f, posY, lbl_1_bss_D8[1].w, lbl_1_bss_D8[1].h, -1);
    HuWinMesSpeedSet(lbl_1_bss_D8[1].winId, 0);
    HuWinBGTPLvlSet(lbl_1_bss_D8[1].winId, 0.0f);
    HuWinAttrSet(lbl_1_bss_D8[1].winId, HUWIN_ATTR_ALIGN_CENTER);
    lbl_1_bss_D8[2].w = 448.0f;
    lbl_1_bss_D8[2].h = 32.0f;
    posY = 440.0f - lbl_1_bss_D8[2].h;
    lbl_1_bss_D8[2].winId = HuWinExCreate(-10000.0f, posY, lbl_1_bss_D8[2].w, lbl_1_bss_D8[2].h, -1);
    HuWinMesSpeedSet(lbl_1_bss_D8[2].winId, 0);
    HuWinBGTPLvlSet(lbl_1_bss_D8[2].winId, 0.0f);
    HuWinAttrSet(lbl_1_bss_D8[2].winId, HUWIN_ATTR_ALIGN_CENTER);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_A8[i].w = 240.0f;
        lbl_1_bss_A8[i].h = 32.0f;
        lbl_1_bss_A8[i].winId = HuWinExCreate(0.0f, 0.0f, lbl_1_bss_A8[i].w, lbl_1_bss_A8[i].h, -1);
        HuWinMesSpeedSet(lbl_1_bss_A8[i].winId, 0);
        HuWinBGTPLvlSet(lbl_1_bss_A8[i].winId, 0.0f);
    }
}

void fn_1_12A8(void)
{
    s16 i;

    HuWinExKill(lbl_1_bss_D8[0].winId);
    HuWinExKill(lbl_1_bss_D8[1].winId);
    HuWinExKill(lbl_1_bss_D8[2].winId);
    for (i = 0; i < 4; i++) {
        HuWinExKill(lbl_1_bss_A8[i].winId);
    }
    HuWinAllKill();
}

/* Only the human players' pads drive the window */
void fn_1_1334(void)
{
    s16 i;
    s16 mask = 0;
    s16 padMask[4] = { 1, 2, 4, 8 };

    for (i = 0; i < 4; i++) {
        if (fn_1_BB40(i) == 0) {
            mask |= padMask[fn_1_BB60(i)];
        }
    }
    HuWinPadMaskSet(lbl_1_bss_D8[0].winId, mask);
}

void fn_1_13E8(void)
{
    HuWinComKeyReset();
}

void fn_1_1408(s16 no)
{
    fn_1_13E8();
    switch (no) {
        case 1:
        case 2:
            HuWinExOpen(lbl_1_bss_D8[0].winId);
            break;
        case 3:
        case 4:
        case 5:
            HuWinExOpen(lbl_1_bss_D8[0].winId);
            HuWinExOpen(lbl_1_bss_D8[1].winId);
            break;
        case 6:
        case 7:
            HuWinExOpen(lbl_1_bss_D8[0].winId);
            break;
        case 8:
        case 9:
        case 10:
            HuWinExOpen(lbl_1_bss_D8[0].winId);
            HuWinExOpen(lbl_1_bss_D8[1].winId);
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
            HuWinExOpen(lbl_1_bss_D8[0].winId);
            break;
        case 100:
        case 101:
            HuWinExOpen(lbl_1_bss_D8[2].winId);
            break;
        case 102:
            HuWinExOpen(lbl_1_bss_D8[1].winId);
            break;
    }
}

void fn_1_1528(s16 no)
{
    switch (no) {
        case 1:
        case 2:
            HuWinExClose(lbl_1_bss_D8[0].winId);
            break;
        case 3:
        case 4:
        case 5:
            HuWinExClose(lbl_1_bss_D8[0].winId);
            HuWinExClose(lbl_1_bss_D8[1].winId);
            break;
        case 6:
        case 7:
            HuWinExClose(lbl_1_bss_D8[0].winId);
            break;
        case 8:
        case 9:
        case 10:
            HuWinExClose(lbl_1_bss_D8[0].winId);
            HuWinExClose(lbl_1_bss_D8[1].winId);
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
            HuWinExClose(lbl_1_bss_D8[0].winId);
            break;
        case 100:
        case 101:
            HuWinExClose(lbl_1_bss_D8[2].winId);
            break;
        case 102:
            HuWinExClose(lbl_1_bss_D8[1].winId);
            break;
    }
    fn_1_13E8();
}

s16 fn_1_1648(s16 no)
{
    s16 num;
    s16 result = 0;
    s16 i;
    s16 insertNo[4] = { 0, 1, 2, 3 };

    fn_1_45BC();
    switch (no) {
        case 1:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(0));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 2:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(1));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 3:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[1].winId, MESSNUM(MESS_SYS_GUIDE, 2));
            HuWinMesWait(lbl_1_bss_D8[1].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 0);
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(2));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 1);
            break;
        case 4:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[1].winId, MESSNUM(MESS_SYS_GUIDE, 2));
            HuWinMesWait(lbl_1_bss_D8[1].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 0);
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(3));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 1);
            break;
        case 5:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[1].winId, MESSNUM(MESS_SYS_GUIDE, 2));
            HuWinMesWait(lbl_1_bss_D8[1].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 0);
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(4));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 1);
            break;
        case 6:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(5));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            result = HuWinChoiceGet(lbl_1_bss_D8[0].winId, -1);
            return result;
        case 7:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(6));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 8:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[1].winId, MESSNUM(MESS_SYS_GUIDE, 2));
            HuWinMesWait(lbl_1_bss_D8[1].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 0);
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(7));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 1);
            break;
        case 9:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[1].winId, MESSNUM(MESS_SYS_GUIDE, 2));
            HuWinMesWait(lbl_1_bss_D8[1].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 0);
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(8));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 1);
            break;
        case 10:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[1].winId, MESSNUM(MESS_SYS_GUIDE, 2));
            HuWinMesWait(lbl_1_bss_D8[1].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 0);
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(9));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            HuWinMesSpeedSet(lbl_1_bss_D8[0].winId, 1);
            break;
        case 11:
            fn_1_13E8();
            fn_1_1334();
            if (MgGameNo == 3) {
                HuWinInsertMesSet(lbl_1_bss_D8[0].winId, MESS(11), 0);
            }
            else if (MgGameNo == 5) {
                HuWinInsertMesSet(lbl_1_bss_D8[0].winId, MESS(12), 0);
            }
            else {
                HuWinInsertMesSet(lbl_1_bss_D8[0].winId, MESS(13), 0);
            }
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(10));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 12:
            fn_1_13E8();
            fn_1_1334();
            HuWinInsertMesSet(lbl_1_bss_D8[0].winId, MgDataTbl[MgModeWork[MgModePlayNum]].nameMes, 0);
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(14));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 13:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(15));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            result = HuWinChoiceGet(lbl_1_bss_D8[0].winId, -1);
            return result;
        case 14:
        case 15:
            fn_1_13E8();
            fn_1_1334();
            for (i = 0, num = 0; i < 4; i++) {
                result = fn_1_BA94(i);
                if (result >= 0) {
                    HuWinInsertMesSet(lbl_1_bss_D8[0].winId, lbl_1_data_0[result], insertNo[num]);
                    num++;
                }
            }
            if (num == 0) {
                HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(19));
            }
            else if (num == 1) {
                HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(16));
            }
            else if (num == 2) {
                HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(17));
            }
            else {
                HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(18));
            }
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 16:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(20));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 17:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(21));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 171:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(23));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 172:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(22));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 18:
            fn_1_13E8();
            fn_1_1334();
            for (i = 0, num = 0; i < 4; i++) {
                result = fn_1_BAEC(i);
                if (result >= 0) {
                    HuWinInsertMesSet(lbl_1_bss_D8[0].winId, lbl_1_data_0[result], insertNo[num]);
                    num++;
                }
            }
            if (num != 0) {
                if (num == 1) {
                    HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(24));
                }
                else if (num == 2) {
                    HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(25));
                }
                else {
                    HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(26));
                }
            }
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 19:
            fn_1_13E8();
            fn_1_1334();
            HuWinAttrSet(lbl_1_bss_D8[0].winId, HUWIN_ATTR_NOCANCEL);
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(27));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            result = HuWinChoiceGet(lbl_1_bss_D8[0].winId, -1);
            HuWinAttrReset(lbl_1_bss_D8[0].winId, HUWIN_ATTR_NOCANCEL);
            return result;
        case 20:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(28));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 21:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(29));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 22:
            fn_1_13E8();
            fn_1_1334();
            HuWinMesSet(lbl_1_bss_D8[0].winId, MESS(30));
            HuWinMesWait(lbl_1_bss_D8[0].winId);
            break;
        case 100:
            HuWinMesSet(lbl_1_bss_D8[2].winId, MESSNUM(MESS_SYS_GUIDE, 3));
            HuWinMesWait(lbl_1_bss_D8[2].winId);
            break;
        case 101:
            HuWinMesSet(lbl_1_bss_D8[2].winId, MESSNUM(MESS_SYS_GUIDE, 0));
            HuWinMesWait(lbl_1_bss_D8[2].winId);
            break;
        case 102:
            HuWinMesSet(lbl_1_bss_D8[1].winId, MESSNUM(MESS_SYS_GUIDE, 2));
            HuWinMesWait(lbl_1_bss_D8[1].winId);
            break;
    }
    return 0;
}

void fn_1_2F10(s16 no, s16 playerNo)
{
    HuWinExOpen(lbl_1_bss_A8[no].winId);
    HuWinMesSet(lbl_1_bss_A8[no].winId, lbl_1_data_0[GwPlayerConf[playerNo].charNo]);
}

void fn_1_2FA0(s16 no, HuVecF *pos)
{
    HuWinPriSet(lbl_1_bss_A8[no].winId, 0);
    HuWinPosSet(lbl_1_bss_A8[no].winId, pos->x, pos->y);
}

void fn_1_3018(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        HuWinExClose(lbl_1_bss_A8[i].winId);
    }
}

void fn_1_3070(HUWINID winId, u32 mess, s16 c)
{
    s16 i;

    for (i = 0; i < 38; i++) {
        if (mess == lbl_1_data_38[i].mess && c == lbl_1_data_38[i].c && lbl_1_data_38[i].seId >= 0) {
            HuAudFXPlayPan(lbl_1_data_38[i].seId, lbl_1_data_200);
            fn_1_45BC();
        }
    }
}

void fn_1_314C(s16 pan)
{
    if (pan < 32) {
        pan = 32;
    }
    if (pan > 96) {
        pan = 96;
    }
    lbl_1_data_200 = pan;
}
