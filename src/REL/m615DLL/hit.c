#include "REL/m615DLL/m615.h"
#include "string.h"

void fn_1_9140(M615_HITLIST **list, s32 num)
{
    M615_HITLIST *work;
    s32 i;

    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M615_HITLIST), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M615_HITLIST));
    work->num = num;
    work->hit = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(M615_HIT *), HU_MEMNUM_OVL);
    for (i = 0; i < num; i++) {
        work->hit[i] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M615_HIT), HU_MEMNUM_OVL);
        memset(work->hit[i], 0, sizeof(M615_HIT));
        work->hit[i]->type = M615_HIT_NONE;
    }
    if (list) {
        *list = work;
    }
}

M615_HIT *fn_1_9228(M615_HITLIST *list, s32 no)
{
    return list->hit[no];
}

/* The hit entry nearest to the start of a moving capsule, or NULL */
M615_HIT *fn_1_9238(M615_HITLIST *list, M615_CAPSULE *capsule)
{
    M615_BOX box;
    M615_HIT *found = NULL;
    float minDist;
    s32 i;

    fn_1_A0C(&box, capsule);
    for (i = 0; i < list->num; i++) {
        M615_HIT *hit = list->hit[i];

        if (hit->type != M615_HIT_NONE && fn_1_1478(&box, &hit->box) && !(fn_1_5A4(&hit->normal, &capsule->seg.dir) >= 0.0f)) {
            if (hit->type == M615_HIT_RECT) {
                if (fn_1_2544(&capsule->seg, &hit->shape.rect, NULL, NULL, NULL) <= capsule->radius * capsule->radius) {
                    found = hit;
                    minDist = fn_1_14E8(&capsule->seg.origin, &hit->shape.rect, NULL, NULL);
                    break;
                }
            } else if (hit->type == M615_HIT_TRI) {
                if (fn_1_4C9C(&capsule->seg, &hit->shape.tri, NULL, NULL, NULL) <= capsule->radius * capsule->radius) {
                    found = hit;
                    minDist = fn_1_42CC(&capsule->seg.origin, &hit->shape.tri, NULL, NULL);
                    break;
                }
            }
        }
    }
    for (; i < list->num; i++) {
        M615_HIT *hit = list->hit[i];

        if (hit->type != M615_HIT_NONE && fn_1_1478(&box, &hit->box) && !(fn_1_5A4(&hit->normal, &capsule->seg.dir) >= 0.0f)) {
            if (hit->type == M615_HIT_RECT) {
                if (fn_1_2544(&capsule->seg, &hit->shape.rect, NULL, NULL, NULL) <= capsule->radius * capsule->radius) {
                    float dist = fn_1_14E8(&capsule->seg.origin, &hit->shape.rect, NULL, NULL);
                    if (minDist > dist) {
                        found = hit;
                        minDist = dist;
                    }
                }
            } else if (hit->type == M615_HIT_TRI) {
                if (fn_1_4C9C(&capsule->seg, &hit->shape.tri, NULL, NULL, NULL) <= capsule->radius * capsule->radius) {
                    float dist = fn_1_42CC(&capsule->seg.origin, &hit->shape.tri, NULL, NULL);
                    if (minDist > dist) {
                        found = hit;
                        minDist = dist;
                    }
                }
            }
        }
    }
    return found;
}
