/* @@HEAD@@ */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics, and the
   0.5 and 3.0 of sqrtf are pooled with the file's own constants (.rodata 0x1D0). */
#define _MATH_H
#include "REL/m668DLL/m668.h"
#include "string.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double acos(double x);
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

static inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fabsf(float x)
{
    return fabs(x);
}

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

#include "datadir_enum.h"

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

/* .bss comes out in reverse definition order */
void *lbl_1_bss_644;
void *lbl_1_bss_640;
HuVecF lbl_1_bss_340[64];
HuVecF lbl_1_bss_40[64];
ANIMDATA *lbl_1_bss_3C;
M668_PLAYER *lbl_1_bss_2C[4];
M668_OBJ72CC *lbl_1_bss_28[1];
s32 lbl_1_bss_24;
M668_WORK *lbl_1_bss_20;
s32 lbl_1_bss_18[2];
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;

extern unsigned int lbl_1_data_3C[10];
extern HuVecF lbl_1_data_64[4];
extern HuVecF lbl_1_data_94[2];
extern s32 lbl_1_data_AC;

/* @@PART1@@ */
M668_PLAYER *fn_1_18B4(s32 no)
{
    return lbl_1_bss_2C[no];
}

M668_OBJ72CC *fn_1_18CC(s32 no)
{
    return lbl_1_bss_28[no];
}

void fn_1_18E4(s32 *team)
{
    s32 grpPlayer[4] = { -1, -1, -1, -1 };
    s32 grpNum[4] = { 0, 0, 0, 0 };
    s32 i;

    for (i = 0; i < 4; i++) {
        grpPlayer[GwPlayerConf[i].grpNo] = i;
        grpNum[GwPlayerConf[i].grpNo]++;
    }
    if (grpPlayer[0] == -1 || grpPlayer[1] == -1 || grpPlayer[2] != -1 || grpPlayer[3] != -1 || grpNum[0] != 2 || grpNum[1] != 2) {
        for (i = 0; i < 4; i++) {
            team[i] = i / 2;
        }
    } else {
        for (i = 0; i < 4; i++) {
            team[i] = GwPlayerConf[i].grpNo;
        }
    }
}

void fn_1_1A48(OMOBJ *obj)
{
    M668_WORK *work;
    s32 i;
    s32 j;
    s32 team[4];
    s16 order[2];

    work = obj->data;
    lbl_1_bss_20 = work;
    work->streamNo = -1;
    lbl_1_bss_644 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    memset(lbl_1_bss_644, 0, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0));
    lbl_1_bss_640 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(40, 32, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    memset(lbl_1_bss_640, 0, GXGetTexBufferSize(40, 32, GX_TF_RGB565, GX_FALSE, 0));
    lbl_1_bss_3C = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m668, 0x0F), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_24 = -1;
    lbl_1_bss_18[0] = lbl_1_bss_18[1] = 0;
    fn_1_18E4(team);
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.5f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowCreate(20.0f, 10.0f, 10000.0f);
        Hu3DShadowColSet(64, 0, 0);
        Hu3DShadowPosSet(&pos, &up, &target);
        Hu3DShadowTPLvlSet(0.5f);
    }
    fn_1_178(10, 8, fn_1_6EC8);
    fn_1_178(5, sizeof(M668_STAGE), fn_1_3858);
    fn_1_178(10, 2, fn_1_4508);
    order[0] = rand8() % 2;
    order[1] = rand8() % 2;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_2C[i] = fn_1_178(30, sizeof(M668_PLAYER), fn_1_494C);
        lbl_1_bss_2C[i]->no = i;
        lbl_1_bss_2C[i]->team = team[i];
        lbl_1_bss_2C[i]->unk8 = order[team[i]] + team[i] * 2;
        order[team[i]] = (order[team[i]] + 1) % 2;
    }
    for (i = 0; i < 1; i++) {
        lbl_1_bss_28[i] = fn_1_178(20, sizeof(M668_OBJ72CC), fn_1_72CC);
        lbl_1_bss_28[i]->no = i;
    }
    CharEffectLayerSet(7);
    HuAudFXPlay(2189);
    fn_1_218(obj, fn_1_1FC4);
}

void fn_1_1FC4(OMOBJ *obj)
{
    M668_WORK *work = obj->data;

    if (lbl_1_bss_20->unk0 == 0) {
        if (work->streamNo == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
            work->streamNo = HuAudSStreamPlay(74);
        }
        if (MgSeqModeGet() == 5) {
            fn_1_218(obj, fn_1_2064);
            return;
        }
    }
}

void fn_1_2064(OMOBJ *obj)
{
    M668_WORK *work = obj->data;

    if (lbl_1_bss_20->unk0 == 0) {
        if (lbl_1_bss_18[0] != 0 || lbl_1_bss_18[1] != 0) {
            if (lbl_1_bss_18[0] != 0 && lbl_1_bss_18[1] != 0) {
                lbl_1_bss_24 = rand8() % 2;
            } else {
                lbl_1_bss_24 = (lbl_1_bss_18[0] != 0) ? 1 : 0;
            }
            MgSeqModeNext();
            fn_1_218(obj, fn_1_216C);
            return;
        }
    }
}

