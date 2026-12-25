#define HuAudSStreamFadeOut HuAudSStreamFadeOut_proto
/* HuPrcVSleep is called without a prototype */
#define HuPrcVSleep HuPrcVSleep_proto
#include "REL/mikeactdll.h"
#include "math.h"
#include "stdio.h"
#undef HuPrcVSleep
int HuPrcVSleep();
#undef HuAudSStreamFadeOut
int HuAudSStreamFadeOut();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_6C;
u16 lbl_1_bss_6A;
u16 lbl_1_bss_68; /* step of the game mode */
u16 lbl_1_bss_66; /* frames of the step */
u16 lbl_1_bss_64;
HUMC_CONTEXTID lbl_1_bss_5A[5];
s16 lbl_1_bss_58; /* context listened for */
HUMC_CONTEXT_CALLBACK lbl_1_bss_54; /* its callback */
u32 lbl_1_bss_50; /* words on the screen */
s16 lbl_1_bss_4E; /* number of them */
s16 lbl_1_bss_4C; /* the same four, saved */
HUMC_CONTEXT_CALLBACK lbl_1_bss_48;
u32 lbl_1_bss_44;
s16 lbl_1_bss_40;
MGTIMER *lbl_1_bss_3C;
u16 lbl_1_bss_3A;
u16 lbl_1_bss_38;
u16 lbl_1_bss_36; /* 0 play, 1 waits for the first word, 2 heard it */
u16 lbl_1_bss_34;
s32 lbl_1_bss_30;
HUWINID lbl_1_bss_2C;
char lbl_1_bss_28[4];
MIKE_MAP_FUNC lbl_1_bss_24;
MIKE_MAP_FUNC lbl_1_bss_20;
HUMC_CONTEXT_CALLBACK lbl_1_bss_1C;
HUPROCESS *lbl_1_bss_18;
BOOL lbl_1_bss_14; /* paused */
BOOL lbl_1_bss_10; /* pause allowed */
s16 lbl_1_bss_E; /* answers in the pause window */
s16 lbl_1_bss_C;
BOOL lbl_1_bss_8; /* the answer was spoken */
s32 lbl_1_bss_4; /* pad that opened the pause */
s32 lbl_1_bss_0; /* not used */

/* .data 0x0 */
MIKE_MODE_FUNC lbl_1_data_0[] = {
    fn_1_634,
    fn_1_A10,
    fn_1_AC8,
    fn_1_B4C,
};

char *lbl_1_data_58[MIKE_MAP_MAX] = {
    "/mic/ctx/mgg_map1_words",
    "/mic/ctx/mgg_map2_words",
    "/mic/ctx/mgg_map3_words",
};

HuVecF lbl_1_data_64[MIKE_PLAYER_MAX] = {
    { 50000.0f, 0.0f, 0.0f },
    { 49850.0f, 0.0f, -300.0f },
    { 49650.0f, 0.0f, -300.0f },
    { 50200.0f, 0.0f, -300.0f },
};

OM_CAMERA_VIEW lbl_1_data_94 = { { 50000.0f, 100.0f, -150.0f }, { -30.62f, 0.0f, 0.0f }, 2500.0f };

s16 lbl_1_data_B0[MIKE_MAP_MAX] = { 107, 108, 109 };

void SLSaveModeExec(); /* called unprototyped: game/saveload.h stays out of this file */

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    lbl_1_bss_6C = MgActorObjectSetup();
    HuPrcChildCreate(fn_1_534, 3000, 0x4000, 0, lbl_1_bss_6C);
    HuPrcChildCreate(fn_1_320, 2000, 0x4000, 0, lbl_1_bss_6C);
    lbl_1_bss_34 = GWSubGameNoGet();
    if (lbl_1_bss_34 > 2) {
        lbl_1_bss_34 = 0;
    }
    GWSubGameNoSet(lbl_1_bss_34);
    lbl_1_bss_6A = 0;
    lbl_1_bss_68 = 0;
    lbl_1_bss_24 = NULL;
    lbl_1_bss_20 = NULL;
}

