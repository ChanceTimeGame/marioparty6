#include "REL/m644dll/m644.h"
#include "game/wipe.h"
#include "game/esprite.h"
#include "game/charman.h"

int rand8(void);

/* Fourth retail file (0x9190-0x96B4): the progress gauge. */
typedef struct M644Gauge_s {
    s16 espId[20];
    s32 count[2];
} M644_GAUGE;

void fn_1_91F4(OMOBJ *obj);
void fn_1_9614(void);

unsigned int lbl_1_data_468[19] = {
    DATANUM(DATA_m644, 0x49), DATANUM(DATA_m644, 0x4A), DATANUM(DATA_m644, 0x46), DATANUM(DATA_m644, 0x48),
    DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47),
    DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47),
    DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47),
    DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47)
};
s32 lbl_1_data_4B4[19] = {
    30000 - 2, 30000 - 2, 30000 - 1, 30000 - 1, 30000, 30000, 30000, 30000, 30000, 30000,
    30000, 30000, 30000, 30000, 30000, 30000, 30000, 30000, 30000
};

M644_GAUGE lbl_1_bss_7C0;

void fn_1_9190(void)
{
    OMOBJ *obj = omAddObjEx(fn_1_A0(), 0x210, 0, 0, 0, fn_1_91F4);
    obj->data = &lbl_1_bss_7C0;
    memset(obj->data, 0, sizeof(M644_GAUGE));
}

void fn_1_91F4(OMOBJ *obj)
{
    M644_GAUGE *work = obj->data;
    s32 i;

    for (i = 0; i < 19; i++) {
        work->espId[i] = espEntry(lbl_1_data_468[i], lbl_1_data_4B4[i], 0);
    }
    espPosSet(work->espId[2], 288.0f, 416.0f);
    espPosSet(work->espId[3], 288.0f, 98.0f);
    for (i = 0; i < 15; i++) {
        espPosSet(work->espId[i + 4], 288.0f, 16.0f + 32.0f * i);
    }
    espPosSet(work->espId[0], 274.0f, 432.0f);
    espPosSet(work->espId[1], 302.0f, 432.0f);
    fn_1_9614();
    obj->objFunc = NULL;
}

void fn_1_9380(OMOBJ *obj)
{
    M644_GAUGE *work = obj->data;
    float posY;

    posY = 432.0f - 328.0f * (work->count[0] / 1500.0f);
    espPosSet(work->espId[0], 274.0f, posY);
    posY = 432.0f - 328.0f * (work->count[1] / 1500.0f);
    espPosSet(work->espId[1], 302.0f, posY);
}

void fn_1_94A4(s32 grpNo)
{
    float posY0;
    float posY1;

    lbl_1_bss_7C0.count[grpNo]++;
    if (grpNo == 0) {
        posY0 = 432.0f - 328.0f * (lbl_1_bss_7C0.count[0] / 1500.0f);
        espPosSet(lbl_1_bss_7C0.espId[0], 274.0f, posY0);
    }
    else {
        posY1 = 432.0f - 328.0f * (lbl_1_bss_7C0.count[1] / 1500.0f);
        espPosSet(lbl_1_bss_7C0.espId[1], 302.0f, posY1);
    }
}

void fn_1_9614(void)
{
    s32 i;

    for (i = 0; i < 19; i++) {
        espDispOff(lbl_1_bss_7C0.espId[i]);
    }
}

void fn_1_9664(void)
{
    s32 i;

    for (i = 0; i < 19; i++) {
        espDispOn(lbl_1_bss_7C0.espId[i]);
    }
}

s32 fn_1_96B4(s32 grpNo)
{
    return lbl_1_bss_7C0.count[grpNo];
}

