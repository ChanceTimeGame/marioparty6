#define _MATH_H
#include "REL/m620Dll/m620.h"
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

OMOBJ *lbl_1_bss_658;

HuVecF lbl_1_data_6E0[4] = {
    { 64.0f, 64.0f, 0.0f },
    { 512.0f, 64.0f, 0.0f },
    { 64.0f, 416.0f, 0.0f },
    { 512.0f, 416.0f, 0.0f },
};

void fn_1_ECB4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M620_SCOREWORK *work;

    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_ED40);
    lbl_1_bss_658 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M620_SCOREWORK));
}

void fn_1_ED3C(void)
{
}

void fn_1_ED40(OMOBJ *obj)
{
    fn_1_EDA4(obj);
    obj->objFunc = fn_1_ED7C;
}

void fn_1_ED7C(OMOBJ *obj)
{
    fn_1_EF00(obj);
}

void fn_1_EDA4(OMOBJ *obj)
{
    M620_SCOREWORK *work = obj->data;
    s32 i;
    M620_SCOREENTRY *entry;
    s16 boxId;
    MGSCORE *score;

    for (i = 0; i < 4; i++) {
        entry = &work->entry[i];
        boxId = MgScoreBoxCreateChar(96, 48, GwPlayerConf[i].charNo);
        entry->boxId = boxId;
        MgScoreBoxPosSet(boxId, lbl_1_data_6E0[i].x, lbl_1_data_6E0[i].y);
        MgScoreBoxDispSet(boxId, FALSE);
        MgScoreBoxTPLvlSet(boxId, 0.0f);
        score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
        entry->score = score;
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScorePosSet(score, 7.0f + lbl_1_data_6E0[i].x, lbl_1_data_6E0[i].y);
        MgScoreColorSet(score, 255, 216, 21);
        MgScorePriSet(score, 10);
    }
}

void fn_1_EF00(OMOBJ *obj)
{
    M620_SCOREWORK *work = obj->data;
    s32 i;
    M620_SCOREENTRY *entry;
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

void fn_1_EFF4(s32 playerNo, s32 value)
{
    M620_SCOREWORK *work = lbl_1_bss_658->data;
    M620_SCOREENTRY *entry = &work->entry[playerNo];

    value += entry->value;
    if (value > 99) {
        value = 99;
    }
    entry->value = value;
    HuAudFXPlay(0x6EE);
}

void fn_1_F070(void)
{
    OMOBJ *obj = lbl_1_bss_658;
    M620_SCOREWORK *work = obj->data;

    if (work->mode == 0) {
        work->mode++;
    }
}

s32 fn_1_F0B4(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_658;
    M620_SCOREWORK *work = obj->data;

    return work->entry[playerNo].value;
}

s32 fn_1_F0EC(void)
{
    return 0;
}

