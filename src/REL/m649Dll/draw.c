#define _MATH_H
#include "REL/m649Dll/m649.h"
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
OMOBJMAN *lbl_1_bss_5A4;
OMOBJ *lbl_1_bss_5A0;

s32 lbl_1_data_538[2] = { 3, 3 };
GXColor lbl_1_data_540[8] = {
    { 0xFF, 0x00, 0x00, 0xC8 },
    { 0xFF, 0x80, 0x00, 0xC8 },
    { 0xFF, 0xFF, 0x00, 0xC8 },
    { 0x00, 0xFF, 0x00, 0xC8 },
    { 0x00, 0x80, 0xFF, 0xC8 },
    { 0x00, 0x00, 0xFF, 0xC8 },
    { 0x80, 0x00, 0xFF, 0xC8 },
    { 0x00, 0x00, 0x00, 0x00 },
};

void fn_1_8F58(OMOBJMAN *objman)
{
    OMOBJ *obj;
    ANIMDATA **anim;

    lbl_1_bss_5A4 = objman;
    obj = omAddObjEx(lbl_1_bss_5A4, 16, 24, 0, -1, fn_1_9014);
    lbl_1_bss_5A0 = obj;
    anim = HuMemDirectMallocNum(HEAP_HEAP, 2 * sizeof(ANIMDATA *), HU_MEMNUM_OVL);
    obj->data = anim;
    memset(anim, 0, 2 * sizeof(ANIMDATA *));
    fn_1_904C(obj);
    fn_1_941C(obj);
    fn_1_9934(obj);
}

void fn_1_9010(void)
{
}

void fn_1_9014(OMOBJ *obj)
{
    obj->objFunc = fn_1_9024;
}

void fn_1_9024(OMOBJ *obj)
{
    fn_1_99FC(obj);
}

void fn_1_904C(OMOBJ *obj)
{
    s32 i;
    s16 modelId;
    HU3D_MODEL *model;
    M649_SHADOW **list;

    for (i = 0; i < 4; i++) {
        modelId = Hu3DHookFuncCreate(fn_1_910C);
        obj->mdlId[i] = modelId;
        Hu3DModelCameraSet(modelId, fn_1_1218(i));
        Hu3DModelLayerSet(modelId, 3);
        model = &Hu3DData[modelId];
        list = HuMemDirectMallocNum(HEAP_HEAP, 1 * sizeof(M649_SHADOW *), HU_MEMNUM_OVL);
        model->hookData = list;
        memset(list, 0, 1 * sizeof(M649_SHADOW *));
    }
}

void fn_1_910C(HU3D_MODEL *model, Mtx *mtx)
{
    M649_SHADOW **list = model->hookData;
    s32 i;
    M649_SHADOW *shadow;
    float radius;
    HuVecF pos;
    Mtx mtxTrans;
    s32 j;
    float angle;
    float z;
    float x;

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
    for (i = 0; i < 1; i++) {
        shadow = list[i];
        if (shadow != NULL && shadow->dispF) {
            radius = shadow->radius;
            PSVECAdd(shadow->pos, shadow->ofs, &pos);
            PSMTXTrans(mtxTrans, pos.x, pos.y, pos.z);
            PSMTXConcat(*mtx, mtxTrans, mtxTrans);
            GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 18);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0x80);
            for (j = 0, angle = 0.0f; j < 16; j++, angle += 22.5) {
                x = radius * cos(M_PI * angle / 180.0);
                z = radius * sin(M_PI * angle / 180.0);
                GXPosition3f32(z, 0.0f, x);
                GXColor1u32(0x30);
            }
            GXPosition3f32(0.0f, 0.0f, radius);
            GXColor1u32(0x30);
            GXEnd();
        }
    }
}

