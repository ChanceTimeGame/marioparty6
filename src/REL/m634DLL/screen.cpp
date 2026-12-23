/* screen.cpp -- what is drawn over or before the whole scene: a copy of it, the depth, a picture. */
#include "REL/m634DLL/screen.h"
#include "REL/m634DLL/com_info.h"
#include "REL/m634DLL/util.h"

extern "C" void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

namespace m634 {

/* not used in this file */
static float s_gravity = 980.665f;
static float s_gravityFrame = 1.0 / 60.0 * (1.0 / 60.0 * s_gravity);

CSceneCopy::CSceneCopy()
{
    setCamera(HU3D_CAM0);
    setLayer(2);
    GXInitTexObj(&m_texObj, m_tex, WIDTH, HEIGHT, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&m_texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

CSceneCopy::~CSceneCopy()
{
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
}

void CSceneCopy::on_update() {}

void CSceneCopy::draw(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    HU3D_CAMERA *camera = &Hu3DCamera[0];
    GXSetNumTexGens(1);
    Mtx m;
    Mtx proj;
    C_MTXLightPerspective(proj, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, *mtx, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0);
    GXSetTexCopySrc(0, 0, WIDTH, HEIGHT);
    GXSetTexCopyDst(WIDTH, HEIGHT, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(m_tex, GX_TRUE);
}

CDepthClear::CDepthClear()
{
    setCamera(HU3D_CAM0);
    setLayer(3);
}

void CDepthClear::on_update() {}

void CDepthClear::draw(Mtx *mtx)
{
    Hu3DZClear();
}

void CDepthClear::onGame(int type)
{
    switch (type) {
        case GAME_FINISH:
            break;
        case GAME_FADEIN:
            break;
    }
}

CScenePanel::CScenePanel()
{
    setCamera(HU3D_CAM1);
    setLayer(1);
}

void CScenePanel::on_update() {}

void CScenePanel::draw(Mtx *mtx)
{
    static const Vec s_pos[2] = {
        { -212.0f, 150.0f, -526.0f },
        { -249.0f, 6.0f, -498.0f },
    };

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    CSceneCopy::getInstance()->loadTex(GX_TEXMAP0);
    GXSetCullMode(GX_CULL_FRONT);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 1, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(s_pos[0].x, s_pos[0].y, s_pos[0].z);
    GXTexCoord2f32(0.4f, 0.0f);
    GXPosition3f32(s_pos[1].x, s_pos[0].y, s_pos[0].z);
    GXTexCoord2f32(0.6f, 0.0f);
    GXPosition3f32(s_pos[1].x, s_pos[1].y, s_pos[1].z);
    GXTexCoord2f32(0.6f, 0.7f);
    GXPosition3f32(s_pos[0].x, s_pos[1].y, s_pos[1].z);
    GXTexCoord2f32(0.4f, 0.7f);
}

void CScenePanel::onGame(int type)
{
    switch (type) {
        case GAME_FINISH:
            break;
        case GAME_FADEIN:
            break;
    }
}

CPicture::CPicture(ANIMDATA *anim) : m_anim(anim), m_lightF(0)
{
    setCamera(HU3D_CAM0);
    setLayer(0);
}

void CPicture::on_update()
{
    if (m_lightF != 1) {
        CComInfo *info = CComInfo::getInstance();
        if (info->isBroken1(1)) {
            m_lightF = 1;
        }
    }
}

void CPicture::draw(Mtx *mtx)
{
    static const GXColor s_color[2] = { { 128, 128, 128, 255 }, { 255, 255, 255, 255 } };
    static const Vec s_pos[2] = {
        { -30.0f, -50.0f, -300.0f },
        { 30.0f, 140.0f, -300.0f },
    };
    Mtx m;

    PSMTXIdentity(m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetTevColor(GX_TEVREG0, s_color[m_lightF]);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(s_pos[0].x, s_pos[0].y, s_pos[0].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(s_pos[1].x, s_pos[0].y, s_pos[0].z);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(s_pos[1].x, s_pos[1].y, s_pos[1].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(s_pos[0].x, s_pos[1].y, s_pos[1].z);
    GXTexCoord2f32(1.0f, 0.0f);
}

static void MaskHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    ((CMaskModel *)drawObj->model->hookData)->setMaterial(drawObj, material);
}

static void ClearHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CMaskModel *)modelP->hookData)->clearDepth(mtx);
}

CMaskModel::CMaskModel(unsigned int dataNum, int clearLayer, int layer)
    : m_model(new CModel(dataNum)), m_clearModel(new CModel(ClearHook))
{
    m_clearModel->setLayer(clearLayer);
    m_clearModel->setCamera(HU3D_CAM1);
    m_clearModel->setHookData(this);
    m_model->setLayer(layer);
    m_model->setCamera(HU3D_CAM1);
    m_model->setHookData(this);
    Hu3DModelMatHookSet(GetModelId(m_model.get()), MaskHook);
}

void CMaskModel::on_update() {}

void CMaskModel::setMaterial(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetColorUpdate(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
}

void CMaskModel::clearDepth(Mtx *mtx)
{
    Hu3DZClear();
}

CMaskModel::~CMaskModel() {}

} // namespace m634
