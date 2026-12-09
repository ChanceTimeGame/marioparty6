/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics, and sqrtf's
   0.5 and 3.0 are pooled with the file's own constants. */
#define _MATH_H
#include "REL/m667dll/m667.h"

#pragma cplusplus on

/* math.h's sqrtf with its constants as literals; defined at the end, where retail emits it (weak). Retail still pools its 3.0 right after fn_1_80AC's constants (.rodata 0x260); here it lands last (0x2A0), so util.c stays NonMatching */
float sqrtf(float x);

#pragma cplusplus reset

/* fabs is called, not inlined: the weak out-of-line copy is m667.c's (0x6C54) */
double fabs(double x);

double atan2(double y, double x);
double fmod(double x, double y);

#pragma dont_inline on

void fn_1_6C88(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M667_PARPARAM *param;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    float alpha;
    float alphaSpeed;

    param = particle->work;
    if (particle->count == 0) {
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            data->scale = 0.0f;
        }
    }
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (!data->scale) {
            continue;
        }
        if (data->parManId != -1) {
            continue;
        }
        data->vel.x *= param[i].velMul.x;
        data->vel.y *= param[i].velMul.y;
        data->vel.z *= param[i].velMul.z;
        VECAdd(&data->vel, &data->pos, &data->pos);
        data->vel.y += param[i].gravity;
        data->color.r = fn_1_7EE0(param[i].colorStart.r, param[i].colorEnd.r, param[i].colorT);
        data->color.g = fn_1_7EE0(param[i].colorStart.g, param[i].colorEnd.g, param[i].colorT);
        data->color.b = fn_1_7EE0(param[i].colorStart.b, param[i].colorEnd.b, param[i].colorT);
        alpha = data->color.a;
        alphaSpeed = param[i].alphaSpeed;
        alpha = data->color.a + param[i].alphaSpeed;
        if (alpha <= 0.0f) {
            data->scale = 0.0f;
        }
        data->color.a = alpha;
        if (data->scale) {
            if (param[i].attr & 1) {
                data->scale = data->scaleBase * (((data->time + i) & 1) ? 1.0 : 0.5);
            } else {
                data->scale = data->scaleBase;
            }
            data->scaleBase += param[i].scaleSpeed;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
        data->time++;
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

s16 fn_1_7104(M667_PARDEF *def, s16 camBit, float x, float y, float z, float scale, M667_PARPARAM *param)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    M667_PARPARAM *work;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 result;
    s16 mdlId;

    result = -1;
    mdlId = def->mdlId;
    if (mdlId == -1) {
        return -1;
    }
    model = &Hu3DData[mdlId];
    particle = model->hookData;
    work = particle->work;
    data = &particle->data[particle->emitCnt];
    for (i = particle->emitCnt; i < particle->maxCnt; i++, data++) {
        if (!data->scale) {
            break;
        }
    }
    if (i >= particle->maxCnt) {
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (!data->scale) {
                break;
            }
        }
    }
    if (i != particle->maxCnt) {
        work[i] = *param;
        data->cameraBit = camBit;
        data->pos.x = x;
        data->pos.y = y;
        data->pos.z = z;
        data->vel = param->vel;
        data->color.r = param->colorEnd.r;
        data->color.g = param->colorEnd.g;
        data->color.b = param->colorEnd.b;
        data->color.a = param->colorEnd.a;
        data->scaleBase = scale;
        data->scale = scale;
        data->time = 0;
        data->parManId = -1;
        particle->emitCnt = i;
        result = i;
    } else {
        result = -1;
    }
    Hu3DModelLayerSet(mdlId, 1);
    return result;
}

void fn_1_7350(M667_MDLDEF *tbl, s32 *mdlNum, s32 *motNum)
{
    s32 mdlCnt;
    s32 motCnt;
    s32 i;
    M667_MDLDEF *def;
    s32 unused;

    mdlCnt = 0;
    motCnt = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        unused = 0;
        if (def->type == 8) {
            break;
        }
        switch (def->type) {
            case 0:
            case 2:
                if (def->linkNum > 0) {
                    mdlCnt += def->linkNum;
                } else {
                    mdlCnt++;
                }
                break;
            case 3:
                mdlCnt++;
                motCnt++;
                break;
            case 1:
                if (def->parent >= 0) {
                    motCnt++;
                }
                break;
            case 5:
                break;
        }
    }
    *mdlNum = mdlCnt;
    *motNum = motCnt;
}

