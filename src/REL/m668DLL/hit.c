#include "REL/m668DLL/m668.h"
#include "math.h"

BOOL fn_1_16FC(M668_SPHERE *sphere, M668_SLAB *slab)
{
    HuVecF pos = sphere->pos;
    float radius = sphere->radius;
    float dist0 = fn_1_404(&pos, &slab->normal) - radius;
    float dist1 = dist0 + fn_1_404(&pos, &slab->unkC);

    if (dist0 * dist1 <= 0.0f) {
        return TRUE;
    }
    return fabsf(dist0) <= slab->width || fabsf(dist1) <= slab->width;
}

BOOL fn_1_1844(M668_SPHERE *a, M668_SPHERE *b)
{
    float dist = fn_1_404(&a->pos, &b->pos);

    return dist <= a->radius + b->radius;
}
