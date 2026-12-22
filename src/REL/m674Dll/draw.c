#define _MATH_H
#include "REL/m674Dll/m674.h"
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
OMOBJMAN *lbl_1_bss_6C4;
OMOBJ *lbl_1_bss_6C0;

void fn_1_E0C4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M674_DRAWWORK *work;

    lbl_1_bss_6C4 = objman;
    obj = omAddObjEx(lbl_1_bss_6C4, 16, 3, 0, -1, fn_1_E180);
    lbl_1_bss_6C0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_DRAWWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M674_DRAWWORK));
    fn_1_E1C8(obj);
    fn_1_E460(obj);
    fn_1_E8B8(obj);
}

void fn_1_E17C(void)
{
}

void fn_1_E180(OMOBJ *obj)
{
    obj->objFunc = fn_1_E190;
}

void fn_1_E190(OMOBJ *obj)
{
    fn_1_E4DC(obj);
    fn_1_E92C(obj);
}

GXColor lbl_1_data_678[2] = { { 0xC0, 0xC0, 0xC0, 0x60 }, { 0x90, 0x90, 0xD0, 0x60 } };

void fn_1_E1C8(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    ANIMDATA *anim;
    HU3D_PARTICLE_DATA *data;
    s16 modelId;
    HU3D_PARTICLE *particle;
    s32 i;

    work->color = lbl_1_data_678[0];
    anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_E18(15), HU_MEMNUM_OVL, HEAP_MODEL));
    modelId = Hu3DParticleCreate(anim, 128);
    obj->mdlId[0] = modelId;
    particle = Hu3DData[modelId].hookData;
    Hu3DParticleBlendModeSet(modelId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(modelId, fn_1_E300);
    Hu3DModelLayerSet(modelId, 6);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
}

void fn_1_E300(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->scale += 4.0f;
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
}

void fn_1_E460(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    s16 modelId = Hu3DHookFuncCreate(fn_1_E56C);

    obj->mdlId[1] = modelId;
    Hu3DModelLayerSet(modelId, 2);
    work->anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_E18(14), HU_MEMNUM_OVL, HEAP_MODEL));
}

void fn_1_E4DC(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    M674_DUST *dust;
    GXColor *color;
    s32 i;
    s32 alpha;

    for (i = 0; i < 128; i++) {
        dust = &work->dust[i];
        if (dust->mode != 0) {
            dust->scale += dust->speed;
            color = (GXColor *)&dust->color;
            alpha = color->a - 2;
            color->a = alpha;
            if (alpha <= 0) {
                dust->mode = 0;
            }
        }
    }
}

