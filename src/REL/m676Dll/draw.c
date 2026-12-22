#define _MATH_H
#include "REL/m676Dll/m676.h"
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
OMOBJMAN *lbl_1_bss_10AC;
OMOBJ *lbl_1_bss_10A8;

void fn_1_1033C(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M676_DRAWWORK *work;

    lbl_1_bss_10AC = objman;
    obj = omAddObjEx(lbl_1_bss_10AC, 16, 4, 0, -1, fn_1_103F8);
    lbl_1_bss_10A8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_DRAWWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M676_DRAWWORK));
    fn_1_10430(obj);
    fn_1_10764(obj);
    fn_1_10B7C(obj);
}

void fn_1_103F4(void)
{
}

void fn_1_103F8(OMOBJ *obj)
{
    obj->objFunc = fn_1_10408;
}

void fn_1_10408(OMOBJ *obj)
{
    fn_1_10C08(obj);
}

void fn_1_10430(OMOBJ *obj)
{
    ANIMDATA *anim;
    s16 modelId;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_1480(13), HU_MEMNUM_OVL, HEAP_MODEL));
    modelId = Hu3DParticleCreate(anim, 128);
    obj->mdlId[0] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleColSet(modelId, 255, 255, 255);
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_10550);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_10550(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        switch (data->time) {
            case 0:
                data->time++;
                data->scale = 40.0 + 20.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
                data->zRot = 0.0f;
                data->color.a = 240;
            case 1:
                data->scale += 4.0;
                data->zRot += 0.008726646192371845;
                data->color.a -= 4;
                if (data->pos.y < -100.0 || data->scale <= 0.0f || data->color.a > 240) {
                    data->time = -1;
                    data->scale = 0.0f;
                } else {
                    PSVECAdd(&data->pos, &data->accel, &data->pos);
                    data->accel.x *= 0.98;
                    data->accel.y -= 0.05;
                    data->accel.z *= 0.98;
                }
                break;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
    PPCSync();
}

void fn_1_10764(OMOBJ *obj)
{
    s16 modelId;
    HU3D_MODEL *model;
    M676_SHADOWWORK *work;
    s32 i;
    float angle;

    modelId = Hu3DHookFuncCreate(fn_1_108A0);
    obj->mdlId[1] = modelId;
    Hu3DModelLayerSet(modelId, 4);
    model = &Hu3DData[modelId];
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_SHADOWWORK), HU_MEMNUM_OVL);
    model->hookData = work;
    memset(work, 0, sizeof(M676_SHADOWWORK));
    for (i = 0, angle = 0.0f; i < 10; i++, angle += 36.0f) {
        work->sinTbl[i] = sin(M_PI * angle / 180.0);
        work->cosTbl[i] = cos(M_PI * angle / 180.0);
    }
}

void fn_1_108A0(HU3D_MODEL *model, Mtx *mtx)
{
    M676_SHADOWWORK *work = model->hookData;
    float *sinTbl = work->sinTbl;
    float *cosTbl = work->cosTbl;
    s32 i;
    M676_SHADOW *shadow;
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
    for (i = 0; i < 10; i++) {
        shadow = work->shadow[i];
        if (shadow != NULL && shadow->dispF) {
            radius = shadow->radius;
            PSMTXTrans(mtxTrans, shadow->pos->x, 3.0 + shadow->pos->y, shadow->pos->z);
            PSMTXConcat(*mtx, mtxTrans, mtxTrans);
            GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 12);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0xC0);
            for (j = 0; j < 10; j++) {
                z = radius * cosTbl[j];
                x = radius * sinTbl[j];
                GXPosition3f32(x, 0.0f, z);
                GXColor1u32(0x28);
            }
            endZ = cosTbl[0] * radius;
            endX = sinTbl[0] * radius;
            GXPosition3f32(endX, 0.0f, endZ);
            GXColor1u32(0x28);
            GXEnd();
        }
    }
}

/* unused: the code below repeats the values */
static const struct {
    HuVecF pos;
    GXTexFmt fmt;
    u16 w;
    u16 h;
    float size;
} waterParam = { { 0.0f, 0.0f, 0.0f }, GX_TF_RGB565, 320, 240, 1200.0f };
static const u8 discColor[2 * 2] ATTRIBUTE_ALIGN(32) = { 0x02, 0xF9, 0x0D, 0x20 };
static const GXColor waterColor = { 0x06, 0x06, 0x06, 0x12 };
/* unused */
static const u8 discColor2[2 * 2] ATTRIBUTE_ALIGN(32) = { 0x00, 0x0B, 0x03, 0x61 };
static const GXColor waterColor2 = { 0x10, 0x10, 0x10, 0x09 };

