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

OMOBJ *lbl_1_bss_660;

void fn_1_F0F4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M620_HITWORK *work;

    obj = omAddObjEx(objman, 18, 0, 0, -1, fn_1_F180);
    lbl_1_bss_660 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_HITWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M620_HITWORK));
}

void fn_1_F17C(void)
{
}

void fn_1_F180(OMOBJ *obj)
{
    obj->objFunc = fn_1_F190;
}

void fn_1_F190(OMOBJ *obj)
{
    M620_HITWORK *work = obj->data;
    s32 i;
    s32 j;
    M620_HIT *hit;
    M620_HIT *other;
    M620_HITBALL *ball;
    M620_HITBALL *otherBall;

    for (i = 0; i < 39; i++) {
        hit = work->actor[i];
        if (hit == NULL) {
            continue;
        }
        ball = &hit->ball;
        if (!(ball->type & 1)) {
            continue;
        }
        if (ball->attr != 0) {
            continue;
        }
        for (j = i + 1; j < 39; j++) {
            other = work->actor[j];
            if (other == NULL) {
                continue;
            }
            otherBall = &other->ball;
            if (!(otherBall->type & 1)) {
                continue;
            }
            if (!(ball->mask & otherBall->mask)) {
                continue;
            }
            if (ball->unk18 != NULL && ball->unk18 == otherBall->obj) {
                continue;
            }
            if (otherBall->unk18 != NULL && otherBall->unk18 == ball->obj) {
                continue;
            }
            if (otherBall->attr == 0) {
                fn_1_F3DC((M620_HITBALL *)hit, (M620_HITBALL *)other);
            }
        }
        if (ball->type & 2) {
            continue;
        }
        for (j = 0; j < 10; j++) {
            other = work->fixed[j];
            if (other == NULL) {
                continue;
            }
            otherBall = &other->ball;
            if (!(otherBall->type & 1)) {
                continue;
            }
            if (!(ball->mask & otherBall->mask)) {
                continue;
            }
            if (ball->unk18 != NULL && ball->unk18 == otherBall->obj) {
                continue;
            }
            if (otherBall->unk18 != NULL && otherBall->unk18 == ball->obj) {
                continue;
            }
            switch (otherBall->attr) {
                case 10:
                    fn_1_F78C((M620_HITBALL *)hit, (M620_HITCYL *)other);
                    break;
                case 11:
                    fn_1_FC68((M620_HITBALL *)hit, (M620_HITOVAL *)other);
                    break;
            }
        }
    }
    for (i = 0; i < 39; i++) {
        hit = work->actor[i];
        if (hit != NULL) {
            ball = &hit->ball;
            if (ball->hook != NULL) {
                ball->hook(ball->obj);
            }
        }
    }
}

