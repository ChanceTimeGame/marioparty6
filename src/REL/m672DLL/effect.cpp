/* effect.cpp -- groups of flat particles that always face the camera */
#include "REL/m672DLL/effect.h"
#include "REL/m672DLL/game_object_man.h"
#include "REL/m672DLL/random.h"

extern "C" void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT,
    GXTexFilter filter);

static inline Vec &Scale(Vec &v, float scale)
{
    PSVECScale(&v, &v, scale);
    return v;
}

namespace m672 {

static bool IsZero(Vec v);

CEffect::CEffect(ANIMDATA *anim, int num, const Vec &pos) : CHookObj(3), m_anim(anim), m_pos(pos), m_num(num) {}

CSmoke::CSmoke(ANIMDATA *anim, int num, int layer, Vec pos) : CEffect(anim, num, pos), m_stopF(false)
{
    setLayer(layer);
    m_proc = 0;
    for (int i = 0; i < m_num; i++) {
        CSmokeParticle p;
        initParticle(p);
        p.m_wait = SecToFrame(2.0 * i / num);
        if (p.m_wait == 0) {
            p.m_dispF = true;
        } else {
            p.m_dispF = false;
        }
        m_particle.push_back(p);
    }
}

CSmoke::~CSmoke() {}

void CSmoke::initParticle(CSmokeParticle &p)
{
    Vec pos;
    SetVec(&pos, CRandom::frandom(-5.0f, 5.0f), CRandom::frandom(-5.0f, 5.0f), CRandom::frandom(5.0f, 5.0f));
    SetVec(&p.m_pos, pos);
    SetVec(&p.m_dir, 0.0f, 0.5f, 0.0f);
    p.m_rot = CRandom::frandom(0.0f, 359.9f);
    p.m_width = 75.0f;
    p.m_height = 75.0f;
    p.m_scale = 0.9f;
    p.m_alpha = 0.0f;
    p.m_speed = 50.0f / 60.0f;
    p.m_state = CSmokeParticle::STATE_WAIT;
}

void CSmoke::on_update()
{
    for (int i = 0; i < m_num; i++) {
        CSmokeParticle &p = m_particle.at(i);
        switch (p.m_state) {
            case CSmokeParticle::STATE_WAIT:
                if (p.m_wait) {
                    p.m_wait--;
                } else {
                    p.m_state = CSmokeParticle::STATE_IN;
                    p.m_dispF = true;
                }
                break;
            case CSmokeParticle::STATE_IN:
                p.m_alpha += 10.0f;
                if (p.m_alpha < 255.0f) {
                    break;
                }
                p.m_alpha = 255.0f;
                p.m_state = CSmokeParticle::STATE_MOVE;
                break;
            case CSmokeParticle::STATE_MOVE:
                if (!IsZero(p.m_dir)) {
                    PSVECNormalize(&p.m_dir, &p.m_dir);
                }
                Vec move = p.m_dir;
                Scale(move, p.m_speed);
                PSVECAdd(&p.m_pos, &move, &p.m_pos);
                p.m_scale -= 0.01f;
                if (p.m_scale <= 0.0f) {
                    if (m_stopF) {
                        p.m_state = CSmokeParticle::STATE_END;
                        p.m_dispF = false;
                    } else {
                        initParticle(p);
                    }
                }
                break;
        }
    }
}

void CSmoke::draw(Mtx *mtx)
{
    Mtx scale;
    Mtx trans;
    Mtx base;
    Mtx m;
    Mtx inv;
    Mtx rot;

    PSMTXTranspose(*mtx, inv); /* turns to the camera */
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_DIVIDE_2, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    PSMTXTrans(base, m_pos.x, m_pos.y, m_pos.z);
    for (int i = 0; i < m_num; i++) {
        CSmokeParticle p = getParticle(i);
        if (!p.m_dispF) {
            continue;
        }
        GXColor color = { 255, 78, 17, 0 };
        color.a = p.m_alpha;
        GXSetTevColor(GX_TEVREG0, color);
        PSMTXScale(scale, p.m_scale, p.m_scale, 1.0f);
        PSMTXTrans(trans, p.m_pos.x, p.m_pos.y, p.m_pos.z);
        PSMTXRotRad(rot, 'z', MTXDegToRad(p.m_rot));
        PSMTXConcat(*mtx, base, m);
        PSMTXConcat(m, trans, m);
        PSMTXConcat(m, inv, m);
        PSMTXConcat(m, scale, m);
        PSMTXConcat(m, rot, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        float width = p.m_width / 2.0f;
        float height = p.m_height / 2.0f;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-width, height, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(width, height, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(width, -height, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(-width, -height, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXEnd();
    }
}

CGas::CGas(ANIMDATA *anim, int num, int layer, Vec pos)
    : CEffect(anim, num, pos), m_rotY(0.0f), m_drawRotY(0.0f), m_startF(false), m_stopF(false)
{
    setLayer(layer);
    m_proc = 0;
    for (int i = 0; i < m_num; i++) {
        CGasParticle p;
        initParticle(p);
        p.m_wait = SecToFrame(2.0f * i / num);
        p.m_dispF = false;
        m_particle.push_back(p);
        m_hit.push_back(new CHitSphere(100.0f));
        CHitSphere *hit = static_cast<CHitSphere *>(m_hit.at(i));
        hit->setPos(pos);
        hit->setRadius(0.0f);
        hit->m_type = 2;
    }
}

CGas::~CGas() {}

void CGas::initParticle(CGasParticle &p)
{
    SetVec(&p.m_pos, 100.0f * CRandom::frandom(-0.3f, 0.3f), 100.0f * CRandom::frandom(-0.3f, 0.3f), 0.0f);
    SetVec(&p.m_dir, 0.0f, 0.0f, 0.0f);
    p.m_dir.z = 1.0f;
    p.m_dir.y = 0.01f;
    p.m_rot = CRandom::frandom(0.0f, 359.9f);
    p.m_width = 150.0f;
    p.m_height = 150.0f;
    p.m_scale = 0.2f;
    p.m_scaleSpeed = 0.02f;
    p.m_speed = 20.0f;
    p.m_alpha = 0.0f;
    p.m_state = CGasParticle::STATE_WAIT;
}

void CGas::on_update()
{
    if (!m_startF) {
        return;
    }
    for (int i = 0; i < m_num; i++) {
        CGasParticle &p = m_particle.at(i);
        switch (p.m_state) {
            case CGasParticle::STATE_WAIT:
                if (p.m_wait) {
                    p.m_wait--;
                } else {
                    p.m_rotY = m_rotY;
                    p.m_dispF = true;
                    p.m_state = CGasParticle::STATE_IN;
                }
                break;
            case CGasParticle::STATE_IN:
                p.m_alpha += 10.0f;
                if (p.m_alpha < 255.0f) {
                    break;
                }
                p.m_alpha = 255.0f;
                p.m_state = CGasParticle::STATE_MOVE;
                break;
            case CGasParticle::STATE_MOVE:
                CHitSphere *hit = static_cast<CHitSphere *>(m_hit.at(i));
                if (!IsZero(p.m_dir)) {
                    PSVECNormalize(&p.m_dir, &p.m_dir);
                }
                Vec move = p.m_dir;
                Scale(move, p.m_speed);
                PSVECAdd(&p.m_pos, &move, &p.m_pos);
                Mtx rot;
                PSMTXRotRad(rot, 'y', MTXDegToRad(p.m_rotY));
                Vec pos;
                PSMTXMultVec(rot, &p.m_pos, &pos);
                PSVECAdd(&pos, &m_pos, &pos);
                hit->setPos(pos);
                hit->setRadius(p.m_width * p.m_scale / 2.0f / 2.0f);
                p.m_scale += p.m_scaleSpeed;
                p.m_speed *= 0.985f;
                if (p.m_scale > 1.0f) {
                    p.m_dir.y *= 1.1f;
                }
                if (p.m_scale > 1.5f) {
                    p.m_alpha -= 25.0f;
                    if (p.m_alpha < 0.0f) {
                        if (m_stopF) {
                            p.m_state = CGasParticle::STATE_END;
                            p.m_dispF = false;
                        } else {
                            initParticle(p);
                            hit->setRadius(p.m_width * p.m_scale / 2.0f);
                        }
                    }
                }
                break;
        }
    }
}

void CGas::draw(Mtx *mtx)
{
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    for (int i = 0; i < m_num; i++) {
        CGasParticle p = getParticle(i);
        if (!p.m_dispF) {
            continue;
        }
        GXColor color = { 255, 78, 17, 0 };
        color.a = p.m_alpha;
        GXSetTevColor(GX_TEVREG0, color);
        Mtx scale;
        Mtx trans;
        Mtx inv;
        Mtx rotY;
        Mtx potRotY;
        Mtx rot;
        Mtx m;
        Vec pos;
        Vec ofs;
        PSMTXRotRad(potRotY, 'y', MTXDegToRad(m_drawRotY));
        PSMTXRotRad(rotY, 'y', MTXDegToRad(p.m_rotY));
        PSMTXMultVec(potRotY, &m_ofs, &ofs);
        PSMTXMultVec(rotY, &p.m_pos, &pos);
        PSVECAdd(&pos, &ofs, &pos);
        PSVECAdd(&pos, &m_pos, &pos);
        PSMTXRotRad(rot, 'z', MTXDegToRad(p.m_rot));
        PSMTXScale(scale, p.m_scale, p.m_scale, 1.0f);
        PSMTXTrans(trans, pos.x, pos.y, pos.z);
        PSMTXConcat(*mtx, trans, m);
        PSMTXConcat(m, rotY, m);
        PSMTXTranspose(m, inv);
        PSMTXConcat(m, inv, m);
        PSMTXConcat(m, scale, m);
        PSMTXConcat(m, rot, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        float width = p.m_width / 2.0f;
        float height = p.m_height / 2.0f;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-width, height, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(width, height, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(width, -height, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(-width, -height, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXEnd();
    }
}

/* the particles are set up again, but only in the copies: retail does not store them back */
void CGas::start()
{
    m_startF = true;
    for (int i = 0; i < m_num; i++) {
        CGasParticle p = m_particle.at(i);
        initParticle(p);
        CHit *hit = m_hit.at(i);
        hit->on();
    }
}

void CGas::stop()
{
    m_stopF = true;
    for (int i = 0; i < m_num; i++) {
        CHit *hit = m_hit.at(i);
        hit->off();
    }
}

CWarp::CWarp(ANIMDATA *anim, ANIMDATA *sparkAnim, int num, int layer, Vec pos)
    : CEffect(anim, num, pos), m_sparkAnim(sparkAnim)
{
    setLayer(layer);
    init();
}

CWarp::~CWarp() {}

void CWarp::init()
{
    m_width = 350.0f;
    m_height = 350.0f;
    m_rotY = 0.0f;
    m_scale = 1.0f;
    m_scaleOfs = 0.0f;
    m_wave = 0.0f;
    m_alpha = 0.0f;
    m_startF = false;
    m_stopF = false;
    m_state = STATE_IN;
    for (int i = 0; i < m_num; i++) {
        CWarpParticle p;
        initParticle(p, i);
        m_particle.push_back(p);
    }
}

void CWarp::initParticle(CWarpParticle &p, int no)
{
    SetVec(&p.m_pos, 0.0f, 0.0f, 0.0f);
    p.m_width = 80.0f;
    p.m_height = 80.0f;
    p.m_scale = 1.0f;
    p.m_angle = 360.0f / m_num * no;
    p.m_wave = CRandom::frandom(0.0f, 359.9f);
    p.m_angleSpeed = 18.0f;
    p.m_waveSpeed = 2.0 * (1.0 / 60.0 * CRandom::frandom(360.0f, 720.0f));
    p.m_radius = 100.0f * CRandom::frandom(0.8f, 1.0f);
    p.m_rot = CRandom::frandom(0.0f, 359.9f);
}

void CWarp::on_update()
{
    if (!m_startF) {
        return;
    }
    switch (m_state) {
        case STATE_IN: {
            float alpha = 128.0 * (1.0 - 2.0f * m_scaleOfs);
            if (m_alpha < alpha) {
                m_alpha += 2.0f;
            } else {
                m_alpha = alpha;
                m_state = STATE_MOVE;
            }
            break;
        }
        case STATE_MOVE:
            if (!m_stopF) {
                m_alpha = 128.0 * (1.0 - 2.0f * m_scaleOfs);
            } else {
                m_alpha -= 10.0f;
                if (m_alpha < 0.0f) {
                    init();
                }
            }
            break;
    }
    m_rotY += 1080.0 / 60.0;
    if (m_rotY > 360.0f) {
        m_rotY -= 360.0f;
    }
    m_wave += 720.0 / 60.0;
    m_scaleOfs = 0.05f * sin(M_PI * m_wave / 180.0);
    m_scale = 1.0f + m_scaleOfs;
    for (int i = 0; i < m_num; i++) {
        CWarpParticle &p = m_particle.at(i);
        p.m_pos.x = p.m_radius * cos(M_PI * p.m_angle / 180.0);
        p.m_pos.z = p.m_radius * sin(M_PI * p.m_angle / 180.0);
        p.m_pos.y = 10.0 + 100.0 * (0.1f * sin(M_PI * p.m_wave / 180.0));
        p.m_wave -= p.m_waveSpeed;
        p.m_angle -= p.m_angleSpeed;
        if (p.m_wave < 0.0f) {
            p.m_wave += 360.0f;
        }
        if (p.m_angle < 0.0f) {
            p.m_angle += 360.0f;
        }
    }
}

void CWarp::draw(Mtx *mtx)
{
    Mtx scale;
    Mtx trans;
    Mtx rotY;
    Mtx m;

    if (!m_startF) {
        return;
    }
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(m_sparkAnim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_DIVIDE_2, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXColor color = { 255, 255, 255, 0 };
    color.a = m_alpha;
    GXSetTevColor(GX_TEVREG0, color);
    PSMTXTrans(trans, m_pos.x, m_pos.y, m_pos.z);
    PSMTXScale(scale, m_scale, 1.0f, m_scale);
    PSMTXRotRad(rotY, 'y', MTXDegToRad(m_rotY));
    PSMTXConcat(*mtx, trans, m);
    PSMTXConcat(m, scale, m);
    PSMTXConcat(m, rotY, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    float ringWidth = m_width / 2.0f;
    float ringHeight = m_height / 2.0f;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-ringWidth, 0.0f, -ringHeight);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(ringWidth, 0.0f, -ringHeight);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(ringWidth, 0.0f, ringHeight);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-ringWidth, 0.0f, ringHeight);
    GXTexCoord2f32(1.0f, 0.0f);
    GXEnd();
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
    GXColor sparkColor = { 255, 255, 255, 0 };
    sparkColor.a = m_alpha;
    GXSetTevColor(GX_TEVREG0, sparkColor);
    for (int i = 0; i < m_num; i++) {
        Mtx inv;
        Mtx rot;
        CWarpParticle p = getParticle(i);
        Vec pos;
        PSVECAdd(&p.m_pos, &m_pos, &pos);
        PSMTXTrans(trans, pos.x, pos.y, pos.z);
        PSMTXScale(scale, p.m_scale, p.m_scale, 1.0f);
        PSMTXRotRad(rot, 'z', MTXDegToRad(p.m_rot));
        PSMTXConcat(*mtx, trans, m);
        PSMTXTranspose(m, inv);
        PSMTXConcat(m, inv, m);
        PSMTXConcat(m, scale, m);
        PSMTXConcat(m, rot, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        float width = p.m_width / 2.0f;
        float height = p.m_height / 2.0f;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-width, height, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(width, height, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(width, -height, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(-width, -height, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXEnd();
    }
}

void CWarp::start()
{
    m_startF = true;
}

void CWarp::stop()
{
    m_stopF = true;
}

static bool IsZero(Vec v)
{
    return 0.0f == v.x && 0.0f == v.y && 0.0f == v.z;
}

} // namespace m672
