/* sprite.cpp -- m639::CSprite: a picture drawn straight to the frame. The file name is ours. */
#include "REL/m639DLL/sprite.h"

extern "C" {
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);
}

namespace m639 {

float CSprite::s_tpLvl;

CSprite::CSprite(ANIMDATA *anim, bool addF)
{
    m_centerX = anim->bmp->sizeX / 2.0;
    m_centerY = anim->bmp->sizeY / 2.0;
    m_no = 0;
    m_anim = anim;
    m_mask = NULL;
    m_addF = addF;
}

CSprite::CSprite(ANIMDATA *anim, ANIMDATA *mask, bool addF)
{
    m_centerX = anim->bmp->sizeX / 2.0;
    m_centerY = anim->bmp->sizeY / 2.0;
    m_no = 0;
    m_anim = anim;
    m_mask = mask;
    m_addF = addF;
}

static const GXVtxDescList s_vtxDesc[] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
static const GXVtxAttrFmtList s_vtxFmt[] = { { GX_VA_POS, GX_POS_XY, GX_F32, 0 }, { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 } };

void CSprite::Begin()
{
    Mtx m;
    PSMTXScale(m, 0.9f, 1.0f, 1.0f);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
}

void CSprite::draw()
{
    if (m_tpLvl <= 0.0f || m_no < 0 || m_no >= m_anim->patNum) {
        return;
    }
    bool maskF = m_mask != NULL;
    HuSprTexLoad(m_anim, m_no, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    if (maskF) {
        HuSprTexLoad(m_mask, 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    }
    static const GXColor black = { 0, 0, 0, 0 };
    GXColor color = black;
    color.a = 255.0f * m_tpLvl * s_tpLvl;
    GXSetTevColor(GX_TEVREG0, color);
    GXBlendFactor dst = m_addF ? GX_BL_ONE : GX_BL_INVSRCALPHA;
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, dst, GX_LO_NOOP);
    GXSetNumTevStages(maskF ? 2 : 1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    if (maskF) {
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    }
    float w = m_centerX;
    float h = m_centerY;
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

} // namespace m639
