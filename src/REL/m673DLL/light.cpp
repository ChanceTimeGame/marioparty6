/* light.cpp -- a light on the floor. The file name is ours: retail has no Id string here. */
#include "REL/m673DLL/light.h"
#include "REL/m673DLL/dark.h"

extern "C" void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

namespace m673 {

static const GXColor s_color = { 255, 255, 255, 255 };

CLight::CLight(const Vec *pos, float size, ANIMDATA *maskAnim)
    : CHookObj(4), m_pos(pos), m_size(size), m_maskAnim(maskAnim), m_showF(true)
{
    setLayer(6);
    m_color = s_color;
    m_level = 1.0f;
}

CLight::~CLight()
{
}

void CLight::on_update()
{
}

void CLight::draw(Mtx *mtx)
{
    if (m_showF && 0.0f != m_level) {
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        HU3D_CAMERA *camera = &Hu3DCamera[0];
        GXSetNumTexGens(2);
        Mtx m;
        Mtx proj;
        C_MTXLightPerspective(proj, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
        PSMTXConcat(proj, *mtx, m);
        GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX3x4);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0);
        GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        CSceneCopy::getInstance()->loadTex(GX_TEXMAP0);
        HuSprTexLoad(m_maskAnim, 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        GXSetZCompLoc(GX_TRUE);
        GXSetAlphaUpdate(GX_TRUE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
        GXColor color = m_color;
        color.a = color.a * m_level;
        GXSetTevColor(GX_TEVREG0, color);
        GXSetNumTevStages(2);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_CLAMP, GX_AF_SPOT);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        float r = 0.5f * m_size;
        Vec pos = *m_pos;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-r + pos.x, pos.y, -r + pos.z);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(r + pos.x, pos.y, -r + pos.z);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(r + pos.x, pos.y, r + pos.z);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-r + pos.x, pos.y, r + pos.z);
        GXTexCoord2f32(1.0f, 0.0f);
    }
}

void CLight::setShow(bool showF)
{
    m_showF = showF;
}

} // namespace m673
