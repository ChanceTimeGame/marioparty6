/* rope.cpp -- m655::CRope: a rope as a chain of points. Each frame the points move by their speed, then the
 * distance between neighbours is brought back to the length of a piece many times over. A player that holds
 * the end pulls it. It is drawn as a strip of seven points around each point of the rope. */
#include "REL/m655DLL/game.h"
#include "REL/m655DLL/assert.h"
#include "REL/m655DLL/util.h"
#include "REL/m655DLL/m655.h"
#include "REL/m655DLL/game_object_man.h"
#include "REL/m655DLL/rope.h"

extern "C" {
void HuSprTexLoad(
    ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);
}

namespace m655 {

enum {
    OBJ_ROPE = 7,
    RING_NUM = 7 /* points around a point of the rope */
};

/* out is the point at t of the way from a to b */
static inline Vec &VecLerp(Vec &out, const Vec &a, const Vec &b, double t)
{
    out.x = Lerp(a.x, b.x, t);
    out.y = Lerp(a.y, b.y, t);
    out.z = Lerp(a.z, b.z, t);
    return out;
}

static inline float SquareMag(const Vec &v)
{
    return PSVECSquareMag(&v);
}

/* puts it at p, at rest */
void CRopeNode::set(const Vec *p)
{
    pos = *p;
    oldPos = *p;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
}

/* moves on, and falls */
void CRopeNode::update()
{
    pos.y -= s_gravity;
    PSVECAdd(&vel, &pos, &pos);
}

/* takes the speed from the way that is left after the rope has kept its length */
void CRopeNode::settle()
{
    PSVECSubtract(&pos, &oldPos, &vel);
    PSVECScale(&vel, &vel, 0.99f);
    oldPos = pos;
}

/* the three ropes, a little longer than the way from the place where they are fixed to the player's hand */
void CRope::Create()
{
    static struct {
        Vec pos;
        unsigned int dataNum;
    } s_rope[NUMBEROF_ROPE] = {
        { { MeterToCm(-2.5), MeterToCm(4.49), MeterToCm(-5.79) }, 0x72000A },
        { { MeterToCm(0.0), MeterToCm(4.49), MeterToCm(-5.79) }, 0x72000B },
        { { MeterToCm(2.5), MeterToCm(4.49), MeterToCm(-5.79) }, 0x72000C },
    };
    for (int i = 0; i < NUMBEROF_ROPE; i++) {
        const Vec &end = s_rope[i].pos;

        /* far above the stage */
        Vec start = end;
        start.y = 2000.0f;
        start.z = 600.0f;
        float len = 1.03 * sqrt(PSVECSquareDistance(&start, &end));
        new CRope(i, &start, &end, len, s_rope[i].dataNum);
    }
}

/*
 * the rope with this number, from the left
 */
CRope *CRope::Get(int id)
{
    assert((id >= 0) && (id < 3));
    std::vector<CGameObj *> objs;
    CGameObjMan::GetObjs(id + OBJ_ROPE, objs);
    int n = objs.size();
    assert(n == 1);
    return static_cast<CRope *>(objs[0]);
}

CRope::CRope(int id, const Vec *start, const Vec *end, float len, unsigned int dataNum)
    : CGameObj(id + OBJ_ROPE), m_model(DrawHook), m_shadowModel(ShadowHook),
      m_anim(HuSprAnimRead(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL))), m_len(len), m_holdF(false)
{
    m_model.setHookData(this);
    m_model.setLayer(4);
    m_shadowModel.setHookData(this);
    m_shadowModel.setLayer(4);
    m_shadowModel.setShadow();
    m_shadowModel.setAttr(8);
    int num = Max(2, (int)(len / 30.0));
    for (int i = 0; i <= num; i++) {
        double t = (double)i / num;
        Vec pos;
        VecLerp(pos, *start, *end, t);
        CRopeNode node;
        node.set(&pos);
        m_node.push_back(node);
    }
    /* lets it come to rest */
    for (int i = 0; i < SecToFrame(2); i++) {
        Vec pos;
        pull(end, &pos, 1.0f);
        on_update();
    }
}

CRope::~CRope() {}

bool CRope::pull(const Vec *pos, Vec *out, float rate)
{
    m_holdF = true;
    Vec dir;
    CRopeNode &first = m_node[0];
    PSVECSubtract(&first.pos, pos, &dir);
    float dist = Length(dir);
    CRopeNode &last = m_node.back();
    last.oldPos = last.pos;
    if (dist <= m_len) {
        VecLerp(last.pos, last.pos, *pos, rate);
        return false;
    }
    float over = (dist - m_len) / dist;
    PSVECScale(&dir, &dir, over);
    PSVECAdd(pos, &dir, out);
    last.pos = *out;
    return true;
}

void CRope::on_update()
{
    std::vector<CRopeNode>::iterator first = m_node.begin() + 1;
    std::vector<CRopeNode>::iterator last = m_node.end() - (m_holdF ? 1 : 0);
    updateNode(first, last);
    keepLength();
    settleNode(first, last);
    m_holdF = false;
}

void CRope::updateNode(CRopeNode *first, CRopeNode *last)
{
    for (CRopeNode *it = first; it != last; ++it) {
        it->update();
    }
}

void CRope::settleNode(CRopeNode *first, CRopeNode *last)
{
    for (CRopeNode *it = first; it != last; ++it) {
        it->settle();
    }
}

