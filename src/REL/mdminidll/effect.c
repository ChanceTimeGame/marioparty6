/* @@HEAD@@ */
/* Retail's effect.c does not carry math.h's sqrtf statics in .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
float sqrtf(float x);
double atan2(double y, double x);
#include "REL/mdminidll.h"
/* Retail calls these unprototyped (extsh on s16 arguments) */
#define HuAudFXPanning HuAudFXPanning_proto
#define HuAudFXVolSet HuAudFXVolSet_proto
#define HuAudFXPlayPan HuAudFXPlayPan_proto
#define HuAudFXPlayVolPan HuAudFXPlayVolPan_proto
#include "game/audio.h"
#undef HuAudFXPanning
#undef HuAudFXVolSet
#undef HuAudFXPlayPan
#undef HuAudFXPlayVolPan
void HuAudFXPanning();
s32 HuAudFXVolSet();
int HuAudFXPlayPan();
int HuAudFXPlayVolPan();
#include "game/data.h"
#include "game/memory.h"
#include "humath.h"
#include "string.h"
#include "stdio.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

/* .bss is laid out in reverse definition order */
ANIMDATA *lbl_1_bss_938[9];
MDMINI_WAVE lbl_1_bss_8E8[2];
s16 lbl_1_bss_8E4;
s16 lbl_1_bss_8DC[4];
s16 lbl_1_bss_8DA;
s16 lbl_1_bss_8D2[4];
s16 lbl_1_bss_8CE[2];
s16 lbl_1_bss_8CA[2];
MDMINI_WORK88E lbl_1_bss_88E[6];
s16 lbl_1_bss_88C;
void *lbl_1_bss_888;
ANIMDATA *lbl_1_bss_884;
ANIMDATA *lbl_1_bss_880;
OMOBJ *lbl_1_bss_87C;
OMOBJMAN *lbl_1_bss_878;

s32 lbl_1_data_998[9] = {
    DATANUM(DATA_mdmini, 90), DATANUM(DATA_mdmini, 91), DATANUM(DATA_mdmini, 89),
    DATANUM(DATA_mdmini, 92), DATANUM(DATA_mdmini, 98), DATANUM(DATA_mdmini, 98),
    DATANUM(DATA_mdmini, 98), DATANUM(DATA_mdmini, 98), DATANUM(DATA_mdmini, 98),
};

/* @@PART1@@ */

float fn_1_1F3AC(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((90.0f / maxTime) * time);
}

float fn_1_1F494(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (time / maxTime) * (end - start);
}

float fn_1_1F4D8(float cur, float target, float speed)
{
    if (cur == target) {
        return target;
    }
    return (target + cur * (speed - 1.0f)) / speed;
}

void fn_1_1F508(s16 layerNo)
{
    if (lbl_1_bss_888) {
        GXSetTexCopySrc(0, 0, 640, 480);
        GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
        GXCopyTex(lbl_1_bss_888, GX_FALSE);
    }
}