void fn_1_7424(OMOBJ *obj, M667_MDLDEF *tbl)
{
    s32 mdlCnt;
    s32 motCnt;
    s32 i;
    M667_MDLDEF *def;
    s32 motId;
    s32 linkId;
    void *data;
    s32 j;
    s32 mdlId;

    mdlCnt = 0;
    motCnt = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        data = NULL;
        if (def->type == 8) {
            return;
        }
        if (def->dataNum >= 0) {
            data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
            if (data == NULL) {
                return;
            }
        }
        switch (def->type) {
            case 0:
            case 2:
                mdlId = Hu3DModelCreate(data);
                linkId = mdlId;
                obj->mdlId[mdlCnt++] = linkId;
                if (def->type == 2) {
                    Hu3DModelAttrSet(linkId, 1);
                }
                if (def->linkNum > 0) {
                    for (j = 0; j < def->linkNum - 1; j++) {
                        linkId = Hu3DModelLink(mdlId);
                        obj->mdlId[mdlCnt++] = linkId;
                        if (def->type == 2) {
                            Hu3DModelAttrSet(linkId, 1);
                        }
                    }
                }
                break;
            case 3:
                motId = Hu3DMotionCreate(data);
                obj->mtnId[motCnt++] = motId;
                linkId = Hu3DModelCameraCreate(motId, 1);
                obj->mdlId[mdlCnt++] = linkId;
                Hu3DCameraMotionOff(linkId);
                break;
            case 1:
                if (def->parent < 0) {
                    break;
                }
                linkId = obj->mdlId[def->parent];
                motId = Hu3DJointMotion(linkId, data);
                if (Hu3DData[linkId].motId < 0) {
                    Hu3DMotionSet(linkId, motId);
                }
                if (def->attr != 0) {
                    Hu3DModelAttrSet(linkId, def->attr);
                }
                obj->mtnId[motCnt++] = motId;
                break;
            case 5:
                break;
        }
    }
}

void fn_1_7664(M667_PARDEF *tbl)
{
    s32 unused;
    s32 i;
    M667_PARDEF *def;
    void *data;
    ANIMDATA *anim;
    s32 blendMode;
    void *work;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *pdata;
    s32 j;
    s32 maxCnt;

    unused = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        data = NULL;
        if (def->dataNum < 0) {
            break;
        }
        if (!(def->attr & 1)) {
            data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
            anim = def->anim = HuSprAnimRead(data);
            maxCnt = def->maxCnt;
            blendMode = def->blendMode;
        }
        if (!(def->attr & 2)) {
            work = HuMemDirectMallocNum(HEAP_HEAP, maxCnt * sizeof(M667_PARPARAM), HU_MEMNUM_OVL);
            memset(work, 0, maxCnt * sizeof(M667_PARPARAM));
        }
        def->mdlId = Hu3DParticleCreate(anim, maxCnt);
        Hu3DParticleBlendModeSet(def->mdlId, blendMode);
        Hu3DParticleHookSet(def->mdlId, fn_1_6C88);
        particle = Hu3DData[def->mdlId].hookData;
        particle->emitCnt = 0;
        particle->work = work;
        particle->count = 1;
        pdata = particle->data;
        for (j = 0; j < particle->maxCnt; j++, pdata++) {
            pdata->scale = 0.0f;
        }
    }
}

void fn_1_77D0(M667_ANIMDEF *tbl)
{
    s32 unused;
    s32 i;
    M667_ANIMDEF *def;
    void *data;
    ANIMDATA *anim;

    unused = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        data = NULL;
        if (def->dataNum < 0) {
            break;
        }
        data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
        anim = def->anim = HuSprAnimRead(data);
        def->anim = anim;
    }
}

OMOBJ *fn_1_7868(M667_MDLDEF *tbl)
{
    OMOBJ *obj;
    s32 mdlNum;
    s32 motNum;

    fn_1_7350(tbl, &mdlNum, &motNum);
    obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, mdlNum, motNum, -1, NULL);
    obj->stat |= 0x100;
    fn_1_7424(obj, tbl);
    return obj;
}

