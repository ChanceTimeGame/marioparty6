/* spark_rain.cpp -- the sparks. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/spark_rain.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/random.h"

extern "C" void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);

namespace m677 {

static inline Vec &Scale(const Vec &v, float s, Vec &out)
{
    PSVECScale(&v, &out, s);
    return out;
}

/* v moves by a */
static inline Vec &AddTo(const Vec &a, Vec &v)
{
    PSVECAdd(&a, &v, &v);
    return v;
}

CSparkRain::CSparkRain(const Vec *pos, float len, float sec, int num) : CHookObj(10)
{
    setLayer(5);
    m_part.clear();
    for (int i = 0; i < num; i++) {
        Vec start;
        Vec dir;

        SetVec(&dir, CRandom::frandom(-1.0f, 1.0f), CRandom::frandom(-0.01f, -1.0f), CRandom::frandom(-1.0f, 1.0f));
        PSVECNormalize(&dir, &dir);
        AddTo(*pos, Scale(dir, 0.1 * len, start));
        Scale(dir, len / SecToFrame(sec));
        m_part.push_back(CPart(start, dir, len));
    }
}

CSparkRain::~CSparkRain()
{
}

CSparkRain::CPart::CPart(const Vec &pos, const Vec &vel, float len) : m_vel(vel), m_len(len), m_rest(len), m_no(0)
{
    m_trail.clear();
    m_trail.assign(8, pos);
}

bool CSparkRain::CPart::update()
{
    const Vec &old = m_trail[m_no];
    if (++m_no >= m_trail.size()) {
        m_no = 0;
    }
    Vec &now = m_trail[m_no];
    PSVECAdd(&old, &m_vel, &now);
    m_rest -= Length(m_vel);

    Vec side = { 0.0f, 0.0f, 0.0f };
    side.x = CRandom::frandom(-4.0f, 4.0f);
    side.y = CRandom::frandom(0.0f, 4.0f);
    side.z = CRandom::frandom(-4.0f, 4.0f);
    m_vel.x = Lerp(m_vel.x, side.x, 0.2);
    m_vel.y = Lerp(m_vel.y, side.y, 0.2);
    m_vel.z = Lerp(m_vel.z, side.z, 0.2);
    return m_rest > 0.0f;
}

void CSparkRain::on_update()
{
    std::list<CPart>::iterator it = m_part.begin();
    std::list<CPart>::iterator end = m_part.end();

    for (; it != end; ++it) {
        if (!it->update()) {
            m_part.erase(it); /* the loop goes on from the deleted node (retail) */
        }
    }
    if (m_part.empty()) {
        delete this;
    }
}

void CSparkRain::draw(Mtx *mtx)
{
    static const int s_vtxDesc[] = { GX_VA_POS, GX_DIRECT, GX_VA_CLR0, GX_DIRECT, GX_VA_NULL, 0 };
    static const int s_vtxFmt[] = { GX_VA_POS, GX_POS_XYZ, GX_F32, 0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0, GX_VA_NULL, 0, 0, 0 };

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
    GXSetLineWidth(6, GX_TO_ZERO);

    std::list<CPart>::iterator it = m_part.begin();
    std::list<CPart>::iterator end = m_part.end();

    GXBegin(GX_LINES, GX_VTXFMT0, m_part.size() * 2);
    for (; it != end; ++it) {
        it->draw();
    }
}

/* a line from the newest place to the oldest */
void CSparkRain::CPart::draw()
{
    const Vec &a = m_trail[m_no];
    const Vec &b = m_trail[(m_no + 1) % m_trail.size()];
    u8 alpha = 255.0f * m_rest / m_len;

    GXPosition3f32(a.x, a.y, a.z);
    GXColor4u8(255, 255, 0, alpha);
    GXPosition3f32(b.x, b.y, b.z);
    GXColor4u8(255, 0, 0, 0);
}

} // namespace m677
