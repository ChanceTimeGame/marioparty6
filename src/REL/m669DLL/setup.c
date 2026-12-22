#include "REL/m669DLL/m669.h"
#include "string.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    30,
    2,
    fn_1_114,
    fn_1_16C,
    fn_1_170,
    fn_1_174,
    fn_1_178,
    fn_1_17C,
    fn_1_180,
    fn_1_184,
    fn_1_188,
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
    lbl_1_bss_0 = MgActorObjectSetup();
    HuPrcChildCreate(fn_1_F0, 100, 0x3000, 0, lbl_1_bss_0);
}

void fn_1_F0(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (1) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_114(s16 mode, s16 frameNo)
{
    HuMCInit(0);
    HuMCSelWinCreate(-10000.0f, -10002.0f);
    fn_1_1A8(100, sizeof(M669_WORK), fn_1_50D8);
    MgSeqModeNext();
}

void fn_1_16C(s16 mode, s16 frameNo)
{
}

void fn_1_170(s16 mode, s16 frameNo)
{
}

void fn_1_174(s16 mode, s16 frameNo)
{
}

void fn_1_178(s16 mode, s16 frameNo)
{
}

void fn_1_17C(s16 mode, s16 frameNo)
{
}

void fn_1_180(s16 mode, s16 frameNo)
{
}

void fn_1_184(s16 mode, s16 frameNo)
{
}

void fn_1_188(s16 mode, s16 frameNo)
{
    HuMCClose();
}

void *fn_1_1A8(int prio, u32 size, OMOBJ_FUNC func)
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

void fn_1_248(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}
