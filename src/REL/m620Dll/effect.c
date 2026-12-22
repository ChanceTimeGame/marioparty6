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

OMOBJMAN *lbl_1_bss_654;
OMOBJ *lbl_1_bss_650;

s32 lbl_1_data_6D0[4] = { 17, 18, 19, 20 };

void fn_1_B7D4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 *work;

    lbl_1_bss_654 = objman;
    obj = omAddObjEx(lbl_1_bss_654, 16, 5, 0, -1, fn_1_B898);
    lbl_1_bss_650 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(s32), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(s32));
    fn_1_B8D0(obj);
    fn_1_BC04(obj);
    fn_1_BF14(obj);
    fn_1_C358(obj);
}

void fn_1_B894(void)
{
}

void fn_1_B898(OMOBJ *obj)
{
    obj->objFunc = fn_1_B8A8;
}

void fn_1_B8A8(OMOBJ *obj)
{
    fn_1_C458(obj);
}

void fn_1_B8D0(OMOBJ *obj)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_FB8(22), HU_MEMNUM_OVL, HEAP_MODEL));
    s16 modelId = Hu3DParticleCreate(anim, 160);
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    obj->mdlId[0] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleColSet(modelId, 218, 203, 158);
    Hu3DParticleBlendModeSet(modelId, 0);
    Hu3DParticleHookSet(modelId, fn_1_B9F0);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_B9F0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->scale = 10.0 + 5.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
                data->zRot = 0.0f;
                data->color.a = 180;
            case 1:
                data->scale += 4.0;
                data->zRot += MTXDegToRad(0.5);
                data->color.a -= 4;
                if (data->pos.y < -100.0 || data->scale <= 0.0f || data->color.a > 240) {
                    data->time = -1;
                    data->scale = 0.0f;
                } else {
                    PSVECAdd(&data->pos, &data->accel, &data->pos);
                    data->accel.x *= 0.95;
                    data->accel.y -= 0.05;
                    data->accel.z *= 0.95;
                }
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_BC04(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_FB8(23), HU_MEMNUM_OVL, HEAP_MODEL));
    s16 modelId = Hu3DParticleCreate(anim, 100);
    HU3D_PARTICLE *particle;
    s32 i;

    obj->mdlId[1] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, 0);
    Hu3DParticleHookSet(modelId, fn_1_BD10);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

static const GXColor lbl_1_rodata_3E0[8] = {
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0xFF, 0xFF, 0xC0, 0xFF },
    { 0xFF, 0xC0, 0xFF, 0xFF },
    { 0xFF, 0xC0, 0xC0, 0xFF },
    { 0xC0, 0xFF, 0xFF, 0xFF },
    { 0xC0, 0xFF, 0xC0, 0xFF },
    { 0xC0, 0xC0, 0xFF, 0xFF },
    { 0xFF, 0xFF, 0xFF, 0xFF },
};