void fn_1_1C0(void)
{
    fn_1_4518(NULL);
    fn_1_45A0(NULL);
    fn_1_3208();
    fn_1_101C0(lbl_1_bss_34);
    fn_1_3FC4();
    fn_1_D950();
    fn_1_1998();
    fn_1_E308();
    fn_1_598();
    fn_1_F1F8();
    fn_1_20E8();
}

void fn_1_220(void)
{
    fn_1_1AE4();
    MgTimerKill(lbl_1_bss_3C);
}

void fn_1_250(OMOBJ *obj)
{
    MIKE_MAP_FUNC func;

    if (lbl_1_bss_24) {
        func = lbl_1_bss_24;
        func();
    }
    MgActorExec();
    if (lbl_1_bss_20) {
        func = lbl_1_bss_20;
        func();
    }
    HuPadBtn[0] = lbl_1_bss_3A;
    HuPadBtnDown[0] = lbl_1_bss_38;
}

void fn_1_300(MIKE_MAP_FUNC func)
{
    lbl_1_bss_24 = func;
}

void fn_1_310(MIKE_MAP_FUNC func)
{
    lbl_1_bss_20 = func;
}

void fn_1_320(void)
{
    OSTick tick;
    OSTick oldTick;

    fn_1_1C0();
    omAddObjEx(lbl_1_bss_6C, 0x2000, 0, 0, OM_GRP_NONE, fn_1_250);
    lbl_1_bss_30 = 0;
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    tick = OSGetTick();
    fn_1_3150(lbl_1_data_B0[lbl_1_bss_34]);
    fn_1_30A0(&lbl_1_bss_F0->pos, 0x536);
    while (!omSysExitReq) {
        if (lbl_1_bss_6A >= 4) {
            break;
        }
        lbl_1_data_0[lbl_1_bss_6A]();
        lbl_1_bss_30++;
        HuPrcVSleep();
        oldTick = tick;
        tick = OSGetTick();
    }
    fn_1_5AD8(lbl_1_bss_C4[0], 0);
    HuAudFadeOut(1000);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    fn_1_220();
    SLSaveModeExec(0);
    if (lbl_1_bss_6A == 4) {
        omOvlReturnEx(0, 1);
    } else {
        omOvlReturnEx(1, 1);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_534(void)
{
    while (!omSysExitReq) {
        lbl_1_bss_3A = HuPadBtn[0];
        lbl_1_bss_38 = HuPadBtnDown[0];
        HuPrcVSleep();
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_598(void)
{
    lbl_1_bss_3C = MgTimerCreate(1);
    MgTimerPosSet(lbl_1_bss_3C, 87.0f, 84.0f);
    MgTimerParamSet(lbl_1_bss_3C, 0, 0x8C9F, GWMikeActRecordGet(lbl_1_bss_34));
    MgTimerRecordDispOff(lbl_1_bss_3C);
}

void fn_1_634(void)
{
    s32 i;
    HuVecF pos;

    switch (lbl_1_bss_68) {
        case 0:
            if (lbl_1_bss_F0->actor->colGroundAttr & 0x407F) {
                for (i = 0; i < MIKE_PLAYER_MAX; i++) {
                    MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 4);
                }
                lbl_1_bss_66 = 0;
                MgActorGravitySet(lbl_1_bss_F0->actor, 130.0f);
                lbl_1_bss_68++;
            }
            break;
        case 1:
            if (lbl_1_bss_C4[0]->mgPlayer->mode == 0) {
                lbl_1_bss_68++;
            }
            if (lbl_1_bss_34 != 0) {
                fn_1_F2D8(1);
                lbl_1_bss_68 = 4;
            }
            break;
        case 2:
            pos = lbl_1_data_2E0[0];
            pos.x += 100.0f;
            if (MgPlayerVecChase(lbl_1_bss_C4[0]->mgPlayer, &pos, 5.0f, 5.0f)) {
                lbl_1_bss_66 = 0;
                fn_1_1B40(2, NULL);
                fn_1_1E1C(0x250000, 1);
                lbl_1_bss_68++;
            }
            break;
        case 3:
            if (lbl_1_bss_C4[0]->mode == 3) {
                lbl_1_bss_68 = 99;
            }
            if (lbl_1_bss_66 == 0) {
                fn_1_F2D8(1);
                fn_1_F370(0x240000, 180);
                HuAudFXPlay(952);
            } else if (lbl_1_bss_66 == 180) {
                fn_1_F370(0x240001, 180);
            } else if (lbl_1_bss_66 == 360) {
                fn_1_F420(0x240021, 180);
                for (i = 1; i < MIKE_PLAYER_MAX; i++) {
                    MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 5);
                }
            } else if (lbl_1_bss_66 == 540) {
                lbl_1_bss_68 = 99;
            }
            lbl_1_bss_66++;
            break;
        case 4:
            fn_1_1B40(2, NULL);
            fn_1_1E1C(0x250000, 1);
        case 99:
            fn_1_F598();
            fn_1_2164(TRUE);
            fn_1_45C4(lbl_1_bss_C4[0], MIKE_PLAYER_STOP);
            MgPlayerAttrReset(lbl_1_bss_C4[0]->mgPlayer, MGPLAYER_ATTR_COMSTK);
            fn_1_E648(1);
            MgTimerRecordDispOn(lbl_1_bss_3C);
            lbl_1_bss_68 = 0;
            lbl_1_bss_6A = 1;
            break;
    }
}

void fn_1_A10(void)
{
    HuVecF pos;

    if (lbl_1_bss_F0->player) {
        MgActorPosGet(lbl_1_bss_F0->player->mgPlayer->actor, &pos);
        if (pos.x > 0.0f) {
            GameMesCreate(2, 0);
            omSysPauseEnable(TRUE);
            MgTimerModeOnSet(lbl_1_bss_3C, 0);
            HuAudFXPlay(13);
            HuAudFXPlay(950);
            lbl_1_bss_6A = 2;
        }
    }
}

void fn_1_AC8(void)
{
    HuVecF pos;

    if (lbl_1_bss_F0->player) {
        MgActorPosGet(lbl_1_bss_F0->player->mgPlayer->actor, &pos);
        if (pos.x > 49000.0f) {
            HuAudFXPlay(13);
            lbl_1_bss_6A = 3;
        }
    }
}

void fn_1_B4C(void)
{
    s32 starTbl[MIKE_MAP_MAX][4] = {
        { 0, 1, 2, 3 },
        { 0, 2, 4, 6 },
        { 0, 3, 6, 10 },
    };
    s32 i;
    HUWIN *winP;
    s32 rank;
    s32 value;
    float ofsY;
    OM_CAMERA_VIEW view;
    HuVecF pos;

    switch (lbl_1_bss_68) {
        case 0:
            HuAudSStreamFadeOut(0, 200);
            HuAudFXPlay(950);
            GameMesCreate(2, 1);
            MgTimerModeOffSet(lbl_1_bss_3C);
            fn_1_F370(0x240020, 0);
            fn_1_10770(1);
            HuMCSelWinKill();
            fn_1_2164(FALSE);
            MgActorColMapMaskSet(1, 0);
            fn_1_1BF4();
            lbl_1_bss_66 = 0;
            lbl_1_bss_68++;
            break;
        case 1:
            if (lbl_1_bss_66++ == 120) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                lbl_1_bss_68++;
            }
            break;
        case 2:
            if (WipeCheck()) {
                break;
            }
            lbl_1_bss_C4[0]->level = 0;
            ofsY = (lbl_1_bss_34 == 2) ? 300.0f : 0.0f;
            fn_1_E648(0);
            MgTimerPosSet(lbl_1_bss_3C, 288.0f, 84.0f);
            fn_1_F2D8(0);
            view = lbl_1_data_94;
            view.center.y += ofsY;
            omCameraViewSet(&view);
            fn_1_36E4(1);
            pos.x = 200.0f + lbl_1_data_64[3].x;
            pos.y = 50.0f + ofsY;
            pos.z = -500.0f;
            Hu3DModelPosSetV(lbl_1_bss_1B8[lbl_1_bss_1B4].mdlId, &pos);
            fn_1_10770(0);
            fn_1_45B0(lbl_1_bss_C4[0], MIKE_PLAYER_STOP);
            MgPlayerAttrSet(lbl_1_bss_C4[0]->mgPlayer, MGPLAYER_ATTR_COMSTK);
            for (i = 0; i < MIKE_PLAYER_MAX; i++) {
                Hu3DModelAttrReset(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, HU3D_ATTR_DISPOFF);
                pos = lbl_1_data_64[i];
                pos.y += ofsY;
                MgPlayerSpawn(lbl_1_bss_C4[i]->mgPlayer, &pos);
                MgActorRotYSet(lbl_1_bss_C4[i]->mgPlayer->actor, 0.0f);
                MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 0);
                if (i != 0) {
                    fn_1_665C(lbl_1_bss_C4[i], 0);
                }
            }
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
            lbl_1_bss_68++;
            break;
        case 3:
            if (!WipeCheck()) {
                MgTimerRecordSet(lbl_1_bss_3C, -1);
                if (GWMikeActRecordGet(lbl_1_bss_34) > MgTimerValueGet(lbl_1_bss_3C)) {
                    GWMikeActRecordSet(lbl_1_bss_34, MgTimerValueGet(lbl_1_bss_3C));
                    lbl_1_bss_64 = GameMesCreate(14, MgTimerValueGet(lbl_1_bss_3C));
                    HuAudJinglePlay(66);
                }
                GWBankStarAdd(1);
                lbl_1_bss_68++;
            }
            break;
        case 4:
            if (!GameMesStatGet(lbl_1_bss_64)) {
                lbl_1_bss_66 = 0;
                lbl_1_bss_68++;
            }
            break;
        case 5:
            if (lbl_1_bss_66++ == 60) {
                HuAudJinglePlay(39);
                MgPlayerModeSet(lbl_1_bss_C4[0]->mgPlayer, 6);
                for (i = 1; i < MIKE_PLAYER_MAX; i++) {
                    MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 5);
                }
                lbl_1_bss_66 = 0;
                lbl_1_bss_68++;
            }
            break;
        case 6:
            if (HuAudSStreamStatGet(2) == 0) {
                HuAudBGMPlay(48);
                HuAudFXPlay(950);
                lbl_1_bss_2C = HuWinExCreateFrame(-10000.0f, 372.0f, 544, 68, -1, 4);
                HuWinAttrSet(lbl_1_bss_2C, 0x800);
                HuWinExOpen(lbl_1_bss_2C);
                HuWinMesSet(lbl_1_bss_2C, 0x24001C);
                fn_1_10770(2);
                HuAudFXPlay(8);
                lbl_1_bss_66 = 0;
                lbl_1_bss_68++;
            }
            break;
        case 7:
            if (lbl_1_bss_66++ == 180) {
                lbl_1_bss_66 = 0;
                HuWinExClose(lbl_1_bss_2C);
                lbl_1_bss_68++;
            }
            break;
        case 8:
            i = MgTimerValueGet(lbl_1_bss_3C);
            if (i >= 10800) {
                rank = 0;
                lbl_1_bss_68 = 98;
                break;
            }
            if (i >= 9000) {
                rank = 1;
            } else if (i >= 7200) {
                rank = 2;
            } else {
                rank = 3;
            }
            lbl_1_bss_2C = HuWinExCreateFrame(-10000.0f, 372.0f, 544, 68, -1, 4);
            HuWinAttrSet(lbl_1_bss_2C, 0x800);
            HuWinAttrSet(lbl_1_bss_2C, 0x10);
            HuWinExOpen(lbl_1_bss_2C);
            for (i = 0; i < 3; i++) {
                lbl_1_bss_28[i] = 0;
            }
            sprintf(lbl_1_bss_28, "%d", starTbl[lbl_1_bss_34][rank]);
            HuWinInsertMesSet(lbl_1_bss_2C, (u32)lbl_1_bss_28, 0);
            switch (rank) {
                case 1:
                    HuWinMesSet(lbl_1_bss_2C, 0x240024);
                    break;
                case 2:
                    HuWinMesSet(lbl_1_bss_2C, 0x240023);
                    break;
                case 3:
                    HuWinMesSet(lbl_1_bss_2C, 0x240022);
                    break;
            }
            GWBankStarAdd(starTbl[lbl_1_bss_34][rank]);
            HuAudFXPlay(8);
            lbl_1_bss_68++;
            break;
        case 9:
            if (lbl_1_bss_66++ == 180) {
                HuWinExClose(lbl_1_bss_2C);
                lbl_1_bss_68 = 98;
            }
            break;
        case 98:
            HuAudFXPlay(950);
            lbl_1_bss_2C = HuWinExCreateFrame(-10000.0f, 372.0f, 544, 68, -1, 4);
            HuWinAttrSet(lbl_1_bss_2C, 0x800);
            HuWinAttrSet(lbl_1_bss_2C, 0x4010);
            HuWinPadMaskSet(lbl_1_bss_2C, 1);
            HuWinExOpen(lbl_1_bss_2C);
            HuWinMesSet(lbl_1_bss_2C, 0x24001D);
            fn_1_10770(0);
            HuMCSessionKill(0);
            lbl_1_bss_68 = 99;
            break;
        case 99:
            winP = &winData[lbl_1_bss_2C];
            fn_1_1B40(4, fn_1_2FB4);
            HuWinChoiceSet(lbl_1_bss_2C, -1);
            lbl_1_bss_C = -1;
            lbl_1_bss_8 = TRUE;
            while (lbl_1_bss_C == -1) {
                value = HuWinStatGet(lbl_1_bss_2C);
                if (value == 0) {
                    lbl_1_bss_8 = FALSE;
                    lbl_1_bss_C = winP->choice;
                }
                HuPrcVSleep();
            }
            fn_1_1BF4();
            if (lbl_1_bss_8) {
                if (winP->choice != lbl_1_bss_C) {
                    winP->choice = lbl_1_bss_C;
                    HuAudFXPlay(0);
                    HuPrcSleep(30);
                }
                HuAudFXPlay(2);
            }
            HuPrcSleep(30);
            lbl_1_bss_6A = (lbl_1_bss_C == 0) ? 4 : 5;
            HuWinKill(lbl_1_bss_2C);
            break;
    }
}

