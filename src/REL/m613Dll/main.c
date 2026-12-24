#include "REL/m613Dll/m613.h"

typedef void (*VoidFunc)(void);

extern const VoidFunc _ctors[];

extern const VoidFunc _dtors[];

MGSEQ_PARAM lbl_1_data_270 = {
    30,
    MGSEQ_TIMER_TOP,
    fn_1_10890,
    fn_1_109BC,
    fn_1_10A40,
    fn_1_10AF0,
    fn_1_10B2C,
    fn_1_10B88,
    fn_1_10BE0,
    fn_1_10C14,
    fn_1_10C48,
};

/* CodeWarrior emits .bss in reverse definition order. */
s32 lbl_1_bss_1260;

s16 lbl_1_bss_125E;

s16 lbl_1_bss_125C;

OMOBJMAN *lbl_1_bss_1258;

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    fn_1_10814();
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

void fn_1_10814(void)
{
    lbl_1_bss_1258 = omInitObjMan(300, 0x1000);
    omGameSysInit(lbl_1_bss_1258);
    MgSeqCreatePrio(&lbl_1_data_270, 2000);
    MgSeqModeHookAdd(4, fn_1_10AB0);
    MgSeqModeDelaySet(2, -1);
    MgSeqModeDelaySet(7, -1);
}

void fn_1_10890(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 0;
    fn_1_F048();
    {
        HuVecF pos = { 0.0f, 5000.0f, 1.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowCreate(30.0f, 20.0f, 5000.0f);
        Hu3DShadowTPLvlSet(0.5f);
        Hu3DShadowPosSet(&pos, &up, &target);
    }
    fn_1_11F8();
    fn_1_4208();
    fn_1_F3C4();
    if (GWMgTimeGet() == 0) {
        Hu3DBGColorSet(0, 0, 0);
    } else {
        Hu3DBGColorSet(0, 0, 0);
    }
    MgSeqModeNext();
}

void fn_1_109BC(s16 mode, s16 frameNo)
{
    u8 cameraF;
    u8 playerF;

    lbl_1_bss_125E = 1;
    cameraF = fn_1_F23C(frameNo);
    playerF = fn_1_4D38(frameNo);
    fn_1_18FC();
    fn_1_F850();
    if (cameraF && playerF) {
        MgSeqModeNext();
    }
}

void fn_1_10A40(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 2;
    lbl_1_bss_125C = 0;
    if (frameNo == 0) {
        lbl_1_bss_1260 = HuAudBGMPlay(76);
    }
    fn_1_F2A0();
    fn_1_5038();
    fn_1_18FC();
    fn_1_F850();
}

void fn_1_10AB0(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 3;
    lbl_1_bss_125C = 0;
    fn_1_F568();
}

void fn_1_10AF0(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 3;
    fn_1_F2A0();
    fn_1_5058();
    fn_1_18FC();
    fn_1_F850();
}

void fn_1_10B2C(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 4;
    fn_1_F2A0();
    fn_1_C2AC();
    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_1260, 100);
    }
    fn_1_F850();
}

void fn_1_10B88(s16 mode, s16 frameNo)
{
    u8 endF;

    lbl_1_bss_125E = 5;
    endF = fn_1_C850(frameNo);
    if (endF) {
        MgSeqModeNext();
    }
    fn_1_F850();
}

void fn_1_10BE0(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 6;
    fn_1_D0C8();
    fn_1_F850();
}

void fn_1_10C14(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 7;
    fn_1_D0C8();
    fn_1_F850();
}

void fn_1_10C48(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 8;
}
