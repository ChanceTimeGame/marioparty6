/* @@HEAD@@ */
#include "REL/m668DLL/m668.h"
#include "string.h"
#include "math.h"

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

s32 lbl_1_data_3C[10] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mario, 0x17),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mariomot, 0x14),
    0,
};

HuVecF lbl_1_data_64[4] = {
    { -650.0f, 0.0f, 0.0f },
    { -450.0f, 0.0f, 0.0f },
    { 450.0f, 0.0f, 0.0f },
    { 650.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_94[2] = {
    { -550.0f, 0.0f, 0.0f },
    { 550.0f, 0.0f, 0.0f },
};

s32 lbl_1_data_AC = 1;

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
/* @@END@@ */
