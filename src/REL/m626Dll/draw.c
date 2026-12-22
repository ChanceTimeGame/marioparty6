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

#include "datadir_enum.h"

/* CodeWarrior emits .bss in reverse definition order. */
OMOBJMAN *lbl_1_bss_6CC;
OMOBJ *lbl_1_bss_6C8;

GXColor lbl_1_data_8C0[2] = {
    { 0xFF, 0xFF, 0xFF, 0x80 },
    { 0x90, 0x90, 0xD0, 0x80 },
};

void fn_1_BA34(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M626_DRAWWORK *work;

    lbl_1_bss_6CC = objman;
    obj = omAddObjEx(lbl_1_bss_6CC, 16, 6, 0, -1, fn_1_BAE0);
    lbl_1_bss_6C8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M626_DRAWWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M626_DRAWWORK));
    fn_1_CB70(obj);
}

void fn_1_BADC(void)
{
}

void fn_1_BAE0(OMOBJ *obj)
{
    fn_1_BB74(obj);
    fn_1_BE74(obj);
    fn_1_C0FC(obj);
    fn_1_C5D0(obj);
    fn_1_CF84(obj);
    obj->objFunc = fn_1_BB3C;
}

void fn_1_BB3C(OMOBJ *obj)
{
    fn_1_C70C(obj);
    fn_1_D1D8(obj);
}

void fn_1_BB74(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_830(6), HU_MEMNUM_OVL, HEAP_MODEL));
    s16 modelId = Hu3DParticleCreate(anim, 256);
    HU3D_PARTICLE *particle;
    s32 i;

    obj->mdlId[0] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_BC80);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_BC80(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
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
                data->color.b = 0xE0;
                data->color.a = 0x30;
                data->scale = 50.0f;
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

void fn_1_BE74(OMOBJ *obj)
{
    HU3D_PARTICLE_DATA *data;
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_830(6), HU_MEMNUM_OVL, HEAP_MODEL));
    s16 modelId = Hu3DParticleCreate(anim, 320);
    HU3D_PARTICLE *particle;
    s32 i;

    obj->mdlId[1] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_BF80);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_BF80(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->color.r = 0xFF;
                data->color.g = 0xFF;
                data->color.b = 0xFF;
                data->color.a = 0x60;
                data->scale = 60.0 + 30.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            case 1:
                PSVECAdd(&data->pos, &data->accel, &data->pos);
                PSVECScale(&data->accel, &data->accel, 0.99f);
                alpha = data->color.a;
                alpha -= 6;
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

void fn_1_C0FC(OMOBJ *obj)
{
    M626_DRAWWORK *work = obj->data;
    HU3D_PARTICLE_DATA *data;
    s16 modelId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;

    if (GWMgTimeGet() != 1) {
        work->color = lbl_1_data_8C0[0];
    } else {
        work->color = lbl_1_data_8C0[1];
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_830(7), HU_MEMNUM_OVL, HEAP_MODEL));
    modelId = Hu3DParticleCreate(anim, 128);
    obj->mdlId[2] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_C278);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_C278(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    OMOBJ *obj = lbl_1_bss_6C8;
    M626_DRAWWORK *work = obj->data;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->accel.x = 0.6 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
                data->accel.y = 2.0 + 0.2 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
                data->accel.z = 0.6 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
                data->scale = 10.0 + 10.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
                data->zRot = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
                data->color = work->color;
            case 1:
                data->scale += 4.0f;
                data->color.a -= 4;
                if (data->color.a > 240) {
                    data->time = -1;
                    data->scale = 0.0f;
                } else {
                    data->pos.x += data->accel.x;
                    data->pos.y += data->accel.y;
                    data->pos.z += data->accel.z;
                    data->accel.x *= 0.9;
                    data->accel.y -= 0.05;
                    data->accel.z *= 0.9;
                }
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_C5D0(OMOBJ *obj)
{
    s16 modelId;
    HU3D_MODEL *model;
    M626_MARKWORK *work;
    s32 i;
    float angle;

    modelId = Hu3DHookFuncCreate(fn_1_C8B0);
    obj->mdlId[3] = modelId;
    Hu3DModelLayerSet(modelId, 3);
    model = &Hu3DData[modelId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M626_MARKWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M626_MARKWORK));
    for (i = 0, angle = 0.0f; i < 10; i++, angle += 36.0f) {
        work->sinTbl[i] = sin(M_PI * angle / 180.0);
        work->cosTbl[i] = cos(M_PI * angle / 180.0);
    }
}

