/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m646Dll/m646.h"

#define M_PI 3.141592653589793

double atan2(double y, double x);

/* math.h's double sqrt (its constants are literals) */
extern int __float_nan[];
extern int __float_huge[];

#pragma cplusplus on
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

OMOBJ *lbl_1_bss_60;

float lbl_1_data_108[5] = { 100.0f, 75.0f, 55.0f, 35.0f, 100.0f };
s32 lbl_1_data_11C[9] = { 0, 1, 3, 2, 0, 1, 3, 2, 0 };

float fn_1_2594(HuVecF *a, HuVecF *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

float fn_1_25C4(HuVecF *a, HuVecF *n, HuVecF *b)
{
    HuVecF d;

    PSVECNormalize(n, n);
    PSVECSubtract(a, b, &d);
    return fn_1_2594(n, &d);
}

void fn_1_263C(HuVecF *p0, HuVecF *p1, HuVecF *n, HuVecF *q, HuVecF *out)
{
    HuVecF d;
    HuVecF dir;
    double num;
    double den;

    PSVECNormalize(n, n);
    num = fn_1_25C4(p0, n, q);
    PSVECSubtract(p1, p0, &dir);
    den = fn_1_2594(n, &dir);
    out->x = p0->x + dir.x * num / den;
    out->y = p0->y + dir.y * num / den;
    out->z = p0->z + dir.z * num / den;
}

/* Retail keeps include/math.h's sqrtf statics out of the collision code: sqrtf with its constants as literals. */

#pragma cplusplus on

static inline float fn_1_SqrtF(float x)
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

void fn_1_27C4(HuVecF a, HuVecF b, HuVecF *out)
{
    out->x = a.x - b.x;
    out->y = a.y - b.y;
}

double fn_1_27E8(HuVecF v)
{
    return sqrt(v.x * v.x + v.y * v.y);
}

double fn_1_2968(HuVecF a, HuVecF b)
{
    HuVecF d;
    fn_1_27C4(a, b, &d);
    return fn_1_27E8(d);
}

void fn_1_2B50(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646COLLWORK *work;

    obj = omAddObjEx(objman, 70, 0, 0, -1, fn_1_2BDC);
    lbl_1_bss_60 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646COLLWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M646COLLWORK));
}

void fn_1_2BD8(void) { }

void fn_1_2BDC(OMOBJ *obj)
{
    obj->objFunc = fn_1_2BEC;
}

