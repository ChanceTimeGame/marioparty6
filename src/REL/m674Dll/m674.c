/* @@HEAD@@ */
#define _MATH_H
#include "REL/m674Dll/m674.h"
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

/* @@FILE object.c@@ */
/* Scratch copies of part 1's object.c functions that retail inlines in part 2's. */
OMOBJ *lbl_1_bss_4BC[128];
OMOBJ *lbl_1_bss_4B8;
OMOBJ *lbl_1_bss_4B4;
s32 lbl_1_bss_4B0;
s32 lbl_1_bss_4AC;
s32 lbl_1_bss_3E0[51];
s32 lbl_1_bss_378[26];
OMOBJ *lbl_1_bss_310[26];
HuVecF lbl_1_data_270[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 160.0f, -850.0f } };

OMOBJ *fn_1_8EF8(s32 type, s32 index)
{
    OMOBJ *obj;
    OMOBJ **list;
    s32 i;
    M674_WORK *work;

    for (list = lbl_1_bss_4BC, i = 0; i < 128; i++, list++) {
        obj = *list;
        if (obj != NULL) {
            work = obj->data;
            if (work->def->type == type && work->index == index) {
                return obj;
            }
        }
    }
    return NULL;
}

void fn_1_8F80(OMOBJ *obj, s32 motNo)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId;
    s32 motId;
    M674_MOTDEF *mot;

    if (base->motNo != motNo && motNo < 8) {
        motId = obj->mtnId[motNo];
        work->motCnt = 0;
        base->motTime = 0;
        if (motId == -1) {
            base->shiftF = 0;
        } else {
            mot = &work->def->mot[motNo];
            modelId = obj->mdlId[0];
            if (base->motNo < 0 || mot->shift == 0.0) {
                Hu3DMotionSet(modelId, motId);
                Hu3DModelAttrSet(modelId, mot->attr);
            } else {
                Hu3DMotionShiftSet(modelId, motId, 0.0f, 60.0f * mot->shift, mot->attr);
            }
            base->motNo = motNo;
        }
    }
}