void fn_1_17C4(HUMC_RESPONSE *resp)
{
    s16 word;

    if ((resp->result == HUMC_RESPONSE_OVERLOAD || resp->result == HUMC_RESPONSE_ABNORMCOND) && HuMCMicGet() != 2 && !lbl_1_bss_14) {
        HuAudFXPlay(954);
        fn_1_F4F4(0x24001E);
    }
    if (resp->result == HUMC_RESPONSE_READY && resp->nbrWords != 0) {
        if (lbl_1_bss_1C) {
            if (fn_1_1C5C() == 1 && resp->itemP[0] == (lbl_1_bss_34 != 2 ? 5 : 6)) {
                fn_1_21A0();
            }
            lbl_1_bss_1C(resp);
            return;
        }
        if (HuMCMicGet() != 2 && resp->itemP[0] == (fn_1_1C5C() == 2 ? 1 : 7)) {
            fn_1_21A0();
            return;
        }
        switch (lbl_1_bss_36) {
            case 0:
                word = resp->itemP[0];
                fn_1_55E8(lbl_1_bss_B8, word);
                break;
            case 1:
                word = (HuMCMicGet() == 2) ? 0 : 6;
                if (resp->itemP[0] == word) {
                    lbl_1_bss_36 = 2;
                    return;
                }
                break;
        }
    }
}