void fn_1_216C(OMOBJ *obj)
{
    M668_WORK *work = obj->data;
    s32 winner[4] = { -1, -1, -1, -1 };
    s32 num = 0;
    s32 i;

    if (lbl_1_bss_20->unk0 == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_24 == lbl_1_bss_2C[i]->team) {
                winner[num] = lbl_1_bss_2C[i]->charNo;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[i].mgCoinBonus = 10;
                }
                num++;
            }
        }
        MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        if (work->streamNo != -1) {
            HuAudSStreamFadeOut(work->streamNo, 100);
        }
        fn_1_218(obj, fn_1_22D4);
    }
}

void fn_1_22D4(OMOBJ *obj)
{
    M668_WORK *work = obj->data;

    if (lbl_1_bss_20->unk0 == 0) {
        if (MgSeqModeGet() == 7) {
            MgSeqModeChangeOff();
            fn_1_218(obj, fn_1_2340);
            return;
        }
    }
}

void fn_1_2340(OMOBJ *obj)
{
    M668_WORK *work = obj->data;

    if (lbl_1_bss_20->unk0 == 0) {
        if (lbl_1_bss_8 == 1) {
            MgSeqModeChangeOn();
            MgSeqModeNext();
            fn_1_218(obj, NULL);
            return;
        }
    }
}

