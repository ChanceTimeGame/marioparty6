#include "REL/m644dll/m644.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

int rand8(void);

OMOBJMAN *lbl_1_bss_0;

s16 lbl_1_data_0 = 1;
s16 lbl_1_data_2[4] = { -1, -1, -1, -1 };
s16 lbl_1_data_A = -1;
s32 lbl_1_data_C = -1;
s32 lbl_1_data_10 = -1;

MGSEQ_PARAM lbl_1_data_14 = {
    300,
    0,
    fn_1_234,
    fn_1_254,
    fn_1_2D4,
    fn_1_330,
    fn_1_334,
    fn_1_490,
    fn_1_4BC,
    fn_1_528,
    fn_1_52C,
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

OMOBJMAN *fn_1_A0(void)
{
    return lbl_1_bss_0;
}

void fn_1_B0(s16 grpNo)
{
    s32 i = 0;
    s32 winGrp;

    for (i = 0; i < 4; i++) {
        if (grpNo == GwPlayerConf[i].grpNo) {
            lbl_1_data_2[i] = GwPlayerConf[i].charNo;
        }
    }
    lbl_1_data_0 = 0;
    lbl_1_data_A = grpNo;
    if (lbl_1_data_2[0] != -1 && lbl_1_data_2[1] != -1 && lbl_1_data_2[2] != -1 && lbl_1_data_2[3] != -1) {
        winGrp = rand8() % 2;
        for (i = 0; i < 4; i++) {
            if (winGrp == GwPlayerConf[i].grpNo) {
                lbl_1_data_2[i] = -1;
            }
        }
        lbl_1_data_A = 1 - winGrp;
    }
}

s32 fn_1_224(void)
{
    return lbl_1_data_A;
}

void fn_1_234(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

void fn_1_254(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0) {
        lbl_1_data_10 = HuAudFXPlay(1974);
    }
    if (MgSeqFrameNoGet() == 170 && lbl_1_data_10 != -1) {
        HuAudFXFadeOut(lbl_1_data_10, 500);
    }
    if (MgSeqFrameNoGet() == 200) {
        MgSeqModeNext();
    }
}

void fn_1_2D4(s16 mode, s16 frameNo)
{
    if (lbl_1_data_C == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        lbl_1_data_C = HuAudSStreamPlay(0x4F);
    }
}

void fn_1_330(s16 mode, s16 frameNo) { }

void fn_1_334(s16 mode, s16 frameNo)
{
    s32 i;

    if (MgSeqFrameNoGet() == 0) {
        if (lbl_1_data_C != -1) {
            HuAudSStreamFadeOut(lbl_1_data_C, 100);
            lbl_1_data_C = -1;
        }
        if (lbl_1_data_0 != 0) {
            MgSeqDrawSet();
            fn_1_913C(0);
            fn_1_913C(1);
            fn_1_1124(0);
            fn_1_1124(1);
        }
        else {
            fn_1_913C(1 - lbl_1_data_A);
            fn_1_1124(1 - lbl_1_data_A);
            for (i = 0; i < 4; i++) {
                if (lbl_1_data_2[i] != -1) {
                    GWMgCoinBonusSet(i, 10);
                }
            }
            MgSeqWinnerSet(lbl_1_data_2[0], lbl_1_data_2[1], lbl_1_data_2[2], lbl_1_data_2[3]);
        }
    }
}

void fn_1_490(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() > 120) {
        MgSeqModeNext();
    }
}

void fn_1_4BC(s16 mode, s16 frameNo)
{
    s32 unused = 0;

    if (MgSeqFrameNoGet() == 0) {
        if (lbl_1_data_0 != 0) {
            fn_1_56D4(1 - lbl_1_data_A);
        }
        else {
            fn_1_559C(lbl_1_data_A);
        }
    }
}

void fn_1_528(s16 mode, s16 frameNo) { }

void fn_1_52C(s16 mode, s16 frameNo) { }

void ObjectSetup(void)
{
    lbl_1_bss_0 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_14);
    fn_1_1690();
    HuPrcChildCreate(fn_1_590, 0x220, 0x2000, 0, lbl_1_bss_0);
}

void fn_1_590(void)
{
    while (TRUE) {
        MgActorExec();
        HuPrcVSleep();
    }
}