void fn_1_1998(void)
{
    HuMCInit(0);
    HuMCSessionSet(0);
    lbl_1_bss_5A[0] = HuMCContextCreate("/mic/ctx/mgg_words");
    lbl_1_bss_5A[1] = HuMCContextCreate(lbl_1_data_58[lbl_1_bss_34]);
    lbl_1_bss_5A[2] = HuMCContextCreate("/mic/ctx/mgg_star");
    lbl_1_bss_5A[3] = HuMCContextCreate("/mic/ctx/mgg_pause");
    lbl_1_bss_5A[4] = HuMCContextCreate("/mic/ctx/mic_yesno");
    lbl_1_bss_1C = NULL;
    lbl_1_bss_58 = -1;
    lbl_1_bss_54 = NULL;
    lbl_1_bss_50 = -1;
    lbl_1_bss_4E = -1;
    lbl_1_bss_4C = -1;
    lbl_1_bss_48 = NULL;
    lbl_1_bss_44 = -1;
    lbl_1_bss_40 = -1;
}

void fn_1_1AE4(void)
{
    s32 i;

    HuMCListenerKill();
    for (i = 0; i < 5; i++) {
        HuMCContextKill(lbl_1_bss_5A[i]);
    }
    HuMCSessionClose();
    HuMCClose();
}