void fn_1_23B4(s16 layerNo)
{
    GXColor color = { 0, 0, 0, 255 };
    Mtx mtx;
    Mtx44 proj;

    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    MTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetZMode(GX_FALSE, GX_LESS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetNumTevStages(1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ZERO, GX_LO_NOOP);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(1.0f, 1.0f, 0.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(0.0f, 1.0f, 0.0f);
    GXColor4u8(0, 0, 0, 255);
    GXEnd();
}

void fn_1_27D0(s16 layerNo)
{
    GXColor color = { 0, 0, 0, 255 };
    GXTexObj tex;
    Mtx mtx;
    Mtx44 proj;
    s32 col;

    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(lbl_1_bss_644, GX_TRUE);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    MTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetZMode(GX_FALSE, GX_LESS, GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXInitTexObj(&tex, lbl_1_bss_644, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tex, GX_TEXMAP0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTevStages(1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0625f, 0.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(0.0625f, 0.06666667f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.0f, 0.06666667f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTexGens(0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetNumTevStages(1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    col = 255;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(col, col, col, col);
    GXPosition3f32(0.0625f, 0.0f, 0.0f);
    GXColor4u8(col, col, col, col);
    GXPosition3f32(0.0625f, 0.06666667f, 0.0f);
    GXColor4u8(col, col, col, col);
    GXPosition3f32(0.0f, 0.06666667f, 0.0f);
    GXColor4u8(col, col, col, col);
    GXEnd();
    Hu3DFbCopyExec(0, 0, 40, 32, GX_TF_RGB565, 0, lbl_1_bss_640);
}

void fn_1_2FA0(s16 layerNo)
{
    GXTexObj tex;
    Mtx mtx;
    Mtx44 proj;
    float ofsY[97];
    float ofsX[97];
    s32 i;

    if (lbl_1_data_AC != 0) {
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        GXSetScissor(0, 0, 640, 480);
        MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        MTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetCullMode(GX_CULL_NONE);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetZCompLoc(GX_TRUE);
        GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
        GXSetZMode(GX_FALSE, GX_LESS, GX_FALSE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXInitTexObj(&tex, lbl_1_bss_640, 40, 32, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&tex, GX_TEXMAP0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetNumTevStages(1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        memset(ofsY, 0, sizeof(ofsY));
        if (!omPauseChk()) {
            lbl_1_bss_10++;
        }
        for (i = 0; i < 97; i++) {
            ofsX[i] = 1.5 * sin(4.0 * (0.02617993877991494 * (float)(lbl_1_bss_10 + i))) / 640.0;
            ofsY[i] = -fabsf(4.0 * cos(0.039269908169872414 * (float)(lbl_1_bss_10 + i * 4)) / 480.0);
        }
        GXBegin(GX_QUADS, GX_VTXFMT0, 384);
        for (i = 0; i < 96; i++) {
            GXPosition3f32(ofsX[i + 1], 0.010416667f * (i + 1) + ofsY[i + 1], 0.0f);
            GXTexCoord2f32(0.0f, (i + 1) / 96.0f);
            GXPosition3f32(1.0f + ofsX[i + 1], 0.010416667f * (i + 1) + ofsY[i + 1], 0.0f);
            GXTexCoord2f32(1.0f, (i + 1) / 96.0f);
            GXPosition3f32(1.0f + ofsX[i], 0.010416667f * i + ofsY[i], 0.0f);
            GXTexCoord2f32(1.0f, i / 96.0f);
            GXPosition3f32(ofsX[i], 0.010416667f * i + ofsY[i], 0.0f);
            GXTexCoord2f32(0.0f, i / 96.0f);
        }
        GXEnd();
    }
}

void fn_1_3858(OMOBJ *obj)
{
    M668_STAGE *stage = obj->data;
    HU3D_LIGHTID lightId;
    HuVecF dir;

    stage->colMdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m668, 0x03));
    stage->colMdlId[1] = Hu3DModelCreateData(DATANUM(DATA_m668, 0x05));
    stage->colMdlId[2] = Hu3DModelCreateData(DATANUM(DATA_m668, 0x01));
    Hu3DModelAttrSet(stage->colMdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(stage->colMdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(stage->colMdlId[2], HU3D_ATTR_DISPOFF);
    MgActorColMapInit(stage->colMdlId, 3, 128);
    stage->unk0 = Hu3DModelCreateData(DATANUM(DATA_m668, 0x00));
    Hu3DModelLayerSet(stage->unk0, 0);
    stage->unk2 = Hu3DModelCreateData(DATANUM(DATA_m668, 0x02));
    Hu3DModelLayerSet(stage->unk2, 0);
    Hu3DLayerHookSet(8, fn_1_23B4);
    stage->unk8 = Hu3DModelCreateData(DATANUM(DATA_m668, 0x04));
    Hu3DModelLayerSet(stage->unk8, 1);
    stage->unk10 = Hu3DJointMotionData(stage->unk8, DATANUM(DATA_m668, 0x06));
    Hu3DMotionSet(stage->unk8, stage->unk10);
    Hu3DModelAttrSet(stage->unk8, HU3D_MOTATTR_LOOP);
    stage->unkA = Hu3DModelCreateData(DATANUM(DATA_m668, 0x07));
    Hu3DModelLayerSet(stage->unkA, 1);
    stage->unk12 = Hu3DJointMotionData(stage->unkA, DATANUM(DATA_m668, 0x08));
    Hu3DMotionSet(stage->unkA, stage->unk12);
    Hu3DModelAttrSet(stage->unkA, HU3D_MOTATTR_LOOP);
    Hu3DLayerHookSet(9, fn_1_27D0);
    stage->unk4 = Hu3DModelLink(stage->unk0);
    Hu3DModelLayerSet(stage->unk4, 2);
    stage->unk6 = Hu3DModelLink(stage->unk2);
    Hu3DModelLayerSet(stage->unk6, 2);
    stage->unkC = Hu3DModelLink(stage->unk8);
    Hu3DMotionSet(stage->unkC, stage->unk10);
    Hu3DModelLayerSet(stage->unkC, 5);
    Hu3DModelAttrSet(stage->unkC, HU3D_MOTATTR_LOOP);
    stage->unkE = Hu3DModelLink(stage->unkA);
    Hu3DMotionSet(stage->unkE, stage->unk12);
    Hu3DModelLayerSet(stage->unkE, 5);
    Hu3DModelAttrSet(stage->unkE, HU3D_MOTATTR_LOOP);
    stage->unk18 = Hu3DModelCreateData(DATANUM(DATA_m668, 0x0B));
    Hu3DModelLayerSet(stage->unk18, 2);
    stage->unk1A = Hu3DJointMotionData(stage->unk18, DATANUM(DATA_m668, 0x0C));
    Hu3DMotionSet(stage->unk18, stage->unk1A);
    Hu3DModelAttrSet(stage->unk18, HU3D_MOTATTR_LOOP);
    stage->unk1C = Hu3DModelCreateData(DATANUM(DATA_m668, 0x0D));
    Hu3DModelLayerSet(stage->unk1C, 6);
    stage->unk1E = Hu3DJointMotionData(stage->unk1C, DATANUM(DATA_m668, 0x0E));
    Hu3DMotionSet(stage->unk1C, stage->unk1E);
    Hu3DModelAttrSet(stage->unk1C, HU3D_MOTATTR_LOOP);
    Hu3DLayerHookSet(5, fn_1_2FA0);
    Hu3DLayerHookSet(6, fn_1_2FA0);
    fn_1_2A4(&dir, 0.0f, -1000.0f, -1000.0f);
    fn_1_4DC(&dir, &dir);
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, dir.x, dir.y, dir.z, 255, 255, 255);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DAmbColorSet(0.75f, 0.75f, 0.75f);
    Hu3DModelShadowMapSet(stage->unk6);
    Hu3DModelShadowMapSet(stage->unkC);
    fn_1_218(obj, fn_1_3CB8);
}

void fn_1_3CB8(OMOBJ *obj)
{
    M668_WORK *work = obj->data;

    if (lbl_1_bss_20->unk0 != 0) {
        return;
    }
}

void fn_1_3CE4(s16 layerNo)
{
    GXTexObj tex;
    Mtx mtx;
    Mtx44 proj;
    HuVec2f st;
    s32 i;
    float size;
    float x;
    float y;

    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(lbl_1_bss_644, GX_FALSE);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    MTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetZMode(GX_FALSE, GX_LESS, GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    {
        GXColor color = { 255, 255, 255, 255 };
        HuSprTexLoad(lbl_1_bss_3C, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    }
    GXInitTexObj(&tex, lbl_1_bss_644, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tex, GX_TEXMAP1);
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    if (!omPauseChk()) {
        lbl_1_bss_14++;
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 256);
    for (i = 0; i < 64; i++) {
        size = 0.125f;
        x = lbl_1_bss_340[i].x + 0.1f * sin(0.017453292519943295 * (lbl_1_bss_14 + i * 5));
        y = lbl_1_bss_340[i].y;
        if (!omPauseChk()) {
            lbl_1_bss_340[i].y -= 0.004f;
        }
        if (lbl_1_bss_340[i].y < -size) {
            lbl_1_bss_340[i].y = 1.0f + size;
        }
        st.x = lbl_1_bss_40[i].x;
        st.y = lbl_1_bss_40[i].y;
        GXPosition3f32(x, y, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXTexCoord2f32(x + st.x, y + st.y);
        GXPosition3f32(x + size, y, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXTexCoord2f32(st.x + (x + size), y + st.y);
        GXPosition3f32(x + size, y + size, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXTexCoord2f32(st.x + (x + size), st.y + (y + size));
        GXPosition3f32(x, y + size, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXTexCoord2f32(x + st.x, st.y + (y + size));
    }
    GXEnd();
}

/* @@PART2@@ */
void fn_1_4508(OMOBJ *obj)
{
    void *work = obj->data;
    s32 i;
    if (!lbl_1_bss_20->unk0) {
        for (i = 0; i < 64; i++) {
            lbl_1_bss_340[i].x = fn_1_16B4(-0.125f, 1.125f);
            lbl_1_bss_340[i].y = fn_1_16B4(-0.125f, 1.125f);
            lbl_1_bss_340[i].z = 0.0f;
            lbl_1_bss_40[i].x = fn_1_16B4(-0.005f, 0.005f);
            lbl_1_bss_40[i].y = fn_1_16B4(-0.005f, 0.005f);
            lbl_1_bss_40[i].z = 0.0f;
        }
        Hu3DCameraLayerHookSet(HU3D_CAM0, 15, fn_1_3CE4);
        fn_1_218(obj, NULL);
    }
}

void fn_1_468C(M668_PLAYER *work, float angle, float rate, float speed)
{
    HuVecF dirA;
    HuVecF dirB;
    float cur;
    float diff;
    float cross;
    float rot;

    work->player->actor->rotY = fmodf(work->player->actor->rotY, 360.0);
    cur = M_PI * (work->player->actor->rotY / 180.0f);
    fn_1_2A4(&dirA, sin(angle), 0.0f, cos(angle));
    fn_1_2A4(&dirB, sin(cur), 0.0f, cos(cur));
    diff = fn_1_220(fn_1_404(&dirA, &dirB));
    cross = dirA.x * dirB.z - dirA.z * dirB.x;
    rot = cur;
    if (cross >= 0.0f) {
        rot += diff * rate;
    } else if (cross < 0.0f) {
        rot -= diff * rate;
    }
    while (rot > 2 * M_PI) {
        rot -= 2 * M_PI;
    }
    while (rot < -2 * M_PI) {
        rot += 2 * M_PI;
    }
    work->player->actor->rotY = 180.0f * rot / M_PI;
    fn_1_2A4(&work->player->actor->vel, 0.0f, 0.0f, speed);
}

void fn_1_494C(OMOBJ *obj)
{
    M668_PLAYER *work;
    s32 i;
    M668_PLAYER *other;

    work = obj->data;
    work->charNo = GwPlayerConf[work->no].charNo;
    work->state = 0;
    work->jumpFlag = 0;
    for (i = 0; i < 4; i++) {
        if (i != work->no) {
            other = lbl_1_bss_2C[i];
            if (work->team == other->team) {
                work->mateNo = i;
            }
        }
    }
    work->startPos = lbl_1_data_64[work->unk8];
    {
        MGACTOR_PARAM param = { 0 };
        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = work->no;
        param.type = 0;
        param.attr = 0;
        param.correctHookParam = 0;
        param.narrowHook = NULL;
        param.correctHook = NULL;
        work->player = MgPlayerCreate(work->no, &param, 2, 1, 0x23, lbl_1_data_3C);
        MgPlayerComStkOn(work->player);
        MgPlayerVibrateCreate(work->player);
        Hu3DModelLayerSet(work->player->actor->mdlId, 7);
        MgActorColMaskSet(work->player->actor, 7);
        Hu3DModelShadowSet(work->player->actor->mdlId);
        work->oldPos = lbl_1_data_64[work->unk8];
        work->pos = work->oldPos;
        MgActorPosSet(work->player->actor, &work->pos);
        work->dir = (rand8() % 2) ? -1.0f : 1.0f;
        fn_1_218(obj, fn_1_4BFC);
    }
}

void fn_1_4BFC(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
            fn_1_218(obj, fn_1_4C64);
            return;
        }
    }
}

void fn_1_4C64(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        if (work->jumpFlag && !MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
            MgActorVelYSet(work->player->actor, (work->player->actor->gravity)
                ? work->player->actor->gravity
                    + work->player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (30000.0f / work->player->actor->gravity))) / 2.0f)
                : 0.0f);
        }
        if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
            work->state = 1;
            if (GwPlayerConf[work->no].type != 0) {
                fn_1_218(obj, fn_1_54CC);
                return;
            }
            MgPlayerComStkOff(work->player);
            fn_1_218(obj, fn_1_4EE8);
            return;
        }
    }
}

void fn_1_4EE8(OMOBJ *obj)
{
    M668_PLAYER *work;
    M668_OBJ72CC *bar;
    float pan;
    s32 colMesh;

    work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        if (lbl_1_bss_24 != -1) {
            MgPlayerComStkOn(work->player);
        }
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        work->oldPos = work->pos;
        MgActorPosGet(work->player->actor, &work->pos);
        if (MgActorColMeshGet(work->player->actor, (u32 *)&colMesh) && colMesh == 1) {
            work->state = 3;
            MgPlayerDespawn(work->player);
            if (fn_1_18B4(work->mateNo)->state != 1 && lbl_1_bss_24 == -1) {
                lbl_1_bss_18[work->team] = 1;
            }
            fn_1_218(obj, fn_1_6778);
            return;
        }
        if (work->state == 2) {
            HuVecF down = { 0.0f, -1.0f, 0.0f };
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            HuVecF pos;
            HuVecF center;
            HuVecF dir;
            HuVecF pos2D;
            fn_1_2A4(&center, 0.0f, 0.0f, 0.0f);
            MgActorPosGet(work->player->actor, &pos);
            fn_1_4A4(&dir, &pos, &center);
            fn_1_4DC(&dir, &dir);
            fn_1_434(&work->vel, &dir, &down);
            fn_1_46C(&work->vel, &work->vel, &up);
            fn_1_4DC(&work->vel, &work->vel);
            fn_1_46C(&work->vel, &work->vel, &up);
            fn_1_4DC(&work->vel, &work->vel);
            bar = fn_1_18CC(work->barNo);
            fn_1_6BC(&work->vel, &work->vel, 20.0f * ((bar->speedMul < 1.0f) ? 1.0f : bar->speedMul));
            work->vel.x *= (bar->speed > 0.0f) ? 1 : -1;
            work->vel.z *= (bar->speed > 0.0f) ? 1 : -1;
            if (work->vel.z > 0.0f) {
                work->vel.z = -work->vel.z;
            }
            MgPlayerDespawn(work->player);
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[5], 0.0f, 4.0f, 0);
            Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 180.0f * atan2f(work->vel.x, work->vel.z) / M_PI, 0.0f);
            if (fn_1_18B4(work->mateNo)->state != 1 && lbl_1_bss_24 == -1) {
                lbl_1_bss_18[work->team] = 1;
            }
            omVibrate(work->no, 20, 30, 0);
            Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2D);
            pan = 64.0f * (pos2D.x / 576.0f);
            pan = (pan < 0.0f) ? 0.0f : ((pan > 64.0f) ? 64.0f : pan);
            pan += 32.0f;
            HuAudFXPlayPan(0x88C, pan);
            CharFXPlayPan(work->charNo, 0x240, pan);
            fn_1_218(obj, fn_1_664C);
            return;
        }
    }
}

void fn_1_54CC(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    s16 comDif = GwPlayerConf[work->no].comDif;
    float jumpTbl[4] = { 7.0f, 5.0f, 3.0f, 1.0f };
    HuVecF toMate;
    HuVecF toBase;
    HuVecF toBase2;
    HuVecF side;
    HuVecF target;
    s32 i;
    s32 colMesh;
    float dist;
    float dist2;
    float angSpeed;
    float ofs;
    float cross;
    float pan;

    if (!lbl_1_bss_20->unk0) {
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        work->oldPos = work->pos;
        MgActorPosGet(work->player->actor, &work->pos);
        if (100.0f * frandf() < 1.0f) {
            work->dir = -work->dir;
        }
        if (lbl_1_bss_24 != -1) {
            MgPlayerComStkOn(work->player);
        } else if (!MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
            fn_1_4A4(&toMate, &work->pos, &fn_1_18B4(work->mateNo)->pos);
            dist = fn_1_4DC(&toMate, &toMate);
            if (dist <= 100.0f) {
                fn_1_4A4(&toBase, &lbl_1_data_94[work->team], &work->pos);
                fn_1_4DC(&toBase, &toBase);
                fn_1_46C(&toMate, &toMate, &toBase);
                fn_1_468C(work, atan2f(toMate.x, toMate.z), 0.1f, 7.0f);
            } else {
                fn_1_2A4(&side, 0.0f, work->dir, 0.0f);
                fn_1_4A4(&toBase2, &lbl_1_data_94[work->team], &work->pos);
                dist2 = fn_1_4DC(&toBase2, &toBase2);
                fn_1_434(&target, &side, &toBase2);
                fn_1_6BC(&toBase2, &toBase2, -(200.0f - dist2) / 7.0f);
                fn_1_46C(&target, &target, &toBase2);
                fn_1_4DC(&target, &target);
                fn_1_468C(work, atan2f(target.x, target.z), 0.1f, 7.0f);
            }
        }
        if (!MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
            work->jumpFlag = 0;
            for (i = 0; i < 1; i++) {
                s32 ofsTbl[4] = { 19, 21, 23, 25 };
                M668_OBJ72CC *bar;
                bar = fn_1_18CC(i);
                angSpeed = (M_PI / 180.0) * (bar->speed * bar->speedMul);
                ofs = angSpeed * ofsTbl[comDif];
                {
                    HuVecF zero = { 0.0f, 0.0f, 0.0f };
                    HuVecF barDir;
                    HuVecF barDirOfs;
                    HuVecF pos;
                    HuVecF dir;
                    fn_1_2A4(&barDir, sin(bar->angle), 0.0f, cos(bar->angle));
                    fn_1_2A4(&barDirOfs, sin(bar->angle + ofs), 0.0f, cos(bar->angle + ofs));
                    MgActorPosGet(work->player->actor, &pos);
                    if (pos.y > 150.0f) {
                        continue;
                    }
                    pos.y = 0.0f;
                    fn_1_4A4(&dir, &pos, &zero);
                    fn_1_4DC(&dir, &dir);
                    cross = bar->speed * (barDir.x * dir.z - barDir.z * dir.x);
                    if (cross < 0.0f) {
                        if (fn_1_404(&barDir, &dir) > 0.0f) {
                            if (fn_1_404(&barDir, &dir) >= fn_1_404(&barDir, &barDirOfs)) {
                                work->jumpFlag = 1;
                                break;
                            }
                        }
                    }
                }
            }
            if (work->jumpFlag) {
                float heightTbl[4] = { 300.0f, 270.0f, 250.0f, 220.0f };
                float missTbl[4] = { 80.0f, 64.0f, 32.0f, 0.0f };
                if (100.0f * frandf() >= missTbl[comDif]) {
                    MgActorVelYSet(work->player->actor, (work->player->actor->gravity)
                        ? work->player->actor->gravity
                            + work->player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * ((100.0f * heightTbl[comDif]) / work->player->actor->gravity))) / 2.0f)
                        : 0.0f);
                }
            }
        }
        if (MgActorColMeshGet(work->player->actor, (u32 *)&colMesh) && colMesh == 1) {
            work->state = 3;
            MgPlayerDespawn(work->player);
            if (fn_1_18B4(work->mateNo)->state != 1 && lbl_1_bss_24 == -1) {
                lbl_1_bss_18[work->team] = 1;
            }
            fn_1_218(obj, fn_1_6778);
            return;
        }
        if (work->state == 2) {
            HuVecF down = { 0.0f, -1.0f, 0.0f };
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            HuVecF pos;
            HuVecF center;
            HuVecF dir;
            HuVecF pos2D;
            M668_OBJ72CC *bar;
            fn_1_2A4(&center, 0.0f, 0.0f, 0.0f);
            MgActorPosGet(work->player->actor, &pos);
            fn_1_4A4(&dir, &pos, &center);
            fn_1_4DC(&dir, &dir);
            fn_1_434(&work->vel, &dir, &down);
            fn_1_46C(&work->vel, &work->vel, &up);
            fn_1_4DC(&work->vel, &work->vel);
            fn_1_46C(&work->vel, &work->vel, &up);
            fn_1_4DC(&work->vel, &work->vel);
            bar = fn_1_18CC(work->barNo);
            fn_1_6BC(&work->vel, &work->vel, 20.0f * ((bar->speedMul < 1.0f) ? 1.0f : bar->speedMul));
            work->vel.x *= (bar->speed > 0.0f) ? 1 : -1;
            work->vel.z *= (bar->speed > 0.0f) ? 1 : -1;
            if (work->vel.z > 0.0f) {
                work->vel.z = -work->vel.z;
            }
            MgPlayerDespawn(work->player);
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[5], 0.0f, 4.0f, 0);
            Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 180.0f * atan2f(work->vel.x, work->vel.z) / M_PI, 0.0f);
            if (fn_1_18B4(work->mateNo)->state != 1 && lbl_1_bss_24 == -1) {
                lbl_1_bss_18[work->team] = 1;
            }
            Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2D);
            pan = 64.0f * (pos2D.x / 576.0f);
            pan = (pan < 0.0f) ? 0.0f : ((pan > 64.0f) ? 64.0f : pan);
            pan += 32.0f;
            HuAudFXPlayPan(0x88C, pan);
            CharFXPlayPan(work->charNo, 0x240, pan);
            fn_1_218(obj, fn_1_664C);
            return;
        }
    }
}