void fn_1_BD10(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->parManId = 0;
                data->scale = 20.0 + 10.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
                data->zRot = MTXDegToRad(360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
                data->color = lbl_1_rodata_3E0[frand() & 7];
            case 1:
                alpha = data->color.a;
                if ((alpha -= data->parManId) < 0) {
                    data->time = -1;
                    data->scale = 0.0f;
                } else {
                    data->color.a = alpha;
                    data->zRot += MTXDegToRad(5.0);
                    data->parManId++;
                }
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_BF14(OMOBJ *obj)
{
    s16 modelId = Hu3DHookFuncCreate(fn_1_C050);
    HU3D_MODEL *model;
    M620_SHADOWWORK *work;
    s32 i;
    float angle;

    obj->mdlId[2] = modelId;
    Hu3DModelLayerSet(modelId, 4);
    model = &Hu3DData[modelId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_SHADOWWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M620_SHADOWWORK));
    for (i = 0, angle = 0.0f; i < 16; i++, angle += 22.0f) {
        work->sinTbl[i] = sin(M_PI * angle / 180.0);
        work->cosTbl[i] = cos(M_PI * angle / 180.0);
    }
}

void fn_1_C050(HU3D_MODEL *model, Mtx *mtx)
{
    M620_SHADOWWORK *work = model->hookData;
    float *sinTbl = work->sinTbl;
    float *cosTbl = work->cosTbl;
    u32 shadowIn = 0x80;
    u32 shadowOut = 0x18;
    u32 lightIn = 0x808000C0;
    u32 lightOut = 0x80700000;
    s32 i;
    M620_SHADOW *shadow;
    u32 colorIn;
    u32 colorOut;
    float radius;
    s32 j;
    Mtx mtxTrans;

    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 35; i++) {
        shadow = work->list[i];
        if (shadow != NULL && shadow->dispF) {
            if (shadow->type == 0) {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                colorIn = shadowIn;
                colorOut = shadowOut;
            } else {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
                colorIn = lightIn;
                colorOut = lightOut;
            }
            radius = shadow->radius;
            PSMTXTrans(mtxTrans, shadow->pos->x, 3.0f, shadow->pos->z);
            PSMTXConcat(*mtx, mtxTrans, mtxTrans);
            GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 18);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(colorIn);
            for (j = 0; j < 16; j++) {
                GXPosition3f32(radius * sinTbl[j], 0.0f, radius * cosTbl[j]);
                GXColor1u32(colorOut);
            }
            GXPosition3f32(sinTbl[0] * radius, 0.0f, cosTbl[0] * radius);
            GXColor1u32(colorOut);
            GXEnd();
        }
    }
}

void fn_1_C358(OMOBJ *obj)
{
    s16 modelId = Hu3DHookFuncCreate(fn_1_C4E0);
    HU3D_MODEL *model;
    M620_ROPEWORK *work;
    s32 i;
    M620_ROPE *rope;

    obj->mdlId[3] = modelId;
    Hu3DModelLayerSet(modelId, 6);
    model = &Hu3DData[modelId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_ROPEWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M620_ROPEWORK));
    for (i = 0; i < 4; i++) {
        work->anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_FB8(lbl_1_data_6D0[i]), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 8; i++) {
        rope = &work->rope[i];
        rope->type = -1;
    }
}

void fn_1_C458(OMOBJ *obj)
{
    s16 modelId = obj->mdlId[3];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M620_ROPEWORK *work = model->hookData;
    s32 i;
    M620_ROPE *rope;

    for (i = 0; i < 8; i++) {
        rope = &work->rope[i];
        if (rope->type != -1) {
            fn_1_CF8C(rope);
        }
    }
}

void fn_1_C4E0(HU3D_MODEL *model, Mtx *mtx)
{
    M620_ROPEWORK *work = model->hookData;
    M620_ROPE *rope;
    s32 i;

    for (i = 0; i < 8; i++) {
        rope = &work->rope[i];
        if (rope->type != -1) {
            fn_1_D45C(mtx, work, rope);
            fn_1_D56C();
            fn_1_D70C(mtx, rope);
        }
    }
}

void fn_1_C564(HU3D_MODEL *model, Mtx *mtx)
{
    M620_ROPEWORK *work = model->hookData;
    M620_ROPE *rope;
    s32 i;

    for (i = 0; i < 8; i++) {
        rope = &work->rope[i];
        if (rope->type != -1) {
            fn_1_D45C(mtx, work, rope);
            fn_1_D60C();
            fn_1_D70C(mtx, rope);
        }
    }
}

