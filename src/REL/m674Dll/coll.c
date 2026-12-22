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
            collA->floor = NULL;
        }
    }
    for (i = 0; i < 31; i++) {
        collA = work->body[i];
        if (collA == NULL) {
            continue;
        }
        a = collA;
        if (!(a->attr & 1)) {
            continue;
        }
        if (a->shape != 0) {
            continue;
        }
        for (j = i + 1; j < 31; j++) {
            collB = work->body[j];
            if (collB != NULL) {
                b = collB;
                if (!(b->attr & 1)) {
                    continue;
                }
                if (!(a->mask & b->mask)) {
                    continue;
                }
                if (a->unk18 != NULL && a->unk18 == b->obj) {
                    continue;
                }
                if (b->unk18 != NULL && b->unk18 == a->obj) {
                    continue;
                }
                if (b->shape == 0) {
                    fn_1_105A0(collA, collB);
                }
            }
        }
        if (a->attr & 2) {
            continue;
        }
        for (j = 0; j < 10; j++) {
            collB = work->field[j];
            if (collB != NULL) {
                b = collB;
                if (!(b->attr & 1)) {
                    continue;
                }
                if (!(a->mask & b->mask)) {
                    continue;
                }
                if (a->unk18 != NULL && a->unk18 == b->obj) {
                    continue;
                }
                if (b->unk18 != NULL && b->unk18 == a->obj) {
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
            if (a->func != NULL) {
                a->func(a->obj);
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
        if (a->unk3C != 0.0 || b->unk3C == 0.0) {
            a->pos->x += dx - dirX * radius;
            a->pos->z += dz - dirZ * radius;
        }
        if (b->unk3C != 0.0 || a->unk3C == 0.0) {
            b->pos->x += -dx + dirX * radius;
            b->pos->z += -dz + dirZ * radius;
        }
        if (a->hitFunc != NULL) {
            a->hitFunc(a, b);
        }
        if (b->hitFunc != NULL) {
            b->hitFunc(b, a);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_10950(M674_COLL *coll, M674_ZONEBOX *cyl)
{
    HuVecF *pos = coll->pos;
    HuVecF *center = &cyl->pos;
    float bottom = center->y + cyl->minY;
    float top = bottom + cyl->maxY;
    float rateIn = cyl->d / cyl->w;
    float rateOut = cyl->outD / cyl->outW;
    float radiusIn = rateIn * (cyl->w - coll->radius);
    float radiusOut = rateOut * (cyl->outW + coll->radius);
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
                    if (depthY < depthIn && depthY < depthOut && !(coll->attr & 4)) {
                        pos->y = top;
                        coll->vel->y = 0.0f;
                        coll->floor = (M674_COLL *)cyl;
                    } else {
                        if (depthIn < depthOut) {
                            radiusX = cyl->w - coll->radius;
                            radiusZ = cyl->d - coll->radius;
                            angle = 180.0 * (atan2(inX, inZ) / M_PI);
                        } else {
                            radiusX = cyl->outW + coll->radius;
                            radiusZ = cyl->outD + coll->radius;
                            angle = 180.0 * (atan2(outX, outZ) / M_PI);
                        }
                        pos->x = center->x + radiusX * sin(M_PI * angle / 180.0);
                        pos->z = center->z + radiusZ * cos(M_PI * angle / 180.0);
                    }
                    if (coll->hitFunc != NULL) {
                        coll->hitFunc(coll, (M674_COLL *)cyl);
                    }
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
BOOL fn_1_10F2C(M674_COLL *coll, M674_ZONERING *area)
{
    float rate = area->d / area->w;
    float dx = rate * (coll->pos->x - area->pos.x);
    float dz = coll->pos->z - area->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    float angle;

    if ((area->unk34 && dist > area->d) || (!area->unk34 && dist < area->d)) {
        angle = 180.0 * (atan2(dx, dz) / M_PI);
        coll->pos->x = area->pos.x + area->w * sin(M_PI * angle / 180.0);
        coll->pos->z = area->pos.z + area->d * cos(M_PI * angle / 180.0);
        if (coll->hitFunc != NULL) {
            coll->hitFunc(coll, (M674_COLL *)area);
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

s32 fn_1_112A8(M674_ZONEBOX *zone)
{
    OMOBJ *obj;
    M674_COLLWORK *work;
    M674_ZONEBOX **list;
    s32 i;

    if (lbl_1_bss_6D0 != NULL) {
        obj = lbl_1_bss_6D0;
        work = obj->data;
        for (list = work->field, i = 0; i < 10; i++, list++) {
            if (*list == NULL) {
                *list = zone;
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

M674_ZONEBOX *fn_1_11444(u32 type, s32 no)
{
    OMOBJ *obj;
    M674_COLLWORK *work;
    M674_ZONEBOX *base;
    s32 i;
    M674_ZONEBOX *coll;

    if (lbl_1_bss_6D0 != NULL) {
        obj = lbl_1_bss_6D0;
        work = obj->data;
        for (i = 0; i < 10; i++) {
            coll = work->field[i];
            if (coll != NULL) {
                base = coll;
                if (base->type == type && base->no == no) {
                    return coll;
                }
            }
        }
    }
    return NULL;
}
