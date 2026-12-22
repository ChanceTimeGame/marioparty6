#include "REL/m645DLL/m645.h"
#include "string.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    300,
    0,
    fn_1_110,
    fn_1_144,
    fn_1_148,
    fn_1_14C,
    fn_1_150,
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

void ObjectSetup(void)
{
    lbl_1_bss_0 = MgActorObjectSetup();
    HuPrcChildCreate(fn_1_F0, 100, 0x6000, 0, lbl_1_bss_0);
}

void fn_1_F0(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_110(s16 mode, s16 frameNo)
{
    fn_1_164(100, sizeof(M645_WORK), fn_1_2ABC);
    MgSeqModeNext();
}

void fn_1_144(s16 mode, s16 frameNo)
{
}

void fn_1_148(s16 mode, s16 frameNo)
{
}

void fn_1_14C(s16 mode, s16 frameNo)
{
}

void fn_1_150(s16 mode, s16 frameNo)
{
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

void *fn_1_164(int prio, u32 size, OMOBJ_FUNC func)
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

void fn_1_204(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}