void fn_1_664C(OMOBJ *obj)
{
    M668_PLAYER *work;
    HuVecF pos;

    work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosGet(work->player->actor->mdlId, &pos);
        if (pos.y <= -200.0f) {
            pos.y = -200.0f;
            Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
            work->state = 3;
            fn_1_218(obj, fn_1_6778);
            return;
        }
        fn_1_46C(&pos, &pos, &work->vel);
        Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
    }
}

void fn_1_6778(OMOBJ *obj)
{
    M668_PLAYER *work;
    HuVecF pos;
    HuVecF center;
    HuVecF dir;

    work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        fn_1_2A4(&center, 0.0f, 0.0f, 0.0f);
        Hu3DModelPosGet(work->player->actor->mdlId, &pos);
        fn_1_4A4(&dir, &pos, &center);
        fn_1_4DC(&dir, &dir);
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[8], 0.0f, 0.0f, 0x40000001);
        work->vel.x = 7.0f * dir.x;
        work->vel.y = 30.0f;
        work->vel.z = 7.0f * dir.z;
        if (work->vel.z > 0.0f) {
            work->vel.z = -work->vel.z;
        }
        omVibrate(work->no, 30, 30, 0);
        fn_1_218(obj, fn_1_6924);
    }
}

void fn_1_6924(OMOBJ *obj)
{
    M668_PLAYER *work;
    HuVecF pos;
    HuVecF dir;
    HuVecF vel;
    float len;
    s32 i;
    float dist;
    float velY;
    float power;

    work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        Hu3DModelPosGet(work->player->actor->mdlId, &pos);
        fn_1_46C(&pos, &pos, &work->vel);
        for (i = 0; i < 2; i++) {
            fn_1_4A4(&dir, &pos, &lbl_1_data_94[i]);
            dist = fn_1_4DC(&dir, &dir);
            if (dist <= 350.0f) {
                velY = work->vel.y;
                work->vel.y = 0.0f;
                len = fn_1_4DC(&work->vel, &work->vel);
                vel = work->vel;
                power = fabsf(2.0f * fn_1_404(&work->vel, &dir));
                work->vel.x += work->vel.x + dir.x * power;
                work->vel.y = 0.0f;
                work->vel.z += work->vel.z + dir.z * power;
                fn_1_4DC(&work->vel, &work->vel);
                fn_1_6BC(&work->vel, &work->vel, 7.0f);
                work->vel.y += velY;
                fn_1_6BC(&dir, &dir, 351.0f);
                fn_1_46C(&pos, &lbl_1_data_94[i], &dir);
                break;
            }
        }
        Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
        if (pos.y < -180.0f && work->vel.y < 0.0f) {
            work->vel.y = 0.8f * -work->vel.y;
        }
    }
}

