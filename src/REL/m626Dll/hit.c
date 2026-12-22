#define _MATH_H
#include "REL/m626Dll/m626.h"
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

extern inline double fabs(double x)
{
    return __fabs(x);
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP01(x) MAX(0.0f, MIN(1.0f, x))

#define HIT_EPS 0.1f

OMOBJ *lbl_1_bss_6D0;

s32 lbl_1_data_908[4] = { 0, 1, 3, 2 };

void fn_1_E268(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M626_HITWORK *work;

    obj = omAddObjEx(objman, 18, 0, 0, -1, fn_1_E2F4);
    lbl_1_bss_6D0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M626_HITWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M626_HITWORK));
}

void fn_1_E2F0(void)
{
}

void fn_1_E2F4(OMOBJ *obj)
{
    obj->objFunc = fn_1_E304;
}

void fn_1_E304(OMOBJ *obj)
{
    M626_HITWORK *work = obj->data;
    s32 i;
    M626_HIT *hit;
    M626_HITCAP *cap;
    M626_HIT *other;
    M626_HITCAP *otherCap;
    s32 j;

    for (i = 0; i < 38; i++) {
        hit = work->actor[i];
        if (hit != NULL) {
            cap = &hit->cap;
            if ((cap->type & 1) && cap->attr == 0) {
                for (j = i + 1; j < 38; j++) {
                    other = work->actor[j];
                    if (other != NULL) {
                        otherCap = &other->cap;
                        if ((otherCap->type & 1) && (cap->mask & otherCap->mask) && (cap->skipObj == NULL || cap->skipObj != otherCap->obj)
                            && (otherCap->skipObj == NULL || otherCap->skipObj != cap->obj) && otherCap->attr == 0) {
                            fn_1_E56C(&hit->cap, &other->cap);
                        }
                    }
                }
                if (!(cap->type & 2)) {
                    for (j = 0; j < 10; j++) {
                        other = work->fixed[j];
                        if (other != NULL) {
                            otherCap = &other->cap;
                            if ((otherCap->type & 1) && (cap->mask & otherCap->mask) && (cap->skipObj == NULL || cap->skipObj != otherCap->obj)
                                && (otherCap->skipObj == NULL || otherCap->skipObj != cap->obj)) {
                                switch (otherCap->attr) {
                                    case 10:
                                        fn_1_E994(&hit->cap, &other->oval);
                                        break;
                                    case 11:
                                        fn_1_EC80(&hit->cap, &other->box);
                                        break;
                                    case 12:
                                        fn_1_ED80(&hit->cap, &other->mesh);
                                        break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 38; i++) {
        hit = work->actor[i];
        if (hit != NULL) {
            cap = &hit->cap;
            if (cap->hook != NULL) {
                cap->hook(cap->obj);
            }
        }
    }
}

BOOL fn_1_E56C(M626_HITCAP *col, M626_HITCAP *other)
{
    HuVecF start;
    HuVecF end;
    HuVecF otherStart;
    HuVecF otherEnd;
    HuVecF hitPos;
    HuVecF otherHitPos;
    HuVecF dir;
    float dist;
    float radius;
    float dirX;
    float dirZ;
    float angle;
    float otherAngle;

    if (col->mtx == NULL) {
        PSVECAdd(col->pos, &col->end[0], &start);
        PSVECAdd(col->pos, &col->end[1], &end);
    } else {
        PSMTXMultVec(*col->mtx, &col->end[0], &start);
        PSVECAdd(&start, col->pos, &start);
        PSMTXMultVec(*col->mtx, &col->end[1], &end);
        PSVECAdd(&end, col->pos, &end);
    }
    if (col->kind == 1 && other->kind == 1) {
        angle = 180.0 * (atan2(col->vel->x, col->vel->z) / M_PI);
        otherAngle = 180.0 * (atan2(other->vel->x, other->vel->z) / M_PI);
        if (fabs(fn_1_3FC8(angle, otherAngle)) < 30.0) {
            return FALSE;
        }
    }
    if (other->mtx == NULL) {
        PSVECAdd(other->pos, &other->end[0], &otherStart);
        PSVECAdd(other->pos, &other->end[1], &otherEnd);
    } else {
        PSMTXMultVec(*other->mtx, &other->end[0], &otherStart);
        PSVECAdd(&otherStart, other->pos, &otherStart);
        PSMTXMultVec(*other->mtx, &other->end[1], &otherEnd);
        PSVECAdd(&otherEnd, other->pos, &otherEnd);
    }
    fn_1_F264(&start, &end, &otherStart, &otherEnd, &hitPos, &otherHitPos);
    PSVECSubtract(&otherHitPos, &hitPos, &dir);
    dist = PSVECMag(&dir);
    radius = col->radius + other->radius;
    if (radius > dist) {
        if (0.0 == dist) {
            dirX = 0.0f;
            dirZ = -1.0f;
        } else {
            dirX = dir.x / dist;
            dirZ = dir.z / dist;
        }
        if (0.0 != col->weight || 0.0 == other->weight) {
            col->pos->x += dir.x - dirX * radius;
            col->pos->z += dir.z - dirZ * radius;
        }
        if (0.0 != other->weight || 0.0 == col->weight) {
            other->pos->x += -dir.x + dirX * radius;
            other->pos->z += -dir.z + dirZ * radius;
        }
        if (col->hitHook != NULL) {
            col->hitHook((M626_HIT *)col, (M626_HIT *)other);
        }
        if (other->hitHook != NULL) {
            other->hitHook((M626_HIT *)other, (M626_HIT *)col);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_E994(M626_HITCAP *col, M626_HITOVAL *oval)
{
    float rate = oval->radiusZ / oval->radiusX;
    float dx = rate * (col->pos->x - oval->pos.x);
    float dz = col->pos->z - oval->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    float angle;

    if ((oval->insideF != 0 && dist > oval->radiusZ) || (oval->insideF == 0 && dist < oval->radiusZ)) {
        angle = 180.0 * (atan2(dx, dz) / M_PI);
        col->pos->x = oval->pos.x + oval->radiusX * sin(M_PI * angle / 180.0);
        col->pos->z = oval->pos.z + oval->radiusZ * cos(M_PI * angle / 180.0);
        if (col->hitHook != NULL) {
            col->hitHook((M626_HIT *)col, (M626_HIT *)oval);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_EC80(M626_HITCAP *col, M626_HITBOX *box)
{
    BOOL hitF = FALSE;

    if (col->pos->x < box->min.x) {
        hitF = TRUE;
        col->pos->x = box->min.x;
    }
    if (col->pos->x > box->max.x) {
        hitF = TRUE;
        col->pos->x = box->max.x;
    }
    if (col->pos->z < box->min.z) {
        hitF = TRUE;
        col->pos->z = box->min.z;
    }
    if (col->pos->z > box->max.z) {
        hitF = TRUE;
        col->pos->z = box->max.z;
    }
    if (hitF && col->hitHook != NULL) {
        col->hitHook((M626_HIT *)col, (M626_HIT *)box);
    }
    return hitF;
}

BOOL fn_1_ED80(M626_HITCAP *col, M626_HITMESH *mesh)
{
    s32 i;
    M626_HITHOOK hook = col->hitHook;
    M626_HITHOOK meshHook = mesh->hitHook;
    BOOL hitF = FALSE;
    HuVecF *center;
    HuVecF *prev;
    HuVecF *pos;
    M626_HITSEG *seg;
    float radius;
    float d;
    float dPos;
    float dPrev;
    float x;
    float z;
    float x2;
    float z2;
    HuVecF t;

    fn_1_F190(col);
    seg = mesh->seg;
    pos = col->pos;
    prev = &col->oldPos;
    center = &col->center;
    if (col->kind == 1) {
        radius = 0.5 * col->radius;
    } else {
        radius = 3.0 * col->radius;
    }
    for (i = 0; i < mesh->edgeNum; i++, seg++) {
        dPrev = seg->dist + (seg->nrm.x * prev->x + seg->nrm.z * prev->z);
        if (dPrev < 0.0f) {
            continue;
        }
        x = center->x - seg->nrm.x * radius;
        z = center->z - seg->nrm.z * radius;
        d = seg->dist + (seg->nrm.x * x + seg->nrm.z * z);
        dPos = seg->dist + (seg->nrm.x * center->x + seg->nrm.z * center->z);
        if (d >= 0.0f && dPos >= 0.0f) {
            continue;
        }
        dPos = -dPos;
        d = dPrev + dPos;
        if (0.0 == d) {
            continue;
        }
        t.x = center->x + dPos * (prev->x - center->x) / d;
        t.z = center->z + dPos * (prev->z - center->z) / d;
        x = t.x - seg->v0.x;
        z = t.z - seg->v0.z;
        x2 = t.x - seg->v1.x;
        z2 = t.z - seg->v1.z;
        if (x * x2 + z * z2 > 0.0f) {
            continue;
        }
        t.x = center->x + 100.0 * (3.0 * seg->nrm.x);
        t.z = center->z + 100.0 * (3.0 * seg->nrm.z);
        dPrev = seg->dist + (seg->nrm.x * t.x + seg->nrm.z * t.z);
        d = dPrev + dPos;
        if (0.0 == d) {
            continue;
        }
        x = dPos * (t.x - center->x) / d + seg->nrm.x * radius;
        z = dPos * (t.z - center->z) / d + seg->nrm.z * radius;
        pos->x += x;
        pos->z += z;
        center->x += x;
        center->z += z;
        mesh->hitSeg = seg;
        hitF = TRUE;
        if (hook != NULL) {
            hook((M626_HIT *)col, (M626_HIT *)mesh);
            hook = NULL;
        }
        if (meshHook != NULL) {
            meshHook((M626_HIT *)mesh, (M626_HIT *)col);
            meshHook = NULL;
        }
    }
    return hitF;
}

void fn_1_F190(M626_HITCAP *col)
{
    HuVecF start;
    HuVecF end;
    HuVecF dir;

    if (col->mtx == NULL) {
        PSVECAdd(col->pos, &col->end[0], &start);
        PSVECAdd(col->pos, &col->end[1], &end);
    } else {
        PSMTXMultVec(*col->mtx, &col->end[0], &start);
        PSVECAdd(&start, col->pos, &start);
        PSMTXMultVec(*col->mtx, &col->end[1], &end);
        PSVECAdd(&end, col->pos, &end);
    }
    PSVECSubtract(&end, &start, &dir);
    PSVECScale(&dir, &dir, 0.5f);
    PSVECAdd(&start, &dir, &col->center);
}

/* The closest points of two segments, TRUE if they touch */
BOOL fn_1_F264(HuVecF *start, HuVecF *end, HuVecF *otherStart, HuVecF *otherEnd, HuVecF *out, HuVecF *otherOut)
{
    HuVecF dir;
    HuVecF otherDir;
    HuVecF ofs;
    float tmp = 0.0f;
    float mag;
    float otherMag;
    float dot;
    float det;
    float dotOfs;
    float otherDotOfs;
    float t;
    float otherT;

    PSVECSubtract(end, start, &dir);
    PSVECSubtract(otherEnd, otherStart, &otherDir);
    mag = PSVECSquareMag(&dir);
    otherMag = PSVECSquareMag(&otherDir);
    if (mag < HIT_EPS * HIT_EPS) {
        *out = *start;
        fn_1_F598(otherStart, &otherDir, start, FALSE, otherOut, &tmp);
    } else if (otherMag < HIT_EPS * HIT_EPS) {
        *otherOut = *otherStart;
        fn_1_F598(start, &dir, otherStart, FALSE, out, &tmp);
    } else {
        PSVECSubtract(otherStart, start, &ofs);
        dot = -PSVECDotProduct(&dir, &otherDir);
        det = mag * otherMag - dot * dot;
        if (fabs(det) < HIT_EPS) {
            fn_1_F73C(start, end, &dir, otherStart, otherEnd, &otherDir, out, otherOut);
        } else {
            dotOfs = PSVECDotProduct(&dir, &ofs);
            otherDotOfs = -PSVECDotProduct(&otherDir, &ofs);
            otherT = (mag * otherDotOfs - dotOfs * dot) / det;
            t = (dotOfs - dot * otherT) / mag;
            PSVECScale(&dir, out, t);
            PSVECAdd(out, start, out);
            PSVECScale(&otherDir, otherOut, otherT);
            PSVECAdd(otherOut, otherStart, otherOut);
            if (t < 0.0f || t > 1.0f || otherT < 0.0f || otherT > 1.0f) {
                fn_1_FC4C(start, &dir, otherStart, &otherDir, t, otherT, out, otherOut);
            }
        }
    }
    return PSVECSquareDistance(out, otherOut) < HIT_EPS * HIT_EPS;
}

/* The point of a segment (lineF: of its line) closest to pos */
void fn_1_F598(HuVecF *start, HuVecF *dir, HuVecF *pos, s32 lineF, HuVecF *out, float *t)
{
    HuVecF ofs;
    float mag = PSVECSquareMag(dir);

    if (mag < HIT_EPS * HIT_EPS) {
        *out = *start;
    } else {
        PSVECSubtract(pos, start, &ofs);
        *t = PSVECDotProduct(dir, &ofs) / mag;
        if (!lineF) {
            *t = CLAMP01(*t);
        }
        PSVECScale(dir, out, *t);
        PSVECAdd(out, start, out);
    }
}

/* The closest points of two parallel segments */
void fn_1_F73C(HuVecF *start, HuVecF *end, HuVecF *dir, HuVecF *otherStart, HuVecF *otherEnd, HuVecF *otherDir, HuVecF *out, HuVecF *otherOut)
{
    HuVecF tmp;
    float t;
    float rate[2];

    fn_1_F598(start, dir, otherStart, TRUE, out, &rate[0]);
    fn_1_F598(start, dir, otherEnd, TRUE, &tmp, &rate[1]);
    if (rate[0] < 0.0f && rate[1] < 0.0f) {
        *out = *start;
        if (rate[0] < rate[1]) {
            *otherOut = *otherEnd;
        } else {
            *otherOut = *otherStart;
        }
    } else if (rate[0] > 1.0f && rate[1] > 1.0f) {
        *out = *end;
        if (rate[0] < rate[1]) {
            *otherOut = *otherStart;
        } else {
            *otherOut = *otherEnd;
        }
    } else {
        t = 0.5f * (CLAMP01(rate[0]) + CLAMP01(rate[1]));
        PSVECScale(dir, out, t);
        PSVECAdd(out, start, out);
        fn_1_F598(otherStart, otherDir, out, TRUE, otherOut, &t);
    }
}

/* The closest points of two segments whose lines meet outside of them */
void fn_1_FC4C(HuVecF *start, HuVecF *dir, HuVecF *otherStart, HuVecF *otherDir, float t, float otherT, HuVecF *out, HuVecF *otherOut)
{
    if ((t < 0.0f || t > 1.0f) && (otherT < 0.0f || otherT > 1.0f)) {
        t = CLAMP01(t);
        PSVECScale(dir, out, t);
        PSVECAdd(out, start, out);
        fn_1_F598(otherStart, otherDir, out, TRUE, otherOut, &otherT);
        if (otherT < 0.0f || otherT > 1.0f) {
            otherT = CLAMP01(otherT);
            PSVECScale(otherDir, otherOut, otherT);
            PSVECAdd(otherOut, otherStart, otherOut);
            fn_1_F598(start, dir, otherOut, FALSE, out, &t);
            fn_1_F598(otherStart, otherDir, out, FALSE, otherOut, &otherT);
        }
    } else if (t < 0.0f || t > 1.0f) {
        t = CLAMP01(t);
        PSVECScale(dir, out, t);
        PSVECAdd(out, start, out);
        fn_1_F598(otherStart, otherDir, out, FALSE, otherOut, &otherT);
    } else if (otherT < 0.0f || otherT > 1.0f) {
        otherT = CLAMP01(otherT);
        PSVECScale(otherDir, otherOut, otherT);
        PSVECAdd(otherOut, otherStart, otherOut);
        fn_1_F598(start, dir, otherOut, FALSE, out, &t);
    }
}

s32 fn_1_10598(M626_HIT *hit)
{
    OMOBJ *obj = lbl_1_bss_6D0;
    M626_HITWORK *work = obj->data;
    M626_HIT **list;
    s32 i;

    for (list = work->actor, i = 0; i < 38; i++, list++) {
        if (*list == NULL) {
            *list = hit;
            return i;
        }
    }
    return -1;
}

s32 fn_1_10610(M626_HIT *hit)
{
    OMOBJ *obj = lbl_1_bss_6D0;
    M626_HITWORK *work = obj->data;
    M626_HIT **list;
    s32 i;

    for (list = work->fixed, i = 0; i < 10; i++, list++) {
        if (*list == NULL) {
            *list = hit;
            return i + 38;
        }
    }
    return -1;
}

void fn_1_10688(s32 no)
{
    OMOBJ *obj = lbl_1_bss_6D0;
    M626_HITWORK *work = obj->data;

    if (no >= 0) {
        if (no < 38) {
            work->actor[no] = NULL;
        }
        no -= 38;
        if (no < 10) {
            work->fixed[no] = NULL;
        }
    }
}

M626_HIT *fn_1_106EC(s32 no)
{
    OMOBJ *obj = lbl_1_bss_6D0;
    M626_HITWORK *work = obj->data;

    if (no < 0) {
        return NULL;
    }
    if (no < 38) {
        return work->actor[no];
    }
    no -= 38;
    if (no < 10) {
        return work->fixed[no];
    }
    return NULL;
}

void fn_1_1075C(M626_HITMESH *mesh, HSF_OBJECT *objs, s32 num)
{
    HSF_OBJECT *object;
    HSF_FACE *face;
    HuVecF *vtx;
    HuVecF *v0;
    HuVecF *v1;
    M626_HITEDGE *edge;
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
    size = quadNum * sizeof(M626_HITEDGE);
    edge = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    mesh->edge = edge;
    memset(edge, 0, size);
    size = quadNum * sizeof(M626_HITSEG);
    mesh->seg = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(mesh->seg, 0, size);
    mesh->oldSeg = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(mesh->oldSeg, 0, size);
    mesh->objNum = num;
    size = mesh->objNum * sizeof(HSF_TRANSFORM *);
    xf = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    mesh->xf = xf;
    memset(xf, 0, size);
    size = mesh->objNum * sizeof(Mtx);
    mtx = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    mesh->mtx = mtx;
    memset(mtx, 0, size);
    object = objs;
    n = num;
    mesh->edgeNum = 0;
    while (n--) {
        if (object->type == HSF_OBJ_MESH) {
            vtx = object->mesh.vertex->data;
            face = object->mesh.face->data;
            size = object->mesh.face->count;
            while (size--) {
                if (face->type == HSF_FACE_QUAD) {
                    for (k = 0; k < 4; k++) {
                        k1 = (k + 1) & 3;
                        v0 = &vtx[face->index[lbl_1_data_908[k]].vertex];
                        v1 = &vtx[face->index[lbl_1_data_908[k1]].vertex];
                        if (v0->y < 0.0 && v1->y < 0.0) {
                            edge->v0.x = v0->x;
                            edge->v0.z = v0->z;
                            edge->v1.x = v1->x;
                            edge->v1.z = v1->z;
                            edge->mtx = mtx;
                            edge++;
                            mesh->edgeNum++;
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

void fn_1_10A1C(M626_HITMESH *mesh, s16 modelId)
{
    HSF_DATA *hsf = Hu3DData[modelId].hsf;

    fn_1_1075C(mesh, hsf->object, hsf->objectNum);
}

void fn_1_10A74(M626_HITMESH *mesh, HSF_OBJECT *obj)
{
    fn_1_1075C(mesh, obj, 1);
}

void fn_1_10AA8(M626_HITMESH *mesh)
{
    Mtx tmp;
    Mtx rot;
    Mtx m;
    HSF_TRANSFORM **xf;
    Mtx *mtx;
    M626_HITEDGE *edge;
    M626_HITSEG *seg;
    double dz;
    double dx;
    double len;
    s32 i;

    xf = mesh->xf;
    mtx = mesh->mtx;
    edge = mesh->edge;
    seg = mesh->oldSeg;
    mesh->oldSeg = mesh->seg;
    mesh->seg = seg;
    for (i = 0; i < mesh->objNum; i++) {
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
    for (i = 0; i < mesh->edgeNum; i++) {
        MTXMultVec(*edge->mtx, &edge->v0, &seg->v0);
        MTXMultVec(*edge->mtx, &edge->v1, &seg->v1);
        dz = seg->v1.z - seg->v0.z;
        dx = seg->v1.x - seg->v0.x;
        len = sqrt(dz * dz + dx * dx);
        if (0.0 != len) {
            dz /= len;
            dx /= len;
        }
        seg->nrm.x = -dz;
        seg->nrm.y = 0.0f;
        seg->nrm.z = dx;
        seg->dist = -(-dz * seg->v0.x + dx * seg->v0.z);
        seg++;
        edge++;
    }
}

BOOL fn_1_10EA0(M626_HITMESH *mesh, HuVecF *pos)
{
    M626_HITSEG *seg = mesh->seg;
    float d;
    s32 i;

    for (i = 0; i < mesh->edgeNum; i++, seg++) {
        d = seg->dist + (seg->nrm.x * pos->x + seg->nrm.z * pos->z);
        if (d < 0.0f) {
            return FALSE;
        }
    }
    return TRUE;
}
