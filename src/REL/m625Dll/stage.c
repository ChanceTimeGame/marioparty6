#include "REL/m625Dll/m625.h"
#include "game/process.h"
#include "math.h"
#include "humath.h"
#include "datanum/effect.h"

M625PLANTDATA lbl_1_data_108[2][5] = {
    {
        { M625_FILE(2), -460.0f, 150.0f },
        { M625_FILE(3), -270.0f, 50.0f },
        { M625_FILE(1), 0.0f, 200.0f },
        { M625_FILE(3), 270.0f, 50.0f },
        { M625_FILE(2), 460.0f, 150.0f },
    },
    {
        { M625_FILE(6), -460.0f, 150.0f },
        { M625_FILE(7), -270.0f, 50.0f },
        { M625_FILE(5), 0.0f, 200.0f },
        { M625_FILE(7), 270.0f, 50.0f },
        { M625_FILE(6), 460.0f, 150.0f },
    },
};

M625LIGHT lbl_1_data_180[2] = {
    { 0, { 0.0f, 20.0f, 2000.0f }, { 0.0f, -0.01f, -1.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } },
    { 0, { 0.0f, -1500.0f, 1000.0f }, { 0.0f, 15.0f, -10.0f }, { 0x80, 0x80, 0x80, 0xFF } },
};

GXColor lbl_1_data_1C0 = { 0xE8, 0xE8, 0xE8, 0x00 };

f32 lbl_1_data_1C4[2][3] = { { 0.03f, 0.0f, 0.0f }, { 0.0f, 0.03f, 0.0f } };

/* CodeWarrior emits .bss in reverse definition order. */
M625STAGE lbl_1_bss_194;

M625WATER lbl_1_bss_0;

