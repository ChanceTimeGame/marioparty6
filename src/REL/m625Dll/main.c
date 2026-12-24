#include "REL/m625Dll/m625.h"

typedef void (*VoidFunc)(void);

extern const VoidFunc _ctors[];

extern const VoidFunc _dtors[];

MGSEQ_PARAM lbl_1_data_448 = {
    30,
    MGSEQ_TIMER_RIGHT,
    fn_1_13C04,
    fn_1_13D30,
    fn_1_13DAC,
    fn_1_13E58,
    fn_1_13EF8,
    fn_1_13F64,
    fn_1_13FEC,
    fn_1_13FEC,
    fn_1_14020,
};

/* CodeWarrior emits .bss in reverse definition order. */
s32 lbl_1_bss_818;

s16 lbl_1_bss_816;

s16 lbl_1_bss_814;

OMOBJMAN *lbl_1_bss_810;

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    fn_1_13B88();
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

void fn_1_13B88(void)
{
    lbl_1_bss_810 = omInitObjMan(300, 0x1000);
    omGameSysInit(lbl_1_bss_810);
    MgSeqCreatePrio(&lbl_1_data_448, 2000);
    MgSeqModeHookAdd(4, fn_1_13E14);
    MgSeqModeDelaySet(2, -1);
    MgSeqModeDelaySet(7, -1);
}

void fn_1_13C04(s16 mode, s16 frameNo)
{
    lbl_1_bss_816 = 0;
    fn_1_1B0();
    {
        HuVecF pos = { 0.0f, 5000.0f, 1.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowCreate(30.0f, 20.0f, 5000.0f);
        Hu3DShadowTPLvlSet(0.5f);
        Hu3DShadowPosSet(&pos, &up, &target);
    }
    fn_1_15C8();
    fn_1_2D48();
    fn_1_1284C();
    if (GWMgTimeGet() == 0) {
        Hu3DBGColorSet(128, 255, 128);
    } else {
        Hu3DBGColorSet(64, 128, 64);
    }
    MgSeqModeNext();
}

void fn_1_13D30(s16 mode, s16 frameNo)
{
    u8 cameraF;
    u8 playerF;

    lbl_1_bss_816 = 1;
    cameraF = fn_1_41C(frameNo);
    playerF = fn_1_3E8C(frameNo);
    if (cameraF && playerF) {
        MgSeqModeNext();
    }
}

void fn_1_13DAC(s16 mode, s16 frameNo)
{
    lbl_1_bss_816 = 2;
    lbl_1_bss_814 = 1;
    if (frameNo == 0) {
        lbl_1_bss_818 = HuAudBGMPlay(76);
    }
    fn_1_CB0();
    fn_1_4E60();
}

void fn_1_13E14(s16 mode, s16 frameNo)
{
    lbl_1_bss_816 = 3;
    lbl_1_bss_814 = 1;
    fn_1_EF40();
    fn_1_12C80();
}

void fn_1_13E58(s16 mode, s16 frameNo)
{
    s16 i;
    s16 air;

    lbl_1_bss_816 = 3;
    fn_1_CB0();
    fn_1_1BAC();
    fn_1_4E80();
    for (i = 0; i < 4; i++) {
        air = fn_1_EF24(i);
        fn_1_12F98(i, air);
    }
    fn_1_12EA8();
    if (fn_1_C19C() == 0) {
        lbl_1_bss_814 = 0;
        MgSeqModeNext();
    }
}

void fn_1_13EF8(s16 mode, s16 frameNo)
{
    lbl_1_bss_816 = 4;
    fn_1_CB0();
    if (frameNo == 0) {
        fn_1_C270(lbl_1_bss_814);
        HuAudSStreamFadeOut(lbl_1_bss_818, 100);
    }
    fn_1_C438();
    fn_1_12EA8();
}

void fn_1_13F64(s16 mode, s16 frameNo)
{
    u8 playerF;
    u8 cameraF;

    lbl_1_bss_816 = 5;
    cameraF = fn_1_CB4(frameNo);
    playerF = fn_1_C438();
    fn_1_12EA8();
    if ((playerF && cameraF) || frameNo > 240) {
        MgSeqModeNext();
    }
}

void fn_1_13FEC(s16 mode, s16 frameNo)
{
    lbl_1_bss_816 = 6;
    fn_1_DE68();
    fn_1_12EA8();
}

void fn_1_14020(s16 mode, s16 frameNo)
{
    lbl_1_bss_816 = 7;
}