void fn_1_E56C(HU3D_MODEL *model, Mtx *mtx)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
    s32 i;
    M674_DUST *dust;
    u32 color;
    float size;
    float x;
    float y;
    float z;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    HuSprTexLoad(work->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (i = 0; i < 128; i++) {
        dust = &work->dust[i];
        if (dust->mode != 0) {
            color = dust->color;
            size = dust->size * dust->scale;
            x = dust->pos.x;
            y = dust->pos.y;
            z = dust->pos.z;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(x - size, y, z - size);
            GXColor1u32(color);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(x + size, y, z - size);
            GXColor1u32(color);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(x + size, y, z + size);
            GXColor1u32(color);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(x - size, y, z + size);
            GXColor1u32(color);
            GXTexCoord2f32(0.0f, 1.0f);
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
} waterParam = { { 0.0f, 0.0f, 0.0f }, GX_TF_RGB565, 320, 240, 600.0f };
static const u8 discColor[2 * 2] ATTRIBUTE_ALIGN(32) = { 0x02, 0xF9, 0x0D, 0x20 };
static const GXColor waterColor = { 0x10, 0x10, 0x10, 0x16 };
/* unused */
static const u8 discColor2[2 * 2] ATTRIBUTE_ALIGN(32) = { 0x00, 0x0B, 0x03, 0x61 };
static const GXColor waterColor2 = { 0x10, 0x10, 0x10, 0x09 };

void fn_1_E8B8(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    M674_WATER *water = &work->water;
    s16 modelId = Hu3DHookFuncCreate(fn_1_E980);

    obj->mdlId[2] = modelId;
    fn_1_E9D8(obj, water);
    work->waterF = 1;
}

void fn_1_E92C(OMOBJ *obj)
{
    M674_DRAWWORK *work = obj->data;
    M674_WATER *water = &work->water;

    if (work->waterF) {
        fn_1_EBDC(water);
    }
}

void fn_1_E980(HU3D_MODEL *model, Mtx *mtx)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
    M674_WATER *water = &work->water;

    fn_1_F028(water, mtx);
}

void fn_1_E9D8(OMOBJ *obj, M674_WATER *water)
{
    u32 size;
    s16 modelId = obj->mdlId[2];

    Hu3DModelLayerSet(modelId, 4);
    if (water->copyBuf == NULL) {
        size = GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0);
        water->copyBuf = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        water->bumpData = HuDataSelHeapReadNum(fn_1_E18(16), HU_MEMNUM_OVL, HEAP_MODEL);
        water->waveAnim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_E18(17), HU_MEMNUM_OVL, HEAP_MODEL));
        water->scrollA = 0.0f;
        water->scrollB = 0.0f;
        PSMTXIdentity(water->model);
        PSMTXIdentity(water->texMtxWave);
        PSMTXIdentity(water->texMtxBump);
        PSMTXIdentity(water->texMtxWave2);
        GXInitTexObj(&water->screenTex, water->copyBuf, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObj(&water->bumpTex, water->bumpData, 128, 128, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_TRUE);
        GXInitTexObjLOD(&water->bumpTex, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, 7.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
}

void fn_1_EB6C(HuVecF *pos, float *far)
{
    HuVecF temp;
    float near;

    Hu3DCameraPosGet(1, pos, &temp, &temp);
    Hu3DCameraPerspectiveGet(1, &near, &near, far);
    *far *= 1.8;
}

void fn_1_EBDC(M674_WATER *water)
{
    HuVecF pos;
    float far;
    float scale;

    fn_1_EB6C(&pos, &far);
    PSMTXScale(water->model, far, 1.0f, far);
    PSMTXTransApply(water->model, water->model, pos.x, 0.0f, pos.z);
    water->scrollA -= 1.4285714285714286;
    water->scrollB -= 0.5882352941176471;
    scale = far / 600.0f;
    PSMTXScale(water->texMtxWave, scale, scale, 1.0f);
    PSMTXTransApply(water->texMtxWave, water->texMtxWave, (pos.x - 0.5 * water->scrollA) / 600.0,
        (pos.z + 0.8 * water->scrollB) / 600.0, 0.0f);
    PSMTXScale(water->texMtxBump, scale, scale, 1.0f);
    PSMTXTransApply(water->texMtxBump, water->texMtxBump, (pos.x + water->scrollA) / 600.0f, (pos.z + water->scrollB) / 600.0f, 0.0f);
    PSMTXScale(water->texMtxWave2, scale, scale, 1.0f);
    PSMTXTransApply(water->texMtxWave2, water->texMtxWave2, pos.x / 600.0f, pos.z / 600.0f, 0.0f);
}

void fn_1_EE3C(M674_WATER *water, GXTexMapID map, u32 texMtx, Mtx mtx)
{
    Mtx mtxTex;
    float fov;
    float temp;

    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(water->copyBuf, GX_FALSE);
    GXPixModeSync();
    GXLoadTexObj(&water->screenTex, map);
    Hu3DCameraPerspectiveGet(1, &fov, &temp, &temp);
    C_MTXLightPerspective(mtxTex, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(mtxTex, mtx, mtxTex);
    GXLoadTexMtxImm(mtxTex, texMtx, GX_MTX3x4);
}

void fn_1_EF30(M674_WATER *water, GXTexMapID map, u32 texMtx)
{
    GXLoadTexObj(&water->bumpTex, map);
    GXLoadTexMtxImm(water->texMtxBump, texMtx, GX_MTX2x4);
}

void fn_1_EF7C(M674_WATER *water, GXTexMapID map, u32 texMtx)
{
    HuSprTexLoad(water->waveAnim, 0, map, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXLoadTexMtxImm(water->texMtxWave2, texMtx, GX_MTX2x4);
}

void fn_1_EFD8(M674_WATER *water, GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord)
{
    GXSetIndTexOrder(stage, coord, map);
    GXSetIndTexCoordScale(stage, GX_ITS_1, GX_ITS_1);
}

void fn_1_F028(M674_WATER *water, Mtx *mtx)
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
    fn_1_EE3C(water, GX_TEXMAP0, GX_TEXMTX0, mv);
    fn_1_EF30(water, GX_TEXMAP1, GX_TEXMTX1);
    fn_1_EF7C(water, GX_TEXMAP2, GX_TEXMTX2);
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
    fn_1_EFD8(water, GX_INDTEXSTAGE0, GX_TEXMAP1, GX_TEXCOORD2);
    fn_1_EFD8(water, GX_INDTEXSTAGE1, GX_TEXMAP2, GX_TEXCOORD3);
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
    fn_1_F5D8(water);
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

void fn_1_F5D8(M674_WATER *water)
{
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)discDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)discFmt);
    GXSetArray(GX_VA_POS, (void *)discPos, 6);
    GXSetArray(GX_VA_CLR0, (void *)discColor, 2);
    GXSetArray(GX_VA_TEX0, (void *)discTex, 4);
    GXCallDisplayList((void *)discList, sizeof(discList));
}

void fn_1_F660(HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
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
            data->pos.y = pos->y + 30.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->pos.z = pos->z + z;
            data->accel.x = 0.05 * x;
            data->accel.y = 5.0 + 0.3 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->accel.z = 0.05 * z;
            data->scale = 40.0 + 20.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->zRot = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            data->color = work->color;
            break;
        }
    }
}

void fn_1_F9A4(HuVecF *pos, float size, float scale, float speed, u8 alpha)
{
    OMOBJ *obj = lbl_1_bss_6C0;
    M674_DRAWWORK *work = obj->data;
    s32 i;
    M674_DUST *dust;

    for (i = 0; i < 128; i++) {
        dust = &work->dust[i];
        if (dust->mode == 0) {
            dust->mode = 1;
            dust->color = 0xFFFFFF00 + alpha;
            dust->size = size;
            dust->speed = speed;
            dust->scale = scale;
            dust->pos = *pos;
            break;
        }
    }
}