void fn_1_78F8(OMOBJ *obj)
{
    s32 i;

    if (obj != NULL) {
        for (i = obj->mdlcnt - 1; i >= 0; i--) {
            Hu3DModelKill(obj->mdlId[i]);
        }
        for (i = 0; i < obj->mtncnt; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
}

M667_PARDEF *fn_1_7998(M667_PARDEF *tbl)
{
    fn_1_7664(tbl);
    return tbl;
}

M667_ANIMDEF *fn_1_79CC(M667_ANIMDEF *tbl)
{
    fn_1_77D0(tbl);
    return tbl;
}

void fn_1_7A00(M667_ANIMDEF *def)
{
    if (def->anim) {
        HuSprAnimKill(def->anim);
        def->anim = NULL;
    }
}

void fn_1_7A44(OMOBJ *obj, s32 dispF)
{
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        if (dispF == 0) {
            Hu3DModelAttrSet(obj->mdlId[i], 1);
        } else {
            Hu3DModelAttrReset(obj->mdlId[i], 1);
        }
    }
}

void fn_1_7AC8(M667_NODE *node)
{
    M667_NODE *n = node;

    if (n->prev) {
        n->prev->next = n->next;
    }
    if (n->next) {
        n->next->prev = n->prev;
    }
}

M667_POOL *fn_1_7B10(u8 *buf, s32 size, s32 itemSize)
{
    M667_POOL *pool;
    M667_NODE *node;
    s32 step;

    memset(buf, 0, size);
    pool = (M667_POOL *)buf;
    buf += sizeof(M667_POOL);
    size -= sizeof(M667_POOL);
    while (size > 0) {
        node = (M667_NODE *)buf;
        if (pool->free) {
            pool->free->prev = node;
        }
        node->next = pool->free;
        pool->free = node;
        step = itemSize + sizeof(M667_NODE);
        buf += step;
        size -= step;
    }
    return pool;
}

void *fn_1_7BA8(M667_POOL *pool)
{
    M667_NODE *node;
    u8 *data;

    if (!pool->free) {
        return NULL;
    }
    node = pool->free;
    pool->free = pool->free->next;
    if (pool->used) {
        pool->used->prev = node;
    }
    node->prev = NULL;
    node->next = pool->used;
    pool->used = node;
    data = (u8 *)node;
    data += sizeof(M667_NODE);
    return data;
}

void fn_1_7C1C(M667_POOL *pool, void *data)
{
    M667_NODE *node;
    u8 *p;

    p = data;
    p -= sizeof(M667_NODE);
    node = (M667_NODE *)p;
    fn_1_7AC8(node);
    if (pool->free) {
        pool->free->prev = node;
    }
    node->next = pool->free;
    pool->free = node;
}

void *fn_1_7C8C(M667_POOL *pool)
{
    M667_NODE *node;
    M667_NODE *head;

    head = pool->used;
    node = head;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M667_NODE);
}

void *fn_1_7CC8(M667_POOL *pool, void *data)
{
    M667_NODE *node;
    M667_NODE *curr;

    node = data;
    node--;
    curr = node;
    node = curr->next;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M667_NODE);
}

BOOL fn_1_7D0C(M667_TIMEOBJ **list, s32 time)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (list[i] != NULL && time <= list[i]->time) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_7D68(M667_KEYTRACK **tracks, s32 time, s32 no, float *out)
{
    M667_KEYTRACK *track;
    M667_KEY *key;
    M667_KEY *prev;
    M667_KEY *next;
    s32 i;
    s32 elapsed;
    s32 len;
    float t;
    s32 j;

    track = tracks[no];
    key = track->key;
    prev = NULL;
    next = NULL;
    for (i = 0;; i++) {
        if (key[i].time < 0) {
            next = prev;
            break;
        }
        if (time >= key[i].time) {
            prev = &key[i];
        } else {
            next = &key[i];
            break;
        }
    }
    switch (track->type) {
        case 0:
            elapsed = time - prev->time;
            len = next->time - prev->time;
            if (len == 0) {
                t = 0.0f;
            } else {
                t = (float)elapsed / (float)len;
            }
            for (j = 0; j < track->num; j++) {
                out[j] = fn_1_7EE0(prev->value[j], next->value[j], t);
            }
            break;
    }
}

float fn_1_7EE0(float a, float b, float t)
{
    return a + t * (b - a);
}

