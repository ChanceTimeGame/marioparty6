#define _MATH_H
#include "REL/m649Dll/m649.h"
#include "string.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double tan(double x);
double atan2(double y, double x);
double fmod(double x, double y);

#pragma cplusplus on
extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

extern inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

#include "datadir_enum.h"

OMOBJ *lbl_1_bss_5A8;

HuVecF lbl_1_data_560[4] = {
    { 151.0f, 214.0f, 0.0f },
    { 425.0f, 214.0f, 0.0f },
    { 151.0f, 416.0f, 0.0f },
    { 425.0f, 416.0f, 0.0f },
};

void fn_1_A220(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M649_SCOREWORK *work;

    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_A2AC);
    lbl_1_bss_5A8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M649_SCOREWORK));
}

void fn_1_A2A8(void)
{
}

void fn_1_A2AC(OMOBJ *obj)
{
    fn_1_A310(obj);
    obj->objFunc = fn_1_A2E8;
}

void fn_1_A2E8(OMOBJ *obj)
{
    fn_1_A434(obj);
}

void fn_1_A310(OMOBJ *obj)
{
    M649_SCOREWORK *work = obj->data;
    s32 i;
    M649_SCOREENTRY *entry;
    s16 boxId;
    MGSCORE *score;

    for (i = 0; i < 4; i++) {
        entry = &work->entry[i];
        boxId = MgScoreBoxCreateChar(96, 48, GwPlayerConf[i].charNo);
        entry->boxId = boxId;
        MgScoreBoxDispSet(boxId, FALSE);
        MgScoreBoxTPLvlSet(boxId, 0.0f);
        score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
        entry->score = score;
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScoreColorSet(score, 255, 216, 21);
        MgScorePriSet(score, 10);
        entry->x = lbl_1_data_560[i].x;
        entry->y = lbl_1_data_560[i].y;
        fn_1_A528(entry);
    }
}

void fn_1_A434(OMOBJ *obj)
{
    M649_SCOREWORK *work = obj->data;
    s32 i;
    M649_SCOREENTRY *entry;
    s16 boxId;
    MGSCORE *score;

    switch (work->mode) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                entry = &work->entry[i];
                boxId = entry->boxId;
                MgScoreBoxDispSet(boxId, TRUE);
                MgScoreBoxTPLvlSet(boxId, 1.0f);
                score = entry->score;
                MgScoreDispOn(score);
            }
            work->mode++;
            break;
        case 2:
            break;
    }
    for (i = 0; i < 4; i++) {
        entry = &work->entry[i];
        if (entry->value > 99) {
            entry->value = 99;
        }
        score = entry->score;
        MgScoreValueSet(score, entry->value);
    }
}

void fn_1_A528(M649_SCOREENTRY *entry)
{
    float x = entry->x;
    float y = entry->y;

    MgScoreBoxPosSet(entry->boxId, x, y);
    MgScorePosSet(entry->score, 7.0f + x, y);
}

void fn_1_A5A4(s32 playerNo, s32 value)
{
    M649_SCOREWORK *work = lbl_1_bss_5A8->data;
    M649_SCOREENTRY *entry;

    if (work->mode != 0) {
        entry = &work->entry[playerNo];
        value += entry->value;
        if (value > 99) {
            value = 99;
        }
        entry->value = value;
    }
}

void fn_1_A600(void)
{
    OMOBJ *obj = lbl_1_bss_5A8;
    M649_SCOREWORK *work = obj->data;

    if (work->mode == 0) {
        work->mode++;
    }
}

s32 fn_1_A644(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_5A8;
    M649_SCOREWORK *work = obj->data;

    return work->entry[playerNo].value;
}

s32 fn_1_A67C(void)
{
    return 0;
}
