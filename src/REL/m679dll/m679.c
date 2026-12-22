#include "REL/m679dll/m679.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_0;

s32 lbl_1_data_0 = -1; /* unused */

MGSEQ_PARAM lbl_1_data_4 = {
    0,
    0,
    fn_1_B0,
    fn_1_D0,
    fn_1_F4,
    fn_1_F8,
    fn_1_134,
    fn_1_154,
    fn_1_158,
    fn_1_15C,
    fn_1_160,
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

void fn_1_B0(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

void fn_1_D0(s16 mode, s16 frameNo)
{
    MgSeqModeSet(MGSEQ_MODE_MAIN);
}

void fn_1_F4(s16 mode, s16 frameNo)
{
}

void fn_1_F8(s16 mode, s16 frameNo)
{
    if (MgSeqTimerValueGet() == 0u) {
        MgSeqModeChangeOff();
    }
    if (fn_1_D830() == 0) {
        MgActorExec();
    }
}

void fn_1_134(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

void fn_1_154(s16 mode, s16 frameNo)
{
}

void fn_1_158(s16 mode, s16 frameNo)
{
}

void fn_1_15C(s16 mode, s16 frameNo)
{
}

void fn_1_160(s16 mode, s16 frameNo)
{
}

void ObjectSetup(void)
{
    lbl_1_bss_0 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_4);
    fn_1_D7A0();
}
