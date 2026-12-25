/* bubble.cpp -- the file name is ours: retail has no Id string here. */
#include "REL/m677DLL/bubble.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/spark_rain.h"
#include "REL/m677DLL/game_object_man.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

extern "C" void GXSetVtxAttrFmtv(GXVtxFmt fmt, const GXVtxAttrFmtList *list);

namespace m677 {

/* the disk of light is seen below this height */
static const float s_diskHeight = MeterToCm(10.0);
static const float s_lightDistance = MeterToCm(0.2);

inline Vec &Subtract(const Vec &a, const Vec &b, Vec &out)
{
    PSVECSubtract(&a, &b, &out);
    return out;
}

int CBubble::GetNum()
{
    std::vector<CGameObj *> obj;

    CGameObjMan::GetObjs(ID, obj);
    return obj.size();
}

CBubble::CBubble(const CModel &model, const Vec &pos, float rotY, bool hitF)
    : CHookObj(ID), m_proc(&CBubble::procStart), m_hitF(hitF), m_light(-1), m_model(model), m_pos(pos), m_rate(1.0f, 0),
      m_phase(0.0f), m_timer(0)
{
    setLayer(4);
    m_model.setLayer(4);
    m_model.setAttr(HU3D_MOTATTR_LOOP);
    m_model.resetAttr(HU3D_ATTR_DISPOFF);
    m_model.setRotY(rotY);
    SetVec(&m_vel, 0.0, 0.0, 0.0);
}

CBubble::~CBubble()
{
    if (m_light >= 0) {
        Hu3DGLightKill(m_light);
    }
}

void CBubble::on_update()
{
    if (m_light >= 0) {
        move();
        updateLight();
    }
    m_phase += 2.0 * M_PI / SecToFrame(0.8);
    if (m_proc) {
        (this->*m_proc)();
    } else {
        delete this;
    }
}

void CBubble::move()
{
    PSVECAdd(&m_vel, &m_pos, &m_pos);
    m_vel.y -= s_gravity;
    if (m_pos.y <= 0.0f) {
        m_pos.y = 0.0f;
        m_vel.y = 0.0f;
    }
    float height = MeterToCm(0.4f);
    Vec pos = m_pos;
    pos.y += (double)height * m_rate.get();
    m_model.setPos(&pos);
    m_model.setScale(m_rate.get());
}

bool CBubble::createLight()
{
    m_light = Hu3DGLightCreate(m_pos.x, m_pos.y, m_pos.z, 0.0f, 0.0f, 1.0f, 255, 160, 0);
    if (m_light < 0) {
        return false;
    }
    Hu3DGLightStaticSet(m_light, TRUE);
    return true;
}

/* it shines along the camera's way */
void CBubble::updateLight()
{
    if (m_light >= 0) {
        Vec dir;
        Vec camera;
        Vec up;

        Hu3DCameraPosGet(1, &camera, &up, &dir);
        Normalize(Subtract(camera, dir, dir));
        Hu3DGLightPointSet(m_light, (double)s_lightDistance * m_rate.get(), 0.99f, GX_DA_STEEP);
        Hu3DGLightPosSetV(m_light, (HuVecF *)&m_pos, (HuVecF *)&dir);
    }
}

void CBubble::procStart()
{
    if (createLight()) {
        setProc(&CBubble::procFall);
    }
}

void CBubble::procFall()
{
    if (!(m_pos.y > 0.0f)) {
        CPlayer::getInstance()->rumble(0, SecToFrame(0.15));
        SetLerp(m_rate, 0.6f, 1.0f, SecToFrame(0.3));
        m_timer.set(SecToFrame(1));
        createSpark(64);
        PlaySe(0x8C9);
        setProc(&CBubble::procStay);
    }
}

void CBubble::procStay()
{
    UpdateLerp(m_rate);
    if (m_rate.isEnd() && m_timer.update()) {
        if (m_hitF) {
            CPlayer::getInstance()->rumble(CPlayerInfo::RUMBLE_HEAVY, SecToFrame(0.8));
        }
        SetLerp(m_rate, 0.0f, SecToFrame(0.8));
        setProc(&CBubble::procVanish);
    }
}

/* the player goes dark and smokes; the sparks climb up to the middle of the player */
void CBubble::burnPlayer(float rate)
{
    CPlayer &player = *CPlayer::getInstance();

    player.setColorRate(Lerp(0.0, 0.7, rate));
    Vec pos = player.getPos();
    pos.y += 0.5 * rate * player.getHeight();
    new CSparkRain(&pos, 400.0f, 1.0f, 10);
    if (rate < 1.0) {
        CEffectMan &effect = *CEffectMan::getInstance();

        effect.createSmoke(&pos, 8, 0.3f, 3.0f, 1);
    }
}

void CBubble::procVanish()
{
    UpdateLerp(m_rate);
    if (m_hitF) {
        burnPlayer(1.0 - m_rate.get());
    }
    if (m_rate.isEnd()) {
        createSpark(32);
        PlaySe(0x8CA);
        setProc(0);
    }
}

void CBubble::createSpark(int num)
{
    new CSparkRain(&m_pos, 200.0f, 2.0f, num);
}

void CBubble::draw(Mtx *mtx)
{
    if (m_rate.get() <= 0.0 || m_pos.y >= s_diskHeight) {
        return;
    }
    setupDraw(mtx);
    drawDisk();
}

void CBubble::setupDraw(Mtx *mtx)
{
    float size = m_rate.get() * (60.0 + 5.0 * sin(m_phase));
    Mtx m;

    PSMTXScale(m, size, 1.0f, size);
    PSMTXTransApply(m, m, m_pos.x, 0.5f, m_pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    u8 alpha = Lerp(255, 0, Clamp(m_pos.y / s_diskHeight, 0.0f, 1.0f));
    GXColor color = { 0, 0, 0, 0 };
    color.a = (u8)alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
}

/* the middle and twelve points round it */
static const GXVtxDescList s_vtxDesc[] = {
    { GX_VA_POS, GX_INDEX8 },
    { GX_VA_CLR0, GX_INDEX8 },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList s_vtxFmt[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_S8, 6 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};
static const s8 s_vtxPos[13][3] ATTRIBUTE_ALIGN(32) = {
    { 0, 0, 0 },     { 0, 0, 64 },   { 31, 0, 55 },   { 55, 0, 32 },  { 64, 0, 0 },    { 55, 0, -31 }, { 31, 0, -55 },
    { 0, 0, -64 },   { -31, 0, -55 }, { -55, 0, -32 }, { -64, 0, 0 }, { -55, 0, 32 }, { -32, 0, 55 },
};
static const u16 s_vtxColor[2] ATTRIBUTE_ALIGN(32) = { 0xFC0F, 0xF000 };
static const u8 s_dispList[32] ATTRIBUTE_ALIGN(32) = {
    GX_TRIANGLEFAN, 0, 14, 0, 0, 1, 1, 2, 1, 3, 1, 4, 1, 5, 1, 6, 1, 7, 1, 8, 1, 9, 1, 10, 1, 11, 1, 12, 1, 1, 1, 0,
};

void CBubble::drawDisk()
{
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, s_vtxFmt);
    GXSetArray(GX_VA_POS, (void *)s_vtxPos, 3);
    GXSetArray(GX_VA_CLR0, (void *)s_vtxColor, 2);
    GXCallDisplayList((void *)s_dispList, sizeof(s_dispList));
}

} // namespace m677
