#define _MATH_H
#include "REL/m699Dll/m699.h"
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

static inline float fabsf(float x)
{
    return (float)fabs((double)x);
}

#include "datadir_enum.h"

extern int __float_nan[];
extern int __float_huge[];
#define NAN (*(float *)__float_nan)
#define INFINITY (*(float *)__float_huge)

extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}

/* MSL's __fpclassifyf (float.h) */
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

#define isnan(x) (fn_1_FpClassifyF(x) == 1)
#define isinf(x) (fn_1_FpClassifyF(x) == 2)

static inline s32 fn_1_VecBadCheck(HuVecF *vec)
{
    return isnan(vec->x) || isinf(vec->x) || isnan(vec->y) || isinf(vec->y) || isnan(vec->z) || isinf(vec->z);
}

extern void __msl_assertion_failed(const char *condition, const char *file, int line);
#define EFFECT_ASSERT(condition, line) ((condition) ? ((void)0) : __msl_assertion_failed(#condition, "m699effect.c", line))


/* CodeWarrior emits .bss in reverse definition order. */
OMOBJMAN *lbl_1_bss_A5C;
OMOBJ *lbl_1_bss_A58;
HuVecF lbl_1_bss_A40[2];
OMOBJ *lbl_1_bss_A38[2];

void fn_1_15010(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M699_DRAWWORK *work;

    lbl_1_bss_A5C = objman;
    obj = omAddObjEx(lbl_1_bss_A5C, 16, 5, 0, -1, fn_1_150D4);
    lbl_1_bss_A58 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_DRAWWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M699_DRAWWORK));
    fn_1_16CC4();
}

void fn_1_150B4(void)
{
    fn_1_16CC8();
}

void fn_1_150D4(OMOBJ *obj)
{
    fn_1_15170(obj);
    fn_1_15470(obj);
    fn_1_1568C(obj);
    fn_1_174AC(obj);
    fn_1_17AE0(obj);
    obj->objFunc = fn_1_15130;
}

void fn_1_15130(OMOBJ *obj)
{
    fn_1_156E0(obj);
    fn_1_175B0(obj);
    fn_1_17B34(obj);
}

void fn_1_15170(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_10B8(12), HU_MEMNUM_OVL, HEAP_MODEL));
    s16 modelId = Hu3DParticleCreate(anim, 256);
    HU3D_PARTICLE *particle;
    s32 i;

    obj->mdlId[0] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_1527C);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_1527C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->vel.x = (1.0 / 32768.0) * (float)((u16)frand() - 0x8000);
                data->vel.y = 2.0 + (1.0 / 65536.0) * (float)(s32)(u16)frand();
                data->vel.z = (1.0 / 32768.0) * (float)((u16)frand() - 0x8000);
                data->color.r = 0xC0;
                data->color.g = 0xC0;
                data->color.b = 0x60;
                data->color.a = 0x60;
                data->scale = 80.0f;
            case 1:
                PSVECAdd(&data->vel, &data->pos, &data->pos);
                alpha = data->color.a;
                alpha -= 4;
                if (alpha < 0) {
                    alpha = 0;
                    data->scale = 0.0f;
                    data->time = -1;
                }
                data->color.a = alpha;
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_15470(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_10B8(12), HU_MEMNUM_OVL, HEAP_MODEL));
    s16 modelId = Hu3DParticleCreate(anim, 256);
    HU3D_PARTICLE *particle;
    s32 i;

    obj->mdlId[1] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_1557C);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_1557C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->color.r = 0xE0;
                data->color.g = 0xE0;
                data->color.b = 0x80;
                data->color.a = 0x80;
                data->scale = 50.0f;
            case 1:
                PSVECAdd(&data->pos, &data->accel, &data->pos);
                alpha = data->color.a;
                alpha -= 5;
                if (alpha < 0) {
                    alpha = 0;
                    data->scale = 0.0f;
                    data->time = -1;
                }
                data->color.a = alpha;
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_1568C(OMOBJ *obj)
{
    s16 modelId = Hu3DHookFuncCreate(fn_1_157C4);

    obj->mdlId[2] = modelId;
    Hu3DModelLayerSet(modelId, 6);
}