BOOL fn_1_F3DC(M620_HITBALL *hit, M620_HITBALL *other)
{
    HuVecF *pos = hit->pos;
    HuVecF *otherPos = other->pos;
    float x = otherPos->x - pos->x;
    float y = otherPos->y - pos->y;
    float z = otherPos->z - pos->z;
    float dist = sqrtf(x * x + y * y + z * z);
    float radius = hit->radius + other->radius;
    float dirX;
    float dirZ;

    if (radius > dist) {
        if (dist == 0.0) {
            dirX = 0.0f;
            dirZ = -1.0f;
        } else {
            dirX = x / dist;
            dirZ = z / dist;
        }
        if (hit->unk3C != 0.0 || other->unk3C == 0.0) {
            hit->pos->x += x - dirX * radius;
            hit->pos->z += z - dirZ * radius;
        }
        if (other->unk3C != 0.0 || hit->unk3C == 0.0) {
            other->pos->x += -x + dirX * radius;
            other->pos->z += -z + dirZ * radius;
        }
        if (hit->hitHook != NULL) {
            hit->hitHook((M620_HIT *)hit, (M620_HIT *)other);
        }
        if (other->hitHook != NULL) {
            other->hitHook((M620_HIT *)other, (M620_HIT *)hit);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_F78C(M620_HITBALL *hit, M620_HITCYL *ring)
{
    float x;
    float z;
    float dist;
    float oldX;
    float oldZ;
    float angle;

    if (hit->pos->y < ring->pos->y + ring->bottom) {
        return FALSE;
    }
    if (hit->pos->y > ring->pos->y + ring->bottom + ring->height) {
        return FALSE;
    }
    x = hit->pos->x - ring->pos->x;
    z = hit->pos->z - ring->pos->z;
    dist = sqrtf(x * x + z * z);
    if (dist < hit->radius + ring->radius + ring->range && dist > ring->radius - hit->radius) {
        oldX = hit->oldPos.x - ring->pos->x;
        oldZ = hit->oldPos.z - ring->pos->z;
        dist = sqrtf(oldX * oldX + oldZ * oldZ);
        if (dist > ring->radius + 0.5 * ring->range) {
            dist = hit->radius + (ring->radius + ring->range);
        } else {
            dist = ring->radius - hit->radius;
        }
        angle = 180.0 * (atan2(x, z) / M_PI);
        hit->pos->x = ring->pos->x + dist * sin(M_PI * angle / 180.0);
        hit->pos->z = ring->pos->z + dist * cos(M_PI * angle / 180.0);
        if (hit->hitHook != NULL) {
            hit->hitHook((M620_HIT *)hit, (M620_HIT *)ring);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_FC68(M620_HITBALL *hit, M620_HITOVAL *oval)
{
    float ratio = oval->radiusZ / oval->radiusX;
    float x = ratio * (hit->pos->x - oval->pos.x);
    float z = hit->pos->z - oval->pos.z;
    float dist = sqrtf(x * x + z * z);
    float angle;

    if ((oval->insideF && dist > oval->radiusZ) || (!oval->insideF && dist < oval->radiusZ)) {
        angle = 180.0 * (atan2(x, z) / M_PI);
        hit->pos->x = oval->pos.x + oval->radiusX * sin(M_PI * angle / 180.0);
        hit->pos->z = oval->pos.z + oval->radiusZ * cos(M_PI * angle / 180.0);
        if (hit->hitHook != NULL) {
            hit->hitHook((M620_HIT *)hit, (M620_HIT *)oval);
        }
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_FF54(M620_HIT *hit)
{
    OMOBJ *obj = lbl_1_bss_660;
    M620_HITWORK *work = obj->data;
    M620_HIT **list;
    s32 i;

    for (list = work->actor, i = 0; i < 39; i++, list++) {
        if (*list == NULL) {
            *list = hit;
            return i;
        }
    }
    return -1;
}

s32 fn_1_FFCC(M620_HIT *hit)
{
    OMOBJ *obj = lbl_1_bss_660;
    M620_HITWORK *work = obj->data;
    M620_HIT **list;
    s32 i;

    for (list = work->fixed, i = 0; i < 10; i++, list++) {
        if (*list == NULL) {
            *list = hit;
            return i + 39;
        }
    }
    return -1;
}

void fn_1_10044(s32 no)
{
    OMOBJ *obj = lbl_1_bss_660;
    M620_HITWORK *work = obj->data;

    if (no >= 0) {
        if (no < 39) {
            work->actor[no] = NULL;
        }
        no -= 39;
        if (no < 10) {
            work->fixed[no] = NULL;
        }
    }
}

M620_HIT *fn_1_100A8(s32 no)
{
    OMOBJ *obj = lbl_1_bss_660;
    M620_HITWORK *work = obj->data;

    if (no < 0) {
        return NULL;
    }
    if (no < 39) {
        return work->actor[no];
    }
    no -= 39;
    if (no < 10) {
        return work->fixed[no];
    }
    return NULL;
}

M620_HIT *fn_1_10118(u32 kind, s32 no)
{
    OMOBJ *obj = lbl_1_bss_660;
    M620_HITWORK *work = obj->data;
    M620_HIT *hit;
    M620_HITBALL *ball;
    s32 i;

    for (i = 0; i < 10; i++) {
        hit = work->fixed[i];
        if (hit != NULL) {
            ball = &hit->ball;
            if (ball->kind == kind && ball->no == no) {
                return hit;
            }
        }
    }
    return NULL;
}
