#define _MATH_H
#include "REL/m699Dll/m699.h"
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

static inline float fabsf(float x)
{
    return (float)fabs((double)x);
}

#include "datadir_enum.h"

extern int __float_nan[];
extern int __float_huge[];
#define NAN (*(float *)__float_nan)
#define INFINITY (*(float *)__float_huge)

extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}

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

OMOBJ *lbl_1_bss_A68;

void fn_1_1B6E4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M699_HITWORK *work;

    obj = omAddObjEx(objman, 18, 0, 0, -1, fn_1_1B770);
    lbl_1_bss_A68 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_HITWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M699_HITWORK));
}

void fn_1_1B76C(void)
{
}

void fn_1_1B770(OMOBJ *obj)
{
    obj->objFunc = fn_1_1B780;
}

void fn_1_1B780(OMOBJ *obj)
{
    M699_COL *colA;
    M699_COL *body;
    M699_COL *other;
    s32 i;
    M699_COL *colB;
    M699_COL *col;
    M699_HITWORK *work = obj->data;
    s32 j;

    for (i = 0; i < 20; i++) {
        col = work->col[i];
        if (col != NULL && col->shape == 0) {
            col->hitF = FALSE;
        }
    }
    for (j = 0; j < 20; j++) {
        other = (M699_COL *)work->field[j];
        if (other != NULL) {
            colB = other;
            ((M699_FIELD *)colB)->hitF = FALSE;
        }
    }
    for (i = 0; i < 20; i++) {
        col = work->col[i];
        if (col != NULL) {
            colA = col;
            if ((colA->flag & 1) && colA->shape == 0) {
                for (j = i + 1; j < 20; j++) {
                    other = work->col[j];
                    if (other != NULL) {
                        colB = other;
                        if ((colB->flag & 1) && (colA->mask & colB->mask) && (colA->skipObj == NULL || colA->skipObj != colB->obj)
                            && (colB->skipObj == NULL || colB->skipObj != colA->obj) && colB->shape == 0) {
                            fn_1_1BED0(col, other);
                        }
                    }
                }
                if (!(colA->flag & 2)) {
                    for (j = 0; j < 20; j++) {
                        other = (M699_COL *)work->field[j];
                        if (other != NULL) {
                            colB = other;
                            if ((colB->flag & 1) && (colA->mask & colB->mask) && (colA->skipObj == NULL || colA->skipObj != colB->obj)
                                && (colB->skipObj == NULL || colB->skipObj != colA->obj)) {
                                switch (colB->shape) {
                                    case 10:
                                        if (fn_1_1C280(col, (M699_FIELDCYL *)other)) {
                                            ((M699_FIELD *)colB)->hitF = TRUE;
                                        }
                                        break;
                                    case 11:
                                        if (fn_1_1C4D4(col, (M699_FIELDWALL *)other)) {
                                            ((M699_FIELD *)colB)->hitF = TRUE;
                                        }
                                        break;
                                    case 12:
                                        if (fn_1_1CA4C(col, (M699_FIELDBOX *)other)) {
                                            ((M699_FIELD *)colB)->hitF = TRUE;
                                        }
                                        break;
                                    case 13:
                                        if (fn_1_1CD80(col, (M699_FIELDBOX *)other)) {
                                            ((M699_FIELD *)colB)->hitF = TRUE;
                                        }
                                        break;
                                    case 14:
                                        if (fn_1_1CE08(col, (M699_FIELDRING *)other)) {
                                            ((M699_FIELD *)colB)->hitF = TRUE;
                                        }
                                        break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 20; i++) {
        col = work->col[i];
        if (col != NULL) {
            colA = col;
            if (colA->shape == 0) {
                body = col;
                if (fn_1_VecBadCheck(body->pos)) {
                    *body->pos = body->oldPos;
                }
            }
            if (colA->func != NULL) {
                colA->func(colA->obj);
            }
            if (colA->shape == 0) {
                body = col;
                body->oldPos = *body->pos;
            }
        }
    }
}

s32 fn_1_1BED0(M699_COL *col, M699_COL *other)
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
        if (0.0 != col->moveF || 0.0 == other->moveF) {
            col->pos->x += dx - dirX * radius;
            col->pos->z += dz - dirZ * radius;
        }
        if (0.0 != other->moveF || 0.0 == col->moveF) {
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

s32 fn_1_1C280(M699_COL *col, M699_FIELDCYL *field)
{
    HuVecF *pos = col->pos;
    HuVecF *center = &field->pos;
    float dx;
    float dz;
    float dist;
    float radius;

    if (!(pos->y - col->radius < center->y) && !(pos->y + col->radius > center->y + field->height)) {
        dx = pos->x - center->x;
        dz = pos->z - center->z;
        dist = sqrtf(dx * dx + dz * dz);
        radius = col->radius + field->radius;
        if (!(dist > radius)) {
            if (0.0 == dist) {
                dx = 0.0f;
                dz = -1.0f;
            } else {
                dx /= dist;
                dz /= dist;
            }
            pos->x = center->x + dx * radius;
            pos->z = center->z + dz * radius;
            return TRUE;
        }
    }
    return FALSE;
}

s32 fn_1_1C4D4(M699_COL *col, M699_FIELDWALL *field)
{
    float rate = field->z / field->x;
    float dx = rate * (col->pos->x - field->pos.x);
    float dz = col->pos->z - field->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    float angle;

    if ((field->insideF != 0 && dist > field->z) || (field->insideF == 0 && dist < field->z)) {
        angle = 180.0 * (atan2(dx, dz) / M_PI);
        col->pos->x = field->pos.x + field->x * sin(M_PI * angle / 180.0);
        col->pos->z = field->pos.z + field->z * cos(M_PI * angle / 180.0);
        if (col->hook != NULL) {
            col->hook(col, (M699_COL *)field);
        }
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_1C7C0(M699_COL *col, M699_FIELDBOX *field)
{
    float *pos = (float *)col->pos;
    float *oldPos = (float *)&col->oldPos;
    float *boxMax = (float *)&col->boxMax;
    float *boxMin = (float *)&col->boxMin;
    float *min = (float *)&field->min;
    float *max = (float *)&field->max;
    s32 i;

    boxMax[0] = col->radius;
    boxMax[1] = col->top;
    boxMax[2] = col->radius;
    boxMin[0] = -col->radius;
    boxMin[1] = col->bottom;
    boxMin[2] = -col->radius;
    for (i = 0; i < 3; i++) {
        float now = pos[i];
        float old = oldPos[i];
        float ofsMax = boxMax[i];
        float ofsMin = boxMin[i];
        float fieldMin = min[i];
        float fieldMax = max[i];
        float move;
        float depth;

        if (!(old + ofsMax > fieldMin) && !(now + ofsMax <= fieldMin)) {
            move = now - old;
            if (!(move <= 0.0f)) {
                depth = fieldMin - (old + ofsMax);
                if (!(depth < 0.0f) && fn_1_1CB70(i, col, field, depth / move)) {
                    if (i == 1 && col->type != 1 && col->vel->y > 0.0) {
                        col->vel->y *= 0.8;
                    }
                    return TRUE;
                }
            }
        }
        if (!(old + ofsMin < fieldMax) && !(now + ofsMin >= fieldMax)) {
            move = old - now;
            if (!(move <= 0.0f)) {
                depth = old + ofsMin - fieldMax;
                if (!(depth < 0.0f) && fn_1_1CB70(i, col, field, depth / move)) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

s32 fn_1_1CA4C(M699_COL *col, M699_FIELDBOX *field)
{
    s32 result = fn_1_1C7C0(col, field);
    HuVecF *pos;
    HuVecF *oldPos;

    if (col->type == 1 && result) {
        pos = col->pos;
        oldPos = &col->oldPos;
        if (pos->x == oldPos->x && pos->y == oldPos->y && pos->z == oldPos->z) {
            if (pos->x < 0.0) {
                col->pos->x += 2.0;
            } else {
                col->pos->x -= 2.0;
            }
        }
    }
    if (result && col->hook != NULL) {
        col->hook(col, (M699_COL *)field);
    }
    return result;
}

s32 fn_1_1CB70(s32 axis, M699_COL *col, M699_FIELDBOX *field, float t)
{
    HuVecF *min = &field->min;
    HuVecF *max = &field->max;
    HuVecF pos;

    fn_1_539C(&col->oldPos, col->pos, t, &pos);
    if (axis != 0) {
        if (pos.x + col->boxMax.x < min->x) {
            return FALSE;
        }
        if (pos.x + col->boxMin.x > max->x) {
            return FALSE;
        }
        pos.x = col->pos->x;
    }
    if (axis != 1) {
        if (pos.y + col->boxMax.y < min->y) {
            return FALSE;
        }
        if (pos.y + col->boxMin.y > max->y) {
            return FALSE;
        }
        pos.y = col->pos->y;
    }
    if (axis != 2) {
        if (pos.z + col->boxMax.z < min->z) {
            return FALSE;
        }
        if (pos.z + col->boxMin.z > max->z) {
            return FALSE;
        }
        pos.z = col->pos->z;
    }
    *col->pos = pos;
    if (col->type == 1) {
        switch (axis) {
            case 0:
                col->vel->x *= -0.7;
                break;
            case 1:
                col->vel->y *= -0.7;
                break;
            case 2:
                col->vel->z *= -0.7;
                break;
        }
    }
    return TRUE;
}

s32 fn_1_1CD80(M699_COL *col, M699_FIELDBOX *field)
{
    if (col->pos->x < field->min.x) {
        col->pos->x = field->min.x;
    }
    if (col->pos->x > field->max.x) {
        col->pos->x = field->max.x;
    }
    if (col->pos->z < field->min.z) {
        col->pos->z = field->min.z;
    }
    if (col->pos->z > field->max.z) {
        col->pos->z = field->max.z;
    }
    return FALSE;
}

s32 fn_1_1CE08(M699_COL *col, M699_FIELDRING *field)
{
    s32 result = FALSE;
    HuVecF *wind;
    HuVecF push;

    if (col->type == 1) {
        if (fn_1_1CF50(col, field, &push)) {
            PSVECAdd(col->vel, &push, col->vel);
            result = TRUE;
        }
        field->passF = fn_1_1D3E4(col, field);
        if (field->passF) {
            col->moveF = 0.0f;
        }
        if (field->passF) {
            col->vel->x *= 0.8;
            col->vel->z *= 0.8;
        }
        wind = fn_1_19080(col->pos);
        PSVECAdd(col->vel, wind, col->vel);
    }
    if (result && col->hook != NULL) {
        col->hook(col, (M699_COL *)field);
    }
    return result;
}

s32 fn_1_1CF50(M699_COL *col, M699_FIELDRING *field, HuVecF *push)
{
    HuVecF ring;
    HuVecF dir;
    float dist;

    PSVECSubtract(col->pos, field->pos, &ring);
    ring.y = 0.0f;
    PSVECScale(&ring, &ring, field->radius / PSVECMag(&ring));
    PSVECAdd(field->pos, &ring, &ring);
    PSVECSubtract(col->pos, &ring, &dir);
    dist = PSVECMag(&dir);
    if (dist > 0.0f && dist < col->radius) {
        PSVECScale(&dir, push, (col->radius + field->width - dist) / dist);
        if (fn_1_VecBadCheck(push)) {
            push->x = 0.0f;
            push->y = 0.0f;
            push->z = 0.0f;
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_1D3E4(M699_COL *col, M699_FIELDRING *field)
{
    double y = field->pos->y;
    double y0 = col->oldPos.y;
    double y1 = col->pos->y;
    double t;
    double dx;
    double dz;

    if (y0 >= y && y1 < y) {
        t = (y0 - y) / (y0 - y1);
        dx = t * col->pos->x + (1.0 - t) * col->oldPos.x - field->pos->x;
        dz = t * col->pos->z + (1.0 - t) * col->oldPos.z - field->pos->z;
        if (sqrt(dx * dx + dz * dz) < field->radius - field->width) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 fn_1_1D6BC(M699_COL *col)
{
    OMOBJ *obj = lbl_1_bss_A68;
    M699_HITWORK *work = obj->data;
    M699_COL **list;
    s32 i;

    for (list = work->col, i = 0; i < 20; i++, list++) {
        if (*list == NULL) {
            *list = col;
            return i;
        }
    }
    return -1;
}

s32 fn_1_1D734(void *field)
{
    OMOBJ *obj = lbl_1_bss_A68;
    M699_HITWORK *work = obj->data;
    M699_FIELD **list;
    s32 i;

    for (list = work->field, i = 0; i < 20; i++, list++) {
        if (*list == NULL) {
            *list = field;
            return i + 20;
        }
    }
    return -1;
}

void fn_1_1D7AC(s32 no)
{
    OMOBJ *obj = lbl_1_bss_A68;
    M699_HITWORK *work = obj->data;

    if (no >= 0) {
        if (no < 20) {
            work->col[no] = NULL;
        }
        no -= 20;
        if (no < 20) {
            work->field[no] = NULL;
        }
    }
}

void *fn_1_1D810(s32 no)
{
    OMOBJ *obj = lbl_1_bss_A68;
    M699_HITWORK *work = obj->data;

    if (no < 0) {
        return NULL;
    }
    if (no < 20) {
        return work->col[no];
    }
    no -= 20;
    if (no < 20) {
        return work->field[no];
    }
    return NULL;
}

M699_FIELD *fn_1_1D880(u32 type, s32 no)
{
    OMOBJ *obj;
    M699_HITWORK *work;
    M699_FIELD *base;
    s32 i;
    M699_FIELD *field;

    if (lbl_1_bss_A68 != NULL) {
        obj = lbl_1_bss_A68;
        work = obj->data;
        for (i = 0; i < 20; i++) {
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