void fn_1_10B7C(OMOBJ *obj)
{
    M676_DRAWWORK *work = obj->data;
    M676_WATER *water = &work->water;
    s16 modelId;

    modelId = Hu3DHookFuncCreate(fn_1_10C5C);
    obj->mdlId[2] = modelId;
    modelId = Hu3DHookFuncCreate(fn_1_10CB4);
    obj->mdlId[3] = modelId;
    fn_1_10D0C(obj, water);
    work->waterF = 1;
}

void fn_1_10C08(OMOBJ *obj)
{
    M676_DRAWWORK *work = obj->data;
    M676_WATER *water = &work->water;

    if (work->waterF) {
        fn_1_10EC4(water);
    }
}

void fn_1_10C5C(HU3D_MODEL *model, Mtx *mtx)
{
    OMOBJ *obj = lbl_1_bss_10A8;
    M676_DRAWWORK *work = obj->data;
    M676_WATER *water = &work->water;

    fn_1_11340(water, mtx);
}

void fn_1_10CB4(HU3D_MODEL *model, Mtx *mtx)
{
    OMOBJ *obj = lbl_1_bss_10A8;
    M676_DRAWWORK *work = obj->data;
    M676_WATER *water = &work->water;

    fn_1_113A0(water, mtx);
}

void fn_1_10D0C(OMOBJ *obj, M676_WATER *water)
{
    u32 size;
    s16 modelId;

    modelId = obj->mdlId[2];
    Hu3DModelLayerSet(modelId, 2);
    modelId = obj->mdlId[3];
    Hu3DModelLayerSet(modelId, 5);
    if (water->copyBuf == NULL) {
        size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
        water->copyBuf = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        water->bumpAnim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_1480(14), HU_MEMNUM_OVL, HEAP_MODEL));
        water->waveAnim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_1480(15), HU_MEMNUM_OVL, HEAP_MODEL));
        water->scrollA = 0.0f;
        water->scrollB = 0.0f;
        PSMTXIdentity(water->model);
        PSMTXIdentity(water->texMtxWave);
        PSMTXIdentity(water->texMtxBump);
        PSMTXIdentity(water->texMtxWave2);
        GXInitTexObj(&water->screenTex, water->copyBuf, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    }
}

void fn_1_10E54(HuVecF *pos, float *far)
{
    HuVecF temp;
    float near;

    Hu3DCameraPosGet(1, pos, &temp, &temp);
    Hu3DCameraPerspectiveGet(1, &near, &near, far);
    *far *= 1.8;
}

void fn_1_10EC4(M676_WATER *water)
{
    HuVecF pos;
    float far;
    float scale;

    fn_1_10E54(&pos, &far);
    PSMTXScale(water->model, far, 1.0f, far);
    PSMTXTransApply(water->model, water->model, pos.x, 0.0f, pos.z);
    water->scrollA -= 2.857142857142857;
    water->scrollB -= 1.1764705882352942;
    scale = far / 1200.0f;
    PSMTXScale(water->texMtxWave, scale, scale, 1.0f);
    PSMTXTransApply(water->texMtxWave, water->texMtxWave, (pos.x - 0.5 * water->scrollA) / 1200.0,
        (pos.z + 0.8 * water->scrollB) / 1200.0, 0.0f);
    PSMTXScale(water->texMtxBump, scale, scale, 1.0f);
    PSMTXTransApply(water->texMtxBump, water->texMtxBump, (pos.x + water->scrollA) / 1200.0f, (pos.z + water->scrollB) / 1200.0f, 0.0f);
    PSMTXScale(water->texMtxWave2, scale, scale, 1.0f);
    PSMTXTransApply(water->texMtxWave2, water->texMtxWave2, pos.x / 1200.0f, pos.z / 1200.0f, 0.0f);
}

void fn_1_11124(M676_WATER *water)
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(water->copyBuf, GX_FALSE);
    GXPixModeSync();
}

