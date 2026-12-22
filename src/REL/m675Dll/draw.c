#define _MATH_H
#include "REL/m675Dll/m675.h"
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

/* CodeWarrior emits .bss in reverse definition order. */
OMOBJMAN *lbl_1_bss_53C;
OMOBJ *lbl_1_bss_538;

GXColor lbl_1_data_858[2] = {
    { 0xC0, 0xC0, 0xC0, 0x60 },
    { 0x90, 0x90, 0xD0, 0x60 },
};

void fn_1_D638(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M675_DRAWWORK *work;

    lbl_1_bss_53C = objman;
    obj = omAddObjEx(lbl_1_bss_53C, 16, 3, 0, -1, fn_1_D6F4);
    lbl_1_bss_538 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_DRAWWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M675_DRAWWORK));
    fn_1_D708(obj);
    fn_1_D9A4(obj);
    fn_1_DCD8(obj);
}

void fn_1_D6F0(void)
{
}

void fn_1_D6F4(OMOBJ *obj)
{
    obj->objFunc = fn_1_D704;
}

void fn_1_D704(OMOBJ *obj)
{
}

void fn_1_D708(OMOBJ *obj)
{
    M675_DRAWWORK *work = obj->data;
    HU3D_PARTICLE_DATA *data;
    s16 modelId;
    HU3D_PARTICLE *particle;
    s32 i;
    ANIMDATA *anim;

    work->color = lbl_1_data_858[0];
    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_A38(17), HU_MEMNUM_OVL, HEAP_MODEL));
    modelId = Hu3DParticleCreate(anim, 128);
    obj->mdlId[0] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_D840);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_D840(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    OMOBJ *obj = lbl_1_bss_538;
    M675_DRAWWORK *work = obj->data;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->scale += 3.0f;
            data->color.a -= 2;
            if (data->color.a < 5) {
                data->time = -1;
                data->scale = 0.0f;
            } else {
                data->pos.x += data->accel.x;
                data->pos.y += data->accel.y;
                data->pos.z += data->accel.z;
                data->accel.x *= 0.9;
                data->accel.y -= 0.2;
                data->accel.z *= 0.9;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_D9A4(OMOBJ *obj)
{
    ANIMDATA *anim;
    s16 modelId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_A38(18), HU_MEMNUM_OVL, HEAP_MODEL));
    modelId = Hu3DParticleCreate(anim, 64);
    obj->mdlId[1] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleColSet(modelId, 218, 203, 158);
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_DAC4);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_DAC4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->scale = 10.0 + 10.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
                data->zRot = 0.0f;
                data->color.a = 180;
            case 1:
                data->scale += 4.0;
                data->zRot += 0.008726646192371845;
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

void fn_1_DCD8(OMOBJ *obj)
{
    s16 modelId;
    HU3D_MODEL *model;
    M675_SHADOWWORK *work;
    s32 i;
    float angle;

    modelId = Hu3DHookFuncCreate(fn_1_DE14);
    obj->mdlId[2] = modelId;
    Hu3DModelLayerSet(modelId, 4);
    model = &Hu3DData[modelId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_SHADOWWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M675_SHADOWWORK));
    for (i = 0, angle = 0.0f; i < 10; i++, angle += 36.0f) {
        work->sinTbl[i] = sin(M_PI * angle / 180.0);
        work->cosTbl[i] = cos(M_PI * angle / 180.0);
    }
}

void fn_1_DE14(HU3D_MODEL *model, Mtx *mtx)
{
    M675_SHADOWWORK *work = model->hookData;
    float *sinTbl = work->sinTbl;
    float *cosTbl = work->cosTbl;
    s32 i;
    M675_SHADOW *shadow;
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
    for (i = 0; i < 5; i++) {
        shadow = work->shadow[i];
        if (shadow != NULL && shadow->dispF) {
            radius = shadow->radius;
            PSMTXTrans(mtxTrans, shadow->pos->x, 3.0 + shadow->pos->y, shadow->pos->z);
            PSMTXConcat(*mtx, mtxTrans, mtxTrans);
            GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 12);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0x80);
            for (j = 0; j < 10; j++) {
                z = radius * cosTbl[j];
                x = radius * sinTbl[j];
                GXPosition3f32(x, 0.0f, z);
                GXColor1u32(0x18);
            }
            endZ = cosTbl[0] * radius;
            endX = sinTbl[0] * radius;
            GXPosition3f32(endX, 0.0f, endZ);
            GXColor1u32(0x30);
            GXEnd();
        }
    }
}

void fn_1_E0F0(HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_538;
    M675_DRAWWORK *work = obj->data;
    s16 modelId = obj->mdlId[0];
    HU3D_PARTICLE *particle = Hu3DData[modelId].hookData;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    float x;
    float z;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            x = 50.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            z = 50.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            data->pos.x = pos->x + x;
            data->pos.y = pos->y + 20.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->pos.z = pos->z + z;
            data->accel.x = 0.05 * x;
            data->accel.y = 3.0 + 0.2 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->accel.z = 0.05 * z;
            data->scale = 20.0 + 10.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->zRot = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->color = work->color;
            break;
        }
    }
}

void fn_1_E434(HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj = lbl_1_bss_538;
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

void fn_1_E4F8(HuVecF *pos, float radius, s32 num)
{
    s32 i;
    float x;
    float z;
    float angle;
    HuVecF effPos;
    HuVecF effVel;

    for (i = 0; i < num; i++) {
        angle = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        x = sin(M_PI * angle / 180.0);
        z = cos(M_PI * angle / 180.0);
        effPos.x = pos->x + x * radius + 10.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effPos.y = 3.0 + (pos->y + 3.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        effPos.z = pos->z + z * radius + 10.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effVel.x = 2.0 * x + (1.0 / 32768.0) * (float)((u16)frand() - 0x8000);
        effVel.y = 0.3 + 0.3 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        effVel.z = 2.0 * z + (1.0 / 32768.0) * (float)((u16)frand() - 0x8000);
        fn_1_E434(&effPos, &effVel);
    }
}

void fn_1_E918(M675_SHADOW *shadow)
{
    OMOBJ *obj = lbl_1_bss_538;
    s16 modelId = obj->mdlId[2];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M675_SHADOWWORK *work = model->hookData;
    M675_SHADOW **list;
    s32 i;

    for (list = work->shadow, i = 0; i < 5; i++, list++) {
        if (*list == NULL) {
            *list = shadow;
            break;
        }
    }
}
