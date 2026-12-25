#include "REL/m609dll/m609.h"

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

void fn_1_16C0C(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);

M609_WATER lbl_1_bss_6E68;

float lbl_1_data_858[2][3] = { { 0.05f, 0.0f, 0.0f }, { 0.0f, 0.05f, 0.0f } };

void fn_1_1661C(void)
{
    lbl_1_bss_6E68.unk00 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m609, 0x2D), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_6E68.unk00, 4);
    Hu3DModelAttrSet(lbl_1_bss_6E68.unk00, HU3D_MOTATTR_SHAPE_LOOP);
    Hu3DModelMatHookSet(lbl_1_bss_6E68.unk00, fn_1_16C0C);
    lbl_1_bss_6E68.unk08 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_TRUE, 1), HU_MEMNUM_OVL);
    lbl_1_bss_6E68.unk0C = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGBA8, GX_FALSE, 0), HU_MEMNUM_OVL);
    lbl_1_bss_6E68.unk10 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_TRUE, 1), HU_MEMNUM_OVL);
    lbl_1_bss_6E68.unk14 = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_effect, 0x0A), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_6E68.unk18 = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m609, 0x2F), HU_MEMNUM_OVL, HEAP_MODEL));
    if (GWMgTimeGet() == 0) {
        lbl_1_bss_6E68.unk1C = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m609, 0x30), HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        lbl_1_bss_6E68.unk1C = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m609, 0x31), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DFbCopyLayerSet(2, 0, 0, 640, 480, GX_TF_RGBA8, 0, lbl_1_bss_6E68.unk0C);
}

void fn_1_1681C(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    HU3D_CAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    Mtx modelMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx invCamera;

    Hu3DTexLoad(lbl_1_bss_6E68.unk08, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, TRUE, GX_TEXMAP0);
    C_MTXLightPerspective(lightMtx, cameraP->fov, cameraP->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXInverse(Hu3DCameraMtx, invCamera);
    PSMTXConcat(invCamera, drawObj->matrix, modelMtx);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, modelMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetZMode(GX_TRUE, GX_GREATER, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
}

void fn_1_16A38(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    HU3D_CAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    Mtx modelMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx invCamera;

    Hu3DTexLoad(lbl_1_bss_6E68.unk0C, 640, 480, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, TRUE, GX_TEXMAP0);
    C_MTXLightPerspective(lightMtx, cameraP->fov, cameraP->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXInverse(Hu3DCameraMtx, invCamera);
    PSMTXConcat(invCamera, drawObj->matrix, modelMtx);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, modelMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
}

void fn_1_16C0C(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    HU3D_CAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    GXColor color = { 0x60, 0x60, 0x60, 0x00 };
    GXColor color2 = { 0xA0, 0xA0, 0xA0, 0x00 };
    s32 sideF = FALSE;
    Mtx modelMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx invCamera;
    HU3D_ATTR_ANIM *attrAnim;
    s16 light;

    if (strcmp(drawObj->object->name, "taki_yoko") == 0) {
        sideF = TRUE;
    }
    Hu3DTexLoad(lbl_1_bss_6E68.unk0C, 640, 480, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, TRUE, GX_TEXMAP2);
    HuSprTexLoad(lbl_1_bss_6E68.unk14, 0, GX_TEXMAP3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    if (sideF) {
        HuSprTexLoad(lbl_1_bss_6E68.unk18, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    }
    HuSprTexLoad(lbl_1_bss_6E68.unk1C, 0, GX_TEXMAP4, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    C_MTXLightPerspective(lightMtx, cameraP->fov, cameraP->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXInverse(Hu3DCameraMtx, invCamera);
    PSMTXConcat(invCamera, drawObj->matrix, modelMtx);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, modelMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    attrAnim = drawObj->object->mesh.attribute[*material->attr].animWorkP;
    PSMTXTrans(texMtx, attrAnim->trans3D.x, attrAnim->trans3D.y, attrAnim->trans3D.z);
    PSMTXInverse(texMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP2, GX_COLOR0);
    GXSetTevColor(GX_TEVREG2, color2);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP4, GX_COLOR0);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXA, GX_CC_RASA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP3);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexOrder(GX_INDTEXSTAGE1, GX_TEXCOORD1, GX_TEXMAP3);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE1, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, lbl_1_data_858, -1);
    GXSetNumIndStages(1);
    if (sideF) {
        attrAnim = drawObj->object->mesh.attribute[*material->attr].animWorkP;
        PSMTXTrans(texMtx, attrAnim->trans3D.x, attrAnim->trans3D.y, attrAnim->trans3D.z);
        PSMTXInverse(texMtx, texMtx);
        GXLoadTexMtxImm(texMtx, GX_TEXMTX3, GX_MTX2x4);
        GXSetTexCoordGen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD3, GX_TEXMAP1, GX_COLOR0);
        GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_TEXA, GX_CC_RASA, GX_CC_CPREV);
        GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
        GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetNumTexGens(4);
        GXSetNumTevStages(4);
    } else {
        GXSetNumTexGens(3);
        GXSetNumTevStages(3);
    }
    GXSetNumChans(1);
    light = Hu3DLightSet(drawObj->model, Hu3DCameraMtx, Hu3DCameraMtxXPose, 0.0f);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, light, GX_DF_CLAMP, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
}
