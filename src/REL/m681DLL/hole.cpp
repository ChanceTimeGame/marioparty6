/* hole.cpp -- the holes in the floor, under the players' stands.
 * This file uses math.h itself (its sqrtf constants open .rodata); see game.h */
#define M681DLL_MATH_H
/* math.h alone would give these C++ linkage */
extern "C" {
double cos(double x);
double sin(double x);
}
#include <math.h>
#include "REL/m681DLL/hole.h"
#include "REL/m681DLL/unit.h"

extern "C" void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);

namespace m681 {

static inline void MtxScale(Mtx m, float s)
{
    PSMTXScale(m, s, s, s);
}

static inline void MtxTransApply(Mtx m, float x, float y, float z)
{
    PSMTXTransApply(m, m, x, y, z);
}

CHole::CHole(const Vec &pos, float radius)
    : CHookObj(1), m_pos(pos), m_radius(radius), m_div(32),
      m_buf(GXGetTexBufferSize(4, 4, GX_TF_Z24X8, GX_FALSE, 0), -1)
{
    setLayer(2);
    GXInitTexObj(&m_tex, GetData(m_buf), 4, 4, GX_TF_Z24X8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(&m_tex, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

CHole::~CHole() {}

void CHole::on_update() {}

void CHole::draw(Mtx *mtx)
{
    if (m_radius <= 0.0f) {
        return;
    }
    Mtx m;
    MtxScale(m, m_radius);
    MtxTransApply(m, m_pos.x, m_pos.y, m_pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    drawHole();
    drawRim();
}

/* a black disc whose Z texture puts it at the far plane */
void CHole::drawHole()
{
    static const GXVtxDescList s_vtxDesc[] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
    static const GXVtxAttrFmtList s_vtxFmt[] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
        { GX_VA_NULL } };

    GXLoadTexObj(&m_tex, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZTexture(GX_ZT_REPLACE, GX_TF_Z24X8, 0);
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
    GXColor black = { 0, 0, 0, 0 };
    GXSetTevColor(GX_TEVREG0, black);
    int div = m_div;
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, div + 2);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.5f, 0.5f);
    for (int i = 0; i < div; i++) {
        float angle = 2 * M_PI * i / div;
        float s = sin(angle);
        float c = cos(angle);
        GXPosition3f32(c, 0.0f, s);
        GXTexCoord2f32(0.5 * (1.0f + c), 0.5 * (1.0f + s));
    }
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.5f);
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z24X8, 0);
}

void CHole::drawRim()
{
    static const GXVtxDescList s_vtxDesc[] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_CLR0, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
    static const GXVtxAttrFmtList s_vtxFmt[] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
        { GX_VA_NULL } };

    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
    int div = m_div;
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (div + 1) * 2);
    for (int i = 0; i <= div; i++) {
        float angle = 2 * M_PI * i / div;
        double c = (float)cos(angle);
        double s = (float)sin(angle);
        GXPosition3f32(c, 0.0f, s);
        GXColor1u16(0x105A);
        GXPosition3f32(1.3 * c, 0.0f, 1.3 * s - 0.1);
        GXColor1u16(0x2040);
    }
}

} // namespace m681