void fn_1_1B40(s16 ctxNo, HUMC_CONTEXT_CALLBACK func)
{
    lbl_1_bss_1C = func;
    HuMCListenerCreate(lbl_1_bss_5A[ctxNo], fn_1_17C4, 0);
    if (lbl_1_bss_50 == -1) {
        HuMCSelWinCreate(HUMC_SEL_POS_RIGHT, HUMC_SEL_POS_BOTTOM);
    }
    lbl_1_bss_58 = ctxNo;
    lbl_1_bss_54 = func;
}

void fn_1_1BF4(void)
{
    HuMCSessionKill(0);
    HuMCListenerKill();
    lbl_1_bss_58 = -1;
    lbl_1_bss_54 = NULL;
    lbl_1_bss_50 = -1;
    lbl_1_bss_4E = -1;
}

s16 fn_1_1C5C(void)
{
    return lbl_1_bss_58;
}

void fn_1_1C6C(void)
{
    lbl_1_bss_4C = lbl_1_bss_58;
    lbl_1_bss_48 = lbl_1_bss_54;
    lbl_1_bss_44 = lbl_1_bss_50;
    lbl_1_bss_40 = lbl_1_bss_4E;
}

void fn_1_1CD0(void)
{
    if (lbl_1_bss_4C != -1) {
        fn_1_1B40(lbl_1_bss_4C, lbl_1_bss_48);
    }
    if (lbl_1_bss_44 != -1) {
        fn_1_1E1C(lbl_1_bss_44, lbl_1_bss_40);
    }
    lbl_1_bss_4C = -1;
    lbl_1_bss_48 = NULL;
    lbl_1_bss_44 = -1;
    lbl_1_bss_40 = -1;
}