void fn_1_C5E8(M620_ROPE *rope, s32 num)
{
    M620_HIT *hit;
    M620_HITCYL *cyl;
    HuVecF *center;
    s32 i;
    M620_NODE *node;
    HuVecF *pos;
    float x;
    float z;
    float radius;
    float top;
    float dist;
    float floorY;
    float y;
    float depth;
    float angle;
    float edgeY;
    float slope;

    if (rope->ringNo == -1) {
        return;
    }
    hit = fn_1_10118(3, rope->ringNo);
    if (hit == NULL) {
        return;
    }
    cyl = &hit->cyl;
    center = cyl->pos;
    radius = cyl->radius + cyl->range;
    top = cyl->height + (cyl->pos->y + cyl->bottom);
    edgeY = top - 60.0;
    slope = (edgeY - top) / radius;
    floorY = 0.0f;
    for (i = 1; i < num; i++) {
        node = &rope->node[i];
        pos = &node->pos;
        if (pos->y > top) {
            continue;
        }
        x = pos->x - center->x;
        z = pos->z - center->z;
        dist = sqrtf(x * x + z * z);
        y = top + slope * dist;
        depth = y - pos->y;
        if (depth > 0.0 && dist < radius) {
            if (depth < radius - dist) {
                pos->y = y;
            } else {
                angle = 180.0 * (atan2(x, z) / M_PI);
                pos->x = cyl->pos->x + radius * sin(M_PI * angle / 180.0);
                pos->z = cyl->pos->z + radius * cos(M_PI * angle / 180.0);
            }
        }
        if (pos->y <= floorY) {
            pos->y = floorY;
            PSVECScale(&node->vel, &node->vel, 0.8f);
        }
    }
}

static inline double RopeLerp(float start, float end, double t)
{
    return (1.0 - t) * start + t * end;
}

void fn_1_C9D0(M620_ROPE *rope, HuVecF *start, HuVecF *end, float length, s32 type, s32 stiffF, s32 ringNo)
{
    s32 i;
    double t;
    HuVecF pos;
    HuVecF out;
    M620_NODE node;

    rope->type = type;
    rope->stiffF = stiffF;
    rope->ringNo = ringNo;
    rope->length = length;
    rope->endF = 0;
    for (i = 0; i < 32; i++) {
        t = i / 31.0;
        pos.x = RopeLerp(start->x, end->x, t);
        pos.y = RopeLerp(start->y, end->y, t);
        pos.z = RopeLerp(start->z, end->z, t);
        fn_1_CC84(&node, &pos);
        rope->node[i] = node;
    }
    for (i = 0; i < 300; i++) {
        fn_1_CE14(rope, end, &out);
        fn_1_CF8C(rope);
    }
}

void fn_1_CC84(M620_NODE *node, HuVecF *pos)
{
    node->pos = *pos;
    node->oldPos = *pos;
    node->vel.x = 0.0f;
    node->vel.y = 0.0f;
    node->vel.z = 0.0f;
}

void fn_1_CCE8(M620_NODE *node, HuVecF *pos, float rate)
{
    HuVecF dir;

    PSVECSubtract(pos, &node->pos, &dir);
    PSVECScale(&dir, &dir, rate);
    PSVECAdd(&node->pos, &dir, &node->pos);
    PSVECAdd(&node->oldPos, &dir, &node->oldPos);
}

void fn_1_CD58(M620_NODE *node)
{
    node->pos.y -= 0.27240694444444447;
    PSVECAdd(&node->vel, &node->pos, &node->pos);
}

void fn_1_CDAC(M620_NODE *node)
{
    PSVECSubtract(&node->pos, &node->oldPos, &node->vel);
    PSVECScale(&node->vel, &node->vel, 0.98f);
    node->oldPos = node->pos;
}

BOOL fn_1_CE14(M620_ROPE *rope, HuVecF *pos, HuVecF *out)
{
    M620_NODE *start = &rope->node[0];
    M620_NODE *end = &rope->node[31];
    HuVecF dir;
    float mag;

    rope->endF = 1;
    PSVECSubtract(&start->pos, pos, &dir);
    mag = PSVECMag(&dir);
    if (mag <= rope->length) {
        fn_1_CC84(end, pos);
        return FALSE;
    }
    PSVECScale(&dir, &dir, (mag - rope->length) / mag);
    PSVECAdd(pos, &dir, out);
    fn_1_CC84(end, out);
    return TRUE;
}

