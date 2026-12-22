/* sky.cpp -- not used. The file name is ours. */
#include "REL/m671DLL/sky.h"

extern "C" void HuSprTexLoad(
    ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

namespace m671 {

CSky::CSky(ANIMDATA *anim) : CHookObj(3), m_anim(anim)
{
    setLayer(3);
    m_vec18.x = 0.0f;
    m_vec18.y = 0.0f;
    m_vec18.z = 0.0f;
    m_vec24.x = 0.0f;
    m_vec24.y = 0.0f;
    m_vec24.z = 0.0f;
    initUv();
}

void CSky::on_update()
{
    scroll();
}

void CSky::draw(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXColor color = { 0, 0, 0, 32 };
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_4, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-200.0f, 400.0f, 100.0f);
    GXTexCoord2f32(m_u[0], m_v[0]);
    GXPosition3f32(200.0f, 400.0f, 100.0f);
    GXTexCoord2f32(m_u[1], m_v[1]);
    GXPosition3f32(200.0f, 0.0f, 100.0f);
    GXTexCoord2f32(m_u[2], m_v[2]);
    GXPosition3f32(-200.0f, 0.0f, 100.0f);
    GXTexCoord2f32(m_u[3], m_v[3]);
}

void CSky::reset()
{
    initUv();
}

void CSky::scroll()
{
    for (int i = 0; i < 4; i++) {
        m_u[i] -= 0.025f;
        if (m_u[i] > 100.0f || m_v[i] > 100.0f) {
            reset();
        }
    }
}

} // namespace m671