void fn_1_C70C(OMOBJ *obj)
{
    s16 modelId = obj->mdlId[3];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M626_MARKWORK *work = model->hookData;
    M626_MARK *mark;
    s32 i;
    s32 num;
    GXColor *color;

    for (mark = work->mark, num = 0, i = 0; i < 640; i++, mark++) {
        switch (mark->mode) {
            case 0:
                break;
            case 1:
                mark->mode++;
                mark->color = 0xFF00;
                mark->alpha = 0.0f;
            case 2:
                mark->alpha += 0.2;
                color = (GXColor *)&mark->color;
                color->a = 16.0f * mark->alpha;
                if (mark->alpha < 1.0) {
                    break;
                }
                mark->mode++;
                break;
            case 3:
                mark->alpha -= 1.0 / 480.0;
                color = (GXColor *)&mark->color;
                color->a = 16.0f * mark->alpha;
                if (mark->alpha > 0.0) {
                    break;
                }
                mark->mode = 0;
                break;
        }
        if (mark->mode != 0) {
            num++;
        }
    }
}

void fn_1_C8B0(HU3D_MODEL *model, Mtx *mtx)
{
    M626_MARKWORK *work = model->hookData;
    M626_MARK *mark = work->mark;
    float *sinTbl = work->sinTbl;
    float *cosTbl = work->cosTbl;
    s32 i;
    float radius;
    u32 color;
    Mtx mtxTrans;
    s32 j;
    float x;
    float z;
    float endX;
    float endZ;

    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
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
    for (i = 0; i < 640; i++, mark++) {
        if (mark->mode >= 2) {
            radius = mark->radius;
            color = mark->color;
            PSMTXTrans(mtxTrans, mark->pos.x, mark->pos.y, mark->pos.z);
            PSMTXConcat(*mtx, mtxTrans, mtxTrans);
            GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 12);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(color);
            for (j = 0; j < 10; j++) {
                z = radius * cosTbl[j];
                x = radius * sinTbl[j];
                GXPosition3f32(x, 0.0f, z);
                GXColor1u32(color);
            }
            endZ = cosTbl[0] * radius;
            endX = sinTbl[0] * radius;
            GXPosition3f32(endX, 0.0f, endZ);
            GXColor1u32(color);
            GXEnd();
        }
    }
}

void fn_1_CB70(OMOBJ *obj)
{
    s16 modelId;
    HU3D_MODEL *model;
    M626_SHADOWWORK *work;
    s32 i;
    float angle;

    modelId = Hu3DHookFuncCreate(fn_1_CCAC);
    obj->mdlId[4] = modelId;
    Hu3DModelLayerSet(modelId, 4);
    model = &Hu3DData[modelId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M626_SHADOWWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M626_SHADOWWORK));
    for (i = 0, angle = 0.0f; i < 10; i++, angle += 36.0f) {
        work->sinTbl[i] = sin(M_PI * angle / 180.0);
        work->cosTbl[i] = cos(M_PI * angle / 180.0);
    }
}