void fn_1_156E0(OMOBJ *obj)
{
    M699_DRAWWORK *work = obj->data;
    M699_BURST *burst;
    s32 i;

    for (burst = work->burst, i = 0; i < 4; i++, burst++) {
        switch (burst->mode) {
            case 0:
                break;
            case 1:
                burst->mode++;
            case 2:
                burst->inRadius += 20.0;
                burst->outRadius += 30.0;
                if ((burst->alpha -= 0.05) > 0.0f) {
                    break;
                }
                burst->mode = 0;
                break;
        }
    }
}

void fn_1_157C4(HU3D_MODEL *model, Mtx *mtx)
{
    M699_DRAWWORK *work = lbl_1_bss_A58->data;
    M699_BURST *burst = work->burst;
    s32 i;
    float step = 15.0f;
    float inRadius;
    float outRadius;
    float angle;
    float nextAngle;
    Mtx drawMtx;
    u32 inColor;
    u32 outColor;

    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 4; i++, burst++) {
        if (burst->mode != 0) {
            inRadius = burst->inRadius;
            outRadius = burst->outRadius;
            inColor = burst->color;
            ((GXColor *)&inColor)->a = 63.0 * burst->alpha;
            outColor = burst->color;
            ((GXColor *)&outColor)->a = 255.0 * burst->alpha;
            PSMTXIdentity(drawMtx);
            PSMTXTrans(drawMtx, burst->pos.x, burst->pos.y, burst->pos.z);
            PSMTXConcat(*mtx, drawMtx, drawMtx);
            GXLoadPosMtxImm(drawMtx, GX_PNMTX0);
            for (angle = 0.0f; angle < 360.0; angle += step) {
                nextAngle = angle + step;
                if (nextAngle >= 360.0) {
                    nextAngle = 0.0f;
                }
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(inRadius * sin(M_PI * angle / 180.0), 0.0f, inRadius * cos(M_PI * angle / 180.0));
                GXColor1u32(inColor);
                GXPosition3f32(inRadius * sin(M_PI * nextAngle / 180.0), 0.0f, inRadius * cos(M_PI * nextAngle / 180.0));
                GXColor1u32(inColor);
                GXPosition3f32(outRadius * sin(M_PI * nextAngle / 180.0), 0.0f, outRadius * cos(M_PI * nextAngle / 180.0));
                GXColor1u32(outColor);
                GXPosition3f32(outRadius * sin(M_PI * angle / 180.0), 0.0f, outRadius * cos(M_PI * angle / 180.0));
                GXColor1u32(outColor);
            }
        }
    }
}

void fn_1_15D08(M699_NETPOINT *point, HuVecF *pos, s32 fixF)
{
    point->fixF = fixF;
    point->pos = *pos;
    point->oldPos = *pos;
    point->vel.x = 0.0f;
    point->vel.y = 0.0f;
    point->vel.z = 0.0f;
}

void fn_1_15D70(M699_NETPOINT *point)
{
    if (!point->fixF) {
        PSVECAdd(&point->pos, &point->vel, &point->pos);
        point->pos.y -= 0.27240694444444447;
    }
}

void fn_1_15DD0(M699_NETPOINT *point, HuVecF *pos, float radius, HuVecF *push)
{
    HuVecF dir;
    float len;

    if (!point->fixF) {
        PSVECSubtract(&point->pos, pos, &dir);
        len = PSVECMag(&dir);
        if (len >= radius) {
            return;
        }
        len = (radius - len) / len;
        if (isnan(len) || isinf(len)) {
            return;
        }
        PSVECScale(&dir, &dir, len);
        PSVECAdd(&point->pos, &dir, &point->pos);
        PSVECAdd(push, &dir, push);
    }
}

void fn_1_15F94(M699_NETPOINT *point)
{
    if (!point->fixF) {
        PSVECSubtract(&point->pos, &point->oldPos, &point->vel);
        PSVECScale(&point->vel, &point->vel, 0.9f);
        point->oldPos = point->pos;
    }
}

void fn_1_16008(M699_NETLINK *link, M699_NETPOINT *start, M699_NETPOINT *end)
{
    HuVecF dir;

    PSVECSubtract(&start->pos, &end->pos, &dir);
    link->start = start;
    link->end = end;
    link->len = PSVECMag(&dir);
}