BOOL fn_1_908C(OMOBJ *obj)
{
    s32 modelId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_9268(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->rot.y = fmodf(base->rot.y, 360.0);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

void fn_1_9324(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;

    if (base->shiftF) {
        if (fn_1_908C(obj)) {
            base->shiftF = 0;
            base->unk10C = 0;
        }
    } else {
        base->unk10C = 0;
    }
    work->motCnt++;
}

/* @@PART2@@ */
/* Wanders: a random target every 3 to 5 seconds, moves in the last 180 frames of each move cycle. */
void fn_1_A400(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    float speed = 0.8333333f;
    s32 modelId = obj->mdlId[0];
    float angle;
    float velX;
    float velZ;

    if (--work->timer <= 0) {
        work->timer = (s32)(120.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 180;
        base->target.x = 800.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->target.y = base->pos.y;
        base->target.z = 800.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    }
    if (--work->time <= 0) {
        work->time = (s32)(120.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 240;
    }
    if (work->time <= 180) {
        angle = fn_1_4D7C(&base->pos, &base->target);
        velX = speed * sin(M_PI * angle / 180.0);
        velZ = speed * cos(M_PI * angle / 180.0);
    } else {
        velX = velZ = 0.0f;
    }
    base->vel.x += 0.1 * (velX - base->vel.x);
    base->vel.z += 0.1 * (velZ - base->vel.z);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    Hu3DModelPosSetV(modelId, &base->pos);
}

void fn_1_A730(M674_WORK *work, s32 dataNo, s32 num)
{
    s32 size = num * sizeof(M674_POINT);
    M674_POINT *point = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    s32 i;

    memset(point, 0, size);
    work->point = point;
    for (i = 0; i < num; i++, point++) {
        point->mdlId = fn_1_4994(fn_1_E18(dataNo));
        Hu3DModelAttrSet(point->mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_A7CC(s32 playerNo, HuVecF *pos)
{
    HuVecF scrPos;

    fn_1_10150(playerNo, &scrPos.x, &scrPos.y);
    scrPos.z = 1000.0f;
    scrPos.y += 30.0;
    Hu3D2Dto3D(&scrPos, 1, pos);
}

void fn_1_A83C(OMOBJ *obj)
{
    M674_WORK *work = obj->data;

    lbl_1_bss_4B8 = obj;
    fn_1_A730(work, 1, 32);
    lbl_1_bss_4B0 = 0;
    obj->objFunc = fn_1_A8FC;
}

HuVecF lbl_1_data_5D4 = { -45.0f, 245.0f, 25.0f };

void fn_1_A8FC(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_POINT *point = work->point;
    s32 i;
    HuVecF pos;

    for (i = 0; i < 32; i++, point++) {
        switch (point->mode) {
            case 0:
                break;
            case 1:
                point->mode = 4;
                point->timer = 10;
                point->scale = 0.8f;
                point->rot.x = 0.0f;
                point->rot.y = 0.0f;
                point->rot.z = 0.0f;
                point->rotSpeed = 0.0f;
                Hu3DModelAttrReset(point->mdlId, HU3D_ATTR_DISPOFF);
                fn_1_4040(0x8AF, &point->pos);
                break;
            case 2:
                point->mode = 6;
                point->scale = 0.8f;
                point->rot.x = 0.0f;
                point->rot.y = 0.0f;
                point->rot.z = 0.0f;
                point->rotSpeed = 5.0f;
                Hu3DModelAttrReset(point->mdlId, HU3D_ATTR_DISPOFF);
                fn_1_4040(0x8AF, &point->pos);
                break;
            case 3:
                point->mode = 8;
                point->timer = 15;
                point->scale = 1.0f;
                point->rot.x = 0.0f;
                point->rot.y = 0.0f;
                point->rot.z = 0.0f;
                point->rotSpeed = 0.0f;
                Hu3DModelAttrReset(point->mdlId, HU3D_ATTR_DISPOFF);
                break;
            case 4:
                if (point->timer <= 5) {
                    point->scale += 0.05;
                }
                point->pos.y += 18.0;
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->timer = 12;
            case 5:
                if (point->timer < 8) {
                    if ((point->scale -= 0.08) < 0.8) {
                        point->scale = 0.8f;
                    }
                }
                if (--point->timer > 0) {
                    break;
                }
            case 6:
                point->mode = 7;
                point->t = 0.0f;
                point->scale = 0.8f;
                point->rotSpeed = 6.0f;
                point->start = point->pos;
                fn_1_A7CC(point->playerNo, &point->end);
            case 7:
                point->t += 0.02;
                fn_1_4F84(&point->start, &point->end, point->t, &point->pos);
                if (point->t < 1.0) {
                    break;
                }
                point->mode = 0;
                fn_1_10028(point->playerNo, 1);
                Hu3DModelAttrSet(point->mdlId, HU3D_ATTR_DISPOFF);
                break;
            case 8:
                if (point->timer <= 5) {
                    point->scale += 0.05;
                }
                point->pos.y += 15.0;
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->timer = 15;
            case 9:
                if (point->timer < 10) {
                    if ((point->scale -= 0.05) < 1.0) {
                        point->scale = 1.0f;
                    }
                }
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->scale = 1.0f;
                PSVECAdd(&lbl_1_data_270[1], &lbl_1_data_5D4, &pos);
                point->timer = fn_1_4FDC(&point->pos, &pos, 0.5448139f, 1600.0f, &point->start);
            case 10:
                if ((point->rot.y += 3.0) > 180.0) {
                    point->rot.y = 180.0f;
                }
                if ((point->rot.z -= 3.0) < -190.0) {
                    point->rot.z = -190.0f;
                }
                point->start.y -= 0.5448138888888889;
                PSVECAdd(&point->pos, &point->start, &point->pos);
                if (point->timer <= 16) {
                    lbl_1_bss_4B0 = 1;
                }
                if (--point->timer > 0) {
                    break;
                }
                point->mode = 0;
                Hu3DModelAttrSet(point->mdlId, HU3D_ATTR_DISPOFF);
                break;
        }
        if (point->mode != 0) {
            point->rot.y += point->rotSpeed;
            Hu3DModelPosSetV(point->mdlId, &point->pos);
            Hu3DModelRotSetV(point->mdlId, &point->rot);
            Hu3DModelScaleSet(point->mdlId, point->scale, point->scale, point->scale);
        }
    }
}

void fn_1_AF30(OMOBJ *obj)
{
    M674_WORK *work = obj->data;

    lbl_1_bss_4B4 = obj;
    fn_1_A730(work, 2, 4);
    obj->objFunc = fn_1_AFE0;
}

void fn_1_AFE0(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_POINT *point = work->point;
    s32 i;
    HuVecF pos;

    for (i = 0; i < 4; i++, point++) {
        switch (point->mode) {
            case 0:
                break;
            case 1:
                point->mode++;
                point->timer = 10;
                point->scale = 1.0f;
                Hu3DModelAttrReset(point->mdlId, HU3D_ATTR_DISPOFF);
            case 2:
                if (point->timer <= 5) {
                    point->scale += 0.05;
                }
                point->pos.y += 18.0;
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->timer = 15;
            case 3:
                if (point->timer < 10) {
                    if ((point->scale -= 0.05) < 1.0) {
                        point->scale = 1.0f;
                    }
                }
                if (--point->timer > 0) {
                    break;
                }
                point->mode++;
                point->t = 0.0f;
                point->timer = 5;
                Hu3DModelAttrSet(point->mdlId, HU3D_ATTR_DISPOFF);
            case 4:
                if ((point->t -= 1.0) >= 0.0) {
                    break;
                }
                point->t = 9.0f;
                pos = point->pos;
                pos.y += 30.0;
                fn_1_DB50(2, point->playerNo, &pos);
                if (--point->timer <= 0) {
                    point->mode = 0;
                }
                break;
        }
        if (point->mode != 0) {
            Hu3DModelPosSetV(point->mdlId, &point->pos);
            Hu3DModelScaleSet(point->mdlId, point->scale, point->scale, point->scale);
        }
    }
}

/* What each target object releases when hit (fn_1_B6A4): 9 the first one, 1 one point (15), 5 five points (4), 0 nothing. */
void fn_1_B27C(void)
{
    s32 no = 0;
    s32 i;

    for (i = 0; i < 26; i++) {
        lbl_1_bss_310[i] = NULL;
    }
    lbl_1_bss_378[no++] = 9;
    for (i = 0; i < 15; i++) {
        lbl_1_bss_378[no++] = 1;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_378[no++] = 5;
    }
    while (no < 26) {
        lbl_1_bss_378[no++] = 0;
    }
}

void fn_1_B37C(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 index = work->index;
    s32 modelId = obj->mdlId[0];
    M674_COLL *coll;

    lbl_1_bss_310[index] = obj;
    if (index != 0) {
        base->pos.x = 450.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->pos.z = 450.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        base->rot.y = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        work->angle.x = 360.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        work->angle.z = 360.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    }
    work->mdlId = fn_1_4994(fn_1_E18(24));
    Hu3DModelLayerSet(work->mdlId, 3);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
    coll = &base->coll;
    coll->flag = 1;
    coll->mask = 0x19;
    coll->type = 3;
    coll->index = index;
    coll->shape = 0;
    coll->obj = obj;
    coll->hook = fn_1_BD0C;
    coll->hitHook = NULL;
    coll->pos = &base->pos;
    coll->vel = &base->vel;
    coll->oldPos = *coll->pos;
    if (index != 0) {
        coll->radius = 100.0f;
        coll->weight = 1.0f;
    } else {
        coll->radius = 120.0f;
        coll->weight = 0.0f;
    }
    fn_1_11218(coll);
    obj->objFunc = fn_1_B6A4;
}

void fn_1_B6A4(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 index = work->index;
    s32 modelId = obj->mdlId[0];
    HuVecF pos;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (++work->time < 30) {
                break;
            }
            work->mode++;
            work->time = (s32)(90.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 30;
            base->coll.mask = 0x11;
            base->coll.radius = 60.0f;
            base->coll.weight = 0.0f;
        case 2:
            if (--work->time <= 0) {
                work->time = (s32)(120.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 120;
                pos = base->pos;
                pos.y += 30.0;
                fn_1_F9A4(&pos, 50.0f, 0.3f, 0.04f, 0x70);
            }
            if (!base->hitF) {
                break;
            }
            work->mode++;
            work->time = 0;
            base->coll.flag &= ~1;
            Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(work->mdlId, HU3D_MOTATTR_PAUSE);
            fn_1_4040(0x8AE, &base->pos);
            pos = base->pos;
            switch (lbl_1_bss_378[index]) {
                case 1:
                    pos.y += 10.0;
                    fn_1_DB50(0, base->hitNo, &pos);
                    break;
                case 5:
                    pos.y -= 10.0;
                    fn_1_DB50(1, base->hitNo, &pos);
                    break;
                case 9:
                    pos.y -= 40.0;
                    fn_1_DB50(3, base->hitNo, &pos);
                    break;
            }
            pos = base->pos;
            pos.y += 30.0;
            fn_1_F9A4(&pos, 40.0f, 0.3f, 0.05f, 0xB0);
        case 3:
            if (work->time < 4) {
                pos = base->pos;
                pos.y += 30.0;
                fn_1_F660(&pos);
            }
            if (++work->time < 45) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 4:
            Hu3DModelTPLvlSet(work->mdlId, 1.0 - (float)work->time / 24.0);
            if (++work->time < 24) {
                break;
            }
            work->mode++;
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
            break;
    }
    base->rot.x = 3.0 * sin(M_PI * work->angle.x / 180.0);
    base->rot.y += 0.2 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
    base->rot.z = 3.0 * sin(M_PI * work->angle.z / 180.0);
    work->angle.x = fmodf(2.0 + work->angle.x, 360.0);
    work->angle.z = fmodf(2.0 + work->angle.z, 360.0);
}

void fn_1_BD0C(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];
    HuVecF pos = base->pos;

    pos.y -= 40.0;
    Hu3DModelPosSetV(modelId, &pos);
    Hu3DModelRotSetV(modelId, &base->rot);
    Hu3DModelPosSetV(work->mdlId, &pos);
    Hu3DModelRotSetV(work->mdlId, &base->rot);
}

void fn_1_BDC8(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    M674_COLL *coll = &base->coll;

    coll->flag = 1;
    coll->mask = 0x11;
    coll->type = 1;
    coll->index = 0;
    coll->shape = 0;
    coll->obj = obj;
    coll->hook = fn_1_C11C;
    coll->hitHook = fn_1_7660;
    coll->pos = &base->pos;
    coll->vel = &base->vel;
    coll->oldPos = *coll->pos;
    coll->radius = 80.0f;
    coll->weight = 1.0f;
    fn_1_11218(coll);
    base->shadowMdlId = fn_1_4994(fn_1_E18(3));
    Hu3DModelLayerSet(base->shadowMdlId, 3);
    Hu3DModelShadowSet(base->shadowMdlId);
    Hu3DModelAttrSet(base->shadowMdlId, 8);
    Hu3DModelScaleSet(base->shadowMdlId, 0.6f, 0.6f, 0.6f);
    Hu3DModelShadowDispOff(base->shadowMdlId);
    base->shadowF = 0;
    fn_1_8F80(obj, 0);
    obj->objFunc = fn_1_BFF0;
}

void fn_1_BFF0(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;

    fn_1_8894(base);
    fn_1_67B0(base);
    switch (work->mode) {
        case 0:
            work->mode++;
            base->mode = 0;
        case 1:
            if (fn_1_C2E8(base)) {
                base->coll.weight = 0.0f;
                work->mode++;
                base->mode = 0;
            }
            break;
        case 2:
            if (fn_1_C61C(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 3:
            if (fn_1_C7E0(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
    }
    fn_1_D8CC(obj);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
}

void fn_1_C11C(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    if (base->shadowF) {
        Hu3DModelShadowDispOff(modelId);
        if (base->pos.y < 500.0) {
            Hu3DModelShadowDispOn(base->shadowMdlId);
        } else {
            Hu3DModelShadowDispOff(base->shadowMdlId);
        }
        Hu3DModelPosSetV(base->shadowMdlId, &base->pos);
    } else {
        if (base->pos.y < 500.0) {
            Hu3DModelShadowDispOn(modelId);
        } else {
            Hu3DModelShadowDispOff(modelId);
        }
        Hu3DModelShadowDispOff(base->shadowMdlId);
    }
    fn_1_9268(obj);
    fn_1_9324(obj);
}

HuVecF lbl_1_data_60C = { -1000.0f, 300.0f, 500.0f };

s32 fn_1_C2E8(M674_OBJ *base)
{
    M674_WORK *work = (M674_WORK *)base;
    s32 ret = FALSE;
    OMOBJ *obj;
    HuVecF pos;

    switch (base->mode) {
        case 0:
            lbl_1_bss_4AC = 1;
            base->mode++;
            base->time = 0;
            base->pos = lbl_1_data_60C;
            base->rot.y = 150.0f;
        case 1:
            if (++base->time < 6) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->moveMode = 0;
            obj = fn_1_8EF8(4, 0);
            if (obj != NULL) {
                M674_WORK *objWork = obj->data;
                pos = objWork->obj.pos;
            }
            pos.y += 100.0;
            base->target = pos;
        case 2:
            if (!fn_1_D5DC(base, 0.5448139f, 500.0f, 3)) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->moveMode = 0;
            base->target = work->pointtPos;
        case 3:
            if (!fn_1_D5DC(base, 1.0896277f, 700.0f, 18)) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->moveMode = 0;
            base->angle = 0.0f;
        case 4:
            if (!fn_1_D020(base, 0.3f)) {
                break;
            }
            if (!lbl_1_bss_4B0) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_67CC(base, 7, 1.0f);
            base->shiftF = 1;
            break;
        case 5:
            if (base->shiftF) {
                break;
            }
            base->mode++;
            base->time = 0;
            lbl_1_bss_4AC = 0;
            fn_1_67CC(base, 0, 1.0f);
        case 6:
            if (MgSeqModeGet() != 5) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->shadowF = 1;
        default:
            ret = TRUE;
    }
    return ret;
}

s32 (*lbl_1_data_634[4])(M674_OBJ *base) = { fn_1_C8BC, fn_1_CB10, fn_1_C8BC, fn_1_CCCC };

s32 fn_1_C61C(M674_OBJ *base)
{
    M674_WORK *work = (M674_WORK *)base;
    s32 ret = FALSE;
    s32 num = 4;
    s32 no;

    switch (base->mode) {
        case 0:
            base->mode++;
            base->time = 0;
            work->actNo = 0;
        case 1:
            if (MgSeqModeGet() != 5) {
                base->mode = 3;
                break;
            }
            base->mode++;
            base->actMode = 0;
            no = work->actNo + 1;
            if (work->actNo == no) {
                no++;
            }
            if (no >= num) {
                no = 0;
            }
            work->actNo = no;
        case 2:
            if (lbl_1_data_634[work->actNo](base)) {
                base->mode--;
            }
        case 3:
            if (!fn_1_E20()) {
                break;
            }
            base->mode = 4;
            base->pos = work->pointtPos;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            base->rot.x = 0.0f;
            base->rot.y = 0.0f;
            base->rot.z = 0.0f;
            fn_1_67CC(base, 0, 1.0f);
            base->shadowF = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

s32 fn_1_C7E0(M674_OBJ *base)
{
    s32 ret = FALSE;

    switch (base->mode) {
        case 0:
            base->mode++;
        case 1:
            if (!fn_1_F3C()) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_67CC(base, 6, 1.0f);
        case 2:
            if (++base->time < 78) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_4040(0x3A7, &base->pos);
        default:
            ret = TRUE;
    }
    return ret;
}

HuVecF lbl_1_data_644 = { 0.0f, 160.0f, -850.0f };

s32 fn_1_C8BC(M674_OBJ *base)
{
    s32 ret = FALSE;
    float speed = 2.0f;
    float angle;
    float ofs;

    switch (base->actMode) {
        case 0:
            base->actMode++;
            base->moveMode = 0;
            base->target = lbl_1_data_644;
        case 1:
            if (!fn_1_D5DC(base, 1.0896277f, 1500.0f, 18)) {
                break;
            }
            base->actMode++;
            base->actTime = 0;
            base->moveMode = 0;
            base->angle = 0.0f;
            if ((s32)frand() & 1) {
                base->actMode++;
            }
        case 2:
            speed = -speed;
        case 3:
            angle = base->actTime * speed;
            ofs = 100.0 * (2.4 * sin(M_PI * angle / 180.0));
            base->target.x = lbl_1_data_644.x + ofs;
            fn_1_D18C(base, 6.6666665f);
        case 4:
            if (++base->actTime < 180) {
                break;
            }
            base->actMode = -1;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_67CC(base, 0, 1.0f);
        default:
            ret = TRUE;
    }
    return ret;
}

HuVecF lbl_1_data_650 = { 760.0f, 80.0f, -620.0f };

s32 fn_1_CB10(M674_OBJ *base)
{
    s32 ret = FALSE;

    switch (base->actMode) {
        case 0:
            base->actMode++;
            base->moveMode = 0;
            base->target = lbl_1_data_650;
        case 1:
            if (!fn_1_D5DC(base, 1.0896277f, 1500.0f, 18)) {
                break;
            }
            base->actMode++;
            base->moveMode = 0;
            base->angle = 330.0f;
        case 2:
            if (!fn_1_D020(base, 0.2f)) {
                break;
            }
            base->actMode++;
            base->actTime = 0;
            base->moveMode = 0;
            HuAudFXPlayVolPan(0x3A7, 90, fn_1_36BC(&base->pos));
        case 3:
            fn_1_67CC(base, 2, 1.0f);
        case 4:
            if (++base->actTime < 120) {
                break;
            }
            base->actMode = -1;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_67CC(base, 0, 1.0f);
        default:
            ret = TRUE;
    }
    return ret;
}

HuVecF lbl_1_data_65C = { 0.0f, 0.0f, 0.0f };

s32 fn_1_CCCC(M674_OBJ *base)
{
    OMOBJ *obj = NULL;
    M674_WORK *objWork = NULL;
    s32 ret = FALSE;

    obj = fn_1_8EF8(0, 2);
    if (obj != NULL) {
        objWork = obj->data;
        lbl_1_data_65C = objWork->obj.pos;
        lbl_1_data_65C.y += 35.0;
    }
    switch (base->actMode) {
        case 0:
            base->actMode++;
            base->moveMode = 0;
            base->target = lbl_1_data_65C;
        case 1:
            if (base->vel.y < 0.0 && base->pos.y < 120.0) {
                if (objWork != NULL) {
                    objWork->actNo = 1;
                }
            }
            if (!fn_1_D5DC(base, 1.0896277f, 2000.0f, 0)) {
                break;
            }
            base->actMode++;
            base->actTime = 0;
        case 2:
            base->pos = lbl_1_data_65C;
            if (++base->actTime < 18) {
                break;
            }
            base->actMode++;
            base->moveMode = 0;
            base->angle = 30.0f;
        case 3:
            base->pos = lbl_1_data_65C;
            if (!fn_1_D020(base, 0.2f)) {
                break;
            }
            base->actMode++;
            base->actTime = 0;
            base->moveMode = 0;
        case 4:
            base->pos = lbl_1_data_65C;
            fn_1_67CC(base, 1, 1.0f);
        case 5:
            base->pos = lbl_1_data_65C;
            if (++base->actTime < 120) {
                break;
            }
            base->actMode = -1;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_67CC(base, 0, 1.0f);
        default:
            ret = TRUE;
    }
    return ret;
}

/* Turns to base->angle; TRUE once there. */
s32 fn_1_D020(M674_OBJ *base, float rate)
{
    s32 ret = FALSE;

    switch (base->moveMode) {
        case 0:
            base->moveMode++;
            if (fabs(fn_1_4CC8(base->rot.y, base->angle)) > 30.0) {
                fn_1_67CC(base, 3, 1.0f);
            }
        case 1:
            base->rot.y = fn_1_4BAC(base->rot.y, base->angle, rate);
            if (fabs(fn_1_4CC8(base->rot.y, base->angle)) > 3.0) {
                break;
            }
            base->rot.y = base->angle;
            fn_1_67CC(base, 0, 1.0f);
        default:
            ret = TRUE;
    }
    return ret;
}

/* Walks to base->target, then turns to base->angle; TRUE once there. */
s32 fn_1_D18C(M674_OBJ *base, float speed)
{
    s32 idleMot = 0;
    s32 walkMot = 3;
    float dx = base->target.x - base->pos.x;
    float dz = base->target.z - base->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    float angle;
    float velX;
    float velZ;

    if (dist < 30.0) {
        base->vel.x *= 0.8;
        base->vel.z *= 0.8;
        base->rot.y = fn_1_4BAC(base->rot.y, base->angle, 0.2f);
        if (fabs(fn_1_4CC8(base->rot.y, base->angle)) > 3.0) {
            return FALSE;
        }
        fn_1_67CC(base, idleMot, 1.0f);
        base->rot.y = base->angle;
        base->vel.x = 0.0f;
        base->vel.y = 0.0f;
        base->vel.z = 0.0f;
        return TRUE;
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    base->rot.y = fn_1_4BAC(base->rot.y, angle, 0.3f);
    if (dist < 50.0) {
        speed *= 0.5;
    }
    velX = speed * sin(M_PI * angle / 180.0);
    base->vel.x += 0.3 * (velX - base->vel.x);
    velZ = speed * cos(M_PI * angle / 180.0);
    base->vel.z += 0.3 * (velZ - base->vel.z);
    fn_1_67CC(base, walkMot, 1.0f);
    return FALSE;
}

/* Turns to base->target, jumps there and waits; TRUE once done. */
s32 fn_1_D5DC(M674_OBJ *base, float gravity, float height, s32 wait)
{
    s32 ret = FALSE;
    HuVecF pos;

    switch (base->moveMode) {
        case 0:
            base->moveMode++;
            base->moveTime = 0;
            base->hitObj = NULL;
            base->angle = fn_1_4D7C(&base->pos, &base->target);
        case 1:
            base->rot.y = fn_1_4BAC(base->rot.y, base->angle, 0.2f);
            if (fabs(fn_1_4CC8(base->rot.y, base->angle)) > 3.0) {
                break;
            }
            base->rot.y = base->angle;
            base->moveMode++;
            base->moveTime = 7;
            fn_1_67CC(base, 4, 1.0f);
        case 2:
            if (--base->moveTime > 0) {
                break;
            }
            base->moveMode++;
            base->jumpF = 1;
            base->moveTime = fn_1_4FDC(&base->pos, &base->target, gravity, height, &base->vel);
            fn_1_4040(0x3E1, &base->pos);
        case 3:
            base->vel.y -= gravity;
            if (base->hitObj == NULL) {
                if (base->moveTime == 7) {
                    fn_1_67CC(base, 5, 1.0f);
                }
                if (--base->moveTime > 0) {
                    break;
                }
            }
            base->moveMode++;
            base->moveTime = 0;
            base->pos = base->target;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            fn_1_67CC(base, 5, 1.0f);
            pos = base->pos;
            pos.y += 10.0;
            CharEffectDustCreate(-1, 1.0f, &pos);
        case 4:
            if (++base->moveTime < wait) {
                break;
            }
            base->moveMode++;
            base->jumpF = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

void fn_1_D8CC(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;

    if (base->nextMotNo != -1) {
        fn_1_8F80(obj, base->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], base->nextMotSpeed);
    }
}

void fn_1_D9FC(OMOBJ *obj)
{
    M674_WORK *work = obj->data;
    M674_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_88C8(base, modelId);
    fn_1_9268(obj);
    fn_1_9324(obj);
}

s32 fn_1_DB40(void)
{
    return lbl_1_bss_4AC;
}

/* Starts a released model: 0 one point, 1 the emitter of five points, 2 one of those points, 3 the one thrown to lbl_1_data_270[1]. */
void fn_1_DB50(s32 type, s32 playerNo, HuVecF *pos)
{
    OMOBJ *obj;
    M674_WORK *work;
    M674_POINT *point;
    s32 i;
    s32 num;

    if (type != 1) {
        obj = lbl_1_bss_4B8;
        num = 32;
    } else {
        obj = lbl_1_bss_4B4;
        num = 4;
    }
    work = obj->data;
    point = work->point;
    for (i = 0; i < num; i++, point++) {
        if (point->mode == 0) {
            switch (type) {
                case 2:
                    point->mode = 2;
                    break;
                case 3:
                    point->mode = 3;
                    break;
                default:
                    point->mode = 1;
                    break;
            }
            point->playerNo = playerNo;
            point->pos = *pos;
            break;
        }
    }
}

/* The nearest target object left within range degrees of rotY and dist; NULL if none. */
M674_OBJ *fn_1_DC2C(HuVecF *pos, float rotY, float range, float dist)
{
    M674_OBJ *base;
    s32 i;
    OMOBJ *obj;
    M674_WORK *work;
    M674_OBJ *ret = NULL;
    float min = 100000.0f;
    float dx;
    float dy;
    float dz;
    float value;

    for (i = 0; i < 26; i++) {
        obj = lbl_1_bss_310[i];
        if (obj == NULL) {
            continue;
        }
        work = obj->data;
        if (work == NULL) {
            continue;
        }
        base = &work->obj;
        if (base->hitF) {
            continue;
        }
        dx = base->pos.x - pos->x;
        dy = base->pos.y - pos->y;
        dz = base->pos.z - pos->z;
        if (range < 180.0) {
            value = 180.0 * (atan2(dx, dz) / M_PI);
            value = fmodf(value - rotY, 360.0);
            if (value < 0.0f) {
                value += 360.0f;
            }
            if (value > range && value < 360.0f - range) {
                continue;
            }
        }
        value = sqrtf(dx * dx + dy * dy + dz * dz);
        if (value > dist) {
            continue;
        }
        if (value < min) {
            min = value;
            ret = base;
        }
    }
    return ret;
}

/* The number of target objects left. */
s32 fn_1_DF88(void)
{
    s32 i;
    OMOBJ *obj;
    s32 num = 0;
    M674_WORK *work;
    M674_OBJ *base;

    for (i = 0; i < 26; i++) {
        obj = lbl_1_bss_310[i];
        if (obj == NULL) {
            continue;
        }
        work = obj->data;
        if (work == NULL) {
            continue;
        }
        base = &work->obj;
        if (base->hitF) {
            continue;
        }
        num++;
    }
    return num;
}

HuVecF lbl_1_data_668 = { 0.0f, 0.0f, 0.0f };
float lbl_1_data_674 = 280.0f;

/* The number of target objects left at least lbl_1_data_674 from the centre. */
s32 fn_1_E014(void)
{
    s32 i;
    OMOBJ *obj;
    M674_OBJ *base;
    s32 num = 0;
    M674_WORK *work;

    for (i = 0; i < 26; i++) {
        obj = lbl_1_bss_310[i];
        if (obj == NULL) {
            continue;
        }
        work = obj->data;
        if (work == NULL) {
            continue;
        }
        base = &work->obj;
        if (base->hitF) {
            continue;
        }
        if (fn_1_4E18(&lbl_1_data_668, &base->pos) < lbl_1_data_674) {
            continue;
        }
        num++;
    }
    return num;
}

/* @@FILE draw.c@@ */
/* CodeWarrior emits .bss in reverse definition order. */
OMOBJMAN *lbl_1_bss_6C4;
OMOBJ *lbl_1_bss_6C0;

void fn_1_E0C4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M674_DRAWWORK *work;

    lbl_1_bss_6C4 = objman;
    obj = omAddObjEx(lbl_1_bss_6C4, 16, 3, 0, -1, fn_1_E180);
    lbl_1_bss_6C0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_DRAWWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M674_DRAWWORK));
    fn_1_E1C8(obj);
    fn_1_E460(obj);
    fn_1_E8B8(obj);
}

void fn_1_E17C(void)
{
}

void fn_1_E180(OMOBJ *obj)
{
    obj->objFunc = fn_1_E190;
}

void fn_1_E190(OMOBJ *obj)
{
    fn_1_E4DC(obj);
    fn_1_E92C(obj);
}

GXColor lbl_1_data_678[2] = { { 0xC0, 0xC0, 0xC0, 0x60 }, { 0x90, 0x90, 0xD0, 0x60 } };

void fn_1_E1C8(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    ANIMDATA *anim;
    HU3D_PARTICLE_DATA *data;
    s16 modelId;
    HU3D_PARTICLE *particle;
    s32 i;

    work->color = lbl_1_data_678[0];
    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_E18(15), HU_MEMNUM_OVL, HEAP_MODEL));
    modelId = Hu3DParticleCreate(anim, 128);
    obj->mdlId[0] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_E300);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_E300(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->scale += 4.0f;
            data->color.a -= 2;
            if (data->color.a < 5) {
                data->time = -1;
                data->scale = 0.0f;
            } else {
                data->pos.x += data->accel.x;
                data->pos.y += data->accel.y;
                data->pos.z += data->accel.z;
                data->accel.x *= 0.9;
                data->accel.y -= 0.2;
                data->accel.z *= 0.9;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_E460(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    s16 modelId = Hu3DHookFuncCreate(fn_1_E56C);

    obj->mdlId[1] = modelId;
    Hu3DModelLayerSet(modelId, 2);
    work->anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_E18(14), HU_MEMNUM_OVL, HEAP_MODEL));
}

void fn_1_E4DC(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    M674_DUST *dust;
    GXColor *color;
    s32 i;
    s32 alpha;

    for (i = 0; i < 128; i++) {
        dust = &work->dust[i];
        if (dust->mode != 0) {
            dust->scale += dust->speed;
            color = (GXColor *)&dust->color;
            alpha = color->a - 2;
            color->a = alpha;
            if (alpha <= 0) {
                dust->mode = 0;
            }
        }
    }
}

void fn_1_E56C(HU3D_MODEL *model, Mtx *mtx)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
    s32 i;
    M674_DUST *dust;
    u32 color;
    float size;
    float x;
    float y;
    float z;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    HuSprTexLoad(work->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (i = 0; i < 128; i++) {
        dust = &work->dust[i];
        if (dust->mode != 0) {
            color = dust->color;
            size = dust->size * dust->scale;
            x = dust->pos.x;
            y = dust->pos.y;
            z = dust->pos.z;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(x - size, y, z - size);
            GXColor1u32(color);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(x + size, y, z - size);
            GXColor1u32(color);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(x + size, y, z + size);
            GXColor1u32(color);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(x - size, y, z + size);
            GXColor1u32(color);
            GXTexCoord2f32(0.0f, 1.0f);
            GXEnd();
        }
    }
}

/* unused: the code below repeats the values */
static const struct {
    HuVecF pos;
    GXTexFmt fmt;
    u16 w;
    u16 h;
    float size;
} waterParam = { { 0.0f, 0.0f, 0.0f }, GX_TF_RGB565, 320, 240, 600.0f };
static const u8 discColor[2 * 2] ATTRIBUTE_ALIGN(32) = { 0x02, 0xF9, 0x0D, 0x20 };
static const GXColor waterColor = { 0x10, 0x10, 0x10, 0x16 };
/* unused */
static const u8 discColor2[2 * 2] ATTRIBUTE_ALIGN(32) = { 0x00, 0x0B, 0x03, 0x61 };
static const GXColor waterColor2 = { 0x10, 0x10, 0x10, 0x09 };

void fn_1_E8B8(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    M674_WATER *water = &work->water;
    s16 modelId = Hu3DHookFuncCreate(fn_1_E980);

    obj->mdlId[2] = modelId;
    fn_1_E9D8(obj, water);
    work->waterF = 1;
}

void fn_1_E92C(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    M674_WATER *water = &work->water;

    if (work->waterF) {
        fn_1_EBDC(water);
    }
}

void fn_1_E980(HU3D_MODEL *model, Mtx *mtx)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
    M674_WATER *water = &work->water;

    fn_1_F028(water, mtx);
}

void fn_1_E9D8(OMOBJ *obj, M674_WATER *water)
{
    u32 size;
    s16 modelId = obj->mdlId[2];

    Hu3DModelLayerSet(modelId, 4);
    if (water->copyBuf == NULL) {
        size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
        water->copyBuf = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        water->bumpData = HuDataSelHeapReadNum(fn_1_E18(16), HU_MEMNUM_OVL, HEAP_MODEL);
        water->waveAnim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_E18(17), HU_MEMNUM_OVL, HEAP_MODEL));
        water->scrollA = 0.0f;
        water->scrollB = 0.0f;
        PSMTXIdentity(water->model);
        PSMTXIdentity(water->texMtxWave);
        PSMTXIdentity(water->texMtxBump);
        PSMTXIdentity(water->texMtxWave2);
        GXInitTexObj(&water->screenTex, water->copyBuf, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObj(&water->bumpTex, water->bumpData, 128, 128, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_TRUE);
        GXInitTexObjLOD(&water->bumpTex, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, 7.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
}

void fn_1_EB6C(HuVecF *pos, float *far)
{
    HuVecF temp;
    float near;

    Hu3DCameraPosGet(1, pos, &temp, &temp);
    Hu3DCameraPerspectiveGet(1, &near, &near, far);
    *far *= 1.8;
}

void fn_1_EBDC(M674_WATER *water)
{
    HuVecF pos;
    float far;
    float scale;

    fn_1_EB6C(&pos, &far);
    PSMTXScale(water->model, far, 1.0f, far);
    PSMTXTransApply(water->model, water->model, pos.x, 0.0f, pos.z);
    water->scrollA -= 1.4285714285714286;
    water->scrollB -= 0.5882352941176471;
    scale = far / 600.0f;
    PSMTXScale(water->texMtxWave, scale, scale, 1.0f);
    PSMTXTransApply(water->texMtxWave, water->texMtxWave, (pos.x - 0.5 * water->scrollA) / 600.0,
        (pos.z + 0.8 * water->scrollB) / 600.0, 0.0f);
    PSMTXScale(water->texMtxBump, scale, scale, 1.0f);
    PSMTXTransApply(water->texMtxBump, water->texMtxBump, (pos.x + water->scrollA) / 600.0f, (pos.z + water->scrollB) / 600.0f, 0.0f);
    PSMTXScale(water->texMtxWave2, scale, scale, 1.0f);
    PSMTXTransApply(water->texMtxWave2, water->texMtxWave2, pos.x / 600.0f, pos.z / 600.0f, 0.0f);
}

void fn_1_EE3C(M674_WATER *water, GXTexMapID map, u32 texMtx, Mtx mtx)
{
    Mtx mtxTex;
    float fov;
    float temp;

    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(water->copyBuf, GX_FALSE);
    GXPixModeSync();
    GXLoadTexObj(&water->screenTex, map);
    Hu3DCameraPerspectiveGet(1, &fov, &temp, &temp);
    C_MTXLightPerspective(mtxTex, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(mtxTex, mtx, mtxTex);
    GXLoadTexMtxImm(mtxTex, texMtx, GX_MTX3x4);
}

void fn_1_EF30(M674_WATER *water, GXTexMapID map, u32 texMtx)
{
    GXLoadTexObj(&water->bumpTex, map);
    GXLoadTexMtxImm(water->texMtxBump, texMtx, GX_MTX2x4);
}

void fn_1_EF7C(M674_WATER *water, GXTexMapID map, u32 texMtx)
{
    HuSprTexLoad(water->waveAnim, 0, map, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(water->texMtxWave2, texMtx, GX_MTX2x4);
}

void fn_1_EFD8(M674_WATER *water, GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord)
{
    GXSetIndTexOrder(stage, coord, map);
    GXSetIndTexCoordScale(stage, GX_ITS_1, GX_ITS_1);
}

void fn_1_F028(M674_WATER *water, Mtx *mtx)
{
    static const float indMtx[3][2][3] = {
        { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } },
        { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } },
        { { 0.03f, 0.0f, 0.0f }, { 0.0f, 0.03f, 0.0f } },
    };
    Mtx mv;

    PSMTXConcat(*mtx, water->model, mv);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    fn_1_EE3C(water, GX_TEXMAP0, GX_TEXMTX0, mv);
    fn_1_EF30(water, GX_TEXMAP1, GX_TEXMTX1);
    fn_1_EF7C(water, GX_TEXMAP2, GX_TEXMTX2);
    GXLoadTexMtxImm(water->texMtxWave, GX_TEXMTX3, GX_MTX2x4);
    GXSetNumTexGens(4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexMtx(GX_ITM_0, (float (*)[3])indMtx[0], 0);
    GXSetIndTexMtx(GX_ITM_1, (float (*)[3])indMtx[1], 0);
    GXSetIndTexMtx(GX_ITM_2, (float (*)[3])indMtx[2], 0);
    GXSetNumIndStages(2);
    fn_1_EFD8(water, GX_INDTEXSTAGE0, GX_TEXMAP1, GX_TEXCOORD2);
    fn_1_EFD8(water, GX_INDTEXSTAGE1, GX_TEXMAP2, GX_TEXCOORD3);
    GXSetTevKColor(GX_KCOLOR0, waterColor);
    GXSetNumTevStages(4);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_CPREV, GX_CC_RASC, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE3, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_2);
    GXSetTevKColorSel(GX_TEVSTAGE3, GX_TEV_KCSEL_K0_A);
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD2, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    fn_1_F5D8(water);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTevDirect(GX_TEVSTAGE3);
    GXSetNumIndStages(0);
}

static const GXVtxDescList discDesc[] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_TEX0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList discFmt[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 14 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_S16, 14 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};
static const u8 discPos[0xc0] ATTRIBUTE_ALIGN(32) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00,
    0xF9, 0x1F, 0x00, 0x00, 0x1F, 0x40, 0xF2, 0x91, 0x00, 0x00, 0x1D, 0x0A,
    0xEC, 0xA3, 0x00, 0x00, 0x19, 0x79, 0xE7, 0x9D, 0x00, 0x00, 0x14, 0xB7,
    0xE3, 0xBB, 0x00, 0x00, 0x0E, 0xFD, 0xE1, 0x2B, 0x00, 0x00, 0x08, 0x8F,
    0xE0, 0x0D, 0x00, 0x00, 0x01, 0xBB, 0xE0, 0x6C, 0x00, 0x00, 0xFA, 0xD3,
    0xE2, 0x46, 0x00, 0x00, 0xF4, 0x28, 0xE5, 0x84, 0x00, 0x00, 0xEE, 0x0B,
    0xE9, 0xFF, 0x00, 0x00, 0xE8, 0xC5, 0xEF, 0x81, 0x00, 0x00, 0xE4, 0x95,
    0xF5, 0xC9, 0x00, 0x00, 0xE1, 0xAD, 0xFC, 0x8B, 0x00, 0x00, 0xE0, 0x31,
    0x03, 0x75, 0x00, 0x00, 0xE0, 0x31, 0x0A, 0x37, 0x00, 0x00, 0xE1, 0xAD,
    0x10, 0x7F, 0x00, 0x00, 0xE4, 0x95, 0x16, 0x01, 0x00, 0x00, 0xE8, 0xC5,
    0x1A, 0x7C, 0x00, 0x00, 0xEE, 0x0B, 0x1D, 0xBA, 0x00, 0x00, 0xF4, 0x28,
    0x1F, 0x94, 0x00, 0x00, 0xFA, 0xD3, 0x1F, 0xF3, 0x00, 0x00, 0x01, 0xBB,
    0x1E, 0xD5, 0x00, 0x00, 0x08, 0x8F, 0x1C, 0x45, 0x00, 0x00, 0x0E, 0xFD,
    0x18, 0x63, 0x00, 0x00, 0x14, 0xB7, 0x13, 0x5D, 0x00, 0x00, 0x19, 0x79,
    0x0D, 0x6F, 0x00, 0x00, 0x1D, 0x0A, 0x06, 0xE1, 0x00, 0x00, 0x1F, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u8 discTex[0x80] ATTRIBUTE_ALIGN(32) = {
    0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x40, 0x00, 0x19, 0x1E, 0x3F, 0x40,
    0x12, 0x90, 0x3D, 0x0A, 0x0C, 0xA2, 0x39, 0x79, 0x07, 0x9C, 0x34, 0xB7,
    0x03, 0xBA, 0x2E, 0xFD, 0x01, 0x2A, 0x28, 0x8F, 0x00, 0x0C, 0x21, 0xBB,
    0x00, 0x6B, 0x1A, 0xD2, 0x02, 0x45, 0x14, 0x27, 0x05, 0x83, 0x0E, 0x0A,
    0x09, 0xFE, 0x08, 0xC4, 0x0F, 0x80, 0x04, 0x94, 0x15, 0xC8, 0x01, 0xAC,
    0x1C, 0x8A, 0x00, 0x30, 0x23, 0x75, 0x00, 0x30, 0x2A, 0x37, 0x01, 0xAC,
    0x30, 0x7F, 0x04, 0x94, 0x36, 0x01, 0x08, 0xC4, 0x3A, 0x7C, 0x0E, 0x0A,
    0x3D, 0xBA, 0x14, 0x27, 0x3F, 0x94, 0x1A, 0xD2, 0x3F, 0xF3, 0x21, 0xBB,
    0x3E, 0xD5, 0x28, 0x8F, 0x3C, 0x45, 0x2E, 0xFD, 0x38, 0x63, 0x34, 0xB7,
    0x33, 0x5D, 0x39, 0x79, 0x2D, 0x6F, 0x3D, 0x0A, 0x26, 0xE1, 0x3F, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u8 discList[0x60] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x1F, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x02, 0x00, 0x02,
    0x03, 0x00, 0x03, 0x04, 0x00, 0x04, 0x05, 0x00, 0x05, 0x06, 0x00, 0x06,
    0x07, 0x00, 0x07, 0x08, 0x00, 0x08, 0x09, 0x00, 0x09, 0x0A, 0x00, 0x0A,
    0x0B, 0x00, 0x0B, 0x0C, 0x00, 0x0C, 0x0D, 0x00, 0x0D, 0x0E, 0x00, 0x0E,
    0x0F, 0x00, 0x0F, 0x10, 0x00, 0x10, 0x11, 0x00, 0x11, 0x12, 0x00, 0x12,
    0x13, 0x00, 0x13, 0x14, 0x00, 0x14, 0x15, 0x00, 0x15, 0x16, 0x00, 0x16,
    0x17, 0x00, 0x17, 0x18, 0x00, 0x18, 0x19, 0x00, 0x19, 0x1A, 0x00, 0x1A,
    0x1B, 0x00, 0x1B, 0x1C, 0x00, 0x1C, 0x1D, 0x00, 0x1D, 0x01, 0x00, 0x01,
};

void fn_1_F5D8(M674_WATER *water)
{
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)discDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)discFmt);
    GXSetArray(GX_VA_POS, (void *)discPos, 6);
    GXSetArray(GX_VA_CLR0, (void *)discColor, 2);
    GXSetArray(GX_VA_TEX0, (void *)discTex, 4);
    GXCallDisplayList((void *)discList, sizeof(discList));
}

void fn_1_F660(HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
    s16 modelId = obj->mdlId[0];
    HU3D_PARTICLE *particle = Hu3DData[modelId].hookData;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    float x;
    float z;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            x = 50.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            z = 50.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            data->pos.x = pos->x + x;
            data->pos.y = pos->y + 30.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->pos.z = pos->z + z;
            data->accel.x = 0.05 * x;
            data->accel.y = 5.0 + 0.3 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->accel.z = 0.05 * z;
            data->scale = 40.0 + 20.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->zRot = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->color = work->color;
            break;
        }
    }
}

void fn_1_F9A4(HuVecF *pos, float size, float scale, float speed, u8 alpha)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
    s32 i;
    M674_DUST *dust;

    for (i = 0; i < 128; i++) {
        dust = &work->dust[i];
        if (dust->mode == 0) {
            dust->mode = 1;
            dust->color = 0xFFFFFF00 + alpha;
            dust->size = size;
            dust->speed = speed;
            dust->scale = scale;
            dust->pos = *pos;
            break;
        }
    }
}

/* @@FILE score.c@@ */
OMOBJ *lbl_1_bss_6C8;

HuVecF lbl_1_data_680[4] = {
    { 76.0f, 64.0f, 0.0f },
    { 192.4f, 64.0f, 0.0f },
    { 383.6f, 64.0f, 0.0f },
    { 500.0f, 64.0f, 0.0f },
};

void fn_1_FA48(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M674_SCOREWORK *work;

    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_FAD4);
    lbl_1_bss_6C8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M674_SCOREWORK));
}

void fn_1_FAD0(void)
{
}

void fn_1_FAD4(OMOBJ *obj)
{
    fn_1_FB38(obj);
    obj->objFunc = fn_1_FB10;
}

void fn_1_FB10(OMOBJ *obj)
{
    fn_1_FDA0(obj);
}

void fn_1_FB38(OMOBJ *obj)
{
    M674_SCOREWORK *work = obj->data;
    ANIMDATA *animIcon;
    ANIMDATA *animNum;
    s32 i;
    M674_SCOREENTRY *entry;
    s16 boxId;
    s16 grpId;
    s32 j;
    MGSCORE *score;

    animIcon = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_E18(13), HU_MEMNUM_OVL, HEAP_MODEL));
    animNum = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mgconst, 0x30), HU_MEMNUM_OVL, HEAP_MODEL));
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
        HuSprGrpMemberSet(grpId, 0, HuSprCreate(animIcon, 50, 0));
        HuSprPosSet(grpId, 0, -9.0f, 0.0f);
        HuSprGrpMemberSet(grpId, 1, HuSprCreate(animNum, 50, 0));
        HuSprPosSet(grpId, 1, 6.0f, 0.0f);
        HuSprBankSet(grpId, 1, 15);
        HuSprColorSet(grpId, 1, 255, 255, 255);
        for (j = 0; j < 2; j++) {
            HuSprAttrSet(grpId, j, HUSPR_ATTR_NOANIM);
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
        }
        entry->x = lbl_1_data_680[i].x;
        entry->y = lbl_1_data_680[i].y;
        fn_1_FF9C(entry);
    }
}

