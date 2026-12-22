/* icon.cpp -- the quads of the score boxes. The file name is ours: retail has no Id string here. */
#include "REL/m654DLL/icon.h"

extern "C" {
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);
}

namespace m654 {

CLerp<float> g_scoreTPLvl(0.0f, 0);

CIcon::CIcon(ANIMDATA *anim)
{
    m_w = anim->bmp->sizeX / 2.0;
    m_h = anim->bmp->sizeY / 2.0;
    m_anim = anim;
}

CIcon &CIcon::operator=(const CIcon &src)
{
    m_anim = src.m_anim;
    m_w = src.m_w;
    m_h = src.m_h;
    m_x = src.m_x;
    m_y = src.m_y;
    m_scale = src.m_scale;
    m_tpLvl = src.m_tpLvl;
    return *this;
}

static const GXVtxDescList s_vtxDesc[] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
static const GXVtxAttrFmtList s_vtxFmt[] = { { GX_VA_POS, GX_POS_XY, GX_F32, 0 }, { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 } };

void CIcon::SetupGX()
{
    Mtx m;
    PSMTXIdentity(m);
    MtxPtr mp = m;
    GXLoadPosMtxImm(mp, GX_PNMTX0);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
}

void CIcon::draw()
{
    if (m_tpLvl <= 0.0f) {
        return;
    }
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    static const GXColor black = { 0, 0, 0, 0 };
    GXColor color = black;
    color.a = 255.0f * m_tpLvl * g_scoreTPLvl.Get();
    GXSetTevColor(GX_TEVREG0, color);
    float w = m_w * m_scale;
    float h = m_h * m_scale;
    float x0 = m_x - w;
    float x1 = m_x + w;
    float y0 = m_y - h;
    float y1 = m_y + h;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXWGFifo.f32 = x0;
    GXWGFifo.f32 = y0;
    GXWGFifo.f32 = 0.0f;
    GXWGFifo.f32 = 0.0f;
    GXWGFifo.f32 = x1;
    GXWGFifo.f32 = y0;
    GXWGFifo.f32 = 1.0f;
    GXWGFifo.f32 = 0.0f;
    GXWGFifo.f32 = x1;
    GXWGFifo.f32 = y1;
    GXWGFifo.f32 = 1.0f;
    GXWGFifo.f32 = 1.0f;
    GXWGFifo.f32 = x0;
    GXWGFifo.f32 = y1;
    GXWGFifo.f32 = 0.0f;
    GXWGFifo.f32 = 1.0f;
}

} // namespace m654