void fn_1_1E1C(u32 mesBase, s16 num)
{
    HuMCSelWinItemSet(mesBase, num, 0);
    lbl_1_bss_50 = mesBase;
    lbl_1_bss_4E = num;
}

void fn_1_1E78(void)
{
    lbl_1_bss_36 = 1;
    fn_1_1B40(0, NULL);
    fn_1_1E1C(0x250007, 1);
}

void fn_1_1F5C(void)
{
    lbl_1_bss_36 = 0;
}

BOOL fn_1_1F70(void)
{
    if (lbl_1_bss_36 != 2) {
        return FALSE;
    } else {
        return TRUE;
    }
}

void fn_1_1F94(void)
{
    fn_1_49D0(lbl_1_bss_B8);
    fn_1_45B0(lbl_1_bss_B8, MIKE_PLAYER_STOP);
}

void fn_1_1FD4(void)
{
    fn_1_49D0(lbl_1_bss_B8);
    fn_1_45C4(lbl_1_bss_B8, MIKE_PLAYER_STOP);
    fn_1_1B40(0, NULL);
    fn_1_1E1C(0x250001, 6);
    fn_1_34C0();
    fn_1_36E4(0);
    fn_1_1F5C();
}

void fn_1_20E8(void)
{
    lbl_1_bss_18 = HuPrcChildCreate(fn_1_2390, 65000, 0x2000, 0, lbl_1_bss_6C);
    HuPrcSetStat(lbl_1_bss_18, HU_PRC_STAT_PAUSE_ON);
    lbl_1_bss_14 = FALSE;
    fn_1_2164(FALSE);
}