void fn_1_FDA0(OMOBJ *obj)
{
    M674_SCOREWORK *work = obj->data;
    s32 i;
    M674_SCOREENTRY *entry;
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

void fn_1_FF9C(M674_SCOREENTRY *entry)
{
    float x = entry->x;
    float y = entry->y;

    MgScoreBoxPosSet(entry->boxId, x, y);
    MgScorePosSet(entry->score, 22.0f + x, y);
    HuSprGrpPosSet(entry->grpId, x, y);
}

void fn_1_10028(s32 playerNo, s32 value)
{
    M674_SCOREWORK *work;
    M674_SCOREENTRY *entry;

    if (lbl_1_bss_6C8 != NULL) {
        work = lbl_1_bss_6C8->data;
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

void fn_1_100A4(void)
{
    M674_SCOREWORK *work;

    if (lbl_1_bss_6C8 != NULL) {
        work = lbl_1_bss_6C8->data;
        if (work->mode == 0) {
            work->mode++;
        }
    }
}

s32 fn_1_100F8(s32 playerNo)
{
    s32 value = 0;
    M674_SCOREWORK *work;

    if (lbl_1_bss_6C8 != NULL) {
        work = lbl_1_bss_6C8->data;
        value = work->entry[playerNo].value;
    }
    return value;
}

void fn_1_10150(s32 playerNo, float *x, float *y)
{
    M674_SCOREWORK *work;
    M674_SCOREENTRY *entry;

    if (lbl_1_bss_6C8 != NULL) {
        work = lbl_1_bss_6C8->data;
        entry = &work->entry[playerNo];
        *x = entry->x;
        *y = entry->y;
    }
}

s32 fn_1_101B0(void)
{
    return 0;
}

/* @@FILE coll.c@@ */
OMOBJ *lbl_1_bss_6D0;

void fn_1_101B8(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M674_COLLWORK *work;

    obj = omAddObjEx(objman, 18, 0, 0, -1, fn_1_10244);
    lbl_1_bss_6D0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_COLLWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M674_COLLWORK));
}

void fn_1_10240(void)
{
}

void fn_1_10244(OMOBJ *obj)
{
    obj->objFunc = fn_1_10254;
}

void fn_1_10254(OMOBJ *obj)
{
    M674_COLLWORK *work = obj->data;
    s32 i;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (++work->time < 3) {
                break;
            }
            for (i = 0; i < 100; i++) {
                fn_1_10308(obj);
            }
            work->mode++;
            break;
        default:
            fn_1_10308(obj);
            break;
    }
}