void fn_1_1F574(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    MDMINI_WAVE *work = drawObj->model->hookData;
    HU3D_CAMERA *cameraP = Hu3DCamera;
    Mtx modelMtx;
    Mtx scaleMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx invCamera;
    GXTexObj texObj;

    GXInitTexObj(&texObj, lbl_1_bss_888, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    HuSprTexLoad(lbl_1_bss_880, 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(lbl_1_bss_884, 0, GX_TEXMAP3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(3);
    GXSetNumTevStages(3);
    MTXLightPerspective(lightMtx, cameraP->fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    MTXInverse(Hu3DCameraMtx, invCamera);
    MTXConcat(invCamera, drawObj->matrix, modelMtx);
    MTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    MTXConcat(texMtx, modelMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    MTXTrans(modelMtx, 0, work->scroll += work->scrollSpeed, 0);
    MTXScale(scaleMtx, 0.8f, 0.8f, 1);
    MTXConcat(scaleMtx, modelMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevColor(GX_TEVREG0, work->color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP3, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A0, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, work->indMtx, -1);
}


void fn_1_1F9F4(OMOBJ *obj)
{
    MDMINI_WAVE *work = &lbl_1_bss_8E8[0];
    work->indMtx[0][0] = work->indMtx[1][0] = 0.0f;
    work->indMtx[0][1] = work->indMtx[1][1] = 0.0f;
    work->indMtx[0][2] = work->indMtx[1][2] = (0.09f * work->time) / 90.0f;
    work->scrollSpeed = (-0.02f * work->time) / 90.0f;
    if ((work->time -= 1.0f) < 0.0f) {
        Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DLayerHookReset(1);
        obj->objFunc = NULL;
    }
}

void fn_1_1FAF4(s16 no, HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_87C;
    if (obj) {
        lbl_1_bss_8E8[no].scroll = 0.0f;
        lbl_1_bss_8E8[no].time = 90.0f;
        Hu3DModelPosSet(obj->mdlId[no], pos->x, pos->y, -840.0f);
        Hu3DModelAttrReset(obj->mdlId[no], HU3D_ATTR_DISPOFF);
        Hu3DLayerHookSet(1, fn_1_1F508);
        obj->objFunc = fn_1_1F9F4;
    }
}

void fn_1_1FBE8(OMOBJ *obj)
{
    HU3D_MODEL *modelP = NULL;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    lbl_1_bss_880 = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 88), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_884 = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 88), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_888 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 87), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->mdlId[0], 90.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 6.0f, 6.0f, 6.0f);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelMatHookSet(obj->mdlId[0], fn_1_1F574);
    memset(&lbl_1_bss_8E8[0], 0, sizeof(MDMINI_WAVE));
    modelP = &Hu3DData[obj->mdlId[0]];
    modelP->hookData = &lbl_1_bss_8E8[0];
    obj->objFunc = NULL;
}

void fn_1_1FDCC(OMOBJ *obj)
{
    HU3D_MODEL *modelP = NULL;
    Hu3DLayerHookReset(1);
    if (obj) {
        modelP = &Hu3DData[obj->mdlId[0]];
        modelP->hookData = &lbl_1_bss_8E8[0];
        Hu3DModelKill(obj->mdlId[0]);
        if (lbl_1_bss_888) {
            HuMemDirectFree(lbl_1_bss_888);
        }
        lbl_1_bss_888 = NULL;
    }
    obj = NULL;
}

void fn_1_1FE7C(void)
{
    lbl_1_bss_87C = omAddObjEx(lbl_1_bss_878, 4096, 1, 0, -1, fn_1_1FBE8);
}

void fn_1_1FECC(void)
{
    if (lbl_1_bss_87C) {
        fn_1_1FDCC(lbl_1_bss_87C);
    }
    lbl_1_bss_87C = NULL;
}

void fn_1_1FFA8(HuVecF *pos)
{
    fn_1_1FAF4(0, pos);
}

void fn_1_20068(s16 layerNo)
{
    GXTexObj texObj;
    Mtx44 proj;
    Mtx modelview;
    float alpha;
    s16 i;

    C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 10.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXInitTexObj(&texObj, lbl_1_bss_888, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    PSMTXIdentity(modelview);
    GXLoadPosMtxImm(modelview, GX_PNMTX0);
    alpha = fn_1_1F494(0.0f, 1.0f, lbl_1_bss_88C, 90.0f);
    lbl_1_bss_88C++;
    if (lbl_1_bss_88C > 90) {
        lbl_1_bss_88C = 90;
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(i * -1, i * -1, 0.0f);
        GXColor4u8(255.0f - 8.0f * alpha, 255.0f - 8.0f * alpha, 255.0f - 8.0f * alpha, 128.0f * alpha);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(i + 640, i * -1, 0.0f);
        GXColor4u8(255.0f - 8.0f * alpha, 255.0f - 8.0f * alpha, 255.0f - 8.0f * alpha, 128.0f * alpha);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(i + 640, i + 480, 0.0f);
        GXColor4u8(255.0f - 8.0f * alpha, 255.0f - 8.0f * alpha, 255.0f - 8.0f * alpha, 128.0f * alpha);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(i * -1, i + 480, 0.0f);
        GXColor4u8(255.0f - 8.0f * alpha, 255.0f - 8.0f * alpha, 255.0f - 8.0f * alpha, 128.0f * alpha);
        GXTexCoord2f32(0.0f, 1.0f);
    }
    GXEnd();
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(lbl_1_bss_888, GX_FALSE);
    Hu3DZClear();
}

void fn_1_20A24(void)
{
    Hu3DLayerHookSet(14, fn_1_20068);
}

void fn_1_20A50(void)
{
    Hu3DLayerHookReset(14);
}

void fn_1_20A74(s16 no, HuVecF *pos, GXColor color, float maxTime, float scale)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_8E4];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data = &particle->data[no];
    data->time = 1;
    data->pos.x = pos->x;
    data->pos.y = pos->y;
    data->pos.z = pos->z;
    data->scale = 0.0f;
    data->color.r = color.r;
    data->color.g = color.g;
    data->color.b = color.b;
    data->color.a = color.a;
    data->vel.x = 0.0f;
    data->vel.y = maxTime;
    data->accel.x = scale;
    data->accel.y = color.a;
    particle->dataCnt++;
    modelP->attr &= ~HU3D_ATTR_DISPOFF;
}

void fn_1_20B74(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    if (particle->dataCnt <= 0) {
        modelP->attr |= HU3D_ATTR_DISPOFF;
    } else {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            if (data->time == 1) {
                data->scale = fn_1_1F3AC(0.0f, data->accel.x, data->vel.x, data->vel.y);
                data->color.a = fn_1_1F3AC(data->accel.y, 0.0f, data->vel.x, data->vel.y);
                if ((data->vel.x += 1.0f) > data->vel.y) {
                    data->time = 0;
                    data->scale = 0.0f;
                    particle->dataCnt--;
                }
            }
        }
        DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    }
}