void fn_1_2164(BOOL enableF)
{
    lbl_1_bss_10 = enableF;
    omSysPauseEnable(enableF);
}

void fn_1_21A0(void)
{
    if (WipeCheck() || omCurrentOvlGet() == DLL_NONE || GameMesStatGet(-1)) {
        return;
    }
    if (lbl_1_bss_10 && !lbl_1_bss_14) {
        omSysPauseCtrl(1);
    }
}

void fn_1_2220(void)
{
    HUPROCESS *proc;

    HuAudFXPlay(5);
    fn_1_1C6C();
    fn_1_1BF4();
    proc = HuPrcChildCreate(fn_1_2548, 65000, 0x2000, 0, lbl_1_bss_6C);
    HuPrcSetStat(proc, HU_PRC_STAT_PAUSE_ON | HU_PRC_STAT_UPAUSE_ON);
    if (omDBGSysKeyObj->work[1] != 0xFFFF) {
        lbl_1_bss_4 = omDBGSysKeyObj->work[1];
    } else {
        lbl_1_bss_4 = 0;
    }
    lbl_1_bss_14 = TRUE;
    omSysPauseEnable(FALSE);
}

void fn_1_2390(void)
{
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_10 && !lbl_1_bss_14 && omPauseChk()) {
            fn_1_2220();
            while (lbl_1_bss_14) {
                HuPrcVSleep();
            }
        }
    }
}

