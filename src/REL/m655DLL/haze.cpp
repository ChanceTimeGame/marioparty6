/* haze.cpp -- the hot air. The file name is ours: retail has no Id string here.
 * This file uses math.h itself: sqrtf's two static constants open its .rodata (see game.h). */
#define M655DLL_MATH_H
extern "C" {
#include <math.h>
}
#include "REL/m655DLL/haze.h"
#include "REL/m655DLL/m655.h"
#include "REL/m655DLL/random.h"

extern "C" {
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);
}

namespace m655 {

static inline Vec &LerpVec(Vec &v, const Vec &a, const Vec &b, double t)
{
    v.x = Lerp(a.x, b.x, t);
    v.y = Lerp(a.y, b.y, t);
    v.z = Lerp(a.z, b.z, t);
    return v;
}

static inline Vec &Add(Vec &v, const Vec &a)
{
    PSVECAdd(&a, &v, &v);
    return v;
}

/* the bytes of a texture buffer */
static inline void *GetData(std::vector<s8> &v)
{
    return v.begin();
}

static Vec s_vel;    /* of the particles, against the camera's */
static bool s_copyF; /* the frame is not copied yet */

inline CHazeParticle::CHazeParticle(const Vec &pos)
    : m_pos(pos), m_size(CRandom::frandom(1.0f, 5.0f)), m_life(SecToFrame(CRandom::frandom(2.0f, 4.0f)))
{
}

bool CHazeParticle::update()
{
    m_prev = m_pos;
    PSVECAdd(&s_vel, &m_pos, &m_pos);
    LerpVec(m_prev, m_pos, m_prev, SecToFrame(0.5));
    return --m_life > 0;
}

CHaze::CHaze()
    : CHookObj(2), m_buf(GXGetTexBufferSize(WIDTH, HEIGHT, GX_TF_RGB565, GX_FALSE, 0)), m_level(0.0f, 0), m_dist(0.0f)
{
    m_anim = HuSprAnimDataRead(0x72001E);
    setLayer(2);
    GXInitTexObj(&m_tex, GetData(m_buf), WIDTH, HEIGHT, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    float dummy;
    Hu3DCameraPerspectiveGet(1, &m_fov, &dummy, &dummy);
    s_copyF = true;
    s_vel.x = 0.0f;
    s_vel.y = 0.0f;
    s_vel.z = 0.0f;
}

CHaze::~CHaze() {}

void CHaze::setLevel(float level)
{
    m_level.set(level, SecToFrame(0.1));
}

void CHaze::on_update()
{
    UpdateLerp(m_level);
    updateCamera();
    float step = 10.0f;
    while (m_dist >= step) {
        m_dist -= step;
        if (m_level.get() > 0.0) {
            addParticle();
        }
    }
    std::list<CHazeParticle>::iterator it = m_particle.begin();
    std::list<CHazeParticle>::iterator end = m_particle.end();
    for (; it != end; ++it) {
        if (!it->update()) {
            m_particle.erase(it); /* the loop goes on from the deleted node (retail) */
        }
    }
    s_copyF = true;
}

/* the particles drift against the camera's movement */
void CHaze::updateCamera()
{
    Vec old = m_camPos;
    Vec move;
    Hu3DCameraPosGet(1, &m_camPos, &move, &move);
    if (m_level.get() <= 0.0) {
        m_dist = 0.0f;
        PSVECScale(&move, &s_vel, -1.0f);
    } else {
        PSVECSubtract(&m_camPos, &old, &move);
        m_dist += Length(move);
        PSVECScale(&move, &move, -1.0f);
        LerpVec(s_vel, s_vel, move, 0.05);
    }
}

void CHaze::addParticle()
{
    float range = 1200.0f;
    Vec pos;
    SetVec(&pos, range * CRandom::frandom(-1.0f, 1.0f), range * CRandom::frandom(-1.0f, 1.0f),
        range * CRandom::frandom(-1.0f, 1.0f));
    m_particle.push_back(CHazeParticle(Add(pos, m_camPos)));
}

void CHaze::draw(Mtx *mtx)
{
    if (m_level.get() > 0.0) {
        setupGX();
        drawFrame();
        drawParticles(mtx);
    }
    if (s_copyF) {
        s_copyF = false;
        copyFrame();
    }
}

void CHaze::copyFrame()
{
    GXSetTexCopySrc(0, 0, WIDTH, HEIGHT);
    GXSetTexCopyDst(WIDTH, HEIGHT, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(GetData(m_buf), GX_FALSE);
    GXPixModeSync();
}

void CHaze::setupGX()
{
    static const GXColor s_color = { 9, 9, 9, 0 };
    static const GXVtxDescList s_vtxDesc[] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
    static const GXVtxAttrFmtList s_vtxFmt[]
        = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 }, { GX_VA_NULL, GX_POS_XY, GX_U8, 0 } };

    GXColor color = s_color;
    color.a = 232.0 * m_level.get();
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumChans(0);
    GXLoadTexObj(&m_tex, GX_TEXMAP0);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
}

/* the last frame over the whole screen */
void CHaze::drawFrame()
{
    Mtx m;
    PSMTXIdentity(m);
    MtxPtr mp = m;
    GXLoadPosMtxImm(mp, GX_PNMTX0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    float t = tan(M_PI * (m_fov / 2) / 180.0);
    float w = 1.2f * t;
    float h = t;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w, h, -1.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(w, h, -1.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(w, -h, -1.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-w, -h, -1.0f);
    GXTexCoord2f32(0.0f, 1.0f);
}

/* the same frame through the particles */
void CHaze::drawParticles(Mtx *mtx)
{
    static const float s_indMtx[2][3] = { { 0.02f, 0.0f, 0.0f }, { 0.0f, -0.02f, 0.0f } };
    Mtx m;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    C_MTXLightPerspective(m, m_fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(m, *mtx, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX3x4);
    GXSetNumTexGens(2);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetIndTexMtx(GX_ITM_0, (float(*)[3])s_indMtx, 0);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetNumTevStages(1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    std::list<CHazeParticle>::iterator it = m_particle.begin();
    std::list<CHazeParticle>::iterator end = m_particle.end();
    for (; it != end; ++it) {
        it->draw();
    }
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumIndStages(0);
}

void CHazeParticle::draw() const
{
    Vec v[4];
    SetVec(&v[0], m_pos.x - m_size, m_pos.y, m_pos.z);
    SetVec(&v[1], m_prev.x - m_size, m_prev.y, m_prev.z);
    SetVec(&v[2], m_prev.x + m_size, m_prev.y, m_prev.z);
    SetVec(&v[3], m_pos.x + m_size, m_pos.y, m_pos.z);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(v[0].x, v[0].y, v[0].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(v[1].x, v[1].y, v[1].z);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(v[2].x, v[2].y, v[2].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(v[3].x, v[3].y, v[3].z);
    GXTexCoord2f32(1.0f, 0.0f);
}

} // namespace m655
