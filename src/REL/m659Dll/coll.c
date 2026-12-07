/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m659Dll/m659.h"

/* math.h's sqrtf and sqrt, with sqrtf's constants as literals: retail's .rodata here has no sqrtf statics */
extern int __float_nan[];
extern int __float_huge[];

#pragma cplusplus on

static inline float sqrtf(float x)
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

static inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    }
    else if (x == 0) {
        return 0;
    }
    else if (x) {
        return *(float *)__float_nan;
    }
    return *(float *)__float_huge;
}

#pragma cplusplus reset

OMOBJ *lbl_1_bss_54;
s32 lbl_1_bss_50;

/* MSL's __fpclassifyf (float.h); isnan() is fpclassify(x) == 1 */
static inline s32 fn_1_FpClassifyF(float value)
{
    switch (*(s32 *)&value & 0x7F800000) {
        case 0x7F800000:
            if ((*(s32 *)&value & 0x7FFFFF) != 0) {
                return 1;
            }
            return 2;
        case 0:
            if ((*(s32 *)&value & 0x7FFFFF) != 0) {
                return 5;
            }
            return 3;
    }
    return 4;
}

void fn_1_41F4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M659_COLWORK *work;
    obj = omAddObjEx(objman, 70, 0, 0, -1, fn_1_4280);
    lbl_1_bss_54 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659_COLWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M659_COLWORK));
}

void fn_1_427C(void)
{
}

void fn_1_4280(OMOBJ *obj)
{
    obj->objFunc = fn_1_4290;
}

void fn_1_4290(OMOBJ *obj)
{
    M659_COLWORK *work = obj->data;
    M659COLL *a;
    M659COLL *pa;
    M659COLL *b;
    M659COLL *pb;
    M659COLL *pc;
    s32 i;
    s32 j;
    s32 hitF = 0;

    for (i = 0; i < 200; i++) {
        a = work->ent[i];
        if (a != NULL) {
            pa = a;
            if ((pa->active & 1) && pa->unk10 == 0) {
                for (j = i + 1; j < 200; j++) {
                    b = work->ent[j];
                    if (b != NULL) {
                        pb = b;
                        if ((pb->active & 1) && pb->unk10 == 0 && (pa->group & pb->group)) {
                            if (fn_1_450C(a, b) == 1) {
                                hitF = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    if (hitF == 1) {
        lbl_1_bss_50 = 1;
    }
    for (i = 0; i < 200; i++) {
        a = work->ent[i];
        if (a != NULL) {
            pa = a;
            if (pa->unk10 == 0) {
                pc = a;
                if (fn_1_FpClassifyF(pc->pos->x) == 1 || fn_1_FpClassifyF(pc->pos->z) == 1) {
                    *pc->pos = pc->unk28;
                }
            }
            if (pa->func != NULL) {
                pa->func(pa->obj);
            }
        }
    }
}

s32 fn_1_450C(M659COLL *a, M659COLL *b)
{
    HuVecF *pa = a->pos;
    HuVecF *pb = b->pos;
    float dx = pa->x - pb->x;
    float dz = pa->z - pb->z;
    float dist = sqrtf(dx * dx + dz * dz);
    float sum = a->radius + b->radius;
    float k;
    HuVecF mid;

    if (sum > dist) {
        if (0.0 == dist) {
            dx = 0.0f;
            dz = -1.0f;
        } else {
            dx /= dist;
            dz /= dist;
        }
        mid.x = pa->x + 0.5 * (pb->x - pa->x);
        mid.z = pa->z + 0.5 * (pb->z - pa->z);
        dist = 0.5 * sum;
        pa->x = mid.x + dx * dist;
        pa->z = mid.z + dz * dist;
        pb->x = mid.x - dx * dist;
        pb->z = mid.z - dz * dist;
        if ((a->unk8 || b->unk8) && (b->unk8 || a->unk8)) {
            k = 0.1f;
            a->unk24->x = a->unk24->x + a->unk38 * (k * (dx * dist));
            a->unk24->z += a->unk38 * (k * (dz * dist));
            k = 0.1f;
            b->unk24->x = b->unk24->x - b->unk38 * (k * (dx * dist));
            b->unk24->z -= b->unk38 * (k * (dz * dist));
        }
        if (!lbl_1_bss_50) {
            if (a->hook != NULL) {
                a->hook(a, b);
            }
            if (b->hook != NULL) {
                b->hook(b, a);
            }
        }
        return 1;
    }
    return 0;
}

void fn_1_4918(HuVecF a, HuVecF b, HuVecF *out)
{
    out->x = a.x - b.x;
    out->z = a.z - b.z;
}

double fn_1_493C(HuVecF v)
{
    return sqrt(v.x * v.x + v.z * v.z);
}

double fn_1_4ABC(HuVecF a, HuVecF b)
{
    HuVecF d;
    fn_1_4918(a, b, &d);
    return fn_1_493C(d);
}

s32 fn_1_4CA4(M659COLL *coll)
{
    OMOBJ *obj = lbl_1_bss_54;
    M659_COLWORK *work = obj->data;
    M659COLL **slot = work->ent;
    s32 i;

    for (i = 0; i < 200; i++, slot++) {
        if (*slot == NULL) {
            *slot = coll;
            return i;
        }
    }
    return -1;
}

s32 fn_1_4D1C(M659COLL *box)
{
    OMOBJ *obj = lbl_1_bss_54;
    M659_COLWORK *work = obj->data;
    M659COLL **slot = work->box;
    s32 i;

    for (i = 0; i < 130; i++, slot++) {
        if (*slot == NULL) {
            *slot = box;
            return i + 200;
        }
    }
    return -1;
}

void fn_1_4D94(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_54;
    M659_COLWORK *work = obj->data;

    if (idx >= 0) {
        if (idx < 200) {
            work->ent[idx] = NULL;
        }
        idx -= 200;
        if (idx < 130) {
            work->box[idx] = NULL;
        }
    }
}

M659COLL *fn_1_4DF8(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_54;
    M659_COLWORK *work = obj->data;

    if (idx < 0) {
        return NULL;
    }
    if (idx < 200) {
        return work->ent[idx];
    }
    idx -= 200;
    if (idx < 130) {
        return work->box[idx];
    }
    return NULL;
}
