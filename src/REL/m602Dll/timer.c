#define _MATH_H
#include "REL/m602Dll/m602.h"

MGTIMER *lbl_1_bss_47C;

/* CodeWarrior emits .bss in reverse definition order. */
u8 lbl_1_bss_478;


void fn_1_9ED8(void)
{
    lbl_1_bss_478 = 0;
}

s32 fn_1_9EEC(void)
{
    if (lbl_1_bss_478) {
        return MgTimerValueGet(lbl_1_bss_47C);
    }
    return -1;
}

void fn_1_9F34(void)
{
    if (lbl_1_bss_478) {
        MgTimerKill(lbl_1_bss_47C);
        lbl_1_bss_478 = 0;
    }
    lbl_1_bss_478 = 1;
    lbl_1_bss_47C = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_47C, 300, 0, 0);
    MgTimerModeOnSet(lbl_1_bss_47C, 1);
}

s32 fn_1_9FD8(void)
{
    if (!lbl_1_bss_478) {
        return 1;
    }
    if (MgTimerDoneCheck(lbl_1_bss_47C)) {
        return 1;
    }
    return 0;
}

void fn_1_A034(void)
{
    if (lbl_1_bss_478) {
        MgTimerRecordDispOff(lbl_1_bss_47C);
    }
}
