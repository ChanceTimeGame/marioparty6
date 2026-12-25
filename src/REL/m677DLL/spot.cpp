/* spot.cpp -- the hole that opens in the floor. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/spot.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/sound3d.h"
#include <math.h>

extern "C" {
void GXPixModeSync(void);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);
}

namespace m677 {

/* the pieces of the circle */
static const int s_pieceNum = 64;

static inline void Position(double x, double y, double z)
{
    GXPosition3f32(x, y, z);
}

static inline void Translate(Mtx m, float x, float y, float z)
{
    PSMTXTransApply(m, m, x, y, z);
}

static inline void *GetData(std::vector<s8> &v)
{
    return v.begin();
}

inline void CSpot::CTexModel::create(u16 w, u16 h, GXTexFmt fmt, s8 x)
{
    m_buf.assign(GXGetTexBufferSize(w, h, fmt, GX_FALSE, 0), x);
    GXInitTexObj(&m_tex, getBuf(), w, h, fmt, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&m_tex, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

CSpot::CSpot(const Vec *pos, float radius, float sec)
    : CGameObj(10), m_pos(*pos), m_radius(0.0f, 0), m_hole(new CTexModel(DrawHole)), m_edge(new CTexModel(DrawEdge)),
      m_model(0x88002Eu), m_light(0x88002Fu)
{
    float clipNear;

    SetLerp(m_radius, 0.0f, radius, SecToFrame(sec));
    PlaySe(0x8CF);
    m_hole->setHookData(this);
    m_hole->setLayer(1);
    /* the farthest depth */
    m_hole->create(4, 4, (GXTexFmt)GX_TF_Z24X8, -1);
    m_edge->setHookData(this);
    m_edge->setLayer(2);
    m_edge->create(640, 480, GX_TF_RGB565, 0);
    Hu3DCameraPerspectiveGet(1, &m_fov, &clipNear, &clipNear);
    m_model.setLayer(1);
    m_model.setAttr(HU3D_MOTATTR_LOOP);
    m_model.setPos(pos);
    m_light.setLayer(5);
    m_light.setAttr(HU3D_MOTATTR_LOOP);
    m_light.setPos(pos);
}

CSpot::~CSpot()
{
}

void CSpot::on_update()
{
    UpdateLerp(m_radius);

    float scale = m_radius.get() / 100.0;

    m_model.setScale(scale);
    m_light.setScale(scale);
}

void CSpot::setRadius(float radius, float sec)
{
    float to = radius > 0.0f ? radius : 0.0f;

    SetLerp(m_radius, to, SecToFrame(sec));
    if (radius <= 0.0f) {
        PlaySe(0x8CF);
    }
}

void CSpot::DrawHole(HU3D_MODEL *model, Mtx *mtx)
{
    CSpot *spot = (CSpot *)model->hookData;
    Mtx m;

    if (spot->m_radius.get() <= 0.0) {
        return;
    }
    spot->copyFrame();
    spot->loadMtx(*mtx, m);
    spot->drawHole();
}

void CSpot::DrawEdge(HU3D_MODEL *model, Mtx *mtx)
{
    CSpot *spot = (CSpot *)model->hookData;
    Mtx m;

    if (spot->m_radius.get() <= 0.0) {
        return;
    }
    spot->loadMtx(*mtx, m);
    spot->drawEdge(m);
}

/* the picture without the hole, for the edge to fade into */
void CSpot::copyFrame()
{
    GXSetTexCopySrc(0, 0, 640, 480);
    GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(GetData(m_edge->m_buf), GX_FALSE);
    GXPixModeSync();
}

void CSpot::loadMtx(Mtx view, Mtx mtx)
{
    const float &scale = m_radius.get();

    PSMTXScale(mtx, scale, scale, scale);
    Translate(mtx, m_pos.x, m_pos.y, m_pos.z);
    PSMTXConcat(view, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
}

/* clears the depth of a disc */
void CSpot::drawHole()
{
    static const int vtxDesc[] = { GX_VA_POS, GX_DIRECT, GX_VA_TEX0, GX_DIRECT, GX_VA_NULL, 0 };
    static const int vtxFmt[] = { GX_VA_POS, GX_POS_XYZ, GX_F32, 0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0, GX_VA_NULL, 0, 0, 0 };

    GXSetNumChans(0);
    GXLoadTexObj(&m_hole->m_tex, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZTexture(GX_ZT_REPLACE, GX_TF_Z24X8, 0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_ZERO, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)vtxFmt);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, s_pieceNum + 2);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(0.5f, 0.5f);
    for (int i = 0; i < s_pieceNum; i++) {
        float angle = 2 * 3.141592653589793 * i / s_pieceNum;
        float s = sin(angle);
        float c = cos(angle);

        GXPosition3f32(c, 0.0f, s);
        GXTexCoord2f32(0.5 * (1.0f + c), 0.5 * (1.0f + s));
    }
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.5f);
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z24X8, 0);
}

/* the floor's picture over the edge of the hole, thinner towards the middle */
void CSpot::drawEdge(Mtx mtx)
{
    static const int vtxDesc[] = { GX_VA_POS, GX_DIRECT, GX_VA_CLR0, GX_DIRECT, GX_VA_NULL, 0 };
    static const int vtxFmt[] = { GX_VA_POS, GX_POS_XYZ, GX_F32, 0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0, GX_VA_NULL, 0, 0, 0 };
    Mtx proj;

    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXLoadTexObj(&m_edge->m_tex, GX_TEXMAP0);
    C_MTXLightPerspective(proj, m_fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, mtx, proj);
    GXLoadTexMtxImm(proj, GX_TEXMTX0, GX_MTX3x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)vtxFmt);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (s_pieceNum + 1) * 2);
    for (int i = 0; i <= s_pieceNum; i++) {
        float angle = 2 * 3.141592653589793 * i / s_pieceNum;
        float s = sin(angle);
        float c = cos(angle);

        Position(s, 0.0, c);
        GXColor1u16(0x000F);
        Position(0.8 * s, 0.0, 0.8 * c);
        GXColor1u16(0x0000);
    }
}

} // namespace m677
