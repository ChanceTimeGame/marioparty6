#include "REL/m656DLL/m656.h"
#include "string.h"
#include "math.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
void *lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_118,
    fn_1_14C,
    fn_1_150,
    fn_1_154,
    fn_1_158,
    fn_1_15C,
    fn_1_160,
    fn_1_164,
    fn_1_168,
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
    HuPrcChildCreate(fn_1_F4, 100, 0x9000, 0, lbl_1_bss_0);
}

void fn_1_F4(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (1) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_118(s16 mode, s16 frameNo)
{
    fn_1_16C(100, sizeof(M656_WORK), fn_1_5050);
    MgSeqModeNext();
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

void fn_1_164(s16 mode, s16 frameNo)
{
}

void fn_1_168(s16 mode, s16 frameNo)
{
}

void *fn_1_16C(int prio, u32 size, OMOBJ_FUNC func)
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

void fn_1_20C(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}
