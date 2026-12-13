#include "REL/m642dll/m642.h"

#pragma dont_inline on

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

MGSEQ_PARAM lbl_1_data_0 = {
    0, 0,
    fn_1_1C0, fn_1_1F4, fn_1_1F8, fn_1_254, fn_1_280, fn_1_2E0, fn_1_30C, fn_1_310, fn_1_314
};
s32 lbl_1_data_28[2] = { -1, 0 };

OMOBJMAN *lbl_1_bss_0;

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

void *fn_1_A0(int prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj = omAddObjEx(lbl_1_bss_0, prio, 0, 0, 0, func);
    if (size != 0) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    } else {
        obj->data = NULL;
    }
    return obj->data;
}

void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}

void ObjectSetup(void)
{
    lbl_1_bss_0 = MgActorObjectSetup();
    MgActorColCylReset();
    HuPrcChildCreate(fn_1_19C, 100, 0x3000, 0, lbl_1_bss_0);
}

void fn_1_19C(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (TRUE) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_1C0(s16 mode, s16 frameNo)
{
    lbl_1_data_28[0] = -1;
    fn_1_5CC();
    MgSeqModeNext();
}

void fn_1_1F4(s16 mode, s16 frameNo)
{
}

void fn_1_1F8(s16 mode, s16 frameNo)
{
    if (lbl_1_data_28[0] == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        lbl_1_data_28[0] = HuAudSStreamPlay(0x4C);
    }
}

void fn_1_254(s16 mode, s16 frameNo)
{
    if (fn_1_64C()) {
        MgSeqModeNext();
    }
}

void fn_1_280(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0 && lbl_1_data_28[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28[0], 100);
        lbl_1_data_28[0] = -1;
    }
}

void fn_1_2E0(s16 mode, s16 frameNo)
{
    if (fn_1_698()) {
        MgSeqModeNext();
    }
}

void fn_1_30C(s16 mode, s16 frameNo)
{
}

void fn_1_310(s16 mode, s16 frameNo)
{
}

void fn_1_314(s16 mode, s16 frameNo)
{
}

void fn_1_318(MGPLAYER *player)
{
}

void fn_1_31C(MGPLAYER *player)
{
}