void fn_1_11184(M676_WATER *water, GXTexMapID map, u32 texMtx, Mtx mtx)
{
    Mtx mtxTex;
    float fov;
    float temp;

    GXLoadTexObj(&water->screenTex, map);
    Hu3DCameraPerspectiveGet(1, &fov, &temp, &temp);
    C_MTXLightPerspective(mtxTex, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(mtxTex, mtx, mtxTex);
    GXLoadTexMtxImm(mtxTex, texMtx, GX_MTX3x4);
}

void fn_1_11238(M676_WATER *water, GXTexMapID map, u32 texMtx)
{
    HuSprTexLoad(water->bumpAnim, 0, map, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(water->texMtxBump, texMtx, GX_MTX2x4);
}

void fn_1_11294(M676_WATER *water, GXTexMapID map, u32 texMtx)
{
    HuSprTexLoad(water->waveAnim, 0, map, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(water->texMtxWave2, texMtx, GX_MTX2x4);
}

void fn_1_112F0(M676_WATER *water, GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord)
{
    GXSetIndTexOrder(stage, coord, map);
    GXSetIndTexCoordScale(stage, GX_ITS_1, GX_ITS_1);
}

void fn_1_11340(M676_WATER *water, Mtx *mtx)
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(water->copyBuf, GX_FALSE);
    GXPixModeSync();
}

void fn_1_113A0(M676_WATER *water, Mtx *mtx)
{
    static const float indMtx[3][2][3] = {
        { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } },
        { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } },
        { { 0.03f, 0.0f, 0.0f }, { 0.0f, 0.03f, 0.0f } },
    };
    Mtx mv;

    PSMTXConcat(*mtx, water->model, mv);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    fn_1_11184(water, GX_TEXMAP0, GX_TEXMTX0, mv);
    fn_1_11238(water, GX_TEXMAP1, GX_TEXMTX1);
    fn_1_11294(water, GX_TEXMAP2, GX_TEXMTX2);
    GXLoadTexMtxImm(water->texMtxWave, GX_TEXMTX3, GX_MTX2x4);
    GXSetNumTexGens(4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexMtx(GX_ITM_0, (float (*)[3])indMtx[0], 0);
    GXSetIndTexMtx(GX_ITM_1, (float (*)[3])indMtx[1], 0);
    GXSetIndTexMtx(GX_ITM_2, (float (*)[3])indMtx[2], 0);
    GXSetNumIndStages(2);
    fn_1_112F0(water, GX_INDTEXSTAGE0, GX_TEXMAP1, GX_TEXCOORD2);
    fn_1_112F0(water, GX_INDTEXSTAGE1, GX_TEXMAP2, GX_TEXCOORD3);
    GXSetTevKColor(GX_KCOLOR0, waterColor);
    GXSetNumTevStages(4);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_1);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_CPREV, GX_CC_RASC, GX_CC_RASA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevIndWarp(GX_TEVSTAGE3, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_2);
    GXSetTevKColorSel(GX_TEVSTAGE3, GX_TEV_KCSEL_K0_A);
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD2, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    fn_1_11928(water);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTevDirect(GX_TEVSTAGE3);
    GXSetNumIndStages(0);
}

