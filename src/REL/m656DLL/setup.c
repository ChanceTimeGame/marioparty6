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

unsigned int lbl_1_data_28[5] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mario, 0x21),
    DATANUM(DATA_mariomot, 0x1A),
    DATANUM(DATA_mariomot, 0x06),
    0,
};

s32 lbl_1_data_3C[8] = {
    DATANUM(DATA_m656, 0x00),
    DATANUM(DATA_m656, 0x01),
    DATANUM(DATA_m656, 0x02),
    DATANUM(DATA_m656, 0x03),
    DATANUM(DATA_m656, 0x04),
    DATANUM(DATA_m656, 0x05),
    DATANUM(DATA_m656, 0x16),
    DATANUM(DATA_m656, 0x17),
};

float lbl_1_data_5C[8] = { 100.0f, 150.0f, 250.0f, 100.0f, 150.0f, 250.0f, 150.0f, 150.0f };

/* Four courses of 16 entries each, picked by the course number in the stage work */
M656_COURSEITEM lbl_1_data_7C[4][16] = {
    {
        { 0, { 1500.0f, 0.0f, 0.0f } },
        { 1, { 2200.0f, 150.0f, 0.0f } },
        { 5, { 2800.0f, 200.0f, -0.5f } },
        { 7, { 3300.0f, 300.0f, -1.0f } },
        { 2, { 4200.0f, 200.0f, 0.0f } },
        { 4, { 4800.0f, -100.0f, 1.0f } },
        { 1, { 5400.0f, 200.0f, 0.0f } },
        { 3, { 5750.0f, 0.0f, -1.0f } },
        { 5, { 6450.0f, 300.0f, 0.0f } },
        { 4, { 6800.0f, 100.0f, 0.0f } },
        { 6, { 7650.0f, -250.0f, 0.0f } },
        { 2, { 8500.0f, 400.0f, 0.0f } },
        { 1, { 8700.0f, -300.0f, 0.0f } },
        { 1, { 9450.0f, -300.0f, 1.5f } },
        { 5, { 10350.0f, 250.0f, 0.5f } },
        { 2, { 10350.0f, -250.0f, -0.5f } },
    },
    {
        { 0, { 1500.0f, 0.0f, 0.0f } },
        { 1, { 2200.0f, 150.0f, 0.0f } },
        { 5, { 2800.0f, 200.0f, -0.5f } },
        { 5, { 3600.0f, 300.0f, 0.0f } },
        { 2, { 4200.0f, -300.0f, 0.5f } },
        { 2, { 4950.0f, -200.0f, 0.0f } },
        { 1, { 5700.0f, 300.0f, 0.0f } },
        { 6, { 6200.0f, 200.0f, 0.0f } },
        { 2, { 6750.0f, -100.0f, 0.0f } },
        { 1, { 7200.0f, 300.0f, 0.0f } },
        { 5, { 8250.0f, -200.0f, 0.0f } },
        { 2, { 8500.0f, 400.0f, 0.0f } },
        { 3, { 8750.0f, 0.0f, 0.0f } },
        { 1, { 9450.0f, -300.0f, 1.5f } },
        { 5, { 10350.0f, 250.0f, 0.5f } },
        { 2, { 10350.0f, -250.0f, -0.5f } },
    },
    {
        { 0, { 1500.0f, 0.0f, 0.0f } },
        { 1, { 2200.0f, 150.0f, 0.0f } },
        { 5, { 2800.0f, 200.0f, -0.5f } },
        { 5, { 3600.0f, 300.0f, 0.0f } },
        { 7, { 4200.0f, -300.0f, 0.5f } },
        { 2, { 4950.0f, -200.0f, 0.0f } },
        { 1, { 5700.0f, 300.0f, -1.0f } },
        { 3, { 5750.0f, 0.0f, -1.0f } },
        { 7, { 6300.0f, 300.0f, -1.0f } },
        { 2, { 7200.0f, 200.0f, 0.0f } },
        { 4, { 7800.0f, -100.0f, 1.0f } },
        { 1, { 8400.0f, 200.0f, 0.0f } },
        { 5, { 8750.0f, 0.0f, -1.0f } },
        { 1, { 9450.0f, -300.0f, 1.5f } },
        { 5, { 10350.0f, 250.0f, 0.5f } },
        { 2, { 10350.0f, -250.0f, -0.5f } },
    },
    {
        { 0, { 1500.0f, 0.0f, 0.0f } },
        { 1, { 2200.0f, 150.0f, 0.0f } },
        { 5, { 2800.0f, 200.0f, -0.5f } },
        { 6, { 3200.0f, 200.0f, 0.0f } },
        { 2, { 3750.0f, -100.0f, 0.0f } },
        { 1, { 4200.0f, 300.0f, 0.0f } },
        { 5, { 5250.0f, -200.0f, 0.0f } },
        { 3, { 5750.0f, 0.0f, 0.0f } },
        { 5, { 6450.0f, 300.0f, 0.0f } },
        { 4, { 6800.0f, 100.0f, 0.0f } },
        { 6, { 7650.0f, -250.0f, 0.0f } },
        { 2, { 8500.0f, 400.0f, 0.0f } },
        { 1, { 8700.0f, -300.0f, 0.0f } },
        { 1, { 9450.0f, -300.0f, 1.5f } },
        { 5, { 10350.0f, 250.0f, 0.5f } },
        { 2, { 10350.0f, -250.0f, -0.5f } },
    },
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