void fn_1_CCAC(HU3D_MODEL *model, Mtx *mtx)
{
    M626_SHADOWWORK *work = model->hookData;
    float *sinTbl = work->sinTbl;
    float *cosTbl = work->cosTbl;
    s32 i;
    M626_SHADOW *shadow;
    float radius;
    Mtx mtxTrans;
    s32 j;
    float x;
    float z;
    float endX;
    float endZ;

    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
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
    for (i = 0; i < 30; i++) {
        shadow = work->shadow[i];
        if (shadow != NULL && shadow->dispF) {
            radius = shadow->radius;
            PSMTXTrans(mtxTrans, shadow->pos->x, 3.0f, shadow->pos->z);
            PSMTXConcat(*mtx, mtxTrans, mtxTrans);
            GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 12);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0x8080);
            for (j = 0; j < 10; j++) {
                z = radius * cosTbl[j];
                x = radius * sinTbl[j];
                GXPosition3f32(x, 0.0f, z);
                GXColor1u32(0x8008);
            }
            endZ = cosTbl[0] * radius;
            endX = sinTbl[0] * radius;
            GXPosition3f32(endX, 0.0f, endZ);
            GXColor1u32(0x8008);
            GXEnd();
        }
    }
}

void fn_1_CF84(OMOBJ *obj)
{
    HU3D_MODEL *model;
    M626_STARWORK *work;
    M626_STAR *star;
    s32 i;
    s16 modelId;
    HuVecF *pos;
    HuVecF *vel;

    modelId = Hu3DHookFuncCreate(fn_1_D7AC);
    obj->mdlId[5] = modelId;
    Hu3DModelLayerSet(modelId, 7);
    model = &Hu3DData[modelId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M626_STARWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M626_STARWORK));
    for (star = work->star, i = 0; i < 256; i++, star++) {
        star->mode = 1;
        star->time = 10;
        pos = &star->pos;
        vel = &star->vel;
        pos->x = 1200.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        pos->y = 100.0 + 1000.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        pos->z = 1000.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        vel->x = 0.0f;
        vel->y = -(3.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        vel->z = 0.0f;
    }
}

void fn_1_D1D8(OMOBJ *obj)
{
    s16 modelId = obj->mdlId[5];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M626_STARWORK *work = model->hookData;
    M626_STAR *star = work->star;
    s32 i;
    s32 newNum = 0;
    s32 num = 0;
    HuVecF *pos;
    HuVecF *vel;
    float x;
    float z;
    float angle;
    float dist;

    work->rot += 3.0;
    for (i = 0; i < 512; i++, star++) {
        pos = &star->pos;
        vel = &star->vel;
        if (star->mode == 0) {
            if (newNum > 3) {
                continue;
            }
            star->mode = 1;
            star->time = 10;
            pos->x = 1200.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            pos->y = 1000.0f;
            pos->z = 1000.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            vel->x = 0.0f;
            vel->y = -(5.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) - 5.0;
            vel->z = 0.0f;
            newNum++;
        }
        if (pos->y < 0.0f || pos->y > 1010.0) {
            star->mode = 0;
            continue;
        }
        if (--star->time == 0) {
            star->time = 4;
            if (pos->y > 500.0) {
                vel->y *= 0.999f;
            } else {
                vel->y += 0.2 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000)) - 0.1;
            }
        }
        x = pos->x;
        z = pos->z;
        angle = 180.0 * (atan2(x, z) / M_PI);
        dist = sqrtf(x * x + z * z);
        angle += 85.0;
        dist *= 0.005;
        vel->x = dist * sin(M_PI * angle / 180.0);
        vel->z = dist * cos(M_PI * angle / 180.0);
        PSVECAdd(pos, vel, pos);
        if (pos->x > 1200.0) {
            pos->x = -pos->x;
        }
        if (pos->x < -1200.0) {
            pos->x = -pos->x;
        }
        if (pos->z > 1000.0) {
            pos->z = -pos->z;
        }
        if (pos->z < -1000.0) {
            pos->z = -pos->z;
        }
        num++;
    }
}

