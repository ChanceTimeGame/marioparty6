/* spark.cpp -- electric sparks. The file name is ours: retail has no Id string here. */
#include "REL/m639DLL/spark.h"
#include "REL/m639DLL/param.h"
#include "REL/m639DLL/random.h"

extern "C" void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);

namespace m639 {

CSparkLine::CSparkLine(const Vec &pos, const Vec &move) : m_startMove(move), m_life(500.0f)
{
    float angle = CRandom::frandom(-M_PI, M_PI);
    float radius = CRandom::frandom(200.0f);
    m_pos[0].x = pos.x;
    m_pos[0].y = pos.y;
    m_pos[0].z = pos.z;
    m_pos[0].x += radius * sin(angle);
    m_pos[0].z += radius * cos(angle);
    m_pos[1].x = m_pos[0].x;
    m_pos[1].y = m_pos[0].y;
    m_pos[1].z = m_pos[0].z;
    m_pos[1].x -= CRandom::frandom(-1.0f, 0.0f) * 20.0;
    m_pos[1].y -= CRandom::frandom(0.0f, 1.0f) * 10.0;
    m_pos[1].z -= CRandom::frandom(0.0f, 1.0f) * 20.0;
    m_move[0].x = move.x;
    m_move[0].y = move.y;
    m_move[0].z = move.z;
    m_move[1].x = move.x;
    m_move[1].y = move.y;
    m_move[1].z = move.z;
    m_move[1].x *= 1.0 + CRandom::frandom(-0.2f, 0.2f);
    m_move[1].y *= 1.0 + CRandom::frandom(-0.2f, 0.2f);
    m_move[1].z *= 1.0 + CRandom::frandom(-0.2f, 0.2f);
    Vec dir;
    PSVECSubtract(&m_pos[0], &m_pos[1], &dir);
    m_length = Length(dir);
}

CSpark::CSpark(const Vec &pos, const Vec &move) : CHookObj(5)
{
    setLayer(3);
    int num = CRandom::frandom(2.0f, 4.0f);
    m_line.clear();
    for (int i = 0; i < num; i++) {
        m_line.push_back(CSparkLine(pos, move));
    }
}

CSpark::~CSpark() {}

bool CSparkLine::update()
{
    Vec old[2];
    for (int i = 0; i < 2; i++) {
        Vec &pos = m_pos[i];
        old[i].x = pos.x;
        old[i].y = pos.y;
        old[i].z = pos.z;
        m_move[i].x *= 1.0 + CRandom::frandom(-0.2f, 0.2f);
        m_move[i].y *= 1.0 + CRandom::frandom(-0.1f, 0.1f);
        m_move[i].z *= 1.0 + CRandom::frandom(-0.2f, 0.2f);
        PSVECAdd(&m_move[i], &pos, &pos);
        pos.y -= s_gravity;
    }
    Vec dir;
    PSVECSubtract(&m_pos[1], &m_pos[0], &dir);
    float length = Length(dir);
    if (length > m_length) {
        float scale = (length - m_length) * 0.5f / length;
        PSVECScale(&dir, &dir, scale);
        PSVECAdd(&m_pos[0], &dir, &m_pos[0]);
        PSVECSubtract(&m_pos[1], &dir, &m_pos[1]);
    }
    for (int i = 0; i < 2; i++) {
        PSVECSubtract(&m_pos[i], &old[i], &m_move[i]);
        Scale(m_move[i], 0.99f);
    }
    m_life -= (Length(m_move[0]) + Length(m_move[1])) * 0.5f;
    return m_life > 0.0f;
}

void CSpark::on_update()
{
    std::list<CSparkLine>::iterator it = m_line.begin();
    std::list<CSparkLine>::iterator end = m_line.end();
    for (; it != end; ++it) {
        if (!it->update()) {
            m_line.erase(it);
        }
    }
    if (m_line.empty()) {
        delete this;
    }
}

void CSpark::draw(Mtx *mtx)
{
    static const GXVtxDescList s_vtxDesc[] = {
        { GX_VA_POS, GX_DIRECT },
        { GX_VA_CLR0, GX_DIRECT },
        { GX_VA_NULL, GX_NONE },
    };
    static const GXVtxAttrFmtList s_vtxFmt[] = {
        { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
        { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
        { GX_VA_NULL, (GXCompCnt)0, (GXCompType)0, 0 },
    };

    if (m_line.empty()) {
        return;
    }
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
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
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
    GXSetLineWidth(12, GX_TO_ZERO);
    std::list<CSparkLine>::iterator it = m_line.begin();
    std::list<CSparkLine>::iterator end = m_line.end();
    GXBegin(GX_LINES, GX_VTXFMT0, m_line.size() * 2);
    for (; it != end; ++it) {
        it->draw();
    }
    GXEnd();
}

void CSparkLine::draw()
{
    const Vec &head = m_pos[0];
    const Vec &tail = m_pos[1];
    GXPosition3f32(head.x, head.y, head.z);
    GXColor4u8(0, 148, 0, 255);
    GXPosition3f32(tail.x, tail.y, tail.z);
    GXColor4u8(0, 64, 0, 32);
}

} // namespace m639