void fn_1_941C(OMOBJ *obj)
{
    ANIMDATA **anim = lbl_1_bss_5A0->data;
    s32 i;
    s32 j;
    s16 modelId;
    HU3D_MODEL *model;

    for (i = 0; i < 2; i++) {
        anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_1210(lbl_1_data_538[i]), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (j = 0; j < 16; j++) {
        modelId = Hu3DHookFuncCreate(fn_1_9500);
        obj->mdlId[j + 4] = modelId;
        Hu3DModelLayerSet(modelId, 5);
        model = &Hu3DData[modelId];
        model->hookData = NULL;
    }
}

static const GXColor lbl_1_rodata_320[4] = {
    { 0xFF, 0x00, 0x00, 0x80 },
    { 0x00, 0x00, 0xFF, 0x80 },
    { 0x10, 0xD0, 0x10, 0xC0 },
    { 0xE0, 0x90, 0x00, 0xC0 },
};

void fn_1_9500(HU3D_MODEL *model, Mtx *mtx)
{
    M649_LANE *lane = model->hookData;
    ANIMDATA **anim;
    float size;
    s32 i;
    M649_LANEENTRY *entry;
    float z;
    Mtx mtxTrans;

    if (lane != NULL && lane->animNo >= 0) {
        anim = lbl_1_bss_5A0->data;
        size = 35.0f;
        HuSprTexLoad(anim[lane->animNo], 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
        GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetNumTevStages(1);
        GXSetTevColor(GX_TEVREG0, lbl_1_rodata_320[lane->laneNo]);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        for (i = 0; i < 64; i++) {
            entry = &lane->entry[i];
            if (entry->active) {
                z = entry->z - lane->pos;
                if (!(z < -480.0) && !(z > 480.0)) {
                    PSMTXTrans(mtxTrans, entry->x, entry->y, z);
                    PSMTXConcat(*mtx, mtxTrans, mtxTrans);
                    GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(-size, 0.0f, -size);
                    GXTexCoord2f32(0.0f, 0.0f);
                    GXPosition3f32(size, 0.0f, -size);
                    GXTexCoord2f32(1.0f, 0.0f);
                    GXPosition3f32(size, 0.0f, size);
                    GXTexCoord2f32(1.0f, 1.0f);
                    GXPosition3f32(-size, 0.0f, size);
                    GXTexCoord2f32(0.0f, 1.0f);
                    GXEnd();
                }
            }
        }
    }
}

void fn_1_9934(OMOBJ *obj)
{
    s32 i;
    s16 modelId;
    HU3D_MODEL *model;
    M649_EFFECT *effect;
    s32 size;

    for (i = 0; i < 4; i++) {
        modelId = Hu3DHookFuncCreate(fn_1_9C14);
        obj->mdlId[i + 20] = modelId;
        Hu3DModelCameraSet(modelId, fn_1_1218(i));
        Hu3DModelLayerSet(modelId, 6);
        size = 24 * sizeof(M649_EFFECT);
        effect = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(effect, 0, size);
        model = &Hu3DData[modelId];
        model->hookData = effect;
    }
}

void fn_1_99FC(OMOBJ *obj)
{
    s32 i;
    s16 modelId;
    HU3D_MODEL *model;
    M649_EFFECT *effect;
    s32 j;

    for (i = 0; i < 4; i++) {
        modelId = obj->mdlId[i + 20];
        model = &Hu3DData[modelId];
        effect = model->hookData;
        for (j = 0; j < 24; j++, effect++) {
            switch (effect->mode) {
                case 0:
                    break;
                case 1:
                    effect->mode++;
                    effect->timer = 4;
                    effect->unk10 = 8;
                    effect->dispF = 1;
                    effect->scale = 30.0f;
                    effect->drawPos = effect->pos;
                    effect->color = lbl_1_data_540[effect->score % 7];
                case 2:
                    if (effect->score != 0 && --effect->timer <= 0) {
                        fn_1_A168(i, &effect->pos, effect->speed, effect->score - 1);
                        effect->score = 0;
                    }
                    effect->pos.z -= *effect->speed;
                    effect->drawPos.z -= *effect->speed;
                    effect->drawPos.y += 4.0;
                    effect->scale += 1.0;
                    if ((effect->color.a -= 6) >= 240) {
                        effect->mode = 0;
                        effect->dispF = 0;
                    }
            }
        }
    }
}

static const HuVecF lbl_1_rodata_360[10] = {
    { 0.0f, 0.0f, -1.0f },
    { 0.195928f, 0.0f, -0.396994f },
    { 0.951057f, 0.0f, -0.309017f },
    { 0.391856f, 0.0f, 0.206011f },
    { 0.587785f, 0.0f, 0.809017f },
    { 0.0f, 0.0f, 0.436339f },
    { -0.587785f, 0.0f, 0.809017f },
    { -0.391856f, 0.0f, 0.206011f },
    { -0.951057f, 0.0f, -0.309017f },
    { -0.195928f, 0.0f, -0.396994f },
};

void fn_1_9C14(HU3D_MODEL *model, Mtx *mtx)
{
    ANIMDATA **anim = lbl_1_bss_5A0->data;
    M649_EFFECT *effect = model->hookData;
    s32 starNum = 10;
    s32 ringNum = 16;
    u32 color;
    s32 i;
    HuVecF *pos;
    float scale;
    Mtx mtxScale;
    s32 j;
    const HuVecF *vtx;
    float angle;

    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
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
    for (i = 0; i < 24; i++, effect++) {
        if (effect->mode != 0 && effect->dispF) {
            pos = &effect->drawPos;
            scale = effect->scale;
            color = *(u32 *)&effect->color;
            PSMTXScale(mtxScale, scale, 1.0f, scale);
            PSMTXTransApply(mtxScale, mtxScale, pos->x, pos->y, pos->z);
            PSMTXConcat(*mtx, mtxScale, mtxScale);
            GXLoadPosMtxImm(mtxScale, GX_PNMTX0);
            GXSetLineWidth(48, GX_TO_ZERO);
            GXBegin(GX_LINESTRIP, GX_VTXFMT0, starNum + 1);
            for (j = 0; j < starNum; j++) {
                vtx = &lbl_1_rodata_360[j];
                GXPosition3f32(vtx->x, vtx->y, vtx->z);
                GXColor1u32(color);
            }
            vtx = &lbl_1_rodata_360[0];
            GXPosition3f32(vtx->x, vtx->y, vtx->z);
            GXColor1u32(color);
            GXEnd();
            GXSetLineWidth(36, GX_TO_ZERO);
            GXBegin(GX_LINESTRIP, GX_VTXFMT0, ringNum + 1);
            for (j = 0, angle = 0.0f; j < ringNum + 1; j++, angle += 360.0f / ringNum) {
                GXPosition3f32(sin(M_PI * angle / 180.0), 0.0f, cos(M_PI * angle / 180.0));
                GXColor1u32(color);
            }
            GXEnd();
        }
    }
}

void fn_1_A018(M649_SHADOW *shadow)
{
    OMOBJ *obj;
    s16 modelId;
    HU3D_MODEL *model;
    M649_SHADOW **list;
    M649_SHADOW **slot;
    s32 i;

    if (shadow != NULL) {
        obj = lbl_1_bss_5A0;
        modelId = obj->mdlId[shadow->camNo];
        model = &Hu3DData[modelId];
        list = model->hookData;
        for (slot = list, i = 0; i < 1; i++, slot++) {
            if (*slot == NULL) {
                *slot = shadow;
                break;
            }
        }
    }
}

void fn_1_A0BC(M649_LANE *lane)
{
    OMOBJ *obj;
    s16 modelId;
    HU3D_MODEL *model;

    if (lane != NULL) {
        obj = lbl_1_bss_5A0;
        modelId = obj->mdlId[lane->type + 4];
        model = &Hu3DData[modelId];
        if (model->hookData == NULL) {
            model->hookData = lane;
            Hu3DModelCameraSet(modelId, fn_1_1218(lane->laneNo));
        }
    }
}

void fn_1_A168(s32 playerNo, HuVecF *pos, float *speed, s32 score)
{
    OMOBJ *obj = lbl_1_bss_5A0;
    s16 modelId = obj->mdlId[playerNo + 20];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M649_EFFECT *effect = model->hookData;
    s32 i;

    for (i = 0; i < 24; i++, effect++) {
        if (effect->mode == 0) {
            effect->mode++;
            effect->score = score;
            effect->speed = speed;
            effect->pos = *pos;
            break;
        }
    }
}
