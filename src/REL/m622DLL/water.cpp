/* water.cpp -- CWater: two full-screen copies projected back on quads. The file name is ours: retail has no Id
 * string here. */
#include "REL/m622DLL/water.h"

extern "C" void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);

namespace m622 {

static void *s_buf0;
static void *s_buf1;

static inline void *GetData(std::vector<s8> &v)
{
    return v.begin();
}

static void CopyLayer0(s16 layerNo);
static void CopyLayer1(s16 layerNo);

CWater::CWater()
    : CModel(Hook), m_buf0(GXGetTexBufferSize(640, 480, GX_TF_I4, GX_FALSE, 0)),
      m_buf1(GXGetTexBufferSize(640, 480, GX_TF_I4, GX_FALSE, 0))
{
    setHookData(this);
    setLayer(4);
    GXInitTexObj(&m_tex0, GetData(m_buf0), 640, 480, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObj(&m_tex1, GetData(m_buf1), 640, 480, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
    s_buf0 = GetData(m_buf0);
    s_buf1 = GetData(m_buf1);
    Hu3DLayerHookSet(8, CopyLayer0);
    Hu3DLayerHookSet(9, CopyLayer1);
    Hu3DZClearLayerSet(1);
}

static void CopyLayer0(s16 layerNo)
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_I4, GX_FALSE);
    GXCopyTex(s_buf0, GX_TRUE);
}

static void CopyLayer1(s16 layerNo)
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_I4, GX_FALSE);
    GXCopyTex(s_buf1, GX_TRUE);
}

/* the layer hooks stay set (retail) */
CWater::~CWater() {}

void CWater::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CWater::on_update() {}

void CWater::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CWater *)modelP->hookData)->draw(*mtx);
}

/* stage 0: copy 1 plus K0; stage 1: adds K1 where copy 0 is bright */
void CWater::draw(Mtx mtx)
{
    Mtx m;
    float fov, clip;

    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXLoadTexObj(&m_tex1, GX_TEXMAP0);
    GXLoadTexObj(&m_tex0, GX_TEXMAP1);
    Hu3DCameraPerspectiveGet(1, &fov, &clip, &clip);
    C_MTXLightPerspective(m, fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(m, mtx, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX3x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0);
    GXColor k0 = { 0, 32, 0, 0 };
    GXColor k1 = { 192, 255, 192, 0 };
    GXSetTevKColor(GX_KCOLOR0, k0);
    GXSetTevKColor(GX_KCOLOR1, k1);
    GXSetNumTevStages(2);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_KONST, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K1);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    drawQuads();
}

/* four quads, 290 apart along z, leaning over the lane */
void CWater::drawQuads()
{
    static const GXVtxDescList s_vtxDesc[] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
    static const GXVtxAttrFmtList s_vtxFmt[] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_NULL } };

    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
    for (int i = 0; i < 4; i++) {
        float x0 = -548.365f;
        float x1 = -421.511f;
        float y0 = 215.392f;
        float y1 = 121.669f;
        float z0 = -512.365 + i * 290;
        float z1 = -440.48 + i * 290;

        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(x0, y0, z0);
        GXPosition3f32(x1, y0, z0);
        GXPosition3f32(x1, y1, z1);
        GXPosition3f32(x0, y1, z1);
    }
}

} // namespace m622