void fn_1_6C24(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        work->timer = 0;
        MgPlayerDespawn(work->player);
        Hu3DModelPosSetV(work->player->actor->mdlId, &lbl_1_data_64[work->unk8]);
        Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(work->player->actor->mdlId, 1.0f, 1.0f, 1.0f);
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[0], 0.0f, 0.0f, 0x40000001);
        Hu3DModelScaleSet(work->player->actor->mdlId, 1.0f, 1.0f, 1.0f);
        work->timer = 0;
        if (lbl_1_bss_24 == work->team) {
            fn_1_218(obj, fn_1_6DF8);
            return;
        }
        Hu3DModelAttrSet(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_218(obj, NULL);
    }
}

void fn_1_6DF8(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        if (work->timer++ >= 60) {
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[6], 0.0f, 4.0f, 0);
            fn_1_218(obj, NULL);
            return;
        }
    }
}

void fn_1_6E9C(OMOBJ *obj)
{
    void *work = obj->data;
    if (!lbl_1_bss_20->unk0) { (void)0; }
}

void fn_1_6EC8(OMOBJ *obj)
{
    M668_CAMERA *work;
    HuVecF target;
    HuVecF pos;
    HuVecF up;

    work = obj->data;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 40.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->motId = Hu3DMotionCreate(HuDataSelHeapReadNum(DATANUM(DATA_m668, 0x0A), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlId = Hu3DModelCameraCreate(work->motId, HU3D_CAM0);
    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    Hu3DModelKill(work->mdlId);
    Hu3DCameraPosSetV(HU3D_CAM0, &pos, &up, &target);
    work->mdlId = Hu3DModelCameraCreate(work->motId, HU3D_CAM0);
    Hu3DCameraMotionStart(work->mdlId, HU3D_CAM0);
    fn_1_218(obj, fn_1_7014);
}

void fn_1_7014(OMOBJ *obj)
{
    M668_CAMERA *work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
            Hu3DModelKill(work->mdlId);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            work->timer = 0;
            fn_1_218(obj, fn_1_70A0);
            return;
        }
    }
}

