#include "REL/m607DLL/m607.h"
#include "string.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_4;
M607_WORK *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    30,
    0,
    fn_1_25C,
    fn_1_29C,
    fn_1_2A0,
    fn_1_2A4,
    fn_1_2A8,
    fn_1_2AC,
    fn_1_2B0,
    fn_1_2B4,
    fn_1_2B8,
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
    lbl_1_bss_4 = MgActorObjectSetup();
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowCreate(10.0f, 10.0f, 10000.0f);
        Hu3DShadowColSet(0, 0, 0);
        Hu3DShadowPosSet(&pos, &up, &target);
        Hu3DShadowTPLvlSet(0.3f);
    }
    HuPrcChildCreate(fn_1_238, 100, 0x3000, 0, lbl_1_bss_4);
}

void fn_1_238(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (1) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_25C(s16 mode, s16 frameNo)
{
    lbl_1_bss_0 = fn_1_2BC(100, sizeof(M607_WORK), fn_1_B2C);
    MgSeqModeNext();
}

void fn_1_29C(s16 mode, s16 frameNo)
{
}

void fn_1_2A0(s16 mode, s16 frameNo)
{
}

void fn_1_2A4(s16 mode, s16 frameNo)
{
}

void fn_1_2A8(s16 mode, s16 frameNo)
{
}

void fn_1_2AC(s16 mode, s16 frameNo)
{
}

void fn_1_2B0(s16 mode, s16 frameNo)
{
}

void fn_1_2B4(s16 mode, s16 frameNo)
{
}

void fn_1_2B8(s16 mode, s16 frameNo)
{
}

void *fn_1_2BC(int prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj = omAddObjEx(lbl_1_bss_4, prio, 0, 0, 0, func);
    if (size != 0) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    } else {
        obj->data = NULL;
    }
    return obj->data;
}

void fn_1_35C(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}
