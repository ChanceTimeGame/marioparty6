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

OMOBJ *lbl_1_bss_10B8;

/* MSL's __fpclassifyf (float.h) */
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

#define isnan(x) (fn_1_FpClassifyF(x) == 1)
#define isinf(x) (fn_1_FpClassifyF(x) == 2)

static inline s32 fn_1_VecBadCheck(HuVecF *vec)
{
    return isnan(vec->x) || isinf(vec->x) || isnan(vec->y) || isinf(vec->y) || isnan(vec->z) || isinf(vec->z);
}

void fn_1_126A4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M676_HITWORK *work;

    obj = omAddObjEx(objman, 18, 0, 0, -1, fn_1_12730);
    lbl_1_bss_10B8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_HITWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M676_HITWORK));
}

void fn_1_1272C(void)
{
}

void fn_1_12730(OMOBJ *obj)
{
    obj->objFunc = fn_1_12740;
}

void fn_1_12740(OMOBJ *obj)
{
    M676_HITWORK *work = obj->data;
    s32 i;
    s32 j;
    M676_COL *colA;
    M676_COL *colB;
    M676_COL *col;
    M676_COL *other;
    M676_COL *colC;

    for (i = 0; i < 84; i++) {
        col = work->col[i];
        if (col != NULL) {
            if (col->unk10 == 0) {
                col->hitF = 0;
            }
        }
    }
    for (i = 0; i < 84; i++) {
        col = work->col[i];
        if (col != NULL) {
            colA = col;
            if ((colA->flag & 1) && colA->unk10 == 0) {
                for (j = i + 1; j < 84; j++) {
                    other = work->col[j];
                    if (other != NULL) {
                        colB = other;
                        if ((colB->flag & 1) && (colA->mask & colB->mask) && (colA->skipObj == NULL || colA->skipObj != colB->obj)
                            && (colB->skipObj == NULL || colB->skipObj != colA->obj) && colB->unk10 == 0) {
                            fn_1_12E04(col, other);
                        }
                    }
                }
                if (!(colA->flag & 2)) {
                    for (j = 0; j < 10; j++) {
                        other = (M676_COL *)work->field[j];
                        if (other != NULL) {
                            colB = other;
                            if ((colB->flag & 1) && (colA->mask & colB->mask) && (colA->skipObj == NULL || colA->skipObj != colB->obj)
                                && (colB->skipObj == NULL || colB->skipObj != colA->obj)) {
                                switch (colB->unk10) {
                                    case 10:
                                        fn_1_131B4(col, (M676_FIELD *)other);
                                        break;
                                    case 11:
                                        fn_1_1378C(col, (M676_FIELD *)other);
                                        break;
                                    case 12:
                                        fn_1_13A78(col, (M676_FIELD *)other);
                                        break;
                                    case 13:
                                        fn_1_13E3C(col, (M676_FIELD *)other);
                                        break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 84; i++) {
        col = work->col[i];
        if (col != NULL) {
            colA = col;
            if (colA->unk10 == 0) {
                colC = col;
                if (fn_1_VecBadCheck(colC->pos)) {
                    *colC->pos = colC->oldPos;
                }
            }
            if (colA->func != NULL) {
                colA->func(colA->obj);
            }
            if (colA->unk10 == 0) {
                colC = col;
                colC->oldPos = *colC->pos;
            }
        }
    }
}

s32 fn_1_12E04(M676_COL *col, M676_COL *other)
{
    HuVecF *posA = col->pos;
    HuVecF *posB = other->pos;
    float dx = posB->x - posA->x;
    float dy = posB->y - posA->y;
    float dz = posB->z - posA->z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    float radius = col->radius + other->radius;
    float dirX;
    float dirZ;

    if (radius > dist) {
        if (0.0 == dist) {
            dirX = 0.0f;
            dirZ = -1.0f;
        } else {
            dirX = dx / dist;
            dirZ = dz / dist;
        }
        if (0.0 != col->unk3C || 0.0 == other->unk3C) {
            col->pos->x += dx - dirX * radius;
            col->pos->z += dz - dirZ * radius;
        }
        if (0.0 != other->unk3C || 0.0 == col->unk3C) {
            other->pos->x += -dx + dirX * radius;
            other->pos->z += -dz + dirZ * radius;
        }
        if (col->hook != NULL) {
            col->hook(col, other);
        }
        if (other->hook != NULL) {
            other->hook(other, col);
        }
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_131B4(M676_COL *col, M676_FIELD *field)
{
    HuVecF *pos = col->pos;
    HuVecF *center = &field->pos;
    float bottom = center->y + field->ring.ofsY;
    float top = bottom + field->ring.height;
    float inRate = field->ring.inZ / field->ring.inX;
    float outRate = field->ring.outZ / field->ring.outX;
    float inRadius = inRate * (field->ring.inX - col->radius);
    float outRadius = outRate * (field->ring.outX + col->radius);
    float depthY;
    float inDx;
    float inDz;
    float inDist;
    float inDepth;
    float outDx;
    float outDz;
    float outDist;
    float outDepth;
    float radiusX;
    float radiusZ;
    float angle;

    if (!(pos->y < bottom)) {
        depthY = top - pos->y;
        if (!(depthY < 0.0f)) {
            inDx = inRate * (pos->x - center->x);
            inDz = pos->z - center->z;
            inDist = sqrtf(inDx * inDx + inDz * inDz);
            inDepth = inDist - inRadius;
            if (!(inDepth < 0.0f)) {
                outDx = outRate * (pos->x - center->x);
                outDz = pos->z - center->z;
                outDist = sqrtf(outDx * outDx + outDz * outDz);
                outDepth = outRadius - outDist;
                if (!(outDepth < 0.0f)) {
                    if (depthY < inDepth && depthY < outDepth && !(col->flag & 4)) {
                        pos->y = top;
                        col->vel->y = 0.0f;
                    } else {
                        if (inDepth < outDepth) {
                            radiusX = field->ring.inX - col->radius;
                            radiusZ = field->ring.inZ - col->radius;
                            angle = 180.0 * (atan2(inDx, inDz) / M_PI);
                        } else {
                            radiusX = field->ring.outX + col->radius;
                            radiusZ = field->ring.outZ + col->radius;
                            angle = 180.0 * (atan2(outDx, outDz) / M_PI);
                        }
                        pos->x = center->x + radiusX * sin(M_PI * angle / 180.0);
                        pos->z = center->z + radiusZ * cos(M_PI * angle / 180.0);
                    }
                    if (col->hook != NULL) {
                        col->hook(col, (M676_COL *)field);
                    }
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

s32 fn_1_1378C(M676_COL *col, M676_FIELD *field)
{
    float rate = field->wall.z / field->wall.x;
    float dx = rate * (col->pos->x - field->pos.x);
    float dz = col->pos->z - field->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    float angle;

    if ((field->wall.insideF != 0 && dist > field->wall.z) || (field->wall.insideF == 0 && dist < field->wall.z)) {
        angle = 180.0 * (atan2(dx, dz) / M_PI);
        col->pos->x = field->pos.x + field->wall.x * sin(M_PI * angle / 180.0);
        col->pos->z = field->pos.z + field->wall.z * cos(M_PI * angle / 180.0);
        if (col->hook != NULL) {
            col->hook(col, (M676_COL *)field);
        }
        return TRUE;
    }
    return FALSE;
}

/* Moves a sphere back out of a box on the first side it crossed */
s32 fn_1_13A78(M676_COL *col, M676_FIELD *field)
{
    float *pos = (float *)col->pos;
    float *oldPos = (float *)&col->oldPos;
    float *min = (float *)&field->pos;
    float *max = (float *)&field->box.max;
    s32 i;
    float now;
    float old;
    float lo;
    float hi;
    float move;
    float dist;

    for (i = 0; i < 3; i++) {
        now = pos[i];
        old = oldPos[i];
        lo = min[i];
        hi = max[i];
        if (!(old + col->radius > lo) && !(now + col->radius <= lo)) {
            move = now - old;
            if (!(move <= 0.0f)) {
                dist = lo - (old + col->radius);
                if (!(dist < 0.0f)) {
                    if (fn_1_13C5C(i, col, field, dist / move)) {
                        return TRUE;
                    }
                }
            }
        }
        if (!(old - col->radius < hi) && !(now - col->radius >= hi)) {
            move = old - now;
            if (!(move <= 0.0f)) {
                dist = old - col->radius - hi;
                if (!(dist < 0.0f)) {
                    if (fn_1_13C5C(i, col, field, dist / move)) {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

s32 fn_1_13C5C(s32 axis, M676_COL *col, M676_FIELD *field, float t)
{
    HuVecF *min = &field->pos;
    HuVecF *max = &field->box.max;
    HuVecF pos;

    fn_1_5698(&col->oldPos, col->pos, t, &pos);
    if (axis != 0) {
        if (pos.x + col->radius < min->x) {
            return FALSE;
        }
        if (pos.x - col->radius > max->x) {
            return FALSE;
        }
    }
    if (axis != 1) {
        if (pos.y + col->radius < min->y) {
            return FALSE;
        }
        if (pos.y - col->radius > max->y) {
            return FALSE;
        }
    }
    if (axis != 2) {
        if (pos.z + col->radius < min->z) {
            return FALSE;
        }
        if (pos.z - col->radius > max->z) {
            return FALSE;
        }
    }
    *col->pos = pos;
    switch (axis) {
        case 0:
            col->vel->x *= -0.8;
            break;
        case 1:
            col->vel->y *= -0.8;
            break;
        case 2:
            col->vel->z *= -0.8;
            break;
    }
    return TRUE;
}

s32 fn_1_13E3C(M676_COL *col, M676_FIELD *field)
{
    if (col->pos->x < field->pos.x) {
        col->pos->x = field->pos.x;
    }
    if (col->pos->x > field->box.max.x) {
        col->pos->x = field->box.max.x;
    }
    if (col->pos->z < field->pos.z) {
        col->pos->z = field->pos.z;
    }
    if (col->pos->z > field->box.max.z) {
        col->pos->z = field->box.max.z;
    }
    return FALSE;
}

s32 fn_1_13EC4(M676_COL *col)
{
    OMOBJ *obj;
    M676_HITWORK *work;
    M676_COL **list;
    s32 i;

    if (lbl_1_bss_10B8 != NULL) {
        obj = lbl_1_bss_10B8;
        work = obj->data;
        for (list = work->col, i = 0; i < 84; i++, list++) {
            if (*list == NULL) {
                *list = col;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_13F54(M676_FIELD *field)
{
    OMOBJ *obj;
    M676_HITWORK *work;
    M676_FIELD **list;
    s32 i;

    if (lbl_1_bss_10B8 != NULL) {
        obj = lbl_1_bss_10B8;
        work = obj->data;
        for (list = work->field, i = 0; i < 10; i++, list++) {
            if (*list == NULL) {
                *list = field;
                return i + 84;
            }
        }
    }
    return -1;
}

void fn_1_13FE4(s32 no)
{
    OMOBJ *obj;
    M676_HITWORK *work;

    if (lbl_1_bss_10B8 != NULL) {
        obj = lbl_1_bss_10B8;
        work = obj->data;
        if (no >= 0) {
            if (no < 84) {
                work->col[no] = NULL;
            }
            no -= 84;
            if (no < 10) {
                work->field[no] = NULL;
            }
        }
    }
}

void *fn_1_14064(s32 no)
{
    OMOBJ *obj;
    M676_HITWORK *work;

    if (lbl_1_bss_10B8 != NULL) {
        obj = lbl_1_bss_10B8;
        work = obj->data;
        if (no < 0) {
            return NULL;
        }
        if (no < 84) {
            return work->col[no];
        }
        no -= 84;
        if (no < 10) {
            return work->field[no];
        }
    }
    return NULL;
}

M676_FIELD *fn_1_140F0(u32 type, s32 no)
{
    OMOBJ *obj;
    M676_HITWORK *work;
    M676_FIELD *base;
    s32 i;
    M676_FIELD *field;

    if (lbl_1_bss_10B8 != NULL) {
        obj = lbl_1_bss_10B8;
        work = obj->data;
        for (i = 0; i < 10; i++) {
            field = work->field[i];
            if (field != NULL) {
                base = field;
                if (base->type == type && base->no == no) {
                    return field;
                }
            }
        }
    }
    return NULL;
}