void fn_1_20E34(void)
{
    lbl_1_bss_8E4 = Hu3DParticleCreate(lbl_1_bss_938[0], 8);
    Hu3DModelPosSet(lbl_1_bss_8E4, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_8E4, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_8E4, 7);
    Hu3DModelAttrSet(lbl_1_bss_8E4, HU3D_ATTR_DISPOFF);
    Hu3DParticleScaleSet(lbl_1_bss_8E4, 1.0f);
    Hu3DParticleHookSet(lbl_1_bss_8E4, fn_1_20B74);
    Hu3DParticleBlendModeSet(lbl_1_bss_8E4, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_20F48(void)
{
    Hu3DModelKill(lbl_1_bss_8E4);
}

void fn_1_20F74(s16 no, float maxTime, HuVecF *pos, GXColor color)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_8DC[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data;
    Hu3DModelPosSetV(lbl_1_bss_8DC[no], pos);
    data = particle->data;
    data->time = 1;
    data->color.r = color.r;
    data->color.g = color.g;
    data->color.b = color.b;
    data->color.a = color.a;
    data->time = 0;
    data->parManId = maxTime;
    particle->dataCnt = 1;
    modelP->attr &= ~HU3D_ATTR_DISPOFF;
}

void fn_1_2105C(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *first;
    s16 i;
    HU3D_PARTICLE_DATA *data;
    if (particle->dataCnt <= 0) {
        modelP->attr |= HU3D_ATTR_DISPOFF;
    } else {
        if (particle->dataCnt == 1) {
            first = particle->data;
            for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
                data->attr |= HU3D_PARTICLE_ATTR_SCALEY;
                data->zRot = 0.017453292f * frandmod(360);
                data->vel.z = frandmod(25) + 50;
                data->vel.x = data->vel.z * -HuSin(57.29578f * data->zRot);
                data->vel.y = data->vel.z * HuCos(57.29578f * data->zRot);
                data->scale = 0.1f * data->vel.z;
                data->scaleY = 3.0f * data->vel.z;
                data->color.r = first->color.r;
                data->color.g = first->color.g;
                data->color.b = first->color.b;
                data->color.a = first->color.a;
                data->pos.x = data->vel.x;
                data->pos.y = data->vel.y;
                data->pos.z = 0.0f;
            }
            particle->dataCnt = 2;
        } else if (particle->dataCnt == 2) {
            first = particle->data;
            for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
                if (i % 2 == 0) {
                    data->zRot += i / 500.0f;
                } else {
                    data->zRot -= i / 500.0f;
                }
                data->vel.x = data->vel.z * -HuSin(57.29578f * data->zRot);
                data->vel.y = data->vel.z * HuCos(57.29578f * data->zRot);
                data->pos.x = data->vel.x;
                data->pos.y = data->vel.y;
                data->pos.z = 0.0f;
                data->color.a = fn_1_1F3AC(255.0f, 0.0f, first->time, first->parManId);
            }
            if ((first->time += 1.0f) > first->parManId) {
                particle->dataCnt = 0;
            }
        }
        DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    }
}