void fn_1_CF8C(M620_ROPE *rope)
{
    s32 num = 32 - (rope->endF ? 1 : 0);

    fn_1_D014(rope, num);
    fn_1_C5E8(rope, num);
    fn_1_D194(rope);
    fn_1_D0B4(rope, num);
    rope->endF = 0;
}

void fn_1_D014(M620_ROPE *rope, s32 num)
{
    s32 i;

    for (i = 1; i < num; i++) {
        fn_1_CD58(&rope->node[i]);
    }
}

void fn_1_D0B4(M620_ROPE *rope, s32 num)
{
    s32 i;

    for (i = 1; i < num; i++) {
        fn_1_CDAC(&rope->node[i]);
    }
}

static inline void RopeLinkFix(M620_NODE *a, M620_NODE *b, float length, s32 stiffF)
{
    HuVecF dir;
    float mag;

    PSVECSubtract(&b->pos, &a->pos, &dir);
    mag = PSVECMag(&dir);
    if (stiffF) {
        if (mag == length || mag == 0.0f) {
            return;
        }
    } else {
        if (mag <= length) {
            return;
        }
    }
    PSVECScale(&dir, &dir, (mag - length) / mag / 2.0f);
    PSVECAdd(&a->pos, &dir, &a->pos);
    PSVECSubtract(&b->pos, &dir, &b->pos);
}

void fn_1_D194(M620_ROPE *rope)
{
    HuVecF start = rope->node[0].pos;
    HuVecF end = rope->node[31].pos;
    float length = rope->length / 31.0f;
    s32 num = 9 / (rope->endF ? 2 : 1);
    M620_NODE *node;
    s32 j;
    M620_NODE *list;
    s32 i;
    M620_NODE *last;

    for (i = 0; i < num; i++) {
        node = &rope->node[0];
        last = &rope->node[32 - (rope->endF ? 2 : 1)];
        for (; node != last; node++) {
            RopeLinkFix(node, node + 1, length, rope->stiffF);
        }
        if (rope->endF) {
            list = &rope->node[0];
            for (j = 31; j >= 1; j--) {
                RopeLinkFix(&list[j], &list[j - 1], length, rope->stiffF);
            }
        }
        rope->node[0].pos = start;
        if (rope->endF) {
            rope->node[31].pos = end;
        }
    }
}

static const GXVtxDescList lbl_1_rodata_484[3] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList lbl_1_rodata_49C[3] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

void fn_1_D45C(Mtx *mtx, M620_ROPEWORK *work, M620_ROPE *rope)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(0);
    HuSprTexLoad(work->anim[rope->type], 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 192, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_484);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_49C);
}