void fn_1_2BEC(OMOBJ *obj)
{
    M646COLLWORK *work = obj->data;
    M646COLL *a;
    M646COLL *pa;
    M646COLL *b;
    M646COLL *pb;
    M646COLL *pc;
    s32 i;
    s32 j;

    for (i = 0; i < 30; i++) {
        a = work->actor[i];
        if (a != NULL) {
            pa = a;
            if ((pa->active & 1) && pa->shape == 0) {
                for (j = i + 1; j < 30; j++) {
                    b = work->actor[j];
                    if (b != NULL) {
                        pb = b;
                        if ((pb->active & 1) && pb->shape == 0) {
                            !(pa->group & pb->group); /* retail: the actor-vs-actor call (fn_1_2EE0) is gone, its test remains */
                        }
                    }
                }
                if (!(pa->active & 2)) {
                    for (j = 0; j < 130; j++) {
                        b = work->mesh[j];
                        if (b != NULL) {
                            pb = b;
                            if ((pb->active & 1) && (pa->active & 1) && (pa->group & pb->group)) {
                                switch (pb->shape) {
                                    case 10:
                                        fn_1_3350(a, (M646COLLOBJ *)b);
                                        break;
                                    case 11:
                                        fn_1_3894(a, (M646COLLCYL *)b);
                                        break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 30; i++) {
        a = work->actor[i];
        if (a != NULL) {
            pa = a;
            if (pa->shape == 0) {
                pc = a;
                if (fn_1_FpClassifyF(pc->pos->x) == 1 || fn_1_FpClassifyF(pc->pos->z) == 1) {
                    *pc->pos = pc->prevPos;
                }
            }
            if (pa->func != NULL) {
                pa->func(pa->obj);
            }
        }
    }
}

s32 fn_1_2EE0(M646COLL *a, M646COLL *b)
{
    HuVecF *pa = a->pos;
    HuVecF *pb = b->pos;
    float dx = pa->x - pb->x;
    float dz = pa->z - pb->z;
    float dist = fn_1_SqrtF(dx * dx + dz * dz);
    float sum = a->radius + b->radius;
    float k;
    HuVecF mid;

    if (sum > dist) {
        if (0.0 == dist) {
            dx = 0.0f;
            dz = -1.0f;
        }
        else {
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
        if (!(a->type == 0 && b->type == 1 && (a->active & 0x10)) && !(b->type == 0 && a->type == 1 && (b->active & 0x10))) {
            k = 0.1f;
            if ((b->active & 4) && !(a->active & 8)) {
                k = 0.5f;
            }
            a->vel->x = a->vel->x + a->push * (k * (dx * dist));
            a->vel->z += a->push * (k * (dz * dist));
            k = 0.1f;
            if ((a->active & 4) && !(b->active & 8)) {
                k = 0.5f;
            }
            b->vel->x = b->vel->x - b->push * (k * (dx * dist));
            b->vel->z -= b->push * (k * (dz * dist));
        }
        if (a->hook != NULL) {
            a->hook(a, b);
        }
        if (b->hook != NULL) {
            b->hook(b, a);
        }
        return 1;
    }
    return 0;
}

s32 fn_1_3350(M646COLL *a, M646COLLOBJ *b)
{
    HuVecF *pos;
    HuVecF *prev;
    M646COLLSEG *seg;
    float d;
    float dPos;
    float dPrev;
    float radius;
    float e0x;
    float e0z;
    float e1x;
    float e1z;
    float scale;
    float mag;
    HuVecF t;
    s32 hit;
    s32 i;

    hit = 0;
    seg = b->seg;
    prev = &a->prevPos;
    pos = a->pos;
    radius = a->radius;
    for (i = 0; i < b->segNum; i++, seg++) {
        dPrev = seg->dist + (seg->normal.x * prev->x + seg->normal.z * prev->z);
        if (dPrev < 0.0f) {
            continue;
        }
        e0x = pos->x - seg->normal.x * radius;
        e0z = pos->z - seg->normal.z * radius;
        d = seg->dist + (seg->normal.x * e0x + seg->normal.z * e0z);
        dPos = seg->dist + (seg->normal.x * pos->x + seg->normal.z * pos->z);
        if (d >= 0.0f && dPos >= 0.0f) {
            continue;
        }
        dPos = -dPos;
        d = dPrev + dPos;
        if (0.0 == d) {
            continue;
        }
        t.x = pos->x + dPos * (prev->x - pos->x) / d;
        t.z = pos->z + dPos * (prev->z - pos->z) / d;
        e0x = t.x - seg->p0.x;
        e0z = t.z - seg->p0.z;
        e1x = t.x - seg->p1.x;
        e1z = t.z - seg->p1.z;
        if (e0x * e1x + e0z * e1z > 0.0f) {
            continue;
        }
        t.x = pos->x + 100.0 * (3.0 * seg->normal.x);
        t.z = pos->z + 100.0 * (3.0 * seg->normal.z);
        dPrev = seg->dist + (seg->normal.x * t.x + seg->normal.z * t.z);
        d = dPrev + dPos;
        if (0.0 == d) {
            continue;
        }
        pos->x = pos->x + (dPos * (t.x - pos->x) / d + seg->normal.x * radius);
        pos->z = pos->z + (dPos * (t.z - pos->z) / d + seg->normal.z * radius);
        hit = 1;
        if (a->hook != NULL) {
            a->hook(a, (M646COLL *)b);
        }
        if (b->hook != NULL) {
            b->hitSeg = seg;
            if (b->hook((M646COLL *)b, a)) {
                continue;
            }
        }
        mag = VECMag(a->vel);
        if (0.0 == mag) {
            continue;
        }
        if (mag > 100.00000521540642) {
            mag = 100.00001f;
        }
        VECReflect(a->vel, &seg->normal, &t);
        if (fn_1_FpClassifyF(t.x) == 1 || fn_1_FpClassifyF(t.z) == 1) {
            continue;
        }
        scale = 0.8 * mag;
        a->vel->x = t.x * scale;
        a->vel->z = t.z * scale;
    }
    return hit;
}

s32 fn_1_3894(M646COLL *a, M646COLLCYL *b)
{
    float scale;
    s32 hit = 0;
    double dist = 0.0;
    M646COLLSEG *seg = b->seg;
    HuVecF *prev = &a->prevPos;
    HuVecF *pos = a->pos;
    float radius = a->radius;
    float dPrev;
    float ex;
    float ey;
    float ez;
    float dz;
    float range;
    float mag;
    HuVecF t;
    HuVecF center;

    if (!(b->active & 1)) {
        return 0;
    }
    dPrev = seg->dist + (seg->normal.x * prev->x + seg->normal.y * prev->y + seg->normal.z * prev->z);
    if (dPrev < 0.0f) {
        return 0;
    }
    ex = pos->x - seg->normal.x * radius;
    ey = pos->y - seg->normal.y * radius;
    ez = pos->z - seg->normal.z * radius;
    center.x = b->xf.pos.x;
    center.y = b->xf.pos.y;
    center.z = b->xf.pos.z;
    dz = ez - center.z;
    if (dz < 0.0f) {
        return 0;
    }
    range = lbl_1_data_108[b->rangeNo];
    dist = fn_1_2968(*pos, center);
    if (dist > range) {
        return 0;
    }
    hit = 1;
    if (a->hook != NULL) {
        a->hook(a, (M646COLL *)b);
    }
    if (b->hook != NULL) {
        b->hitSeg = seg;
        if (b->hook((M646COLL *)b, a)) {
            return 0;
        }
    }
    mag = VECMag(a->vel);
    if (0.0 == mag) {
        return 0;
    }
    if (mag > 100.00000521540642) {
        mag = 100.00001f;
    }
    VECReflect(a->vel, &seg->normal, &t);
    if (fn_1_FpClassifyF(t.x) != 1 && fn_1_FpClassifyF(t.z) != 1) {
        scale = 0.8 * mag;
        a->vel->x = t.x * scale;
        a->vel->z = t.z * scale;
    }
    return hit;
}

#pragma push
#pragma auto_inline off
s32 fn_1_3E80(M646COLL *coll)
{
    OMOBJ *obj = lbl_1_bss_60;
    M646COLLWORK *work = obj->data;
    M646COLL **slot = work->actor;
    s32 i;

    for (i = 0; i < 30; i++, slot++) {
        if (*slot == NULL) {
            *slot = coll;
            return i;
        }
    }
    return -1;
}
#pragma pop

s32 fn_1_3EF8(M646COLL *coll)
{
    OMOBJ *obj = lbl_1_bss_60;
    M646COLLWORK *work = obj->data;
    M646COLL **slot = work->mesh;
    s32 i;

    for (i = 0; i < 130; i++, slot++) {
        if (*slot == NULL) {
            *slot = coll;
            return i + 30;
        }
    }
    return -1;
}

void fn_1_3F70(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_60;
    M646COLLWORK *work = obj->data;

    if (idx >= 0) {
        if (idx < 30) {
            work->actor[idx] = NULL;
        }
        idx -= 30;
        if (idx < 130) {
            work->mesh[idx] = NULL;
        }
    }
}

M646COLL *fn_1_3FD4(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_60;
    M646COLLWORK *work = obj->data;

    if (idx < 0) {
        return NULL;
    }
    if (idx < 30) {
        return work->actor[idx];
    }
    idx -= 30;
    if (idx < 130) {
        return work->mesh[idx];
    }
    return NULL;
}

void fn_1_4044(M646COLLOBJ *b, HSF_OBJECT *objs, s32 num)
{
    HSF_OBJECT *object;
    HSF_FACE *face;
    HuVecF *vtx;
    HuVecF *v0;
    HuVecF *v1;
    M646COLLEDGE *edge;
    HSF_TRANSFORM **xf;
    s32 size;
    s32 k;
    s32 n;
    Mtx *mtx;
    s32 k1;
    s32 quadNum;

    quadNum = 0;
    object = objs;
    n = num;
    while (n--) {
        if (object->type == HSF_OBJ_MESH) {
            face = object->mesh.face->data;
            size = object->mesh.face->count;
            while (size--) {
                if (face->type == HSF_FACE_QUAD) {
                    quadNum++;
                }
                face++;
            }
        }
        object++;
    }
    size = quadNum * sizeof(M646COLLEDGE);
    edge = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    b->edge = edge;
    memset(edge, 0, size);
    size = quadNum * sizeof(M646COLLSEG);
    b->seg = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(b->seg, 0, size);
    b->segOld = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(b->segOld, 0, size);
    b->objNum = num;
    size = b->objNum * sizeof(HSF_TRANSFORM *);
    xf = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    b->xform = xf;
    memset(xf, 0, size);
    size = b->objNum * sizeof(Mtx);
    mtx = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    b->mtx = mtx;
    memset(mtx, 0, size);
    object = objs;
    n = num;
    b->segNum = 0;
    while (n--) {
        if (object->type == HSF_OBJ_MESH) {
            vtx = object->mesh.vertex->data;
            face = object->mesh.face->data;
            size = object->mesh.face->count;
            while (size--) {
                if (face->type == HSF_FACE_QUAD) {
                    for (k = 0; k < 4; k++) {
                        k1 = (k + 1) & 3;
                        v0 = &vtx[face->index[lbl_1_data_11C[k]].vertex];
                        v1 = &vtx[face->index[lbl_1_data_11C[k1]].vertex];
                        if (v0->y < 50.0 && v1->y < 50.0) {
                            edge->p0.x = v0->x;
                            edge->p0.y = v0->y;
                            edge->p0.z = v0->z;
                            edge->p1.x = v1->x;
                            edge->p1.y = v1->y;
                            edge->p1.z = v1->z;
                            edge->mtx = mtx;
                            edge++;
                            b->segNum++;
                            break;
                        }
                    }
                }
                face++;
            }
        }
        *xf = &object->mesh.base;
        xf++;
        mtx++;
        object++;
    }
}

void fn_1_4314(M646COLLOBJ *b, s16 mdlId)
{
    HSF_DATA *hsf = Hu3DData[mdlId].hsf;

    fn_1_4044(b, hsf->object, hsf->objectNum);
}

void fn_1_436C(M646COLLOBJ *b, HSF_OBJECT *obj)
{
    fn_1_4044(b, obj, 1);
}

void fn_1_43A0(M646COLLOBJ *b)
{
    Mtx tmp;
    Mtx rot;
    Mtx m;
    HSF_TRANSFORM **xf;
    Mtx *mtx;
    M646COLLEDGE *edge;
    M646COLLSEG *seg;
    double dz;
    double dx;
    double dy;
    double len;
    s32 i;

    xf = b->xform;
    mtx = b->mtx;
    edge = b->edge;
    seg = b->segOld;
    b->segOld = b->seg;
    b->seg = seg;
    for (i = 0; i < b->objNum; i++) {
        MTXRotRad(rot, 'z', MTXDegToRad((*xf)->rot.z));
        MTXRotRad(tmp, 'y', MTXDegToRad((*xf)->rot.y));
        MTXConcat(rot, tmp, m);
        MTXRotRad(rot, 'x', MTXDegToRad((*xf)->rot.x));
        MTXConcat(m, rot, tmp);
        MTXTrans(rot, (*xf)->pos.x, (*xf)->pos.y, (*xf)->pos.z);
        MTXConcat(rot, tmp, m);
        MTXScale(rot, (*xf)->scale.x, (*xf)->scale.y, (*xf)->scale.z);
        MTXConcat(m, rot, *mtx);
        xf++;
        mtx++;
    }
    for (i = 0; i < b->segNum; i++) {
        MTXMultVec(*edge->mtx, &edge->p0, &seg->p0);
        MTXMultVec(*edge->mtx, &edge->p1, &seg->p1);
        dz = seg->p1.z - seg->p0.z;
        dy = seg->p1.y - seg->p0.y;
        dx = seg->p1.x - seg->p0.x;
        len = sqrt(dz * dz + dy * dy + dx * dx);
        if (0.0 != len) {
            dz /= len;
            dy /= len;
            dx /= len;
        }
        seg->normal.x = -dz;
        seg->normal.y = dy;
        seg->normal.z = dx;
        seg->dist = -(-dz * seg->p0.x + dy * seg->p0.y + dx * seg->p0.z);
        seg++;
        edge++;
    }
}

s32 fn_1_4804(M646COLLOBJ *b, HuVecF *pos)
{
    M646COLLSEG *seg = b->seg;
    float d;
    s32 i;

    for (i = 0; i < b->segNum; i++, seg++) {
        d = seg->dist + (seg->normal.x * pos->x + seg->normal.y * pos->y + seg->normal.z * pos->z);
        if (d < 0.0f) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_48A4(M646COLLOBJ *b, HuVecF *pos)
{
    M646COLLSEG *seg = b->seg;

    if (pos->z < lbl_1_bss_84[0].z) {
        return 0;
    }
    return 1;
}

void fn_1_48DC(M646COLLCYL *b, HSF_OBJECT *objs, s16 mdlId, char *name)
{
    HSF_OBJECT *object;
    HSF_FACE *face;
    s32 size;
    s32 n;
    s32 quadNum = 0;
    Mtx *mtx;
    HuVecF pos;
    HSF_TRANSFORM xf;
    Mtx *curMtx;
    M646COLLSEG *seg;
    double dz;
    double dx;
    double dy;
    double len;
    OMOBJ *collObj;
    M646COLLWORK *work;
    M646COLL **slot;
    s32 i;

    b->mdlId = mdlId;
    memset(b->name, 0, sizeof(b->name));
    strcpy(b->name, name);
    object = objs;
    b->hsfObj = object;
    n = 1;
    while (n--) {
        if (object->type == HSF_OBJ_MESH) {
            face = object->mesh.face->data;
            size = object->mesh.face->count;
            while (size--) {
                if (face->type == HSF_FACE_QUAD) {
                    quadNum++;
                }
                face++;
            }
        }
        object++;
    }
    size = quadNum * sizeof(M646COLLSEG);
    b->seg = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(b->seg, 0, size);
    b->segOld = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(b->segOld, 0, size);
    b->objNum = 1;
    size = b->objNum * sizeof(Mtx);
    mtx = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    b->mtx = mtx;
    memset(mtx, 0, size);
    Hu3DModelObjPosGet(mdlId, name, &pos);
    b->xf.pos.x = pos.x;
    b->xf.pos.y = pos.y;
    b->xf.pos.z = pos.z;
    b->xf.scale.x = b->xf.scale.y = b->xf.scale.z = 1.0f;
    xf = b->xf;
    curMtx = b->mtx;
    seg = b->segOld;
    b->segOld = b->seg;
    b->seg = seg;
    dz = seg->p1.z - seg->p0.z;
    dy = seg->p1.y - seg->p0.y;
    dx = seg->p1.x - seg->p0.x;
    len = sqrt(dz * dz + dy * dy + dx * dx);
    if (0.0 != len) {
        dz /= len;
        dy /= len;
        dx /= len;
    }
    seg->normal.x = -dz;
    seg->normal.y = dy;
    seg->normal.z = dx;
    seg->dist = -(-dz * seg->p0.x + dy * seg->p0.y + dx * seg->p0.z);
    fn_1_3EF8((M646COLL *)b);
}

#pragma push
#pragma auto_inline off
void fn_1_4DD0(M646COLLCYL *b)
{
    void *obj = b->obj;
    HuVecF pos;

    Hu3DModelObjPosGet(b->mdlId, b->name, &pos);
    b->xf.pos.x = pos.x;
    b->xf.pos.y = pos.y;
    b->xf.pos.z = pos.z;
}
#pragma pop