void fn_1_215A4(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_8DC[i] = Hu3DParticleCreate(lbl_1_bss_938[1], 16);
        Hu3DModelPosSet(lbl_1_bss_8DC[i], 200.0f * i, 200.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_8DC[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(lbl_1_bss_8DC[i], 7);
        Hu3DModelAttrSet(lbl_1_bss_8DC[i], HU3D_ATTR_DISPOFF);
        Hu3DParticleScaleSet(lbl_1_bss_8DC[i], 1.0f);
        Hu3DParticleHookSet(lbl_1_bss_8DC[i], fn_1_2105C);
        Hu3DParticleBlendModeSet(lbl_1_bss_8DC[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
}

void fn_1_21764(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        Hu3DModelKill(lbl_1_bss_8DC[i]);
    }
}

void fn_1_217BC(void)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_8DA];
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    HU3D_PARTICLE_DATA *data;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 0;
        data->scale = 0.0f;
    }
    particle->dataCnt = 1;
    modelP->attr &= ~HU3D_ATTR_DISPOFF;
}

void fn_1_2185C(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 color;
    s16 num = 0;
    float speed = 125.0f;
    if (particle->dataCnt == 1) {
        particle->emitCnt -= 2;
        if (particle->emitCnt < 0) {
            particle->emitCnt += 360.0f;
        }
        if (particle->count > 100) {
            speed -= particle->count - 100;
            if (speed < 1.0f) {
                speed = 1.0f;
            }
        }
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            if (data->time == 0) {
                if (num < 7) {
                    color = rand8() + 128;
                    color = color & 0xFF;
                    data->color.r = 255;
                    color = rand8() + 128;
                    color = color & 0xFF;
                    data->color.g = 255;
                    color = rand8() % 204;
                    color = color & 0xFF;
                    data->color.b = color;
                    if (i % 4 == 0) {
                        data->color.b = 255;
                    }
                    data->color.a = 255;
                    data->scale = 80.0f;
                    data->vel.x = 45.0f * (i % 8) + particle->emitCnt;
                    data->vel.z = 750.0f - (particle->count * 2);
                    if (data->vel.z < 1.0f) {
                        data->vel.z = 1.0f;
                    }
                    data->accel.x = 0.0f;
                    data->accel.y = frandmod(30) + 90;
                    data->pos.x = data->vel.z * -HuSin(data->vel.x);
                    data->pos.y = data->vel.z * HuCos(data->vel.x);
                    data->pos.z = 800.0f;
                    data->time = 1;
                    num++;
                }
            } else if (data->time == 1) {
                data->pos.x = data->vel.z * -HuSin(data->vel.x);
                data->pos.y = data->vel.z * HuCos(data->vel.x);
                data->pos.z = fn_1_1F494(800.0f, -2000.0f, data->accel.x, data->accel.y);
                data->zRot += 0.1f;
                data->scale = fn_1_1F494(150.0f, 50.0f, data->accel.x, data->accel.y);
                data->vel.x += 2.0f;
                data->vel.z = fn_1_1F494(500.0f, speed, data->accel.x, data->accel.y);
                if (data->accel.x > data->accel.y - 10.0f) {
                    data->color.a = fn_1_1F494(255.0f, 0.0f, data->accel.x - (data->accel.y - 10.0f), 10.0f);
                }
                if ((data->accel.x += 1.0f) > data->accel.y) {
                    data->time = 0;
                    data->scale = 0.0f;
                }
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_21FE8(void)
{
    lbl_1_bss_8DA = Hu3DParticleCreate(lbl_1_bss_938[2], 1000);
    Hu3DModelPosSet(lbl_1_bss_8DA, 0.0f, 275.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_8DA, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_8DA, 7);
    Hu3DModelAttrSet(lbl_1_bss_8DA, HU3D_ATTR_DISPOFF);
    Hu3DParticleScaleSet(lbl_1_bss_8DA, 1.0f);
    Hu3DParticleHookSet(lbl_1_bss_8DA, fn_1_2185C);
}

void fn_1_220E8(void)
{
    Hu3DModelKill(lbl_1_bss_8DA);
}

void fn_1_22114(s16 no, float maxTime, HuVecF *pos)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_8D2[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data;
    Hu3DModelPosSetV(lbl_1_bss_8D2[no], pos);
    data = particle->data;
    data->time = 0;
    data->parManId = maxTime;
    particle->dataCnt = 1;
    modelP->attr &= ~HU3D_ATTR_DISPOFF;
}

void fn_1_221E0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HuVecF dir;
    HuVecF vel;
    HU3D_PARTICLE_DATA *first;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 color;
    float speed;
    if (particle->dataCnt == 1) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            dir.x = frandmod(100) - 50;
            dir.y = frandmod(100) - 50;
            dir.z = frandmod(100) - 50;
            PSVECNormalize(&dir, &vel);
            speed = 200.0f;
            data->vel.x = vel.x * speed;
            data->vel.y = vel.y * speed;
            data->vel.z = vel.z * speed;
            color = rand8() + 128;
            color = color & 0xFF;
            data->color.r = color;
            color = rand8() + 128;
            color = color & 0xFF;
            data->color.g = color;
            color = rand8() % 128;
            color = color & 0xFF;
            data->color.b = color;
            data->color.a = 204;
            data->pos.x = data->accel.x = frandmod(4) - 2;
            data->pos.y = data->accel.y = frandmod(4) - 2;
            data->pos.z = data->accel.z = frandmod(4) - 2;
            data->scale = 0.0f;
        }
        particle->dataCnt = 2;
    } else if (particle->dataCnt == 2) {
        first = particle->data;
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->scale = fn_1_1F3AC(0.0f, 125.0f, first->time, 5.0f);
        }
        if ((first->time += 1.0f) > 15) {
            first->time = 0;
            particle->dataCnt = 3;
        }
    } else if (particle->dataCnt == 3) {
        first = particle->data;
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->pos.x = fn_1_1F3AC(data->accel.x, data->vel.x, first->time, first->parManId);
            data->pos.y = fn_1_1F3AC(data->accel.y, data->vel.y, first->time, first->parManId);
            data->pos.z = fn_1_1F3AC(data->accel.z, data->vel.z, first->time, first->parManId);
            data->scale = fn_1_1F494(50.0f, 0.0f, first->time, first->parManId);
        }
        if ((first->time += 1.0f) > first->parManId) {
            particle->dataCnt = 0;
            modelP->attr |= HU3D_ATTR_DISPOFF;
        }
    }
}