void fn_1_10308(OMOBJ *obj)
{
    M674_COLLWORK *work = obj->data;
    M674_COLL *a;
    M674_COLL *b;
    s32 i;
    M674_COLL *collA;
    s32 j;
    void *collB;

    for (i = 0; i < 31; i++) {
        collA = work->body[i];
        if (collA != NULL && collA->shape == 0) {
            collA->ground = NULL;
        }
    }
    for (i = 0; i < 31; i++) {
        collA = work->body[i];
        if (collA == NULL) {
            continue;
        }
        a = collA;
        if (!(a->flag & 1)) {
            continue;
        }
        if (a->shape != 0) {
            continue;
        }
        for (j = i + 1; j < 31; j++) {
            collB = work->body[j];
            if (collB != NULL) {
                b = collB;
                if (!(b->flag & 1)) {
                    continue;
                }
                if (!(a->mask & b->mask)) {
                    continue;
                }
                if (a->ignoreObj != NULL && a->ignoreObj == b->obj) {
                    continue;
                }
                if (b->ignoreObj != NULL && b->ignoreObj == a->obj) {
                    continue;
                }
                if (b->shape == 0) {
                    fn_1_105A0(collA, collB);
                }
            }
        }
        if (a->flag & 2) {
            continue;
        }
        for (j = 0; j < 10; j++) {
            collB = work->field[j];
            if (collB != NULL) {
                b = collB;
                if (!(b->flag & 1)) {
                    continue;
                }
                if (!(a->mask & b->mask)) {
                    continue;
                }
                if (a->ignoreObj != NULL && a->ignoreObj == b->obj) {
                    continue;
                }
                if (b->ignoreObj != NULL && b->ignoreObj == a->obj) {
                    continue;
                }
                switch (b->shape) {
                    case 10:
                        fn_1_10950(collA, collB);
                        break;
                    case 11:
                        fn_1_10F2C(collA, collB);
                        break;
                }
            }
        }
    }
    for (i = 0; i < 31; i++) {
        collA = work->body[i];
        if (collA != NULL) {
            a = collA;
            if (a->hook != NULL) {
                a->hook(a->obj);
            }
        }
    }
}

