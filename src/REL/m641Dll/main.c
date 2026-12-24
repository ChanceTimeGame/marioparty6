#include "REL/m641Dll/m641.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void fn_1_142C0(void);
void fn_1_1433C(s16 mode, s16 frameNo);
void fn_1_143F4(s16 mode, s16 frameNo);
void fn_1_14474(s16 mode, s16 frameNo);
void fn_1_144B8(s16 mode, s16 frameNo);
void fn_1_144F8(s16 mode, s16 frameNo);
void fn_1_1453C(s16 mode, s16 frameNo);
void fn_1_14598(s16 mode, s16 frameNo);
void fn_1_14624(s16 mode, s16 frameNo);
void fn_1_14664(s16 mode, s16 frameNo);
void fn_1_146A4(s16 mode, s16 frameNo);

MGSEQ_PARAM lbl_1_data_4B0 = {
    30,
    MGSEQ_TIMER_RIGHT,
    fn_1_1433C,
    fn_1_143F4,
    fn_1_14474,
    fn_1_144F8,
    fn_1_1453C,
    fn_1_14598,
    fn_1_14624,
    fn_1_14664,
    fn_1_146A4,
};

/* CodeWarrior emits .bss in reverse definition order. */
s32 lbl_1_bss_7E4;
s16 lbl_1_bss_7E0;
s16 lbl_1_bss_7DE;
s16 lbl_1_bss_7DC;
OMOBJMAN *lbl_1_bss_7D8;

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    fn_1_142C0();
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

void fn_1_142C0(void)
{
    lbl_1_bss_7D8 = omInitObjMan(300, 0x1000);
    omGameSysInit(lbl_1_bss_7D8);
    MgSeqCreatePrio(&lbl_1_data_4B0, 2000);
    MgSeqModeHookAdd(4, fn_1_144B8);
    MgSeqModeDelaySet(2, -1);
    MgSeqModeDelaySet(7, -1);
}

void fn_1_1433C(s16 mode, s16 frameNo)
{
    lbl_1_bss_7E0 = 0;
    lbl_1_bss_7DC = GWMgTimeGet();
    fn_1_126C();
    fn_1_1798();
    fn_1_A220();
    fn_1_13D10();
    if (GWMgTimeGet() == 0) {
        Hu3DBGColorSet(0, 0, 0);
    } else {
        Hu3DBGColorSet(0, 0, 0);
    }
    lbl_1_bss_7E4 = HuAudBGMPlay(73);
    MgSeqModeNext();
}

void fn_1_143F4(s16 mode, s16 frameNo)
{
    u8 playerF;
    u8 stageF;

    lbl_1_bss_7E0 = 1;
    stageF = fn_1_820C(frameNo);
    playerF = fn_1_ACE0(frameNo);
    if (playerF && stageF) {
        MgSeqModeNext();
    }
    fn_1_1D7C();
}

void fn_1_14474(s16 mode, s16 frameNo)
{
    lbl_1_bss_7E0 = 2;
    lbl_1_bss_7DE = 0;
    fn_1_B0C0();
    fn_1_1D7C();
}

void fn_1_144B8(s16 mode, s16 frameNo)
{
    lbl_1_bss_7E0 = 3;
    lbl_1_bss_7DE = -1;
    fn_1_13FC4();
}

void fn_1_144F8(s16 mode, s16 frameNo)
{
    lbl_1_bss_7E0 = 3;
    fn_1_682C(frameNo);
    fn_1_B0E0();
    fn_1_1D7C();
    fn_1_14118();
}

void fn_1_1453C(s16 mode, s16 frameNo)
{
    lbl_1_bss_7E0 = 4;
    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_7E4, 100);
    }
    fn_1_8A7C();
    fn_1_10530();
    fn_1_14118();
}

void fn_1_14598(s16 mode, s16 frameNo)
{
    u8 endF;

    lbl_1_bss_7E0 = 5;
    if (frameNo == 0) {
        lbl_1_bss_7DE = fn_1_141C0();
        fn_1_10550(lbl_1_bss_7DE);
    }
    fn_1_8A7C();
    endF = fn_1_10844(frameNo);
    if (endF) {
        MgSeqModeNext();
    }
}

void fn_1_14624(s16 mode, s16 frameNo)
{
    lbl_1_bss_7E0 = 6;
    fn_1_10D10();
    fn_1_8D9C(lbl_1_bss_7DE);
}

void fn_1_14664(s16 mode, s16 frameNo)
{
    lbl_1_bss_7E0 = 7;
    fn_1_10D10();
    fn_1_8D9C(lbl_1_bss_7DE);
}

void fn_1_146A4(s16 mode, s16 frameNo)
{
    lbl_1_bss_7E0 = 8;
}