void fn_1_70A0(OMOBJ *obj)
{
    M668_CAMERA *work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        if (work->timer++ >= 60) {
            HuVecF posTbl[2] = { { -550.0f, 200.0f, 950.0f }, { 550.0f, 200.0f, 950.0f } };
            HuVecF targetTbl[2] = { { -550.0f, 200.0f, 0.0f }, { 550.0f, 200.0f, 0.0f } };
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            Hu3DCameraPerspectiveSet(HU3D_CAM0, 40.0f, 20.0f, 15000.0f, 1.2f);
            Hu3DCameraPosSetV(HU3D_CAM0, &posTbl[lbl_1_bss_24], &up, &targetTbl[lbl_1_bss_24]);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
            work->timer = 0;
            lbl_1_bss_C = 1;
            fn_1_218(obj, fn_1_7240);
            return;
        }
    }
}

void fn_1_7240(OMOBJ *obj)
{
    M668_CAMERA *work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        if (work->timer++ >= 60) {
            lbl_1_bss_8++;
            fn_1_218(obj, NULL);
            return;
        }
    }
}

void fn_1_72CC(OMOBJ *obj)
{
    M668_OBJ72CC *work;
    s32 i;

    work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        work->speedMul = 1.0f;
        work->speed = 1.5f;
        if (rand8() % 2 == 1) {
            work->speed *= -1.0f;
        }
        work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m668, 0x09));
        Hu3DModelLayerSet(work->mdlId, 0);
        Hu3DModelPosSet(work->mdlId, 0.0f, 0.0f, 0.0f);
        work->linkMdlId = Hu3DModelLink(work->mdlId);
        Hu3DModelLayerSet(work->linkMdlId, 2);
        Hu3DModelLayerSet(work->linkMdlId, 6);
        work->angle = (M_PI / 180.0) * (10.0f * work->no);
        for (i = 0; i < 16; i++) {
            work->hist[i] = work->angle;
        }
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        Hu3DModelRotSet(work->linkMdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        Hu3DModelShadowSet(work->linkMdlId);
        fn_1_218(obj, fn_1_7508);
    }
}