void fn_1_D56C(void)
{
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

void fn_1_D60C(void)
{
    GXColor color = { 0x00, 0x00, 0x00, 0x66 };

    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

#define CLAMP(x, min, max) ((x) < (min) ? (min) : ((x) > (max) ? (max) : (x)))

void fn_1_D70C(Mtx *mtx, M620_ROPE *rope)
{
    HuVecF eye = { 0.0f, 0.0f, 0.0f };
    Mtx mtxInv;
    s32 i;
    s32 prev;
    s32 cur;
    s32 next;
    HuVecF pos[3];
    HuVecF nextDir;
    HuVecF prevDir;
    HuVecF side;
    HuVecF view;
    HuVecF axis;
    Mtx mtxRot;
    s32 j;
    s32 k;
    HuVecF vtx[32 * 3];
    HuVecF *vtx0;
    HuVecF *vtx1;
    float u;
    float u2;
    float v;

    PSMTXInverse(*mtx, mtxInv);
    PSMTXMultVec(mtxInv, &eye, &eye);
    for (i = 0; i < 32; i++) {
        prev = CLAMP(i - 1, 0, 31);
        cur = CLAMP(i, 0, 31);
        next = CLAMP(i + 1, 0, 31);
        pos[0] = rope->node[prev].pos;
        pos[1] = rope->node[cur].pos;
        pos[2] = rope->node[next].pos;
        PSVECSubtract(&pos[1], &pos[0], &prevDir);
        PSVECSubtract(&pos[2], &pos[1], &nextDir);
        if (PSVECSquareMag(&prevDir) <= 0.0f) {
            prevDir = nextDir;
        } else if (PSVECSquareMag(&nextDir) <= 0.0f) {
            nextDir = prevDir;
        }
        PSVECAdd(&prevDir, &nextDir, &axis);
        if (PSVECSquareMag(&axis) <= 0.0f) {
            PSVECSubtract(&pos[1], &pos[0], &axis);
            if (PSVECSquareMag(&axis) <= 0.0f) {
                axis.y = 1.0f;
            }
        }
        PSVECNormalize(&axis, &axis);
        PSVECSubtract(&pos[1], &eye, &view);
        PSVECNormalize(&view, &view);
        PSVECCrossProduct(&axis, &view, &side);
        PSVECNormalize(&side, &side);
        PSVECScale(&side, &side, 9.0f);
        PSMTXRotAxisRad(mtxRot, &axis, 0.34906584f);
        PSMTXMultVecSR(mtxRot, &side, &side);
        PSMTXRotAxisRad(mtxRot, &axis, 1.2217305f);
        for (k = 0; k < 3; k++) {
            PSVECAdd(&pos[1], &side, &vtx[i * 3] + k);
            PSMTXMultVecSR(mtxRot, &side, &side);
        }
    }
    for (i = 0; i < 31; i++) {
        u = (i == 30) ? 0.6 : 0.2;
        u2 = 0.4 + u;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 6);
        for (j = 0; j < 3; j++) {
            vtx0 = &vtx[j + i * 3];
            vtx1 = &vtx[j + (i + 1) * 3];
            v = j / 2.0f;
            GXPosition3f32(vtx0->x, vtx0->y, vtx0->z);
            GXTexCoord2f32(u, v);
            GXPosition3f32(vtx1->x, vtx1->y, vtx1->z);
            GXTexCoord2f32(u2, v);
        }
        GXEnd();
    }
}

void fn_1_DC54(HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj = lbl_1_bss_650;
    s16 modelId = obj->mdlId[0];
    HU3D_PARTICLE *particle = Hu3DData[modelId].hookData;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            data->accel = *vel;
            break;
        }
    }
}

void fn_1_DD18(HuVecF *pos, float radius, s32 num)
{
    s32 i;
    float x;
    float z;
    float angle;
    HuVecF partPos;
    HuVecF vel;

    for (i = 0; i < num; i++) {
        angle = 240.0 + 240.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        x = sin(M_PI * angle / 180.0);
        z = cos(M_PI * angle / 180.0);
        partPos.x = pos->x + x * radius + 30.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        partPos.y = 10.0 + (pos->y + 20.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        partPos.z = pos->z + z * radius + 30.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        vel.x = 3.0 * x + (1.0 / 32768.0) * (float)((u16)frand() - 0x8000);
        vel.y = 0.3 + 0.3 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        vel.z = 3.0 * z + (1.0 / 32768.0) * (float)((u16)frand() - 0x8000);
        fn_1_DC54(&partPos, &vel);
    }
}

void fn_1_E148(HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_650;
    s16 modelId = obj->mdlId[1];
    HU3D_PARTICLE *particle = Hu3DData[modelId].hookData;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = *pos;
            break;
        }
    }
}

