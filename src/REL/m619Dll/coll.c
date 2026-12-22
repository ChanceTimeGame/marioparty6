/* m619's fourth retail file (text 0xE05C-0xE788, .rodata 0x468-0x480, .bss 0x10-0x1420):
   the collision list and the per-frame task list. Retail keeps include/math.h out of this file. */
#define _MATH_H
#include "REL/m619Dll/m619.h"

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

/* .bss comes out in reverse definition order */
M619_TASKMAN lbl_1_bss_1414;
M619_TASK lbl_1_bss_14[256];
M619_COLL *lbl_1_bss_10;

void fn_1_E05C(void)
{
    lbl_1_bss_10 = NULL;
}

void fn_1_E070(void)
{
    M619_COLL *col;
    M619_COLL *col2;
    M619_COLL *next;
    float distSq;
    float radiusSq;
    float dx;
    float dz;
    float dist;
    float radius;

    for (col = lbl_1_bss_10; col; col = col->next) {
        col->oldPos = *col->posP;
        col->func(col->owner);
        col->vel.x = col->posP->x - col->oldPos.x;
        col->vel.z = col->posP->z - col->oldPos.z;
    }
    for (col = lbl_1_bss_10; col; col = col->next) {
        for (col2 = lbl_1_bss_10; col2; col2 = col2->next) {
            if (col != col2) {
                radiusSq = (col->radius + col2->radius) * (col->radius + col2->radius);
                radius = sqrtf(radiusSq);
                dx = col2->posP->x - col->posP->x;
                dz = col2->posP->z - col->posP->z;
                distSq = dx * dx + dz * dz;
                if (distSq < radiusSq) {
                    dist = sqrtf(distSq);
                    col->hit(col, col2, radius - dist);
                }
            }
        }
    }
    for (col = lbl_1_bss_10; col; col = next) {
        next = col->next;
        col->posP->x = col->oldPos.x + col->vel.x;
        col->posP->z = col->oldPos.z + col->vel.z;
        if (col->check(col->owner)) {
            fn_1_E4A4(col);
        }
    }
}

void fn_1_E43C(M619_COLL *col, void *owner, M619_COLLFUNC func, M619_COLLCHECK check, M619_COLLHIT hit, HuVecF *pos)
{
    col->next = lbl_1_bss_10;
    col->prev = NULL;
    lbl_1_bss_10 = col;
    if (col->next) {
        col->next->prev = col;
    }
    col->owner = owner;
    col->func = func;
    col->check = check;
    col->hit = hit;
    col->posP = pos;
    col->oldPos = *pos;
}

void fn_1_E4A4(M619_COLL *col)
{
    if (col->prev) {
        col->prev->next = col->next;
    }
    else {
        lbl_1_bss_10 = col->next;
    }
    if (col->next) {
        col->next->prev = col->prev;
        col->next = NULL;
        if (col->prev) {
            col->prev = NULL;
        }
    }
}

void fn_1_E508(M619_COLL *col, float radius, s32 type)
{
    col->radius = radius;
    col->type = type;
}

void fn_1_E514(void)
{
    M619_TASKMAN *man;
    M619_TASK *task;
    s32 i;

    man = &lbl_1_bss_1414;
    task = lbl_1_bss_14;
    man->free = man->base = task;
    man->head = NULL;
    for (i = 0; i < 255; i++, task++) {
        task->man = man;
        task->prev = NULL;
        task->next = task + 1;
        task->arg = NULL;
        task->func = NULL;
    }
    task->man = man;
    task->prev = NULL;
    task->next = NULL;
    task->arg = NULL;
    task->func = NULL;
}

M619_TASK *fn_1_E5B8(M619_TASKFUNC func, void *arg)
{
    M619_TASK *task;
    M619_TASKMAN *man;

    task = NULL;
    man = &lbl_1_bss_1414;
    task = man->free;
    if (task) {
        man->free = task->next;
        task->func = func;
        task->arg = arg;
        task->next = man->head;
        if (task->next) {
            task->next->prev = task;
        }
        man->head = task;
    }
    return task;
}

void fn_1_E620(M619_TASK **taskP)
{
    M619_TASK *task;
    M619_TASKMAN *man;

    task = *taskP;
    man = task->man;
    if (task->prev) {
        task->prev->next = task->next;
    }
    else {
        man->head = task->next;
    }
    if (task->next) {
        task->next->prev = task->prev;
    }
    task->prev = NULL;
    task->next = man->free;
    task->func = NULL;
    task->arg = NULL;
    man->free = task;
    *taskP = NULL;
}

void fn_1_E6AC(void)
{
    M619_TASKMAN *man;
    M619_TASK *task;
    M619_TASK *next;

    man = &lbl_1_bss_1414;
    task = man->head;
    while (task) {
        next = task->next;
        if (task->func && task->func(task->arg)) {
            fn_1_E620(&task);
        }
        task = next;
    }
}