static const GXVtxDescList discDesc[] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_TEX0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList discFmt[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S16, 14 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_S16, 14 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};
static const u8 discPos[0xc0] ATTRIBUTE_ALIGN(32) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00,
    0xF9, 0x1F, 0x00, 0x00, 0x1F, 0x40, 0xF2, 0x91, 0x00, 0x00, 0x1D, 0x0A,
    0xEC, 0xA3, 0x00, 0x00, 0x19, 0x79, 0xE7, 0x9D, 0x00, 0x00, 0x14, 0xB7,
    0xE3, 0xBB, 0x00, 0x00, 0x0E, 0xFD, 0xE1, 0x2B, 0x00, 0x00, 0x08, 0x8F,
    0xE0, 0x0D, 0x00, 0x00, 0x01, 0xBB, 0xE0, 0x6C, 0x00, 0x00, 0xFA, 0xD3,
    0xE2, 0x46, 0x00, 0x00, 0xF4, 0x28, 0xE5, 0x84, 0x00, 0x00, 0xEE, 0x0B,
    0xE9, 0xFF, 0x00, 0x00, 0xE8, 0xC5, 0xEF, 0x81, 0x00, 0x00, 0xE4, 0x95,
    0xF5, 0xC9, 0x00, 0x00, 0xE1, 0xAD, 0xFC, 0x8B, 0x00, 0x00, 0xE0, 0x31,
    0x03, 0x75, 0x00, 0x00, 0xE0, 0x31, 0x0A, 0x37, 0x00, 0x00, 0xE1, 0xAD,
    0x10, 0x7F, 0x00, 0x00, 0xE4, 0x95, 0x16, 0x01, 0x00, 0x00, 0xE8, 0xC5,
    0x1A, 0x7C, 0x00, 0x00, 0xEE, 0x0B, 0x1D, 0xBA, 0x00, 0x00, 0xF4, 0x28,
    0x1F, 0x94, 0x00, 0x00, 0xFA, 0xD3, 0x1F, 0xF3, 0x00, 0x00, 0x01, 0xBB,
    0x1E, 0xD5, 0x00, 0x00, 0x08, 0x8F, 0x1C, 0x45, 0x00, 0x00, 0x0E, 0xFD,
    0x18, 0x63, 0x00, 0x00, 0x14, 0xB7, 0x13, 0x5D, 0x00, 0x00, 0x19, 0x79,
    0x0D, 0x6F, 0x00, 0x00, 0x1D, 0x0A, 0x06, 0xE1, 0x00, 0x00, 0x1F, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u8 discTex[0x80] ATTRIBUTE_ALIGN(32) = {
    0x20, 0x00, 0x20, 0x00, 0x20, 0x00, 0x40, 0x00, 0x19, 0x1E, 0x3F, 0x40,
    0x12, 0x90, 0x3D, 0x0A, 0x0C, 0xA2, 0x39, 0x79, 0x07, 0x9C, 0x34, 0xB7,
    0x03, 0xBA, 0x2E, 0xFD, 0x01, 0x2A, 0x28, 0x8F, 0x00, 0x0C, 0x21, 0xBB,
    0x00, 0x6B, 0x1A, 0xD2, 0x02, 0x45, 0x14, 0x27, 0x05, 0x83, 0x0E, 0x0A,
    0x09, 0xFE, 0x08, 0xC4, 0x0F, 0x80, 0x04, 0x94, 0x15, 0xC8, 0x01, 0xAC,
    0x1C, 0x8A, 0x00, 0x30, 0x23, 0x75, 0x00, 0x30, 0x2A, 0x37, 0x01, 0xAC,
    0x30, 0x7F, 0x04, 0x94, 0x36, 0x01, 0x08, 0xC4, 0x3A, 0x7C, 0x0E, 0x0A,
    0x3D, 0xBA, 0x14, 0x27, 0x3F, 0x94, 0x1A, 0xD2, 0x3F, 0xF3, 0x21, 0xBB,
    0x3E, 0xD5, 0x28, 0x8F, 0x3C, 0x45, 0x2E, 0xFD, 0x38, 0x63, 0x34, 0xB7,
    0x33, 0x5D, 0x39, 0x79, 0x2D, 0x6F, 0x3D, 0x0A, 0x26, 0xE1, 0x3F, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u8 discList[0x60] ATTRIBUTE_ALIGN(32) = {
    0xA0, 0x00, 0x1F, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x02, 0x00, 0x02,
    0x03, 0x00, 0x03, 0x04, 0x00, 0x04, 0x05, 0x00, 0x05, 0x06, 0x00, 0x06,
    0x07, 0x00, 0x07, 0x08, 0x00, 0x08, 0x09, 0x00, 0x09, 0x0A, 0x00, 0x0A,
    0x0B, 0x00, 0x0B, 0x0C, 0x00, 0x0C, 0x0D, 0x00, 0x0D, 0x0E, 0x00, 0x0E,
    0x0F, 0x00, 0x0F, 0x10, 0x00, 0x10, 0x11, 0x00, 0x11, 0x12, 0x00, 0x12,
    0x13, 0x00, 0x13, 0x14, 0x00, 0x14, 0x15, 0x00, 0x15, 0x16, 0x00, 0x16,
    0x17, 0x00, 0x17, 0x18, 0x00, 0x18, 0x19, 0x00, 0x19, 0x1A, 0x00, 0x1A,
    0x1B, 0x00, 0x1B, 0x1C, 0x00, 0x1C, 0x1D, 0x00, 0x1D, 0x01, 0x00, 0x01,
};

void fn_1_11928(M676_WATER *water)
{
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)discDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)discFmt);
    GXSetArray(GX_VA_POS, (void *)discPos, 6);
    GXSetArray(GX_VA_CLR0, (void *)discColor, 2);
    GXSetArray(GX_VA_TEX0, (void *)discTex, 4);
    GXCallDisplayList((void *)discList, sizeof(discList));
}

void fn_1_119B0(HuVecF *pos, HuVecF *vel)
{
    OMOBJ *obj = lbl_1_bss_10A8;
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

void fn_1_11A74(HuVecF *pos, float radius, s32 num)
{
    s32 i;
    float x;
    float z;
    float angle;
    HuVecF effPos;
    HuVecF effVel;

    for (i = 0; i < num; i++) {
        angle = 270.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()) - 135.0;
        x = sin(M_PI * angle / 180.0);
        z = cos(M_PI * angle / 180.0);
        effPos.x = pos->x + x * radius + 15.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effPos.y = 20.0 + (pos->y + 40.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        effPos.z = pos->z + z * radius + 15.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effVel.x = x + 2.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        effVel.y = 4.0 + 2.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        effVel.z = z + 2.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        fn_1_119B0(&effPos, &effVel);
    }
}

void fn_1_11EA4(M676_SHADOW *shadow)
{
    OMOBJ *obj = lbl_1_bss_10A8;
    s16 modelId = obj->mdlId[1];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M676_SHADOWWORK *work = model->hookData;
    M676_SHADOW **list;
    s32 i;

    for (list = work->shadow, i = 0; i < 10; i++, list++) {
        if (*list == NULL) {
            *list = shadow;
            break;
        }
    }
}
