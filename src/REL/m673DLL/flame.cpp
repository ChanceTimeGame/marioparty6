/* flame.cpp -- groups of flat particles that turn to the camera */
#include "REL/m673DLL/flame.h"
#include "REL/m673DLL/game_object_man.h"
#include "REL/m673DLL/random.h"
#include "REL/m673DLL/util.h"
#include "REL/m673DLL/world.h"

extern "C" void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT,
    GXTexFilter filter);

namespace m673 {

CFlameBase::CFlameBase(ANIMDATA *anim, int num, const Vec &pos) : CHookObj(4), m_anim(anim), m_pos(pos), m_num(num) {}

CSmoke::CSmoke(ANIMDATA *anim, int num, int layer, Vec pos)
    : CFlameBase(anim, num, pos), m_stopF(false), m_level(1.0f), m_dispF(true)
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
    SetVec(&p.m_dir, 0.0f, 1.0f, 0.0f);
    p.m_rot = CRandom::frandom(0.0f, 359.9f);
    p.m_width = 150.0f;
    p.m_height = 150.0f;
    p.m_scale = 0.5f;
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
                p.m_scale -= 0.005f;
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

    if (!m_dispF) {
        return;
    }
    if (0.0f == m_level) {
        return;
    }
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
        float alpha = p.m_alpha;
        alpha *= m_level;
        GXColor color = { 255, 78, 17, 0 };
        color.a = alpha;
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

void CSmoke::setDisp(bool dispF)
{
    m_dispF = dispF;
}

CFlame::CFlame(ANIMDATA *anim, int num, int layer, Vec pos)
    : CFlameBase(anim, num, pos), m_rotY(0.0f), m_swing(0.0f), m_count(0), m_onF(false)
{
    setLayer(layer);
    for (int i = 0; i < m_num; i++) {
        CFlameItem *item = new CFlameItem(i, num);
        item->m_no = i;
        m_item.push_back(item);
    }
}

CFlame::~CFlame()
{
    int num = m_item.size();
    for (int i = 0; i < num; i++) {
        delete m_item.at(i);
    }
}

void CFlame::on_update()
{
    if (!m_onF) {
        return;
    }
    for (int i = 0; i < m_num; i++) {
        CFlameItem *item = m_item.at(i);
        item->update();
        if (m_count == item->m_no * 4) {
            float rotY = 45.0 * sin(M_PI * m_swing / 180.0);
            rotY += m_rotY;
            item->start(rotY, m_pos);
            m_swing -= 760.0 / 60.0;
        }
        if (m_count >= SecToFrame(5.0f)) {
            stop();
        }
    }
    m_count++;
}

void CFlame::draw(Mtx *mtx)
{
    Mtx scale;
    Mtx base;
    Mtx trans;
    Mtx inv;
    Mtx rotY;
    Mtx rot;
    Mtx m;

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
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    PSMTXTrans(base, m_pos.x, m_pos.y, m_pos.z);
    PSMTXConcat(*mtx, base, base);
    for (int i = 0; i < m_num; i++) {
        CFlameItem *item = getItem(i);
        if (!item->m_dispF) {
            continue;
        }
        GXColor color = { 255, 78, 17, 0 };
        color.a = item->m_alpha;
        GXSetTevColor(GX_TEVREG0, color);
        PSMTXRotRad(rotY, 'y', MTXDegToRad(item->m_rotY));
        PSMTXRotRad(rot, 'z', MTXDegToRad(item->m_rot));
        PSMTXScale(scale, item->m_scale, item->m_scale, 1.0f);
        PSMTXTrans(trans, item->m_pos.x, item->m_pos.y, item->m_pos.z);
        PSMTXConcat(base, trans, m);
        PSMTXTranspose(m, inv);
        PSMTXConcat(m, inv, m);
        PSMTXConcat(m, scale, m);
        PSMTXConcat(m, rot, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        float width = item->m_width / 2.0f;
        float height = item->m_height / 2.0f;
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

void CFlame::start(float rotY)
{
    if (m_onF) {
        return;
    }
    m_onF = true;
    m_rotY = rotY;
    m_swing = 0.0f;
    m_count = 0;
    m_ofs.x = sin(M_PI * m_rotY / 180.0);
    m_ofs.y = 0.0f;
    m_ofs.z = cos(M_PI * m_rotY / 180.0);
    PSVECScale(&m_ofs, &m_ofs, 100.0f);
    m_ofs.y = 140.0f;
}

void CFlame::stop()
{
    m_onF = false;
}

static ANIMDATA *GetLightAnim()
{
    CWorld *world = CWorld::getInstance();
    return world->getAnim(CWorld::ANIM_DUST);
}

static const GXColor s_lightColor = { 255, 200, 200, 255 };

CFlameItem::CFlameItem(int no, int num) : m_hit(100.0f), m_light(&m_lightPos, 100.0f, GetLightAnim())
{
    init(0.0f);
    SetVec(&m_lightPos, 0.0f, 0.0f, 0.0f);
    m_light.setColor(s_lightColor);
    m_light.setLevel(0.0f);
    setProc(&CFlameItem::procIdle);
}

CFlameItem::~CFlameItem() {}

void CFlameItem::init(float rotY)
{
    SetVec(&m_pos, 100.0f * CRandom::frandom(-0.2f, 0.2f), 100.0f * CRandom::frandom(-0.2f, 0.2f), 0.0f);
    SetVec(&m_dir, 0.0f, 0.0f, 0.0f);
    m_dir.x = sin(M_PI * rotY / 180.0);
    m_dir.z = cos(M_PI * rotY / 180.0);
    m_dir.y = 0.01f;
    m_rot = CRandom::frandom(0.0f, 359.9f);
    m_width = 150.0f;
    m_height = 150.0f;
    m_scale = 0.3f;
    m_scaleSpeed = 0.02f;
    m_speed = 10.0f;
    m_alpha = 0.0f;
    m_dispF = false;
    m_wait = 0;
    m_light.setSize(0.0f);
    m_hit.setRadius(m_width * m_scale / 2.0f);
}

void CFlameItem::start(float rotY, Vec base)
{
    init(rotY);
    SetVec(&m_base, base);
    m_rotY = rotY;
    m_dispF = true;
    m_light.setLevel(0.0f);
    m_light.setSize(m_width);
    SetVec(&m_lightPos, 0.0f, 0.0f, 0.0f);
    SetVec(&m_hit.m_pos, m_base.x, m_base.y, m_base.z);
    setProc(&CFlameItem::procWait);
}

void CFlameItem::update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    SetVec(&m_lightPos, m_hit.m_pos);
    m_light.setSize(m_width * m_scale * 3.0f);
    m_hit.setRadius(m_width * m_scale / 2.0f);
}

void CFlameItem::procWait()
{
    if (m_wait) {
        m_wait--;
        return;
    }
    m_hit.m_type = HIT_ATTACK;
    m_hit.m_activeF = true;
    setProc(&CFlameItem::procIn);
}

void CFlameItem::procIdle() {}

void CFlameItem::procIn()
{
    m_alpha = 255.0f;
    m_alpha += 10.0f;
    if (m_alpha > 255.0f) {
        m_alpha = 255.0f;
    }
    m_light.setLevel(0.5f * (m_alpha / 255.0f));
    if (m_alpha < 255.0f) {
        return;
    }
    m_light.setLevel(0.5f);
    setProc(&CFlameItem::procMove);
}

void CFlameItem::procMove()
{
    if (!IsZero(m_dir)) {
        PSVECNormalize(&m_dir, &m_dir);
    }
    Vec move = m_dir;
    Scale(move, m_speed);
    PSVECAdd(&m_pos, &move, &m_pos);
    PSVECAdd(&m_pos, &m_base, &m_hit.m_pos);
    m_hit.m_pos.y -= 100.0;
    m_scale += m_scaleSpeed;
    m_speed *= 0.985f;
    if (m_scale > 1.0f) {
        m_dir.y *= 1.2f;
    }
    if (m_scale > 1.5f) {
        m_alpha -= 25.0f;
        if (m_alpha < 30.0f) {
            m_hit.m_activeF = false;
        }
        if (m_alpha < 0.0f) {
            m_alpha = 0.0f;
            m_dispF = false;
            m_hit.m_activeF = false;
            setProc(&CFlameItem::procIdle);
        }
        float level = 0.5f * (m_alpha / 255.0f);
        m_light.setLevel(level);
    }
}

/* nothing calls it: the file uses vec.cpp's */
bool IsZero(Vec v)
{
    return 0.0f == v.x && 0.0f == v.y && 0.0f == v.z;
}

} // namespace m673
