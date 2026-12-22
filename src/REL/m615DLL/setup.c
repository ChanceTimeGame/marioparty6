#include "REL/m615DLL/m615.h"
#include "string.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_4;
M615_WORK *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    30,
    0,
    fn_1_290,
    fn_1_2D0,
    fn_1_2D4,
    fn_1_2D8,
    fn_1_2DC,
    fn_1_2E0,
    fn_1_2E4,
    fn_1_2E8,
    fn_1_2EC,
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
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 1.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    {
        HuVecF shadowPos = { 1000.0f, 2000.0f, 4000.0f };
        HuVecF shadowUp = { 0.0f, 0.0f, 1.0f };
        HuVecF shadowTarget = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
        Hu3DShadowColSet(0, 0, 0);
        Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
        if (GWMgTimeGet() == 0) {
            Hu3DShadowTPLvlSet(0.4f);
        } else {
            Hu3DShadowTPLvlSet(0.8f);
        }
    }
    HuPrcChildCreate(fn_1_26C, 100, 0x3000, 0, lbl_1_bss_4);
}

void fn_1_26C(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (1) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_290(s16 mode, s16 frameNo)
{
    lbl_1_bss_0 = fn_1_2F0(100, sizeof(M615_WORK), fn_1_9620);
    MgSeqModeNext();
}

void fn_1_2D0(s16 mode, s16 frameNo)
{
}

void fn_1_2D4(s16 mode, s16 frameNo)
{
}

void fn_1_2D8(s16 mode, s16 frameNo)
{
}

void fn_1_2DC(s16 mode, s16 frameNo)
{
}

void fn_1_2E0(s16 mode, s16 frameNo)
{
}

void fn_1_2E4(s16 mode, s16 frameNo)
{
}

void fn_1_2E8(s16 mode, s16 frameNo)
{
}

void fn_1_2EC(s16 mode, s16 frameNo)
{
}

void *fn_1_2F0(int prio, u32 size, OMOBJ_FUNC func)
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

void fn_1_390(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}