void fn_1_1606C(M699_NETLINK *link)
{
    M699_NETPOINT *start = link->start;
    M699_NETPOINT *end = link->end;
    HuVecF dir;
    float len;

    PSVECSubtract(&end->pos, &start->pos, &dir);
    len = PSVECMag(&dir);
    if (len <= link->len) {
        return;
    }
    len = (len - link->len) / len;
    PSVECScale(&dir, &dir, len);
    if (start->fixF) {
        PSVECSubtract(&end->pos, &dir, &end->pos);
    } else if (end->fixF) {
        PSVECAdd(&start->pos, &dir, &start->pos);
    } else {
        PSVECScale(&dir, &dir, 0.5f);
        PSVECAdd(&start->pos, &dir, &start->pos);
        PSVECSubtract(&end->pos, &dir, &end->pos);
    }
}

void fn_1_1617C(M699_NETLINK *link)
{
    HuVecF *start = &link->start->pos;
    HuVecF *end = &link->end->pos;
    HuVecF cameraPos;
    HuVecF cameraTarget;
    HuVecF dir;
    HuVecF view;
    HuVecF startOfs;
    HuVecF endOfs;
    float len;

    Hu3DCameraPosGet(1, &cameraPos, &cameraTarget, &cameraTarget);
    PSVECSubtract(end, start, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECSubtract(start, &cameraPos, &view);
    PSVECNormalize(&view, &view);
    PSVECCrossProduct(&dir, &view, &startOfs);
    len = PSVECMag(&startOfs);
    if (len <= 0.0f) {
        return;
    }
    PSVECScale(&startOfs, &startOfs, 1.5f / len);
    PSVECSubtract(end, &cameraPos, &view);
    PSVECNormalize(&view, &view);
    PSVECCrossProduct(&dir, &view, &endOfs);
    if (len <= 0.0f) {
        return;
    }
    PSVECScale(&endOfs, &endOfs, 1.5f / len);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 6);
    GXPosition3f32(start->x - startOfs.x, start->y - startOfs.y, start->z - startOfs.z);
    GXColor1u16(0xA514);
    GXPosition3f32(end->x - endOfs.x, end->y - endOfs.y, end->z - endOfs.z);
    GXColor1u16(0xA514);
    GXPosition3f32(start->x, start->y, start->z);
    GXColor1u16(0xDEFB);
    GXPosition3f32(end->x, end->y, end->z);
    GXColor1u16(0xDEFB);
    GXPosition3f32(start->x + startOfs.x, start->y + startOfs.y, start->z + startOfs.z);
    GXColor1u16(0xA514);
    GXPosition3f32(end->x + endOfs.x, end->y + endOfs.y, end->z + endOfs.z);
    GXColor1u16(0xA514);
}

void fn_1_16570(M699_NET *net, s32 no)
{
    Mtx *mtx = fn_1_14790(no);
    M699_NETPOINT *point;
    s32 i;
    float angle;
    HuVecF pos;

    for (i = 0; i < 12; i++) {
        point = &net->point[0][i];
        angle = 2.0 * M_PI * i / 12.0;
        pos.x = 42.0 * sin(angle);
        pos.y = 0.0f;
        pos.z = 42.0 * cos(angle);
        PSMTXMultVec(*mtx, &pos, &pos);
        fn_1_15D08(point, &pos, TRUE);
    }
}

