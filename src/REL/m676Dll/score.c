#define _MATH_H
#include "REL/m676Dll/m676.h"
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

OMOBJ *lbl_1_bss_10B0;

HuVecF lbl_1_data_7B0[4] = {
    { 76.0f, 64.0f, 0.0f },
    { 192.4f, 64.0f, 0.0f },
    { 383.6f, 64.0f, 0.0f },
    { 500.0f, 64.0f, 0.0f },
};

void fn_1_11F34(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M676_SCOREWORK *work;

    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_11FC0);
    lbl_1_bss_10B0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M676_SCOREWORK));
}

void fn_1_11FBC(void)
{
}

void fn_1_11FC0(OMOBJ *obj)
{
    fn_1_12024(obj);
    obj->objFunc = fn_1_11FFC;
}

void fn_1_11FFC(OMOBJ *obj)
{
    fn_1_1228C(obj);
}

void fn_1_12024(OMOBJ *obj)
{
    M676_SCOREWORK *work = obj->data;
    s32 i;
    M676_SCOREENTRY *entry;
    ANIMDATA *anim;
    ANIMDATA *numAnim;
    s16 boxId;
    s16 grpId;
    s32 j;
    MGSCORE *score;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_1480(12), HU_MEMNUM_OVL, HEAP_MODEL));
    numAnim = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mgconst, 0x30), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        entry = &work->entry[i];
        boxId = MgScoreBoxCreateChar(120, 48, GwPlayerConf[i].charNo);
        entry->boxId = boxId;
        MgScoreBoxDispSet(boxId, FALSE);
        MgScoreBoxTPLvlSet(boxId, 0.0f);
        score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
        entry->score = score;
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScoreColorSet(score, 255, 216, 21);
        MgScorePriSet(score, 10);
        entry->mode = 0;
        entry->scale = 1.0f;
        grpId = HuSprGrpCreate(2);
        entry->grpId = grpId;
        HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 50, 0));
        HuSprPosSet(grpId, 0, -9.0f, 0.0f);
        HuSprGrpMemberSet(grpId, 1, HuSprCreate(numAnim, 50, 0));
        HuSprPosSet(grpId, 1, 6.0f, 0.0f);
        HuSprBankSet(grpId, 1, 15);
        HuSprColorSet(grpId, 1, 255, 255, 255);
        for (j = 0; j < 2; j++) {
            HuSprAttrSet(grpId, j, HUSPR_ATTR_NOANIM);
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
        }
        entry->x = lbl_1_data_7B0[i].x;
        entry->y = lbl_1_data_7B0[i].y;
        fn_1_12488(entry);
    }
}

void fn_1_1228C(OMOBJ *obj)
{
    M676_SCOREWORK *work = obj->data;
    s32 i;
    M676_SCOREENTRY *entry;
    s16 boxId;
    MGSCORE *score;
    s16 grpId;
    s32 j;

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
                grpId = entry->grpId;
                for (j = 0; j < 2; j++) {
                    HuSprAttrReset(grpId, j, HUSPR_ATTR_DISPOFF);
                }
            }
            work->mode++;
        case 2:
            for (i = 0; i < 4; i++) {
                entry = &work->entry[i];
                switch (entry->mode) {
                    case 0:
                        break;
                    case 1:
                        entry->mode++;
                        entry->scale = 1.0f;
                    case 2:
                        if ((entry->scale += 0.2) < 1.8) {
                            break;
                        }
                        entry->mode++;
                    case 3:
                        if ((entry->scale -= 0.1) > 1.0) {
                            break;
                        }
                        entry->mode = 0;
                        entry->scale = 1.0f;
                        break;
                }
                score = entry->score;
                if (entry->value > 99) {
                    entry->value = 99;
                }
                MgScoreValueSet(score, entry->value);
                MgScoreDigitScaleSet(score, entry->scale, entry->scale);
            }
            break;
    }
}

void fn_1_12488(M676_SCOREENTRY *entry)
{
    float x = entry->x;
    float y = entry->y;

    MgScoreBoxPosSet(entry->boxId, x, y);
    MgScorePosSet(entry->score, 22.0f + x, y);
    HuSprGrpPosSet(entry->grpId, x, y);
}

void fn_1_12514(s32 playerNo, s32 value)
{
    M676_SCOREWORK *work;
    M676_SCOREENTRY *entry;

    if (lbl_1_bss_10B0 != NULL) {
        work = lbl_1_bss_10B0->data;
        if (work->mode != 0) {
            entry = &work->entry[playerNo];
            value += entry->value;
            if (value > 99) {
                value = 99;
            }
            entry->value = value;
            entry->mode = 1;
        }
    }
}

void fn_1_12590(void)
{
    M676_SCOREWORK *work;

    if (lbl_1_bss_10B0 != NULL) {
        work = lbl_1_bss_10B0->data;
        if (work->mode == 0) {
            work->mode++;
        }
    }
}

s32 fn_1_125E4(s32 playerNo)
{
    s32 value = 0;
    M676_SCOREWORK *work;

    if (lbl_1_bss_10B0 != NULL) {
        work = lbl_1_bss_10B0->data;
        value = work->entry[playerNo].value;
    }
    return value;
}

void fn_1_1263C(s32 playerNo, float *x, float *y)
{
    M676_SCOREWORK *work;
    M676_SCOREENTRY *entry;

    if (lbl_1_bss_10B0 != NULL) {
        work = lbl_1_bss_10B0->data;
        entry = &work->entry[playerNo];
        *x = entry->x;
        *y = entry->y;
    }
}

s32 fn_1_1269C(void)
{
    return 0;
}