void fn_1_15C8(void)
{
    s16 nightF = GWMgTimeGet();
    s16 i;

    if (nightF == 0) {
        lbl_1_data_180[0].lightId = Hu3DGLightCreateV(&lbl_1_data_180[0].pos, &lbl_1_data_180[0].dir, &lbl_1_data_180[0].color);
        Hu3DGLightStaticSet(lbl_1_data_180[0].lightId, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_data_180[0].lightId);
        lbl_1_data_180[1].lightId = lbl_1_data_180[0].lightId;
    } else {
        lbl_1_data_180[1].lightId = Hu3DGLightCreateV(&lbl_1_data_180[1].pos, &lbl_1_data_180[1].dir, &lbl_1_data_180[1].color);
        Hu3DGLightStaticSet(lbl_1_data_180[1].lightId, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_data_180[1].lightId);
        lbl_1_data_180[0].lightId = lbl_1_data_180[1].lightId;
        lbl_1_data_1C0.r = 255;
        lbl_1_data_1C0.g = 255;
        lbl_1_data_1C0.b = 255;
        lbl_1_data_1C0.a = 0;
    }
    if (nightF == 0) {
        lbl_1_bss_194.mdlId = Hu3DModelCreateData(M625_FILE(0));
        for (i = 0; i < 5; i++) {
            lbl_1_bss_194.plantMdlId[i] = Hu3DModelCreateData(lbl_1_data_108[0][i].dataNum);
            lbl_1_bss_194.plantPosX[i] = lbl_1_data_108[0][i].posX;
            Hu3DModelPosSet(lbl_1_bss_194.plantMdlId[i], lbl_1_bss_194.plantPosX[i], 0.0f, 0.0f);
            lbl_1_bss_194.plantRange[i] = lbl_1_data_108[0][i].range;
            Hu3DModelAttrSet(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_PAUSE);
            if (i == 2) {
                Hu3DModelAttrReset(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(lbl_1_bss_194.plantMdlId[i], 16.0f);
                Hu3DModelAttrReset(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_PAUSE);
            }
        }
    } else {
        lbl_1_bss_194.mdlId = Hu3DModelCreateData(M625_FILE(4));
        for (i = 0; i < 5; i++) {
            lbl_1_bss_194.plantMdlId[i] = Hu3DModelCreateData(lbl_1_data_108[1][i].dataNum);
            lbl_1_bss_194.plantPosX[i] = lbl_1_data_108[1][i].posX;
            Hu3DModelPosSet(lbl_1_bss_194.plantMdlId[i], lbl_1_bss_194.plantPosX[i], 0.0f, 0.0f);
            lbl_1_bss_194.plantRange[i] = lbl_1_data_108[1][i].range;
            Hu3DModelAttrSet(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_PAUSE);
            if (i == 2) {
                Hu3DModelAttrReset(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(lbl_1_bss_194.plantMdlId[i], 16.0f);
                Hu3DModelAttrReset(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_PAUSE);
            }
        }
    }
    Hu3DModelAttrSet(lbl_1_bss_194.mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_194.mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_194.mdlId, 0);
    fn_1_1E80();
}

void fn_1_1BAC(void)
{
}

void fn_1_1BB0(HuVecF *pos)
{
    *pos = fn_1_1398(*pos, 1200.0f);
    fn_1_1FEC(*pos);
}

void fn_1_1C58(f32 posX, f32 velX)
{
    f32 dist;
    f32 unused = 0.0f;
    f32 time;
    s16 i;

    for (i = 0; i < 5; i++) {
        dist = lbl_1_bss_194.plantPosX[i] - (posX + velX);
        if (dist < 0.0f) {
            dist *= -1.0f;
        }
        time = Hu3DMotionTimeGet(lbl_1_bss_194.plantMdlId[i]);
        if (dist < lbl_1_bss_194.plantRange[i] && 0.0f != velX) {
            Hu3DModelAttrReset(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_LOOP);
        } else if (time <= 1.0f) {
            Hu3DModelAttrReset(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_PAUSE);
        } else {
            Hu3DModelAttrReset(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(lbl_1_bss_194.plantMdlId[i], HU3D_MOTATTR_LOOP);
        }
    }
}

void fn_1_1E80(void)
{
    s16 nightF;

    lbl_1_bss_0.mdlId = Hu3DModelCreateData(M625_FILE(8));
    Hu3DModelLayerSet(lbl_1_bss_0.mdlId, 6);
    Hu3DModelMatHookSet(lbl_1_bss_0.mdlId, fn_1_2528);
    lbl_1_bss_0.texBuf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    lbl_1_bss_0.indAnim = HuSprAnimDataRead(EFFECT_ANM_water_bump);
    nightF = GWMgTimeGet();
    if (nightF == 0) {
        lbl_1_bss_0.anim = HuSprAnimDataRead(M625_FILE(14));
    } else {
        lbl_1_bss_0.anim = HuSprAnimDataRead(M625_FILE(15));
    }
    lbl_1_bss_0.scroll = 0.0f;
    HuPrcChildCreate(fn_1_20AC, 100, 12288, 0, lbl_1_bss_810);
}

void fn_1_1FEC(HuVecF pos)
{
    s16 i;

    for (i = 0; i < 32; i++) {
        if (-100000.0f == lbl_1_bss_0.ripplePosX[i]) {
            lbl_1_bss_0.ripplePosX[i] = pos.x;
            lbl_1_bss_0.rippleHeight[i] = 30.0f;
            lbl_1_bss_0.rippleRadius[i] = 0.0f;
            break;
        }
    }
}

void fn_1_20AC(void)
{
    HuVecF pos;
    s32 unused = 0;
    s32 i;
    HuVecF *vtx;
    HSF_OBJECT *obj;
    HuVecF **edgeVtx;
    s32 edgeNum;
    s32 j;
    s32 no;
    f32 dist;
    f32 baseY;
    f32 angle;

    obj = Hu3DModelObjPtrGet(lbl_1_bss_0.mdlId, "wave2");
    Hu3DModelObjPosGet(lbl_1_bss_0.mdlId, "wave2", &pos);
    for (i = 0; i < 32; i++) {
        lbl_1_bss_0.ripplePosX[i] = -100000.0f;
    }
    DCInvalidateRange(obj->mesh.vertex->data, obj->mesh.vertex->count * sizeof(HuVecF));
    baseY = -100000.0f;
    for (vtx = obj->mesh.vertex->data, i = 0; i < obj->mesh.vertex->count; i++, vtx++) {
        if (baseY < vtx->y) {
            baseY = vtx->y;
        }
    }
    for (vtx = obj->mesh.vertex->data, i = edgeNum = 0; i < obj->mesh.vertex->count; i++, vtx++) {
        if (baseY == vtx->y) {
            edgeNum++;
        }
    }
    edgeVtx = HuMemDirectMallocNum(HEAP_HEAP, edgeNum * sizeof(HuVecF *), HU_MEMNUM_OVL);
    for (vtx = obj->mesh.vertex->data, i = no = 0; i < obj->mesh.vertex->count; i++, vtx++) {
        if (baseY == vtx->y) {
            edgeVtx[no] = vtx;
            no++;
        }
    }
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        for (i = 0; i < edgeNum; i++) {
            vtx = edgeVtx[i];
            vtx->y = baseY + 5.0 * HuSin(2.0f * vtx->x + angle);
        }
        for (i = 0; i < 32; i++) {
            if (-100000.0f != lbl_1_bss_0.ripplePosX[i]) {
                for (j = 0; j < edgeNum; j++) {
                    vtx = edgeVtx[j];
                    dist = lbl_1_bss_0.ripplePosX[i] - vtx->x;
                    dist = (dist < 0.0f) ? -dist : dist;
                    if (!(dist < lbl_1_bss_0.rippleRadius[i] - 50.0f) && !(dist > 50.0f + lbl_1_bss_0.rippleRadius[i])) {
                        dist -= lbl_1_bss_0.rippleRadius[i];
                        vtx->y += lbl_1_bss_0.rippleHeight[i] * HuCos(90.0f * (dist / 50.0f));
                    }
                }
                lbl_1_bss_0.rippleRadius[i] += 2.0f;
                lbl_1_bss_0.rippleHeight[i] *= 0.99;
                if (lbl_1_bss_0.rippleRadius[i] > 500.0f) {
                    lbl_1_bss_0.ripplePosX[i] = -100000.0f;
                }
            }
        }
        DCFlushRangeNoSync(obj->mesh.vertex->data, obj->mesh.vertex->count * sizeof(HuVecF));
        angle += 2.0f;
        lbl_1_bss_0.scroll += 0.0002;
    }
}

void fn_1_2528(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    HU3D_CAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    GXColor color = lbl_1_data_1C0;
    Mtx modelMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx invCamera;

    Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_RGB565, 0, lbl_1_bss_0.texBuf);
    GXPixModeSync();
    Hu3DTexLoad(lbl_1_bss_0.texBuf, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, TRUE, GX_TEXMAP0);
    HuSprTexLoad(lbl_1_bss_0.indAnim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(lbl_1_bss_0.anim, 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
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
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR0);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C0, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    PSMTXIdentity(texMtx);
    mtxTransCat(texMtx, lbl_1_bss_0.scroll, 0, 0);
    mtxScaleCat(texMtx, 0.5f, 0.5f, 0.5f);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, lbl_1_data_1C4, -1);
    GXSetNumIndStages(1);
    GXSetNumTexGens(3);
    GXSetNumTevStages(2);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
}