void fn_1_166F8(M699_NET *net, s32 no)
{
    Mtx *mtx = fn_1_14790(no);
    float radius = 33.6f;
    M699_NETPOINT *point;
    M699_NETPOINT *start;
    M699_NETPOINT *end;
    M699_NETPOINT *endNext;
    M699_NETLINK *link_end;
    M699_NETPOINT *edge;
    M699_NETPOINT *edgeNext;
    M699_NETLINK *link;
    s32 i;
    s32 j;
    s32 row;
    s32 col;
    float y;
    float angle;
    HuVecF pos;

    fn_1_16570(net, no);
    for (i = 1; i < 9; i++) {
        y = -(70.0f * i) / 8.0f;
        for (j = 0; j < 12; j++) {
            point = &net->point[i][j];
            angle = 2.0 * M_PI * (j - 0.5 * i) / 12.0;
            pos.x = radius * sin(angle);
            pos.y = y - 20.0;
            pos.z = radius * cos(angle);
            PSMTXMultVec(*mtx, &pos, &pos);
            fn_1_15D08(point, &pos, FALSE);
        }
        radius *= 0.98;
    }
    link = net->link;
    link_end = link + (8 * 2 + 1) * 12;
    for (row = 0; row < 8; row++) {
        for (col = 0; col < 12; col++) {
            start = &net->point[row][col];
            end = &net->point[row + 1][col];
            endNext = &net->point[row + 1][(col + 1) % 12];
            fn_1_16008(link++, start, end);
            fn_1_16008(link++, start, endNext);
        }
    }
    for (col = 0; col < 12; col++) {
        edge = &net->point[8][col];
        edgeNext = &net->point[8][(col + 1) % 12];
        fn_1_16008(link++, edge, edgeNext);
    }
    EFFECT_ASSERT(link == link_end, 662);
    lbl_1_bss_A40[0].x = 0.0f;
    lbl_1_bss_A40[0].y = 0.0f;
    lbl_1_bss_A40[0].z = 0.0f;
    lbl_1_bss_A40[1].x = 0.0f;
    lbl_1_bss_A40[1].y = 0.0f;
    lbl_1_bss_A40[1].z = 0.0f;
}

void fn_1_16CC4(void)
{
}

void fn_1_16CC8(void)
{
}

void fn_1_16CCC(OMOBJ *obj)
{
    s16 modelId = Hu3DHookFuncCreate(fn_1_17308);
    HU3D_MODEL *model = &Hu3DData[modelId];
    M699_NET *net = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_NET), HU_MEMNUM_OVL);

    Hu3DModelLayerSet((s32)modelId, 3);
    obj->work[1] = modelId;
    model->hookData = net;
    fn_1_166F8(net, modelId);
    obj->objFunc = fn_1_16D78;
}

void fn_1_16D78(OMOBJ *obj)
{
    s16 modelId = obj->work[1];
    s16 no = modelId & 1;
    HU3D_MODEL *model = &Hu3DData[modelId];
    M699_NET *net = model->hookData;
    HuVecF *push = &lbl_1_bss_A40[no];
    M699_NETPOINT *point;
    M699_NETPOINT *pointTop;
    M699_NETPOINT *pointEnd;
    M699_NETLINK *link;
    M699_NETLINK *linkEnd;
    HuVecF ballPos;

    fn_1_14ACC(&ballPos, NULL);
    fn_1_16570(net, no);
    pointTop = net->point[0];
    pointEnd = pointTop + 9 * 12;
    link = net->link;
    linkEnd = link + (8 * 2 + 1) * 12;
    for (point = pointTop; point != pointEnd; point++) {
        fn_1_15D70(point);
    }
    push->x = 0.0f;
    push->y = 0.0f;
    push->z = 0.0f;
    for (point = pointTop; point != pointEnd; point++) {
        fn_1_15DD0(point, &ballPos, 36.0f, push);
    }
    push->x *= -0.1;
    push->y *= -0.02;
    push->z *= -0.1;
    for (; link != linkEnd; link++) {
        fn_1_1606C(link);
    }
    for (point = pointTop; point != pointEnd; point++) {
        fn_1_15F94(point);
    }
}

void fn_1_17308(HU3D_MODEL *model, Mtx *mtx)
{
    static const GXVtxDescList vtxDesc[] = {
        { GX_VA_POS, GX_DIRECT },
        { GX_VA_CLR0, GX_DIRECT },
        { GX_VA_NULL, GX_NONE },
    };
    static const GXVtxAttrFmtList vtxFmt[] = {
        { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
        { GX_VA_CLR0, GX_CLR_RGB, GX_RGB565, 0 },
        { GX_VA_NULL, 0, 0, 0 },
    };
    M699_NET *net;
    M699_NETLINK *link;
    M699_NETLINK *linkEnd;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)vtxFmt);
    net = model->hookData;
    link = net->link;
    linkEnd = link + 8 * 2 * 12;
    for (; link != linkEnd; link++) {
        fn_1_1617C(link);
    }
}