void fn_1_22AC8(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_8D2[i] = Hu3DParticleCreate(lbl_1_bss_938[2], 64);
        Hu3DModelPosSet(lbl_1_bss_8D2[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_8D2[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(lbl_1_bss_8D2[i], 7);
        Hu3DModelAttrSet(lbl_1_bss_8D2[i], HU3D_ATTR_DISPOFF);
        Hu3DParticleScaleSet(lbl_1_bss_8D2[i], 1.0f);
        Hu3DParticleHookSet(lbl_1_bss_8D2[i], fn_1_221E0);
        Hu3DParticleBlendModeSet(lbl_1_bss_8D2[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
}

void fn_1_22C5C(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        Hu3DModelKill(lbl_1_bss_8D2[i]);
    }
}

void fn_1_22CB4(s16 no, s16 dispF)
{
    if (dispF) {
        Hu3DModelAttrReset(lbl_1_bss_8CE[no], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_8CE[no], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_22D30(s16 no, HuVecF *pos, GXColor *color)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_8CE[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    HU3D_PARTICLE_DATA *data;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 1;
        if (color != NULL) {
            data->color.r = color->r;
            data->color.g = color->g;
            data->color.b = color->b;
        }
    }
    if (pos != NULL) {
        Hu3DModelPosSetV(lbl_1_bss_8CE[no], pos);
    }
    Hu3DModelAttrReset(lbl_1_bss_8CE[no], HU3D_ATTR_DISPOFF);
}

void fn_1_22E34(s16 no)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_8CE[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    HU3D_PARTICLE_DATA *data;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 2;
    }
}

void fn_1_22EBC(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    u8 tbl[5][2] = { { 16, 255 }, { 16, 255 }, { 48, 128 }, { 128, 64 }, { 255, 32 } };
    s16 i;
    HU3D_PARTICLE_DATA *data;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 1) {
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            data->vel.x = tbl[i % 5][1];
            data->vel.y = tbl[i % 5][0];
            data->color.a = fn_1_1F4D8(data->color.a, data->vel.x, 10.0f);
            data->scale = fn_1_1F4D8(data->scale, data->vel.y, 10.0f);
        } else if (data->time == 2) {
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            data->vel.x = 0.0f;
            data->vel.y = 0.0f;
            data->color.a = fn_1_1F4D8(data->color.a, data->vel.x, 10.0f);
            data->scale = fn_1_1F4D8(data->scale, data->vel.y, 10.0f);
        } else {
            data->color.a = 0;
            data->scale = 0.0f;
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}



void fn_1_23334(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_8CE[i] = Hu3DParticleCreate(lbl_1_bss_938[0], 10);
        Hu3DModelPosSet(lbl_1_bss_8CE[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_8CE[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(lbl_1_bss_8CE[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_8CE[i], 2);
        Hu3DParticleHookSet(lbl_1_bss_8CE[i], fn_1_22EBC);
        Hu3DParticleBlendModeSet(lbl_1_bss_8CE[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
}

void fn_1_234A0(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(lbl_1_bss_8CE[i]);
    }
}

void fn_1_234F8(s16 no, s16 dispF)
{
    if (dispF) {
        Hu3DModelAttrReset(lbl_1_bss_8CA[no], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_8CA[no], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_23574(s16 no, HuVecF *pos, GXColor *color)
{
    HU3D_PARTICLE *particle;
    HU3D_MODEL *modelP;
    modelP = &Hu3DData[lbl_1_bss_8CA[no]];
    particle = modelP->hookData;
    particle->dataCnt = 1;
    if (color != NULL) {
        particle->pos.x = color->r;
        particle->pos.y = color->g;
        particle->pos.z = color->b;
    }
    if (pos != NULL) {
        particle->unk_10.x = pos->x;
        particle->unk_10.y = pos->y;
        particle->unk_10.z = pos->z;
    }
    Hu3DModelAttrReset(lbl_1_bss_8CA[no], HU3D_ATTR_DISPOFF);
}

void fn_1_236AC(s16 no)
{
    HU3D_MODEL *modelP;
    HU3D_PARTICLE *particle;
    modelP = &Hu3DData[lbl_1_bss_8CA[no]];
    particle = modelP->hookData;
    particle->dataCnt = 0;
}

void fn_1_23700(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 num;
    float ofs;
    float color;
    num = 0;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
        particle->dataCnt = 1;
        particle->pos.x = 255;
        particle->pos.y = 255;
        particle->pos.z = 255;
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0 && particle->dataCnt == 1 && num <= 3) {
            num++;
            data->time = 1;
            data->vel.x = 0;
            data->vel.y = frandmod(30) + 60;
            data->accel.x = frandmod(100) - 50;
            data->accel.y = -frandmod(100) - 50;
            data->accel.z = frandmod(100) - 50;
            PSVECNormalize(&data->accel, &data->accel);
            data->accel.x *= 2;
            data->accel.y *= 5;
            data->accel.z *= 2;
            data->pos.x = particle->unk_10.x + frandmod(100) - 50;
            data->pos.y = particle->unk_10.y + frandmod(100) - 50;
            data->pos.z = particle->unk_10.z + frandmod(100) - 50;
            ofs = frandmod(128);
            color = particle->pos.x + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.r = color;
            color = particle->pos.y + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.g = color;
            color = particle->pos.z + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.b = color;
            data->color.a = 0;
        } else if (data->time == 1) {
            data->pos.x += data->accel.x;
            data->pos.y += data->accel.y;
            data->pos.z += data->accel.z;
            if (rand8() % 5 == 0) {
                data->zRot = 0.017453292f * frandmod(360);
                data->color.a = frandmod(127) + 128;
            }
            ofs = fn_1_1F494(1, 0, data->vel.x, data->vel.y);
            data->scale = ofs * frandmod(90);
            if ((data->vel.x += 1) > data->vel.y) {
                data->time = 0;
                data->scale = 0;
                data->color.a = 0;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_23D00(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_8CA[i] = Hu3DParticleCreate(lbl_1_bss_938[3], 256);
        Hu3DModelPosSet(lbl_1_bss_8CA[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_8CA[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(lbl_1_bss_8CA[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_8CA[i], 2);
        Hu3DParticleHookSet(lbl_1_bss_8CA[i], fn_1_23700);
        Hu3DParticleBlendModeSet(lbl_1_bss_8CA[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
}

void fn_1_23E6C(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(lbl_1_bss_8CA[i]);
    }
}

void fn_1_23EC4(s16 no, HuVecF *pos, s16 mode)
{
    GXColor colorTbl[2] = { { 255, 114, 46, 0 }, { 109, 207, 246, 0 } };
    if (mode == 1) {
        fn_1_22D30(no, pos, &colorTbl[no]);
        fn_1_23574(no, pos, &colorTbl[no]);
    } else if (mode == 0) {
        fn_1_22E34(no);
        fn_1_236AC(no);
    } else if (mode == 2) {
        fn_1_22CB4(no, FALSE);
        fn_1_234F8(no, FALSE);
    }
}

void fn_1_24288(s16 grpNo, s16 dispF)
{
    s16 i;
    for (i = 0; i < 5; i++) {
        if (dispF) {
            Hu3DModelAttrReset(lbl_1_bss_88E[grpNo].unk0[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_88E[grpNo].unk0[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_2433C(s16 grpNo, HuVecF *pos, GXColor *color)
{
    HU3D_PARTICLE *particle;
    HU3D_MODEL *modelP;
    s16 i;
    for (i = 0; i < 5; i++) {
        modelP = &Hu3DData[lbl_1_bss_88E[grpNo].unk0[i]];
        particle = modelP->hookData;
        particle->dataCnt = 1;
        if (color != NULL) {
            particle->pos.x = color->r;
            particle->pos.y = color->g;
            particle->pos.z = color->b;
        }
        if (pos != NULL) {
            particle->unk_10.x = pos->x;
            particle->unk_10.y = pos->y;
            particle->unk_10.z = pos->z;
        }
        Hu3DModelAttrReset(lbl_1_bss_88E[grpNo].unk0[i], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_244A4(s16 grpNo)
{
    HU3D_MODEL *modelP;
    HU3D_PARTICLE *particle;
    s16 i;
    for (i = 0; i < 5; i++) {
        modelP = &Hu3DData[lbl_1_bss_88E[grpNo].unk0[i]];
        particle = modelP->hookData;
        particle->dataCnt = 0;
    }
}

void fn_1_24524(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 num;
    float ofs;
    float color;
    num = 0;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
        particle->dataCnt = 1;
        particle->pos.x = 255;
        particle->pos.y = 255;
        particle->pos.z = 255;
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0 && particle->dataCnt == 1 && num < 1) {
            num++;
            data->time = 1;
            data->vel.x = 0;
            data->vel.y = frandmod(30) + 30;
            data->accel.x = frandmod(100) - 50;
            data->accel.y = -frandmod(100) - 50;
            data->accel.z = frandmod(100) - 50;
            PSVECNormalize(&data->accel, &data->accel);
            data->accel.x *= 2;
            data->accel.z *= 2;
            data->colorIdx = frandmod(10) + 5;
            data->pos.x = particle->unk_10.x + frandmod(100) - 50;
            data->pos.y = particle->unk_10.y;
            data->pos.z = particle->unk_10.z + frandmod(100) - 50;
            ofs = frandmod(32);
            color = particle->pos.x + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.r = color;
            color = particle->pos.y + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.g = color;
            color = particle->pos.z + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.b = color;
            data->color.a = 0;
        } else if (data->time == 1) {
            data->pos.y += data->colorIdx;
            data->colorIdx += data->accel.y;
            if (rand8() % 5 == 0) {
                data->zRot = 0.017453292f * frandmod(360);
                data->color.a = frandmod(127) + 128;
            }
            ofs = fn_1_1F494(1, 0, data->vel.x, data->vel.y);
            data->scale = 40 * ofs;
            if ((data->vel.x += 1) > data->vel.y) {
                data->time = 0;
                data->scale = 0;
                data->color.a = 0;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_24AD0(void)
{
    s16 maxCnt[5] = { 10, 10, 10, 10, 256 };
    s16 i;
    s16 j;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 5; j++) {
            lbl_1_bss_88E[i].unk0[j] = Hu3DParticleCreate(lbl_1_bss_938[j + 4], maxCnt[j]);
            Hu3DModelPosSet(lbl_1_bss_88E[i].unk0[j], 0, 0, 0);
            Hu3DModelScaleSet(lbl_1_bss_88E[i].unk0[j], 1, 1, 1);
            Hu3DModelAttrSet(lbl_1_bss_88E[i].unk0[j], HU3D_ATTR_DISPOFF);
            Hu3DModelLayerSet(lbl_1_bss_88E[i].unk0[j], 2);
            Hu3DParticleHookSet(lbl_1_bss_88E[i].unk0[j], fn_1_24524);
            Hu3DParticleBlendModeSet(lbl_1_bss_88E[i].unk0[j], HU3D_PARTICLE_BLEND_ADDCOL);
        }
    }
}

void fn_1_24CFC(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 5; j++) {
            Hu3DModelKill(lbl_1_bss_88E[i].unk0[j]);
        }
    }
}

void fn_1_24D80(OMOBJMAN *objman)
{
    s16 i;
    lbl_1_bss_878 = objman;
    fn_1_1FE7C();
    for (i = 0; i < 9; i++) {
        lbl_1_bss_938[i] = HuSprAnimDataRead(lbl_1_data_998[i]);
    }
    fn_1_20E34();
    fn_1_215A4();
    fn_1_21FE8();
    fn_1_22AC8();
    fn_1_23334();
    fn_1_23D00();
    fn_1_24AD0();
}

void fn_1_257D0(void)
{
    fn_1_20F48();
    fn_1_21764();
    fn_1_220E8();
    fn_1_22C5C();
    fn_1_234A0();
    fn_1_23E6C();
    fn_1_24CFC();
    fn_1_20A50();
    fn_1_1FECC();
}

void fn_1_259FC(HuVecF *pos)
{
    fn_1_1FFA8(pos);
    fn_1_20A74(5, pos, (GXColor){ 128, 128, 255, 128 }, 120.0f, 3000.0f);
}

void fn_1_25BF4(s16 no, HuVecF *pos, s16 dif)
{
    GXColor colorTbl[5] = {
        { 254, 77, 75, 255 },
        { 50, 127, 200, 255 },
        { 199, 175, 0, 255 },
        { 52, 192, 63, 255 },
        { 159, 93, 200, 255 },
    };
    HuVecF effPos;
    effPos.x = pos->x;
    effPos.y = pos->y;
    effPos.z = 10.0f + pos->z;
    fn_1_20A74(no, &effPos, colorTbl[dif], 10.0f, 500.0f);
    fn_1_20F74(no, 10.0f, &effPos, colorTbl[dif]);
}

void fn_1_25EF0(s16 playerNo, HuVecF *pos, s16 dif, s16 mode)
{
    GXColor colorTbl[5] = {
        { 254, 77, 75, 255 },
        { 50, 127, 200, 255 },
        { 199, 175, 0, 255 },
        { 52, 192, 63, 255 },
        { 159, 93, 200, 255 },
    };
    HuVecF effPos;
    effPos.x = pos->x;
    effPos.y = pos->y;
    effPos.z = pos->z;
    Hu3DZClearLayerSet(7);
    if (mode == 0) {
        fn_1_20A74(playerNo, &effPos, colorTbl[dif], 20.0f, 300.0f);
        fn_1_22114(playerNo, 30.0f, &effPos);
    } else {
        fn_1_20A74(playerNo, &effPos, colorTbl[dif], 60.0f, 300.0f);
        fn_1_20F74(playerNo, 30.0f, &effPos, colorTbl[dif]);
    }
}

void fn_1_26394(void)
{
    fn_1_20A24();
    fn_1_217BC();
}

void fn_1_26454(s16 playerNo, HuVecF *pos, s16 mode, s16 dif)
{
    GXColor colorTbl[7] = {
        { 254, 77, 75, 0 },
        { 50, 127, 200, 0 },
        { 199, 175, 0, 0 },
        { 52, 192, 63, 0 },
        { 159, 93, 200, 0 },
        { 255, 114, 46, 0 },
        { 109, 207, 246, 0 }
    };
    if (mode == 1) {
        fn_1_2433C(playerNo, pos, &colorTbl[dif]);
    } else if (mode == 0) {
        fn_1_244A4(playerNo);
    } else if (mode == 2) {
        fn_1_24288(playerNo, 0);
    }
}

/* @@END@@ */