/* moves both points, each half of the way */
static inline void KeepLength(CRopeNode &a, CRopeNode &b, float pieceLen)
{
    Vec dir;
    PSVECSubtract(&b.pos, &a.pos, &dir);
    float len = Length(dir);
    if (len != pieceLen && 0.0f != len) {
        PSVECScale(&dir, &dir, (len - pieceLen) / len / 2.0f);
        PSVECAdd(&a.pos, &dir, &a.pos);
        PSVECSubtract(&b.pos, &dir, &b.pos);
    }
}

void CRope::keepLength()
{
    Vec firstPos = m_node[0].pos;
    Vec lastPos = m_node.back().pos;
    int num = m_node.size();
    float pieceLen = m_len / (num - 1);
    int count = 6000 / num / (m_holdF ? 2 : 1);
    for (int i = 0; i < count; i++) {
        std::vector<CRopeNode>::iterator it = m_node.begin();
        std::vector<CRopeNode>::iterator end = m_node.end() - (m_holdF ? 2 : 1);
        for (; it != end; ++it) {
            KeepLength(it[0], it[1], pieceLen);
        }
        if (m_holdF) {
            std::vector<CRopeNode>::reverse_iterator it = m_node.rbegin();
            std::vector<CRopeNode>::reverse_iterator rend = m_node.rend() - 2;
            for (; it != rend; ++it) {
                KeepLength(it[0], it[1], pieceLen);
            }
        }
        m_node[0].pos = firstPos;
        if (m_holdF) {
            m_node.back().pos = lastPos;
        }
    }
}

void CRope::DrawHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CRope *rope = static_cast<CRope *>(modelP->hookData);
    rope->initGX(mtx);
    rope->setTev();
    rope->drawRope(mtx);
}

void CRope::ShadowHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CRope *rope = static_cast<CRope *>(modelP->hookData);
    rope->initGX(mtx);
    rope->setShadowTev();
    rope->drawRope(mtx);
}

void CRope::initGX(Mtx *mtx)
{
    static const GXVtxDescList s_vtxDesc[] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT },
        { GX_VA_NULL, GX_NONE } };
    static const GXVtxAttrFmtList s_vtxFmt[] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
        { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 }, { GX_VA_NULL } };

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(0);
    HuSprTexLoad(m_anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 0xC0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
}

void CRope::setTev()
{
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

/* black, for the alpha 0x66 of the shadow */
void CRope::setShadowTev()
{
    GXColor color = { 0, 0, 0, 0x66 };
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

static inline Vec &Add(const Vec &a, const Vec &b, Vec &out)
{
    PSVECAdd(&a, &b, &out);
    return out;
}

static inline Vec &Subtract(const Vec &a, const Vec &b, Vec &out)
{
    PSVECSubtract(&a, &b, &out);
    return out;
}

/* num points around p[1], on the side of the eye; p[0] and p[2] give the way of the rope */
void CRope::MakeRing(const Vec *p, Vec *ring, const Vec *eye, float radius, int num)
{
    Mtx m;
    Vec axis;
    Vec look;
    Vec side;
    Vec before;
    Vec after;
    PSVECSubtract(&p[1], &p[0], &before);
    PSVECSubtract(&p[2], &p[1], &after);
    if (SquareMag(before) <= 0.0f) {
        before = after;
    } else if (SquareMag(after) <= 0.0f) {
        after = before;
    }
    Normalize(Add(before, after, axis));
    Normalize(Subtract(p[1], *eye, look));
    PSVECCrossProduct(&axis, &look, &side);
    Scale(Normalize(side), radius);
    PSMTXRotAxisRad(m, &axis, MTXDegToRad(20.0f));
    PSMTXMultVecSR(m, &side, &side);
    PSMTXRotAxisRad(m, &axis, 140.0 / 180.0 * M_PI / (float)(num - 1));
    for (int i = 0; i < num; i++) {
        Add(p[1], side, ring[i]);
        PSMTXMultVecSR(m, &side, &side);
    }
}

static inline void AddTo(const Vec &add, Vec &v)
{
    PSVECAdd(&add, &v, &v);
}

void CRope::drawRope(Mtx *mtx)
{
    int num = m_node.size();
    Vec eye = { 0.0f, 0.0f, 0.0f };
    Mtx inv;
    PSMTXInverse(*mtx, inv);
    PSMTXMultVec(inv, &eye, &eye);

    std::vector<Vec> pos(num + 2);
    for (int i = 0; i < num; i++) {
        pos[i + 1] = m_node[i].pos;
    }
    pos[0] = pos[1];
    /* the end hangs over a little */
    Vec dir;
    float len = Distance(pos[num], pos[num - 1], dir);
    if (len > 0.0f) {
        AddTo(Scale(dir, 9.0f / len), pos[num]);
    }
    pos[num + 1] = pos[num];

    std::vector<Vec> ring(num * RING_NUM);
    for (int i = 0; i < num; i++) {
        MakeRing(&pos[i], &ring[i * RING_NUM], &eye, 9.0f, RING_NUM);
    }
    for (int i = 0; i < num - 1; i++) {
        float s0 = i == num - 2 ? 0.6 : 0.2;
        float s1 = s0 + 0.4;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 2 * RING_NUM);
        for (int j = 0; j < RING_NUM; j++) {
            int no = j + i * RING_NUM;
            const Vec &a = ring[no];
            const Vec &b = ring[no + RING_NUM];
            float t = j / 6.0f;
            GXPosition3f32(a.x, a.y, a.z);
            GXTexCoord2f32(s0, t);
            GXPosition3f32(b.x, b.y, b.z);
            GXTexCoord2f32(s1, t);
        }
        GXEnd();
    }
}

} // namespace m655