HuVecF lbl_1_data_8C8[5] = {
    { 0.0f, 10.0f, 0.0f },
    { 9.51057f, 3.09017f, 0.0f },
    { 5.87785f, -8.09017f, 0.0f },
    { -5.87785f, -8.09017f, 0.0f },
    { -9.51057f, 3.09017f, 0.0f },
};

void fn_1_D7AC(HU3D_MODEL *model, Mtx *mtx)
{
    M626_STARWORK *work = model->hookData;
    M626_STAR *star = work->star;
    u32 colorIn = 0xFFFFFFFF;
    HuVecF *pos;
    u32 colorOut = 0xFFFFFF00;
    HuVecF vtx[5];
    Mtx mtxRot;
    s32 i;
    float x;
    float y;
    float z;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    PSMTXRotRad(mtxRot, 'z', MTXDegToRad(work->rot));
    PSMTXMultVecArray(mtxRot, lbl_1_data_8C8, vtx, 5);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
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
    for (i = 0; i < 512; i++, star++) {
        if (star->mode != 0) {
            pos = &star->pos;
            x = pos->x;
            y = pos->y;
            z = pos->z;
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 7);
            GXPosition3f32(x, y, z);
            GXColor1u32(colorIn);
            GXPosition3f32(x + vtx[0].x, y + vtx[0].y, z + vtx[0].z);
            GXColor1u32(colorOut);
            GXPosition3f32(x + vtx[1].x, y + vtx[1].y, z + vtx[1].z);
            GXColor1u32(colorOut);
            GXPosition3f32(x + vtx[2].x, y + vtx[2].y, z + vtx[2].z);
            GXColor1u32(colorOut);
            GXPosition3f32(x + vtx[3].x, y + vtx[3].y, z + vtx[3].z);
            GXColor1u32(colorOut);
            GXPosition3f32(x + vtx[4].x, y + vtx[4].y, z + vtx[4].z);
            GXColor1u32(colorOut);
            GXPosition3f32(x + vtx[0].x, y + vtx[0].y, z + vtx[0].z);
            GXColor1u32(colorOut);
            GXEnd();
        }
    }
}

void fn_1_DBC0(HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj = lbl_1_bss_6C8;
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

void fn_1_DC84(HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj = lbl_1_bss_6C8;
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

void fn_1_DD48(s32 num, float radius, HuVecF *pos)
{
    s32 i;
    HuVecF effPos;
    HuVecF effVel;

    for (i = 0; i < num; i++) {
        effPos.x = pos->x + radius * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effPos.y = 10.0 + (pos->y + 20.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        effPos.z = pos->z + radius * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effVel.x = 3.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effVel.y = 2.0 + 3.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        effVel.z = 3.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        fn_1_DC84(&effPos, &effVel);
    }
}

void fn_1_E068(HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_6C8;
    s16 modelId = obj->mdlId[2];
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

void fn_1_E114(HuVecF *pos, float radius)
{
    OMOBJ *obj = lbl_1_bss_6C8;
    s16 modelId = obj->mdlId[3];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M626_MARKWORK *work = model->hookData;
    M626_MARK *mark;
    s32 i;

    for (mark = work->mark, i = 0; i < 640; i++, mark++) {
        if (mark->mode == 0) {
            mark->mode++;
            mark->pos.x = pos->x;
            mark->pos.y = 3.0 + pos->y;
            mark->pos.z = pos->z;
            mark->radius = radius;
            break;
        }
    }
}

void fn_1_E1D8(M626_SHADOW *shadow)
{
    OMOBJ *obj = lbl_1_bss_6C8;
    s16 modelId = obj->mdlId[4];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M626_SHADOWWORK *work = model->hookData;
    M626_SHADOW **list;
    s32 i;

    for (list = work->shadow, i = 0; i < 30; i++, list++) {
        if (*list == NULL) {
            *list = shadow;
            break;
        }
    }
}