void fn_1_7EF0(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

float fn_1_7F48(HuVecF *vec)
{
    return 180.0 * atan2(vec->x, vec->z) / 3.141592653589793;
}

float fn_1_7FA0(float a, float b, float t)
{
    float start;
    float end;
    float diff;

    start = fmod(a, 360.0);
    if (start < 0.0f) {
        start += 360.0f;
    }
    end = fmod(b, 360.0);
    if (end < 0.0f) {
        end += 360.0f;
    }
    diff = end - start;
    if (fabs(diff) > 180.0) {
        diff -= 360.0f;
    }
    return start + diff * t;
}

float fn_1_80AC(HuVecF *start, HuVecF *end)
{
    float x0;
    float a;
    float y0;
    float dist;
    float dy;
    float b;
    float vtx;
    float c;
    float peak;
    HuVecF dir;

    a = 1.0f;
    VECSubtract(end, start, &dir);
    x0 = 0.0f;
    y0 = 0.0f;
    dist = sqrtf(dir.x * dir.x + dir.z * dir.z);
    dy = end->y - start->y;
    b = ((x0 * (-a * x0) + dist * (a * dist)) + y0 - dy) / (x0 - dist);
    c = y0 - x0 * (a * x0) - b * x0;
    vtx = -(b / 2.0f * a);
    peak = -(a * ((b * b - 4.0f * a * c) / 4.0f));
    return vtx;
}

void fn_1_8254(float *curve, HuVecF *origin, HuVecF *p1, HuVecF *p2)
{
    float d12sq;
    float b;
    float x0;
    float x1;
    float x2;
    float sq0;
    float sq1;
    float nx0;
    float nx1;
    float ny0;
    float ny1;
    float d01sq;
    float d12x;
    float d12y;
    float sq2;
    float nx2;
    float ny2;
    float d01x;
    float d01y;
    float den;
    float num;
    float a;
    float c;
    float y0;
    float y1;
    float y2;
    HuVecF dir1;
    HuVecF dir2;

    VECSubtract(p1, origin, &dir1);
    VECSubtract(p2, origin, &dir2);
    x0 = 0.0f;
    y0 = 0.0f;
    x1 = sqrtf(dir1.x * dir1.x + dir1.z * dir1.z);
    y1 = dir1.y;
    x2 = sqrtf(dir2.x * dir2.x + dir2.z * dir2.z);
    y2 = dir2.y;
    sq0 = x0 * x0;
    nx0 = x0;
    ny0 = -y0;
    sq1 = x1 * x1;
    nx1 = x1;
    ny1 = -y1;
    sq2 = x2 * x2;
    nx2 = x2;
    ny2 = -y2;
    d01sq = sq0 - sq1;
    d01x = nx0 - nx1;
    d01y = ny0 - ny1;
    d12sq = sq1 - sq2;
    d12x = nx1 - nx2;
    d12y = ny1 - ny2;
    den = d01x + d01sq * (-d12x / d12sq);
    num = d01sq * (d12y / d12sq) - d01y;
    b = -num / den;
    a = (d12y + -d12x * b) / d12sq;
    c = -sq0 * a - nx0 * b + ny0;
    curve[0] = a;
    curve[1] = b;
    curve[2] = c;
}

float fn_1_84E8(float *curve, float x)
{
    float a;
    float b;
    float c;

    a = curve[0];
    b = curve[1];
    c = curve[2];
    return c + (x * (a * x) + b * x);
}

s32 fn_1_8544(HuVecF *in, HuVecF *out)
{
    s32 result;

    if (VECSquareMag(in) < 0.000001) {
        out->x = 0.01f * (frandmod(20) - 10.0f);
        out->z = 0.01f * (frandmod(20) - 10.0f);
        out->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(out, out);
        result = FALSE;
    } else {
        VECNormalize(in, out);
        result = TRUE;
    }
    return result;
}

void fn_1_869C(Mtx mtx, s32 camBit)
{
    HuVecF eye;
    HuVecF center;
    HuVecF camUp;
    HuVecF x;
    HuVecF y;
    HuVecF z;
    HuVecF tmp;
    HuVecF dir;
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    Hu3DCameraPosGet(camBit, &pos, &up, &target);
    eye.x = pos.x;
    eye.y = pos.y;
    eye.z = pos.z;
    center.x = target.x;
    center.y = target.y;
    center.z = target.z;
    camUp.x = up.x;
    camUp.y = up.y;
    camUp.z = up.z;
    x.x = 1.0f;
    x.y = 0.0f;
    x.z = 0.0f;
    y.x = 0.0f;
    y.y = 1.0f;
    y.z = 0.0f;
    z.x = 0.0f;
    z.y = 0.0f;
    z.z = 1.0f;
    VECSubtract(&center, &eye, &dir);
    tmp = dir;
    tmp.y = 0.0f;
    if (VECSquareMag(&tmp) < 0.001) {
        tmp = dir;
        dir = camUp;
        VECScale(&tmp, &camUp, -1.0f);
    }
    dir.y = 0.0f;
    fn_1_8544(&dir, &dir);
    if (VECDotProduct(&y, &camUp) < 0.0f) {
        y.y *= -1.0f;
        z.z *= -1.0f;
    }
    VECCrossProduct(&dir, &y, &x);
    z = dir;
    mtx[0][0] = x.x;
    mtx[0][1] = x.y;
    mtx[0][2] = x.z;
    mtx[0][3] = 0.0f;
    mtx[1][0] = y.x;
    mtx[1][1] = y.y;
    mtx[1][2] = y.z;
    mtx[1][3] = 0.0f;
    mtx[2][0] = z.x;
    mtx[2][1] = z.y;
    mtx[2][2] = z.z;
    mtx[2][3] = 0.0f;
}

s8 *fn_1_895C(s32 mdlId)
{
    s16 unused;
    s8 *buf;
    s8 *p;
    HU3D_MODEL *model;
    s16 i;
    HSF_MATERIAL *mat;

    unused = 0;
    model = &Hu3DData[mdlId];
    buf = HuMemDirectMallocNum(HEAP_HEAP, model->hsf->materialNum * 3, HU_MEMNUM_OVL);
    p = buf;
    for (i = 0, mat = model->hsf->material; i < model->hsf->materialNum; i++, mat++) {
        *p = mat->color[0];
        p++;
        *p = mat->color[1];
        p++;
        *p = mat->color[2];
        p++;
    }
    return buf;
}

void fn_1_8A34(s32 mdlId, s8 *buf)
{
    s16 unused;
    HU3D_MODEL *model;
    s8 *p;
    s16 i;
    HSF_MATERIAL *mat;

    unused = 0;
    model = &Hu3DData[mdlId];
    p = buf;
    for (i = 0, mat = model->hsf->material; i < model->hsf->materialNum; i++, mat++) {
        mat->color[0] = *p;
        p++;
        mat->color[1] = *p;
        p++;
        mat->color[2] = *p;
        p++;
    }
}

void fn_1_8AE4(s32 mdlId, s8 *buf, float r, float g, float b)
{
    s16 unused;
    HU3D_MODEL *model;
    s8 *p;
    s16 i;
    HSF_MATERIAL *mat;

    unused = 0;
    model = &Hu3DData[mdlId];
    p = buf;
    for (i = 0, mat = model->hsf->material; i < model->hsf->materialNum; i++, mat++) {
        mat->color[0] = *p * r;
        p++;
        mat->color[1] = *p * g;
        p++;
        mat->color[2] = *p * b;
        p++;
    }
}

void fn_1_8C30(s32 mdlId, char *objName, s32 dstMdlId)
{
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;
    HuVecF scale;

    Hu3DModelObjMtxGet(mdlId, objName, mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DMtxScaleGet(mtx, &scale);
    Hu3DModelPosSetV(dstMdlId, &pos);
    Hu3DModelRotSetV(dstMdlId, &rot);
    Hu3DModelScaleSetV(dstMdlId, &scale);
}

void fn_1_8CBC(HuVecF *pos, s32 seNo)
{
    s32 camBit;
    s16 pan;
    s16 vol;
    HuVecF pos2D;
    float t;
    float dist;

    camBit = 1;
    Hu3D3Dto2D(pos, camBit, &pos2D);
    if (pos2D.x > 608.0f) {
        pan = 96;
    } else if (pos2D.x < 32.0f) {
        pan = 32;
    } else {
        t = (pos2D.x - 32.0f) / 576.0f;
        pan = (int)(64.0f * t) + 32;
    }
    if (pos->z > 700.0f) {
        vol = 110;
    } else if (pos->z < -700.0f) {
        vol = 64;
    } else {
        dist = fabs(pos->z - 110.0f);
        t = dist / 1400.0f;
        vol = 110 - (int)(46.0f * t);
    }
    HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_8E5C(s32 seNo)
{
    return HuAudFXPlayVolPan(seNo, 127, 64);
}


/* File 3 data (0x558 on): the model tables of fn_1_8F58. */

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
