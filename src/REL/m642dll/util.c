/* The shared minigame library (m667dll's util.c). Retail keeps include/math.h out of this file
   (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m642dll/m642.h"

#pragma dont_inline on

float fn_1_89E8(float a, float b, float t);

void fn_1_78A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M642_PARPARAM *param;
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
        data->color.r = fn_1_89E8(param[i].colorStart.r, param[i].colorEnd.r, param[i].colorT);
        data->color.g = fn_1_89E8(param[i].colorStart.g, param[i].colorEnd.g, param[i].colorT);
        data->color.b = fn_1_89E8(param[i].colorStart.b, param[i].colorEnd.b, param[i].colorT);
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

s16 fn_1_7D1C(M642_PARDEF *def, s16 camBit, float x, float y, float z, float scale, M642_PARPARAM *param)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    M642_PARPARAM *work;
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

BOOL fn_1_7F68(M642_PARDEF *def)
{
    s16 result;
    HU3D_MODEL *model;
    s16 mdlId;
    HU3D_PARTICLE *particle;
    M642_PARPARAM *work;
    HU3D_PARTICLE_DATA *data;
    s16 i;

    result = -1;
    mdlId = def->mdlId;
    if (mdlId == -1) {
        return -1;
    }
    model = &Hu3DData[mdlId];
    particle = model->hookData;
    work = particle->work;
    data = particle->data;
    for (i = particle->emitCnt; i < particle->maxCnt; i++, data++) {
        if (data->scale) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_8024(OMOBJ *obj, M642_MDLTBL *tbl)
{
    s32 mdlCnt;
    s32 motCnt;
    s32 i;
    M642_MDLDEF *def;
    void *data;
    s32 mdlId;
    s32 motId;
    s32 j;
    ANIMDATA *anim;

    mdlCnt = 0;
    motCnt = 0;
    for (i = 0;; i++) {
        def = &tbl->def[i];
        data = NULL;
        if (def->type == 8) {
            break;
        }
        if (def->dataNum >= 0) {
            data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
        }
        switch (def->type) {
            case 0:
                mdlId = Hu3DModelCreate(data);
                obj->mdlId[mdlCnt++] = mdlId;
                if (def->linkNum != 0) {
                    for (j = 0; j < def->linkNum; j++) {
                        obj->mdlId[mdlCnt++] = Hu3DModelLink(mdlId);
                    }
                }
                break;
            case 2:
                mdlId = Hu3DModelCreate(data);
                obj->mdlId[mdlCnt++] = mdlId;
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                break;
            case 3:
                motId = Hu3DMotionCreate(data);
                obj->mtnId[motCnt++] = motId;
                mdlId = Hu3DModelCameraCreate(motId, 1);
                obj->mdlId[mdlCnt++] = mdlId;
                break;
            case 1:
                if (def->parent < 0) {
                    break;
                }
                mdlId = obj->mdlId[def->parent];
                motId = Hu3DJointMotion(mdlId, data);
                if (Hu3DData[mdlId].motId < 0) {
                    Hu3DMotionSet(mdlId, motId);
                }
                if (def->attr != 0) {
                    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
                }
                obj->mtnId[motCnt++] = motId;
                break;
            case 6:
                anim = HuSprAnimRead(data);
                mdlId = Hu3DParticleCreate(anim, def->linkNum);
                Hu3DParticleBlendModeSet(mdlId, def->attr);
                obj->mdlId[mdlCnt++] = mdlId;
                break;
            case 7:
                if (!anim) {
                    break;
                }
                mdlId = obj->mdlId[def->parent];
                mdlId = Hu3DParticleCreate(anim, def->linkNum);
                Hu3DParticleBlendModeSet(mdlId, def->attr);
                obj->mdlId[mdlCnt++] = mdlId;
                break;
            case 4:
            case 5:
                break;
        }
    }
}

void fn_1_82D4(M642_PARDEF *tbl)
{
    s32 unused;
    s32 i;
    M642_PARDEF *def;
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
            work = HuMemDirectMallocNum(HEAP_HEAP, maxCnt * sizeof(M642_PARPARAM), HU_MEMNUM_OVL);
            memset(work, 0, maxCnt * sizeof(M642_PARPARAM));
        }
        def->mdlId = Hu3DParticleCreate(anim, maxCnt);
        Hu3DParticleBlendModeSet(def->mdlId, blendMode);
        Hu3DParticleHookSet(def->mdlId, fn_1_78A0);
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

void fn_1_8440(M642_ANIMDEF *tbl)
{
    s32 unused;
    s32 i;
    M642_ANIMDEF *def;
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

OMOBJ *fn_1_84D8(M642_MDLTBL *tbl)
{
    s32 unused;
    OMOBJ *obj;
    s32 mdlNum;
    s32 motNum;

    unused = 1;
    mdlNum = tbl->mdlNum + tbl->linkNum;
    motNum = tbl->motNum;
    obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, mdlNum, motNum, -1, NULL);
    fn_1_8024(obj, tbl);
    return obj;
}

M642_PARDEF *fn_1_8568(M642_PARDEF *tbl)
{
    fn_1_82D4(tbl);
    return tbl;
}

M642_ANIMDEF *fn_1_859C(M642_ANIMDEF *tbl)
{
    fn_1_8440(tbl);
    return tbl;
}

void fn_1_85D0(M642_NODE *node)
{
    M642_NODE *n = node;

    if (n->prev) {
        n->prev->next = n->next;
    }
    if (n->next) {
        n->next->prev = n->prev;
    }
}

M642_POOL *fn_1_8618(u8 *buf, s32 size, s32 itemSize)
{
    M642_POOL *pool;
    M642_NODE *node;
    s32 step;

    memset(buf, 0, size);
    pool = (M642_POOL *)buf;
    buf += sizeof(M642_POOL);
    size -= sizeof(M642_POOL);
    while (size > 0) {
        node = (M642_NODE *)buf;
        if (pool->free) {
            pool->free->prev = node;
        }
        node->next = pool->free;
        pool->free = node;
        step = itemSize + sizeof(M642_NODE);
        buf += step;
        size -= step;
    }
    return pool;
}

void *fn_1_86B0(M642_POOL *pool)
{
    M642_NODE *node;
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
    data += sizeof(M642_NODE);
    return data;
}

void fn_1_8724(M642_POOL *pool, void *data)
{
    M642_NODE *node;
    u8 *p;

    p = data;
    p -= sizeof(M642_NODE);
    node = (M642_NODE *)p;
    fn_1_85D0(node);
    if (pool->free) {
        pool->free->prev = node;
    }
    node->next = pool->free;
    pool->free = node;
}

void *fn_1_8794(M642_POOL *pool)
{
    M642_NODE *node;
    M642_NODE *head;

    head = pool->used;
    node = head;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M642_NODE);
}

void *fn_1_87D0(M642_POOL *pool, void *data)
{
    M642_NODE *node;
    M642_NODE *curr;

    node = data;
    node--;
    curr = node;
    node = curr->next;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M642_NODE);
}

BOOL fn_1_8814(M642_KEYTRACK **list, s32 time)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (list[i] != NULL && time <= list[i]->time) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_8870(M642_KEYTRACK **tracks, s32 time, s32 no, float *out)
{
    M642_KEYTRACK *track;
    M642_KEY *key;
    M642_KEY *prev;
    M642_KEY *next;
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
                out[j] = fn_1_89E8(prev->value[j], next->value[j], t);
            }
            break;
    }
}

float fn_1_89E8(float a, float b, float t)
{
    return a + t * (b - a);
}

void fn_1_89F8(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

s32 fn_1_8A50(HuVecF *in, HuVecF *out)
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

void fn_1_8BA8(Mtx mtx, s32 camBit)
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
    fn_1_8A50(&dir, &dir);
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

s16 fn_1_8E68(HuVecF *pos, s32 camBit, float min, float max)
{
    s32 cam;
    s16 pan;
    s32 ofs;
    float t;
    HuVecF pos2D;
    HuVecF p;

    cam = camBit;
    ofs = (cam == 1) ? 0 : 32;
    p = *pos;
    p.z += 1000.0f;
    Hu3D3Dto2D(&p, cam, &pos2D);
    if (pos2D.x > max) {
        pan = ofs + 64;
    } else if (pos2D.x < min) {
        pan = ofs + 32;
    } else {
        t = (pos2D.x - min) / (max - min);
        pan = ofs + 32 + (int)(32.0f * t);
    }
    return pan;
}

int fn_1_8F9C(HuVecF *pos, s32 camBit, float min, float max, s32 seNo)
{
    s16 pan;
    s16 vol;

    pan = fn_1_8E68(pos, camBit, min, max);
    vol = 127;
    return HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_9008(HuVecF *pos, float min, float max, s32 seNo)
{
    s16 pan;
    s16 vol;
    s32 camBit;
    float t;
    HuVecF pos2D;
    HuVecF p;

    camBit = 1;
    p = *pos;
    Hu3D3Dto2D(&p, camBit, &pos2D);
    if (pos2D.x > max) {
        pan = 96;
    } else if (pos2D.x < min) {
        pan = 32;
    } else {
        t = (pos2D.x - min) / (max - min);
        pan = (int)(64.0f * t) + 32;
    }
    vol = 127;
    return HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_9120(s32 seNo)
{
    return HuAudFXPlayVolPan(seNo, 127, 64);
}

s32 fn_1_9150(u32 max, s32 num, s32 *tbl)
{
    u32 sum;
    s32 i;
    u32 total;

    sum = 0;
    for (i = 0; i < num; i++) {
        sum += frandmod(max);
    }
    total = 0;
    for (i = 0;; i++) {
        total += tbl[i];
        if (total >= sum) {
            return i;
        }
    }
}