void fn_1_2548(void)
{
    GAMEMES mes;
    HUWINID winId[2];
    HUWIN *winP;
    s16 i;
    float value;

    for (i = 0; i < GAMEMES_SPR_MAX; i++) {
        mes.sprId[i] = mes.grpId[i] = -1;
    }
    GameMesStrWinCreate(&mes, 0x420010);
    for (i = 0; i < mes.charNum; i++) {
        HuSprPriSet(mes.grpId[0], i, 0);
    }
    winId[0] = HuWinExCreateFrame(-10000.0f, 132.0f, 340, 198, -1, 0);
    HuWinPriSet(winId[0], 5);
    HuWinDispOn(winId[0]);
    HuWinMesSpeedSet(winId[0], 0);
    HuWinMesSet(winId[0], 0x240018);
    winId[1] = HuWinExCreateFrame(-10000.0f, 346.0f, 340, 94, -1, 0);
    HuWinPriSet(winId[1], 5);
    HuWinDispOn(winId[1]);
    HuWinMesSpeedSet(winId[1], 0);
    HuWinMesSet(winId[1], 0x240019);
    HuWinAttrSet(winId[1], 0x10);
    HuWinPadMaskSet(winId[1], 1 << lbl_1_bss_4);
    for (i = 1; i <= 20; i++) {
        value = HuSin(4.5f * i);
        HuSprGrpPosSet(mes.grpId[0], 288.0f, 150.0f * value - 50.0f);
        HuWinPosSet(winId[0], 458.0f * value - 340.0f, 132.0f);
        HuWinPosSet(winId[1], 340.0f + -222.0f * value, 346.0f);
        HuPrcVSleep();
    }
    lbl_1_bss_E = -1;
    winP = &winData[winId[1]];
    while (lbl_1_bss_E == -1) {
        HuWinAttrSet(winId[1], 0x10);
        fn_1_1B40(3, fn_1_2FB4);
        HuWinChoiceSet(winId[1], -1);
        lbl_1_bss_8 = TRUE;
        while (lbl_1_bss_E == -1) {
            if (HuWinStatGet(winId[1]) == 0) {
                lbl_1_bss_8 = FALSE;
                lbl_1_bss_E = winP->choice;
            }
            if (HuPadBtnDown[lbl_1_bss_4] & PAD_BUTTON_START) {
                lbl_1_bss_E = 0;
            }
            HuPrcVSleep();
        }
        fn_1_1BF4();
        if (lbl_1_bss_E != 0) {
            if (lbl_1_bss_8) {
                if (winP->choice != lbl_1_bss_E) {
                    winP->choice = lbl_1_bss_E;
                    HuAudFXPlay(0);
                    HuPrcSleep(30);
                }
                HuAudFXPlay(2);
            }
            if (lbl_1_bss_E == 1) {
                HuWinMesSet(winId[1], 0x24001A);
            } else {
                HuWinMesSet(winId[1], 0x24001B);
            }
            HuWinAttrReset(winId[1], 0x10);
            fn_1_1B40(4, fn_1_2FB4);
            lbl_1_bss_C = -1;
            HuWinChoiceSet(winId[1], -1);
            lbl_1_bss_8 = TRUE;
            while (lbl_1_bss_C == -1) {
                if (HuWinStatGet(winId[1]) == 0) {
                    lbl_1_bss_8 = FALSE;
                    if (winP->choice == -1) {
                        lbl_1_bss_C = 1;
                    } else {
                        lbl_1_bss_C = winP->choice;
                    }
                }
                HuPrcVSleep();
            }
            fn_1_1BF4();
            if (lbl_1_bss_8) {
                if (winP->choice != lbl_1_bss_C) {
                    winP->choice = lbl_1_bss_C;
                    HuAudFXPlay(0);
                    HuPrcSleep(30);
                }
                HuAudFXPlay(2);
            }
            if (lbl_1_bss_C == 1) {
                HuWinMesSet(winId[1], 0x240019);
                lbl_1_bss_E = -1;
            } else {
                HuPrcSleep(30);
            }
        } else if (HuMCMicGet() != 2) {
        }
    }
    for (i = 1; i <= 10; i++) {
        value = HuCos(9.0f * i);
        HuSprGrpPosSet(mes.grpId[0], 288.0f, 150.0f * value - 50.0f);
        HuWinPosSet(winId[0], 458.0f * value - 340.0f, 132.0f);
        HuWinPosSet(winId[1], 340.0f + -222.0f * value, 346.0f);
        HuPrcVSleep();
    }
    fn_1_1BF4();
    HuWinKill(winId[0]);
    HuWinKill(winId[1]);
    HuSprGrpKill(mes.grpId[0]);
    omSysPauseEnable(TRUE);
    omSysPauseCtrl(0);
    if (lbl_1_bss_E > 0) {
        lbl_1_bss_6A = (lbl_1_bss_E == 1) ? 4 : 5;
    }
    fn_1_1CD0();
    lbl_1_bss_14 = FALSE;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_2FB4(HUMC_RESPONSE *resp)
{
    s16 ctxNo = fn_1_1C5C();

    if (ctxNo == 3) {
        lbl_1_bss_E = resp->itemP[0];
    } else if (ctxNo == 4) {
        lbl_1_bss_C = resp->itemP[0];
    }
}