void fn_1_E1F4(HuVecF *pos, float radius, s32 num)
{
    s32 i;
    float angle;
    float x;
    float z;
    HuVecF partPos;

    for (i = 0; i < num; i++) {
        angle = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        x = sin(M_PI * angle / 180.0);
        z = cos(M_PI * angle / 180.0);
        partPos.x = pos->x + x * radius + 20.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        partPos.y = 10.0 + (pos->y + 20.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        partPos.z = pos->z + z * radius + 20.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        fn_1_E148(&partPos);
    }
}

void fn_1_E4E0(M620_SHADOW *shadow)
{
    OMOBJ *obj = lbl_1_bss_650;
    s16 modelId = obj->mdlId[2];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M620_SHADOWWORK *work = model->hookData;
    M620_SHADOW **list;
    s32 i;

    for (list = work->list, i = 0; i < 35; i++, list++) {
        if (*list == NULL) {
            *list = shadow;
            break;
        }
    }
}

s32 fn_1_E570(HuVecF *start, HuVecF *end, float length, u32 type, s32 stiffF, s32 ringNo)
{
    OMOBJ *obj = lbl_1_bss_650;
    s16 modelId = obj->mdlId[3];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M620_ROPEWORK *work = model->hookData;
    s32 i;
    M620_ROPE *rope;

    for (i = 0; i < 8; i++) {
        rope = &work->rope[i];
        if (rope->type == -1) {
            fn_1_C9D0(rope, start, end, length, type & 3, stiffF, ringNo);
            return i;
        }
    }
    return -1;
}

void fn_1_E640(s32 no, HuVecF *pos)
{
    OMOBJ *obj;
    s16 modelId;
    HU3D_MODEL *model;
    M620_ROPEWORK *work;
    M620_ROPE *rope;

    if (no >= 0 && no < 8) {
        obj = lbl_1_bss_650;
        modelId = obj->mdlId[3];
        model = &Hu3DData[modelId];
        work = model->hookData;
        rope = &work->rope[no];
        rope->node[0].pos = *pos;
    }
}

BOOL fn_1_E6D0(s32 no, HuVecF *pos, HuVecF *out)
{
    OMOBJ *obj;
    s16 modelId;
    HU3D_MODEL *model;
    M620_ROPEWORK *work;
    M620_ROPE *rope;

    if (no >= 0 && no < 8) {
        obj = lbl_1_bss_650;
        modelId = obj->mdlId[3];
        model = &Hu3DData[modelId];
        work = model->hookData;
        rope = &work->rope[no];
        return fn_1_CE14(rope, pos, (HuVecF *)out);
    }
    return FALSE;
}

static inline void RopeLerpPos(HuVecF *out, HuVecF *start, HuVecF *end, double t)
{
    out->x = RopeLerp(start->x, end->x, t);
    out->y = RopeLerp(start->y, end->y, t);
    out->z = RopeLerp(start->z, end->z, t);
}

void fn_1_E8A8(s32 no, float rate)
{
    OMOBJ *obj;
    s16 modelId;
    HU3D_MODEL *model;
    M620_ROPEWORK *work;
    M620_NODE *node;
    s32 i;
    M620_ROPE *rope;
    M620_NODE *start;
    M620_NODE *end;
    double t;
    HuVecF pos;

    if (no >= 0 && no < 8) {
        obj = lbl_1_bss_650;
        modelId = obj->mdlId[3];
        model = &Hu3DData[modelId];
        work = model->hookData;
        rope = &work->rope[no];
        start = &rope->node[0];
        end = &rope->node[31];
        for (i = 1; i < 31; i++) {
            node = &rope->node[i];
            t = i / 31.0;
            RopeLerpPos(&pos, (HuVecF *)start, (HuVecF *)end, t);
            fn_1_CCE8(node, &pos, 1.0f);
        }
    }
}

void fn_1_EB28(s32 no, float speed)
{
    OMOBJ *obj;
    s16 modelId;
    HU3D_MODEL *model;
    M620_ROPEWORK *work;
    M620_ROPE *rope;
    HuVecF *node;
    s32 i;
    float angle;

    if (no >= 0 && no < 8) {
        obj = lbl_1_bss_650;
        modelId = obj->mdlId[3];
        model = &Hu3DData[modelId];
        work = model->hookData;
        rope = &work->rope[no];
        angle = 60.0 + 90.0 * no;
        for (i = 1; i < 31; i++, angle += 30.0) {
            node = &rope->node[i].pos;
            node->x += speed * sin(M_PI * angle / 180.0);
            node->z += speed * cos(M_PI * angle / 180.0);
        }
    }
}

