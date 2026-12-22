#define _MATH_H
#include "REL/m675Dll/m675.h"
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

OMOBJ *lbl_1_bss_548;

void fn_1_F118(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M675_HITWORK *work;

    obj = omAddObjEx(objman, 18, 0, 0, -1, fn_1_F1A4);
    lbl_1_bss_548 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_HITWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M675_HITWORK));
}

void fn_1_F1A0(void)
{
}

void fn_1_F1A4(OMOBJ *obj)
{
    obj->objFunc = fn_1_F268;
}

void fn_1_F1B4(OMOBJ *obj)
{
    M675_HITWORK *work = obj->data;
    s32 i;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (++work->time < 3) {
                break;
            }
            work->mode++;
            for (i = 0; i < 180; i++) {
                fn_1_F268(obj);
            }
            break;
        default:
            fn_1_F268(obj);
            break;
    }
}

void fn_1_F268(OMOBJ *obj)
{
    M675_HITWORK *work = obj->data;
    s32 i;
    s32 j;
    M675_COL *col;
    M675_COL *colA;
    M675_COL *other;
    M675_COL *colB;

    for (i = 0; i < 84; i++) {
        col = work->col[i];
        if (col != NULL) {
            col->unk10 != 0;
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
                            fn_1_F4FC(col, other);
                        }
                    }
                }
                if (!(colA->flag & 2)) {
                    for (j = 0; j < 10; j++) {
                        other = (M675_COL *)work->field[j];
                        if (other != NULL) {
                            colB = other;
                            if ((colB->flag & 1) && (colA->mask & colB->mask) && (colA->skipObj == NULL || colA->skipObj != colB->obj)
                                && (colB->skipObj == NULL || colB->skipObj != colA->obj)) {
                                switch (colB->unk10) {
                                    case 10:
                                        fn_1_F8AC(col, (M675_FIELD *)other);
                                        break;
                                    case 11:
                                        fn_1_FE84(col, (M675_FIELD *)other);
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
            if (colA->func != NULL) {
                colA->func(colA->obj);
            }
        }
    }
}

s32 fn_1_F4FC(M675_COL *col, M675_COL *other)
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

s32 fn_1_F8AC(M675_COL *col, M675_FIELD *field)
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
                        col->hook(col, (M675_COL *)field);
                    }
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

s32 fn_1_FE84(M675_COL *col, M675_FIELD *field)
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
            col->hook(col, (M675_COL *)field);
        }
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_10170(M675_COL *col)
{
    OMOBJ *obj;
    M675_HITWORK *work;
    M675_COL **list;
    s32 i;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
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

s32 fn_1_10200(M675_FIELD *field)
{
    OMOBJ *obj;
    M675_HITWORK *work;
    M675_FIELD **list;
    s32 i;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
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

void fn_1_10290(s32 no)
{
    OMOBJ *obj;
    M675_HITWORK *work;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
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

void *fn_1_10310(s32 no)
{
    OMOBJ *obj;
    M675_HITWORK *work;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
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

M675_FIELD *fn_1_1039C(u32 type, s32 no)
{
    OMOBJ *obj;
    M675_HITWORK *work;
    M675_FIELD *base;
    s32 i;
    M675_FIELD *field;

    if (lbl_1_bss_548 != NULL) {
        obj = lbl_1_bss_548;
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
