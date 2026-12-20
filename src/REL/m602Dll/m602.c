#include "REL/m602Dll/m602.h"
#include "math.h"

typedef void (*VoidFunc)(void);

extern const VoidFunc _ctors[];

extern const VoidFunc _dtors[];

/* CodeWarrior emits .bss in reverse definition order. */
s16 lbl_1_bss_10;


s32 lbl_1_bss_C;

OMOBJMAN *lbl_1_bss_8;

s16 lbl_1_bss_4;

s16 lbl_1_bss_2;

s16 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    MGSEQ_TIMER_RIGHT,
    fn_1_10C,
    fn_1_210,
    fn_1_278,
    fn_1_2AC,
    fn_1_7B8,
    fn_1_8F0,
    fn_1_A5C,
    NULL,
    fn_1_AB8,
};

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
    lbl_1_bss_8 = omInitObjMan(300, 0x1000);
    omGameSysInit(lbl_1_bss_8);
    MgSeqCreatePrio(&lbl_1_data_0, 2000);
    MgSeqModeDelaySet(2, -1);
    MgSeqModeDelaySet(7, -1);
}

void fn_1_10C(s16 mode, s16 frameNo)
{
    lbl_1_bss_10 = 0;
    fn_1_AD8();
    {
        HuVecF pos = { 0.0f, 5000.0f, 1.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowCreate(30.0f, 20.0f, 5000.0f);
        Hu3DShadowTPLvlSet(0.5f);
        Hu3DShadowPosSet(&pos, &up, &target);
    }
    fn_1_411C();
    fn_1_179C();
    fn_1_5254();
    fn_1_9ED8();
    fn_1_A074();
    lbl_1_bss_C = HuAudBGMPlay(83);
    MgSeqModeNext();
}

void fn_1_210(s16 mode, s16 frameNo)
{
    u8 doneF;
    u8 unused;

    doneF = fn_1_D54(frameNo);
    unused = fn_1_5C7C(frameNo);
    fn_1_A648(frameNo);
    fn_1_4AAC();
    if (doneF) {
        fn_1_6078();
        MgSeqModeNext();
    }
}

void fn_1_278(s16 mode, s16 frameNo)
{
    lbl_1_bss_10 = 1;
    fn_1_A81C();
    fn_1_4AAC();
}

void fn_1_2AC(s16 mode, s16 frameNo)
{
    s16 result;
    s16 no;
    s16 target;

    if (lbl_1_bss_10 == 1) {
        if (frameNo == 0) {
            fn_1_A78C();
        }
        lbl_1_bss_10 = 0;
        lbl_1_bss_0 = 0;
        fn_1_2998();
        fn_1_22DC();
        fn_1_61E0();
        HuAudFXPlay(1571);
    } else if (lbl_1_bss_10 == 0) {
        fn_1_22DC();
        fn_1_61E0();
        if (fn_1_2E3C(0) == 2 && fn_1_2E3C(1) == 2 && fn_1_2E3C(2) == 2) {
            lbl_1_bss_10 = 1;
            fn_1_9F34();
            lbl_1_bss_10 = 2;
            lbl_1_bss_0 = 0;
            HuAudFXPlay(1578);
        }
    } else if (lbl_1_bss_10 == 2) {
        fn_1_22DC();
        fn_1_647C();
        if (fn_1_9FD8() != 0 || fn_1_4F90() != 0) {
            lbl_1_bss_10 = 3;
            lbl_1_bss_0 = 0;
        }
    } else if (lbl_1_bss_10 == 3) {
        if (lbl_1_bss_0 == 2) {
            fn_1_A034();
        }
        if (lbl_1_bss_0 == 60) {
            result = fn_1_2B28();
            if (result == 0) {
                HuAudFXPanning(HuAudFXPlay(1572), 32);
            } else if (result == 1) {
                HuAudFXPanning(HuAudFXPlay(1572), 64);
            } else {
                HuAudFXPanning(HuAudFXPlay(1572), 96);
            }
        }
        if (lbl_1_bss_0 > 150) {
            lbl_1_bss_10 = 4;
            lbl_1_bss_0 = 0;
        }
        fn_1_22DC();
        fn_1_6DB8();
    } else if (lbl_1_bss_10 == 4) {
        if ((fn_1_2E3C(0) & 3) && (fn_1_2E3C(1) & 3) && (fn_1_2E3C(2) & 3)) {
            if (lbl_1_bss_0 == 1) {
                fn_1_6F00();
                target = fn_1_2D5C();
                result = fn_1_5048();
                if (result >= 0) {
                    no = fn_1_502C(result);
                    if (target == no) {
                        fn_1_8D90(result, 1);
                        no = fn_1_50D4(result);
                        fn_1_A914(result, no);
                        lbl_1_bss_2 = fn_1_4A80();
                    } else {
                        fn_1_8D90(result, 0);
                    }
                } else {
                    fn_1_8D90(-1, 0);
                }
            }
            fn_1_22DC();
            result = fn_1_6F14();
            if (result < 0 && lbl_1_bss_2 <= 0) {
                fn_1_4A98();
                lbl_1_bss_10 = 5;
                lbl_1_bss_0 = 0;
            }
        } else {
            fn_1_22DC();
            fn_1_6DB8();
            lbl_1_bss_0 = 0;
        }
    } else if (lbl_1_bss_10 == 5) {
        if (fn_1_178C() >= 10 || fn_1_5170() != 0) {
            if (lbl_1_bss_0 >= 30) {
                MgSeqModeNext();
                HuAudSStreamFadeOut(lbl_1_bss_C, 100);
                lbl_1_bss_0 = 0;
            }
            if (fn_1_51D4() >= 0) {
                fn_1_3908();
            }
        } else if (lbl_1_bss_0 >= 60) {
            lbl_1_bss_10 = 1;
            lbl_1_bss_0 = 0;
        }
    }
    fn_1_4AAC();
    fn_1_4CD0(frameNo);
    fn_1_A81C();
    fn_1_1428();
    fn_1_1778(frameNo);
    lbl_1_bss_0++;
    lbl_1_bss_2--;
    if (lbl_1_bss_2 < 0) {
        lbl_1_bss_2 = 0;
    }
}

void fn_1_7B8(s16 mode, s16 frameNo)
{
    s16 winner[4];
    s16 i;
    s16 playerNo;

    playerNo = fn_1_51D4();
    if (frameNo == 1) {
        if (playerNo >= 0) {
            if (!_CheckFlag(0x1000F)) {
                GwPlayer[playerNo].mgCoinBonus = 10;
            }
            for (i = 0; i < 4; i++) {
                winner[i] = -1;
            }
            winner[playerNo] = fn_1_5238(playerNo);
            MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        } else {
            for (i = 0; i < 4; i++) {
                winner[i] = -1;
            }
            MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        }
    }
    if (playerNo >= 0) {
        fn_1_3908();
    }
    fn_1_22DC();
    fn_1_A81C();
    fn_1_4AAC();
}

void fn_1_8F0(s16 mode, s16 frameNo)
{
    s16 result;
    s16 playerNo;

    playerNo = fn_1_51D4();
    if (frameNo == 0) {
        lbl_1_bss_4 = 1;
    }
    fn_1_A81C();
    if (playerNo >= 0) {
        if (frameNo < 60) {
            result = fn_1_8E64(frameNo);
        }
        result = 0;
        if (frameNo < lbl_1_bss_4) {
            result = fn_1_34A4(frameNo);
            if (result > 0) {
                lbl_1_bss_4 = frameNo + 1;
            } else {
                lbl_1_bss_4 = frameNo + 2;
            }
        }
        if (result == -1) {
            fn_1_AB68(1);
            fn_1_9480(1);
            fn_1_48B4();
            fn_1_90B4();
            MgSeqModeNext();
        }
    } else if (frameNo == 0) {
        fn_1_2BB0(135, 3);
    } else if (frameNo < 135) {
        fn_1_22DC();
    } else {
        fn_1_22DC();
        result = fn_1_8E64(frameNo - 135);
        if (result != 0) {
            fn_1_90B4();
            MgSeqModeNext();
        }
    }
    fn_1_4AAC();
}

void fn_1_A5C(s16 mode, s16 frameNo)
{
    s16 playerNo;

    playerNo = fn_1_51D4();
    fn_1_A81C();
    fn_1_AB68(0);
    fn_1_9480(0);
    if (playerNo >= 0) {
        fn_1_34A4(1);
    }
    fn_1_9378();
    fn_1_4AAC();
}

void fn_1_AB8(s16 mode, s16 frameNo)
{
    fn_1_22A0();
}
