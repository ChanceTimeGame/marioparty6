#include "REL/m668DLL/m668.h"
#include "string.h"
#include "math.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_4;
void *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_118,
    fn_1_158,
    fn_1_15C,
    fn_1_160,
    fn_1_164,
    fn_1_168,
    fn_1_16C,
    fn_1_170,
    fn_1_174,
};

/* Unreferenced */
s32 lbl_1_data_28[5] = {
    DATANUM(DATA_m668, 0x00),
    DATANUM(DATA_m668, 0x02),
    DATANUM(DATA_m668, 0x04),
    DATANUM(DATA_m668, 0x03),
    DATANUM(DATA_m668, 0x05),
};

unsigned int lbl_1_data_3C[10] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mario, 0x17),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mariomot, 0x14),
    0,
};

HuVecF lbl_1_data_64[4] = {
    { -650.0f, 0.0f, 0.0f },
    { -450.0f, 0.0f, 0.0f },
    { 450.0f, 0.0f, 0.0f },
    { 650.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_94[2] = {
    { -550.0f, 0.0f, 0.0f },
    { 550.0f, 0.0f, 0.0f },
};

s32 lbl_1_data_AC = 1;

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
    HuPrcChildCreate(fn_1_F4, 100, 0x9000, 0, lbl_1_bss_4);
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
    lbl_1_bss_0 = fn_1_178(100, sizeof(M668_WORK), fn_1_1A48);
    MgSeqModeNext();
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

void fn_1_16C(s16 mode, s16 frameNo)
{
}

void fn_1_170(s16 mode, s16 frameNo)
{
}

void fn_1_174(s16 mode, s16 frameNo)
{
}

void *fn_1_178(int prio, u32 size, OMOBJ_FUNC func)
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

void fn_1_218(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}
