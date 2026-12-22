/* icon.cpp */
#include "REL/m655DLL/icon.h"
#include "REL/m655DLL/assert.h"
#include "REL/m655DLL/m655.h"

#define numberof(array) ((int)(sizeof(array) / sizeof((array)[0])))

extern "C" {
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);
}

namespace m655 {

static const unsigned int char_anim[] = { 0x72000F, 0x720010, 0x720011, 0x720012, 0x720013, 0x720014, 0x720015, 0x720016,
    0x720017, 0x720018, 0x720019, 0x72001A, 0x72001B, 0x72001C };
static const unsigned int base_anim[] = { 0x72000D, 0x72000E };

/* over the ropes */
static Vec icon_pos[] = { { -MeterToCm(2.5), MeterToCm(5.5), -MeterToCm(4.0) },
    { MeterToCm(0.0), MeterToCm(5.5), -MeterToCm(4.0) }, { MeterToCm(2.5), MeterToCm(5.5), -MeterToCm(4.0) } };

CIcon::CIcon(int no, int charNo)
    : CHookObj(1), m_baseAnim(HuSprAnimDataRead(base_anim[no])), m_charAnim(HuSprAnimDataRead(char_anim[charNo])),
      m_maskAnim(HuSprAnimDataRead(0x72001D)), m_pos(icon_pos[0]), m_tpLvl(0.0f, 0)
{
    setLayer(5);
}

CIcon::~CIcon()
{
}

void CIcon::setPos(int pos)
{
#line 60
    assert((pos >= 0) && (pos < numberof(icon_pos)));
    m_pos.x = icon_pos[pos].x;
    m_pos.y = icon_pos[pos].y;
    m_pos.z = icon_pos[pos].z;
}

void CIcon::show()
{
    m_tpLvl.set(1.0f, SecToFrame(0.2));
}

void CIcon::hide()
{
    m_tpLvl.set(0.0f, SecToFrame(0.2));
}

void CIcon::on_update()
{
    UpdateLerp(m_tpLvl);
}

void SetTevColor(GXTevStageID stage, GXTevColorArg a, GXTevColorArg b, GXTevColorArg c, GXTevColorArg d)
{
    GXSetTevColorIn(stage, a, b, c, d);
    GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

void SetTevAlpha(GXTevStageID stage, GXTevAlphaArg a, GXTevAlphaArg b, GXTevAlphaArg c, GXTevAlphaArg d)
{
    GXSetTevAlphaIn(stage, a, b, c, d);
    GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

void CIcon::draw(Mtx *mtx)
{
    if (m_tpLvl.get() <= 0.0) {
        return;
    }
    static const GXColor black = { 0, 0, 0, 0 };
    static const GXVtxDescList vtxDesc[]
        = { { GX_VA_POS, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
    static const GXVtxAttrFmtList vtxFmt[] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
        { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 }, { GX_VA_NULL, GX_POS_XY, GX_U8, 0 } };
    Mtx m;
    PSMTXTranspose(*mtx, m); /* turns to the camera */
    PSMTXTransApply(m, m, m_pos.x, m_pos.y, m_pos.z);
    Mtx scale;
    PSMTXScale(scale, 1.7f, 1.7f, 1.7f);
    PSMTXConcat(m, scale, m);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(0);
    HuSprTexLoad(m_baseAnim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    HuSprTexLoad(m_charAnim, 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    HuSprTexLoad(m_maskAnim, 0, GX_TEXMAP2, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    const float &w = m_baseAnim->bmp->sizeX;
    const float &h = m_baseAnim->bmp->sizeY;
    float scaleX = w / m_charAnim->bmp->sizeX;
    float scaleY = h / m_charAnim->bmp->sizeY;
    float ofsX = (1.0 - scaleX) / 2;
    float ofsY = (1.0 - scaleY) / 2;
    PSMTXScale(m, scaleX, scaleY, 1.0f);
    PSMTXTransApply(m, m, ofsX, ofsY, 0.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXColor color = black;
    color.a = 255.0 * m_tpLvl.get();
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(3);
    /* the face, cut out by the mask, on the plate */
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    SetTevColor(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    SetTevAlpha(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR_NULL);
    SetTevColor(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    SetTevAlpha(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    SetTevColor(GX_TEVSTAGE2, GX_CC_TEXC, GX_CC_CPREV, GX_CC_APREV, GX_CC_ZERO);
    SetTevAlpha(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)vtxFmt);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w, 0.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(0.0f, -h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-w, -h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
}

} // namespace m655
