/* The monitor that shows a minigame's picture, or its movie */
#include "REL/mgmrenshodll/mgmrensho.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/memory.h"
#include "game/thpmain.h"
#include "math.h"

#include "datadir_enum.h"

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

#define SCREEN_W 284
#define SCREEN_H 256

/* .bss comes out in reverse definition order */
HU3D_MODELID lbl_1_bss_A4;
HUSPR_GROUPID lbl_1_bss_A2;
s16 lbl_1_bss_A0;
ANIMDATA *lbl_1_bss_9C;
ANIMDATA *lbl_1_bss_98;
void *lbl_1_bss_94;
MG_DATA *lbl_1_bss_90;
ANIMDATA **lbl_1_bss_8C;
s16 lbl_1_bss_88;
ANIMDATA *lbl_1_bss_84;
u8 lbl_1_bss_2[128];
s16 lbl_1_bss_0;

HU3D_MODELID fn_1_0(s16 mgNo, s16 time, HuVecF *pos)
{
    void *data;
    HUSPRID sprId;

    lbl_1_bss_A0 = time;
    lbl_1_bss_A4 = Hu3DHookFuncCreate(fn_1_898);
    Hu3DModelCameraSet(lbl_1_bss_A4, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_A4, 5);
    Hu3DModelPosSetV(lbl_1_bss_A4, pos);
    Hu3DModelScaleSet(lbl_1_bss_A4, 1.0f, 1.0f, 1.0f);
    lbl_1_bss_9C = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mgmrensho, 0x19), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A2 = HuSprGrpCreate(1);
    if (mgNo != -1) {
        lbl_1_bss_90 = &MgDataTbl[mgNo];
        data = HuDataReadNumHeapShortForce(lbl_1_bss_90->instPic[time][0], HU_MEMNUM_OVL, HEAP_MODEL);
        lbl_1_bss_98 = HuSprAnimRead(data);
        sprId = HuTHPSprCreateVol(lbl_1_bss_90->movie[time][0], 1, 100, 0.0f);
        HuSprGrpMemberSet(lbl_1_bss_A2, 0, sprId);
        HuSprGrpDrawNoSet(lbl_1_bss_A2, 127);
        HuSprPosSet(lbl_1_bss_A2, 0, 128.0f, 128.0f);
    }
    else {
        lbl_1_bss_90 = NULL;
        data = HuDataReadNumHeapShortForce(DATANUM(DATA_mgmrensho, 0x19), HU_MEMNUM_OVL, HEAP_MODEL);
        lbl_1_bss_98 = HuSprAnimRead(data);
    }
    lbl_1_bss_94 = HuMemDirectMallocNum(HEAP_HEAP, GXGetTexBufferSize(SCREEN_W, SCREEN_H, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    Hu3DCameraLayerHookSet(HU3D_CAM0, 0, fn_1_854);
    return lbl_1_bss_A4;
}

void fn_1_2A4(s16 num, u8 *mgList)
{
    s16 i;

    lbl_1_bss_88 = 0;
    lbl_1_bss_0 = num;
    lbl_1_bss_8C = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(ANIMDATA *) * 2, HU_MEMNUM_OVL);
    for (i = 0; i < lbl_1_bss_0; i++) {
        lbl_1_bss_2[i] = mgList[i];
        lbl_1_bss_8C[i * 2] = HuSprAnimRead(HuDataReadNumHeapShortForce(MgDataTbl[lbl_1_bss_2[i]].instPic[MG_TIME_DAY][0], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_8C[i * 2 + 1] = HuSprAnimRead(HuDataReadNumHeapShortForce(MgDataTbl[lbl_1_bss_2[i]].instPic[MG_TIME_NIGHT][0], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    lbl_1_bss_2[i] = 255;
    lbl_1_bss_84 = lbl_1_bss_98;
}

void fn_1_43C(void)
{
    s16 time;

    HuTHPClose();
    time = frandmod(2);
    lbl_1_bss_98 = lbl_1_bss_8C[time + lbl_1_bss_88 * 2];
    lbl_1_bss_88++;
    if (lbl_1_bss_0 <= lbl_1_bss_88) {
        lbl_1_bss_88 = 0;
    }
}

void fn_1_4F8(void)
{
    s16 i;

    if (lbl_1_bss_0 > 0) {
        for (i = 0; i < lbl_1_bss_0; i++) {
            HuSprAnimKill(lbl_1_bss_8C[i * 2]);
            HuSprAnimKill(lbl_1_bss_8C[i * 2 + 1]);
        }
        HuMemDirectFree(lbl_1_bss_8C);
        lbl_1_bss_0 = 0;
        lbl_1_bss_8C = NULL;
    }
    lbl_1_bss_98 = lbl_1_bss_84;
}

void fn_1_5E0(s16 mgNo, s16 time)
{
    ANIMDATA *animOld;
    void *data;

    HuTHPClose();
    HuSprGrpMemberKill(lbl_1_bss_A2, 0);
    animOld = lbl_1_bss_98;
    if (mgNo != -1) {
        lbl_1_bss_A0 = time;
        lbl_1_bss_90 = &MgDataTbl[mgNo];
        data = HuDataReadNumHeapShortForce(lbl_1_bss_90->instPic[time][0], HU_MEMNUM_OVL, HEAP_MODEL);
    }
    else {
        lbl_1_bss_90 = NULL;
        data = HuDataReadNumHeapShortForce(DATANUM(DATA_mgmrensho, 0x19), HU_MEMNUM_OVL, HEAP_MODEL);
    }
    lbl_1_bss_98 = HuSprAnimRead(data);
    HuSprAnimKill(animOld);
}

void fn_1_6F4(void)
{
    HUSPRID sprId;

    HuTHPClose();
    HuSprGrpMemberKill(lbl_1_bss_A2, 0);
    while (HuTHPProcCheck()) {
        HuPrcVSleep();
    }
    if (lbl_1_bss_90) {
        sprId = HuTHPSprCreateVol(lbl_1_bss_90->movie[lbl_1_bss_A0][0], 1, 100, 0.0f);
        HuSprGrpMemberSet(lbl_1_bss_A2, 0, sprId);
        HuSprGrpDrawNoSet(lbl_1_bss_A2, 127);
        HuSprPosSet(lbl_1_bss_A2, 0, 128.0f, 128.0f);
    }
}

void fn_1_7F0(void)
{
    HuTHPClose();
    while (HuTHPProcCheck()) {
        HuPrcVSleep();
    }
}

void fn_1_824(void)
{
    HuSprGrpMemberKill(lbl_1_bss_A2, 0);
}

void fn_1_854(s16 layerNo)
{
    Hu3DFbCopyExec(0, 0, SCREEN_W, SCREEN_H, GX_TF_RGB565, FALSE, lbl_1_bss_94);
}

void fn_1_898(HU3D_MODEL *model, Mtx *mtx)
{
    GXInvalidateTexAll();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetNumChans(0);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    if (HuTHPStartCheck()) {
        Hu3DTexLoad(lbl_1_bss_94, SCREEN_W, SCREEN_H, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, TRUE, GX_TEXMAP0);
    }
    else {
        HuSprTexLoad(lbl_1_bss_98, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    }
    HuSprTexLoad(lbl_1_bss_9C, 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-185.0f, 140.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(185.0f, 140.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(185.0f, -140.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-185.0f, -140.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-200.0f, 150.0f, 3.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(200.0f, 150.0f, 3.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(200.0f, -150.0f, 3.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-200.0f, -150.0f, 3.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXEnd();
}