void fn_1_7508(OMOBJ *obj)
{
    M668_OBJ72CC *work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
            work->seNo = HuAudFXPlay(0x88E);
            HuAudFXPitchSet(work->seNo, 2000);
            fn_1_218(obj, fn_1_758C);
            return;
        }
    }
}

void fn_1_758C(OMOBJ *obj)
{
    M668_OBJ72CC *work = obj->data;
    float speed = (M_PI / 180.0) * (work->speed * work->speedMul);
    s32 i;
    s32 j;
    M668_PLAYER *player;
    float width;
    float midAngle;

    if (!lbl_1_bss_20->unk0) {
        for (i = 15; i >= 1; i--) {
            work->hist[i] = work->hist[i - 1];
        }
        work->hist[0] = work->angle;
        work->angle += speed;
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        Hu3DModelRotSet(work->linkMdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        {
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            HuVecF down = { 0.0f, -1.0f, 0.0f };
            HuVecF dirA;
            HuVecF dirB;
            HuVecF mid;
            M668_SPHERE planeA;
            M668_SPHERE planeB;
            HuVecF center = { 0.0f, 0.0f, 0.0f };
            HuVecF dir;
            M668_SPHERE sphere;
            width = 25.0f * speed;
            if (speed > 0.0f) {
                fn_1_2A4(&dirA, sin(work->angle), 0.0f, cos(work->angle));
                fn_1_2A4(&dirB, sin(work->angle + width), 0.0f, cos(work->angle + width));
            } else {
                fn_1_2A4(&dirB, sin(work->angle), 0.0f, cos(work->angle));
                fn_1_2A4(&dirA, sin(work->angle + width), 0.0f, cos(work->angle + width));
            }
            fn_1_434(&planeA.pos, &dirA, &up);
            fn_1_434(&planeB.pos, &dirB, &down);
            planeA.radius = 25.0f;
            planeB.radius = 25.0f;
            midAngle = work->angle + 0.5f * width;
            fn_1_2A4(&mid, sin(midAngle), 0.0f, cos(midAngle));
            fn_1_6BC(&mid, &mid, -100.0f);
            fn_1_46C(&center, &center, &mid);
            fn_1_4DC(&mid, &mid);
            for (j = 0; j < 4; j++) {
                player = fn_1_18B4(j);
                sphere.pos = player->pos;
                sphere.radius = 40.0f;
                fn_1_4A4(&dir, &center, &player->pos);
                fn_1_4DC(&dir, &dir);
                if (fn_1_404(&dir, &mid) > 0.0f && fn_1_1844(&planeA, &sphere) && fn_1_1844(&planeB, &sphere)
                    && player->pos.y < 100.0f) {
                    player->jumpFlag = 1;
                } else {
                    player->jumpFlag = 0;
                }
            }
            if (work->angle >= 2 * M_PI || work->angle <= -2 * M_PI) {
                for (i = 15; i >= 1; i--) {
                    work->hist[i] = work->hist[i - 1];
                }
                work->hist[0] = work->angle;
                work->angle = 0.0f;
                Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
                Hu3DModelRotSet(work->linkMdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
                HuAudFXStop(work->seNo);
                fn_1_218(obj, fn_1_7B30);
                return;
            }
        }
    }
}

void fn_1_7B30(OMOBJ *obj)
{
    M668_OBJ72CC *work = obj->data;
    s32 i;
    if (!lbl_1_bss_20->unk0) {
        for (i = 15; i >= 1; i--) {
            work->hist[i] = work->hist[i - 1];
        }
        work->hist[0] = work->angle;
        if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
            work->seNo = HuAudFXPlay(0x88E);
            fn_1_218(obj, fn_1_7BE8);
            return;
        }
    }
}

void fn_1_7BE8(OMOBJ *obj)
{
    M668_OBJ72CC *work;
    float speed;
    s16 pitch;
    s32 i;
    s32 j;
    M668_PLAYER *player;
    float width;
    float midAngle;

    work = obj->data;
    if (!lbl_1_bss_20->unk0) {
        speed = (M_PI / 180.0) * (work->speed * work->speedMul);
        if (lbl_1_bss_24 == -1) {
            work->speedMul += 0.004f;
        } else {
            work->speedMul += -work->speedMul / 10.0f;
            if (work->speedMul < 0.0f) {
                work->speedMul = 0.0f;
            }
        }
        if (work->speedMul > 0.01f) {
            pitch = 2000.0f + 1000.0f * work->speedMul;
            if (pitch > 0x2000) {
                pitch = 0x2000;
            }
            HuAudFXPitchSet(work->seNo, pitch);
        } else if (work->seNo != -1) {
            HuAudFXStop(work->seNo);
            work->seNo = -1;
        }
        for (i = 15; i >= 1; i--) {
            work->hist[i] = work->hist[i - 1];
        }
        work->hist[0] = work->angle;
        work->angle += speed;
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        Hu3DModelRotSet(work->linkMdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        {
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            HuVecF down = { 0.0f, -1.0f, 0.0f };
            HuVecF dirA;
            HuVecF dirB;
            HuVecF mid;
            M668_SPHERE planeA;
            M668_SPHERE planeB;
            HuVecF center = { 0.0f, 0.0f, 0.0f };
            HuVecF dir;
            M668_SPHERE sphere;
            width = 3.0f * speed;
            if (speed > 0.0f) {
                fn_1_2A4(&dirA, sin(work->angle), 0.0f, cos(work->angle));
                fn_1_2A4(&dirB, sin(work->angle + width), 0.0f, cos(work->angle + width));
            } else {
                fn_1_2A4(&dirB, sin(work->angle), 0.0f, cos(work->angle));
                fn_1_2A4(&dirA, sin(work->angle + width), 0.0f, cos(work->angle + width));
            }
            fn_1_434(&planeA.pos, &dirA, &up);
            fn_1_434(&planeB.pos, &dirB, &down);
            planeA.radius = 25.0f;
            planeB.radius = 25.0f;
            midAngle = work->angle + 0.5f * width;
            fn_1_2A4(&mid, sin(midAngle), 0.0f, cos(midAngle));
            fn_1_6BC(&mid, &mid, -100.0f);
            fn_1_46C(&center, &center, &mid);
            fn_1_4DC(&mid, &mid);
            for (j = 0; j < 4; j++) {
                player = fn_1_18B4(j);
                if (player->state == 1) {
                    sphere.pos = player->pos;
                    sphere.radius = 40.0f;
                    fn_1_4A4(&dir, &center, &player->pos);
                    fn_1_4DC(&dir, &dir);
                    if (fn_1_404(&dir, &mid) > 0.0f && fn_1_1844(&planeA, &sphere) && fn_1_1844(&planeB, &sphere)
                        && player->pos.y < 100.0f) {
                        player->state = 2;
                        player->barNo = work->no;
                    }
                }
            }
            if (lbl_1_bss_C) {
                Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->linkMdlId, HU3D_ATTR_DISPOFF);
                fn_1_218(obj, NULL);
                return;
            }
        }
    }
}
/* @@END@@ */