void fn_1_174AC(OMOBJ *obj)
{
    s16 modelId = Hu3DHookFuncCreate(fn_1_17658);
    HU3D_MODEL *model;
    M699_BLUR *blur;

    obj->mdlId[3] = modelId;
    Hu3DModelLayerSet(modelId, 7);
    model = &Hu3DData[modelId];
    blur = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_BLUR), HU_MEMNUM_OVL);
    model->hookData = blur;
    memset(blur, 0, sizeof(M699_BLUR));
    blur->copyF = blur->dispF = FALSE;
    blur->alpha = blur->targetAlpha = 0.0f;
    blur->scale = blur->targetScale = 1.0f;
    blur->tex = HuMemDirectMallocNum(HEAP_HEAP, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
}

void fn_1_175B0(OMOBJ *obj)
{
    s16 modelId = obj->mdlId[3];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M699_BLUR *blur = model->hookData;

    blur->alpha += 0.3 * (blur->targetAlpha - blur->alpha);
    blur->scale += 0.1 * (blur->targetScale - blur->scale);
    blur->dispF = TRUE;
}

void fn_1_17658(HU3D_MODEL *model, Mtx *mtx)
{
    M699_BLUR *blur = model->hookData;
    u32 color;
    Mtx proj;
    Mtx texMtx;
    Mtx ofsMtx;
    GXTexObj texObj;

    if (blur->alpha <= 0.01 && blur->targetAlpha <= 0.01) {
        blur->copyF = FALSE;
        blur->alpha = blur->targetAlpha = 0.0f;
        return;
    }
    if (blur->copyF) {
        color = 0xFFFFFF00 + (u32)(255.0f * blur->alpha);
        GXInitTexObj(&texObj, blur->tex, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXLoadTexObj(&texObj, GX_TEXMAP0);
        PSMTXTrans(texMtx, 0.5f, 0.5f, 0.0f);
        PSMTXScaleApply(texMtx, texMtx, blur->scale, blur->scale, 1.0f);
        PSMTXTrans(ofsMtx, -0.5f, -0.5f, 0.0f);
        PSMTXConcat(texMtx, ofsMtx, texMtx);
        GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 100.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(texMtx);
        GXLoadPosMtxImm(texMtx, GX_PNMTX0);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_U16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition2u16(0, 0);
        GXColor1u32(color);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition2u16(640, 0);
        GXColor1u32(color);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition2u16(640, 480);
        GXColor1u32(color);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition2u16(0, 480);
        GXColor1u32(color);
        GXTexCoord2f32(0.0f, 1.0f);
    }
    if (blur->dispF) {
        Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_RGB565, GX_FALSE, blur->tex);
        blur->copyF = TRUE;
        blur->dispF = FALSE;
    }
}

void fn_1_17AE0(OMOBJ *obj)
{
    s16 modelId = Hu3DHookFuncCreate(fn_1_17B8C);

    obj->mdlId[4] = modelId;
    Hu3DModelLayerSet(modelId, 6);
}

void fn_1_17B34(OMOBJ *obj)
{
    M699_DRAWWORK *work = obj->data;
    M699_PATH *path = &work->path;

    switch (path->mode) {
        case 0:
            break;
        case 1:
            if (--path->time <= 0) {
                path->mode = 0;
            }
            break;
    }
}

void fn_1_17B8C(HU3D_MODEL *model, Mtx *mtx)
{
    M699_DRAWWORK *work = lbl_1_bss_A58->data;
    M699_PATH *path = &work->path;
    float size;
    u32 color;
    Mtx drawMtx;
    HuVecF pos;
    HuVecF vel;

    if (path->mode == 0) {
        return;
    }
    size = 10.0f;
    color = 0x4040C0C0;
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetLineWidth(12, GX_TO_ZERO);
    pos = path->pos;
    vel = path->vel;
    while (pos.y > 0.0) {
        PSMTXIdentity(drawMtx);
        PSMTXTrans(drawMtx, pos.x, pos.y, pos.z);
        PSMTXConcat(*mtx, drawMtx, drawMtx);
        GXLoadPosMtxImm(drawMtx, GX_PNMTX0);
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
        GXPosition3f32(-size, -size, 0.0f);
        GXColor1u32(color);
        GXPosition3f32(size, -size, 0.0f);
        GXColor1u32(color);
        GXPosition3f32(size, size, 0.0f);
        GXColor1u32(color);
        GXPosition3f32(-size, size, 0.0f);
        GXColor1u32(color);
        GXPosition3f32(-size, -size, 0.0f);
        GXColor1u32(color);
        vel.y -= 1.0896277777777779;
        PSVECAdd(&pos, &vel, &pos);
    }
}