BOOL fn_1_105A0(M674_COLL *a, M674_COLL *b)
{
    HuVecF *posA = a->pos;
    HuVecF *posB = b->pos;
    float dx = posB->x - posA->x;
    float dy = posB->y - posA->y;
    float dz = posB->z - posA->z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    float radius = a->radius + b->radius;
    float dirX;
    float dirZ;

    if (radius > dist) {
        if (dist == 0.0) {
            dirX = 0.0f;
            dirZ = -1.0f;
        } else {
            dirX = dx / dist;
            dirZ = dz / dist;
        }
        if (a->weight != 0.0 || b->weight == 0.0) {
            a->pos->x += dx - dirX * radius;
            a->pos->z += dz - dirZ * radius;
        }
        if (b->weight != 0.0 || a->weight == 0.0) {
            b->pos->x += -dx + dirX * radius;
            b->pos->z += -dz + dirZ * radius;
        }
        if (a->hitHook != NULL) {
            a->hitHook(a, b);
        }
        if (b->hitHook != NULL) {
            b->hitHook(b, a);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_10950(M674_COLL *coll, M674_COLLCYL *cyl)
{
    HuVecF *pos = coll->pos;
    HuVecF *center = &cyl->pos;
    float bottom = center->y + cyl->ofsY;
    float top = bottom + cyl->height;
    float rateIn = cyl->inZ / cyl->inX;
    float rateOut = cyl->outZ / cyl->outX;
    float radiusIn = rateIn * (cyl->inX - coll->radius);
    float radiusOut = rateOut * (cyl->outX + coll->radius);
    float depthY;
    float inX;
    float inZ;
    float distIn;
    float depthIn;
    float outX;
    float outZ;
    float distOut;
    float depthOut;
    float radiusX;
    float radiusZ;
    float angle;

    if (!(pos->y < bottom)) {
        depthY = top - pos->y;
        if (!(depthY < 0.0f)) {
            inX = rateIn * (pos->x - center->x);
            inZ = pos->z - center->z;
            distIn = sqrtf(inX * inX + inZ * inZ);
            depthIn = distIn - radiusIn;
            if (!(depthIn < 0.0f)) {
                outX = rateOut * (pos->x - center->x);
                outZ = pos->z - center->z;
                distOut = sqrtf(outX * outX + outZ * outZ);
                depthOut = radiusOut - distOut;
                if (!(depthOut < 0.0f)) {
                    if (depthY < depthIn && depthY < depthOut && !(coll->flag & 4)) {
                        pos->y = top;
                        coll->vel->y = 0.0f;
                        coll->ground = cyl;
                    } else {
                        if (depthIn < depthOut) {
                            radiusX = cyl->inX - coll->radius;
                            radiusZ = cyl->inZ - coll->radius;
                            angle = 180.0 * (atan2(inX, inZ) / M_PI);
                        } else {
                            radiusX = cyl->outX + coll->radius;
                            radiusZ = cyl->outZ + coll->radius;
                            angle = 180.0 * (atan2(outX, outZ) / M_PI);
                        }
                        pos->x = center->x + radiusX * sin(M_PI * angle / 180.0);
                        pos->z = center->z + radiusZ * cos(M_PI * angle / 180.0);
                    }
                    if (coll->hitHook != NULL) {
                        coll->hitHook(coll, (M674_COLL *)cyl);
                    }
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
BOOL fn_1_10F2C(M674_COLL *coll, M674_COLLAREA *area)
{
    float rate = area->radiusZ / area->radiusX;
    float dx = rate * (coll->pos->x - area->pos.x);
    float dz = coll->pos->z - area->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    float angle;

    if ((area->insideF && dist > area->radiusZ) || (!area->insideF && dist < area->radiusZ)) {
        angle = 180.0 * (atan2(dx, dz) / M_PI);
        coll->pos->x = area->pos.x + area->radiusX * sin(M_PI * angle / 180.0);
        coll->pos->z = area->pos.z + area->radiusZ * cos(M_PI * angle / 180.0);
        if (coll->hitHook != NULL) {
            coll->hitHook(coll, (M674_COLL *)area);
        }
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_11218(M674_COLL *coll)
{
    OMOBJ *obj;
    M674_COLLWORK *work;
    M674_COLL **list;
    s32 i;

    if (lbl_1_bss_6D0 != NULL) {
        obj = lbl_1_bss_6D0;
        work = obj->data;
        for (list = work->body, i = 0; i < 31; i++, list++) {
            if (*list == NULL) {
                *list = coll;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_112A8(void *field)
{
    OMOBJ *obj;
    M674_COLLWORK *work;
    M674_COLLFIELD **list;
    s32 i;

    if (lbl_1_bss_6D0 != NULL) {
        obj = lbl_1_bss_6D0;
        work = obj->data;
        for (list = work->field, i = 0; i < 10; i++, list++) {
            if (*list == NULL) {
                *list = field;
                return i + 31;
            }
        }
    }
    return -1;
}

void fn_1_11338(s32 no)
{
    OMOBJ *obj;
    M674_COLLWORK *work;

    if (lbl_1_bss_6D0 != NULL) {
        obj = lbl_1_bss_6D0;
        work = obj->data;
        if (no < 0) {
            return;
        }
        if (no < 31) {
            work->body[no] = NULL;
        }
        no -= 31;
        if (no < 10) {
            work->field[no] = NULL;
        }
    }
}

void *fn_1_113B8(s32 no)
{
    OMOBJ *obj;
    M674_COLLWORK *work;

    if (lbl_1_bss_6D0 != NULL) {
        obj = lbl_1_bss_6D0;
        work = obj->data;
        if (no < 0) {
            return NULL;
        }
        if (no < 31) {
            return work->body[no];
        }
        no -= 31;
        if (no < 10) {
            return work->field[no];
        }
    }
    return NULL;
}

void *fn_1_11444(u32 type, s32 index)
{
    OMOBJ *obj;
    M674_COLLWORK *work;
    M674_COLLFIELD *base;
    s32 i;
    M674_COLLFIELD *coll;

    if (lbl_1_bss_6D0 != NULL) {
        obj = lbl_1_bss_6D0;
        work = obj->data;
        for (i = 0; i < 10; i++) {
            coll = work->field[i];
            if (coll != NULL) {
                base = coll;
                if (base->type == type && base->index == index) {
                    return coll;
                }
            }
        }
    }
    return NULL;
}

/* @@END@@ */

/* @@STUBS@@ part 1 functions called here, for scoring only */
s32 fn_1_E18(s32 fileNo)
{
    return 0;
}

s32 fn_1_E20(void)
{
    return 0;
}

s32 fn_1_F3C(void)
{
    return 0;
}

s32 fn_1_36BC(HuVecF *pos)
{
    return 0;
}

s32 fn_1_4040(s32 seNo, HuVecF *pos)
{
    return 0;
}

s32 fn_1_4994(s32 dataNum)
{
    return 0;
}

float fn_1_4BAC(float start, float end, float t)
{
    return 0;
}

float fn_1_4CC8(float start, float end)
{
    return 0;
}

float fn_1_4D7C(HuVecF *a, HuVecF *b)
{
    return 0;
}

float fn_1_4E18(HuVecF *a, HuVecF *b)
{
    return 0;
}

void fn_1_4F84(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
}

s32 fn_1_4FDC(HuVecF *a, HuVecF *b, float gravity, float height, HuVecF *vel)
{
    return 0;
}

void fn_1_67B0(M674_OBJ *work)
{
}

void fn_1_67CC(M674_OBJ *work, s32 motNo, float speed)
{
}

s32 fn_1_7660(M674_COLL *coll, M674_COLL *other)
{
    return 0;
}

void fn_1_8894(M674_OBJ *work)
{
}

void fn_1_88C8(M674_OBJ *work, s32 modelId)
{
}