void fn_1_17EB0(HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj = lbl_1_bss_A58;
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

void fn_1_17F74(HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj = lbl_1_bss_A58;
    s16 modelId = obj->mdlId[1];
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

void fn_1_18038(HuVecF *pos)
{
    M699_DRAWWORK *work = lbl_1_bss_A58->data;
    M699_BURST *burst;
    s32 i;
    HuVecF start;
    HuVecF vel;

    for (burst = work->burst, i = 0; i < 4; i++, burst++) {
        if (burst->mode == 0) {
            burst->mode++;
            burst->pos = *pos;
            burst->color = 0xFFFFFFFF;
            burst->inRadius = 10.0f;
            burst->outRadius = 50.0f;
            burst->alpha = 1.0f;
            break;
        }
    }
    for (i = 0; i < 128; i++) {
        start.x = pos->x + 400.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        start.y = 100.0 + (pos->y + 200.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        start.z = pos->z + 400.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        PSVECSubtract(pos, &start, &vel);
        PSVECScale(&vel, &vel, 0.03f);
        fn_1_17F74(&start, &vel);
    }
}

void fn_1_18300(s32 no)
{
    OMOBJ *obj = omAddObjEx(lbl_1_bss_A5C, 16, 0, 0, -1, fn_1_16CCC);

    lbl_1_bss_A38[no & 1] = obj;
    obj->work[0] = no;
}

BOOL fn_1_18378(HuVecF *pos, HuVecF *oldPos, HuVecF *center)
{
    float y = center->y;
    double y0;
    double y1;
    double t;
    double dx;
    double dz;

    if (oldPos->y >= y && pos->y <= y) {
        y0 = oldPos->y;
        y1 = pos->y;
        t = y0 / (y0 - y1);
        dx = t * pos->x + (1.0 - t) * oldPos->x - center->x;
        dz = t * pos->z + (1.0 - t) * oldPos->z - center->z;
        if (sqrt(dx * dx + dz * dz) < 37.0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL fn_1_18640(HuVecF *pos, HuVecF *push, s32 no)
{
    HuVecF center = *fn_1_14778(no);
    HuVecF ring;
    HuVecF dir;
    float len;

    PSVECSubtract(pos, &center, &ring);
    ring.y = 0.0f;
    PSVECScale(&ring, &ring, 42.0 / PSVECMag(&ring));
    PSVECAdd(&center, &ring, &ring);
    PSVECSubtract(pos, &ring, &dir);
    len = PSVECMag(&dir);
    if (len > 0.0f && len < 30.0) {
        PSVECScale(&dir, push, (35.0 - len) / len);
        if (fn_1_VecBadCheck(push)) {
            push->x = 0.0f;
            push->y = 0.0f;
            push->z = 0.0f;
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

void fn_1_18B0C(HuVecF *velocity)
{
    HuVecF ballPos;
    HuVecF push;
    s32 i;

    EFFECT_ASSERT(velocity != NULL, 1245);
    velocity->x = 0.0f;
    velocity->y = 0.0f;
    velocity->z = 0.0f;
    fn_1_14ACC(&ballPos, NULL);
    for (i = 0; i < 2; i++) {
        PSVECAdd(velocity, &lbl_1_bss_A40[i], velocity);
        if (fn_1_18640(&ballPos, &push, i)) {
            PSVECAdd(velocity, &push, velocity);
            break;
        }
    }
}

HuVecF *fn_1_19080(HuVecF *pos)
{
    return &lbl_1_bss_A40[(pos->x < 0.0) ? 0 : 1];
}

void fn_1_190C8(float alpha, float scale)
{
    OMOBJ *obj = lbl_1_bss_A58;
    s16 modelId = obj->mdlId[3];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M699_BLUR *blur = model->hookData;

    blur->targetAlpha = alpha;
    blur->targetScale = scale;
}

void fn_1_1912C(s32 time, HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj = lbl_1_bss_A58;
    M699_DRAWWORK *work = obj->data;
    M699_PATH *path = &work->path;

    if (path->mode == 0) {
        path->mode++;
    }
    path->time = time;
    path->pos = *pos;
    path->vel = *vel;
}
