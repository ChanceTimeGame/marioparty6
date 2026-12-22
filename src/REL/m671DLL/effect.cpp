/* effect.cpp -- the effects. The file name is ours: retail has no Id string here. */
#include "REL/m671DLL/effect.h"
#include "REL/m671DLL/random.h"
#include "REL/m671DLL/sound3d.h"
#include "REL/m671DLL/world.h"

extern "C" void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

namespace m671 {

#define FRAME_TIME (1.0 / 60.0)

/* cm per second squared, and per frame squared */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

CHitEffect::CHitEffect(ANIMDATA *anim, const Vec *pos) : CGameObj(2), m_particle(Hook, anim, PARTICLE_NUM)
{
    ((CModel &)m_particle).setPos(pos);
    ((CModel &)m_particle).setLayer(2);
    m_particle.setScale(0.0f);
    m_particle.setTPLvl(0.0f);
}

CHitEffect::~CHitEffect() {}

void CHitEffect::on_update()
{
    HU3D_PARTICLE *particle = m_particle.getParticle();
    if (particle->dataCnt < 0) {
        delete this;
    }
}

static const GXColor s_hitColor = { 250, 250, 230, 128 };

void CHitEffect::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];

    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            float angle = CRandom::frandom(-(float)M_PI, (float)M_PI);
            data->vel.x = cos(angle);
            data->vel.y = 0.0f;
            data->vel.z = sin(angle);
            data->pos.x = 100.0f * (0.1f * data->vel.x);
            data->pos.y = 50.0f + CRandom::frandom(0.0f, 50.0f);
            data->pos.z = 100.0f * (0.1f * data->vel.z);
            data->vel.x *= 10.0f;
            data->vel.z *= 10.0f;
            data->color = s_hitColor;
            data->scale = 150.0f;
        }
    }
    int count = 0;
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        if (data->scale <= 0.0f) {
            continue;
        }
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        data->vel.x *= 0.9f;
        data->vel.z *= 0.9f;
        data->scale += 5.0 / 60.0;
        int alpha = data->color.a;
        alpha -= 4;
        if (alpha < 0) {
            alpha = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = alpha;
        count++;
    }
    particle->emitCnt = count;
}

static const GXColor s_steamColor[] = { { 210, 220, 240, 0 }, { 180, 190, 220, 0 }, { 160, 180, 200, 0 }, { 120, 130, 160, 0 } };

void CSteam::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CSteam *steam = (CSteam *)particle->work;
    steam->hook(mtx);
}

void CSteam::init(HU3D_PARTICLE_DATA *data)
{
    data->time = 0;
    data->parManId = (CRandom::irandom() & 3) + 2;
    data->pos.x = CRandom::frandom(-(100.0f * 0.3f), 100.0f * 0.3f);
    data->pos.y = 0.0f;
    data->pos.z = CRandom::frandom(-(100.0f * 0.3f), 100.0f * 0.3f);
    data->vel.x = CRandom::frandom(-0.5f, 0.5f);
    data->vel.y = FRAME_TIME * (100.0f * CRandom::frandom(5.0f, 6.0f));
    data->vel.z = CRandom::frandom(-0.5f, 0.5f);
    data->scale = 100.0f * (0.4f + CRandom::frandom(0.0f, 0.2f));
    data->zRot = MTXDegToRad(CRandom::frandom(0.0f, 360.0f));
    data->color = s_steamColor[CRandom::irandom() & 3];
}

CSteam::CSteam(ANIMDATA *anim, const Vec *pos, const Vec *rot) : CGameObj(2), m_pos(*pos)
{
    const HU3D_MODELID model = Hu3DParticleCreate(anim, PARTICLE_NUM);
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(model, Hook);
    Hu3DModelCameraSet(model, 1);
    Hu3DParticleBlendModeSet(model, 0);
    Hu3DModelLayerSet(model, 6);
    Hu3DModelPosSetV(model, (Vec *)pos);
    Hu3DModelRotSetV(model, (Vec *)rot);
    m_model = model;
    HU3D_PARTICLE_DATA *end = &m_particle->data[m_particle->maxCnt];
    for (HU3D_PARTICLE_DATA *data = m_particle->data; data != end; data++) {
        data->scale = 0.0f;
    }
    m_state = STATE_WAIT;
    m_time = 0.0f;
    m_wait = 2.0f;
    m_endF = false;
}

CSteam::~CSteam()
{
    m_particle->work = NULL;
    Hu3DModelKill(m_model);
}

void CSteam::on_update()
{
    switch (m_state) {
    case STATE_WAIT:
        m_time += FRAME_TIME;
        if (m_time < m_wait) {
            break;
        }
        m_time = 0.0f;
        PlaySound3D(1, 0x8A2, &m_pos);
        m_state++;
    case STATE_START: {
        HU3D_PARTICLE_DATA *end = &m_particle->data[m_particle->maxCnt];
        for (HU3D_PARTICLE_DATA *data = m_particle->data; data != end; data++) {
            init(data);
        }
        m_state++;
    }
    case STATE_BLOW:
        m_time += FRAME_TIME;
        if (m_endF) {
            m_wait = CRandom::frandom(4.0f, 6.0f);
            m_time = 0.0f;
            m_state = STATE_WAIT;
        }
        break;
    }
}

void CSteam::hook(MtxPtr mtx)
{
    HU3D_PARTICLE *particle = m_particle;
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];

    m_endF = true;
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        if (0.0f == data->scale) {
            continue;
        }
        data->zRot += MTXDegToRad(0.5f);
        data->pos.x += data->vel.x;
        data->pos.z += data->vel.z;
        if (data->time == 0) {
            data->scale += FRAME_TIME * (100.0 * 0.2f);
            float vel = data->vel.y;
            data->vel.y += -s_gravityFrame;
            vel = 0.5f * (vel + data->vel.y);
            data->pos.y += vel;
            data->color.a += 16;
            if (data->color.a > 190) {
                data->color.a = 190;
            }
            if (data->pos.y > 80.0f) {
                data->time++;
            }
        } else {
            data->scale += FRAME_TIME * (100.0 * 0.4f);
            data->pos.y -= FRAME_TIME * 20.0;
            data->color.a -= data->parManId;
            if (data->color.a < 6) {
                if (m_time > 3.0f) {
                    data->color.a = 0;
                    data->scale = 0.0f;
                } else {
                    init(data);
                }
            }
        }
        m_endF = true;
    }
}

static const GXColor s_smokeColor = { 250, 250, 230, 0 };

void CSmoke::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CSmoke *smoke = (CSmoke *)particle->work;
    smoke->hook(mtx);
}

CSmoke::CSmoke() : m_startF(false), m_stopF(false)
{
    CWorld *world = CWorld::getInstance();
    m_anim = world->getAnim(0);
    const HU3D_MODELID model = Hu3DParticleCreate(m_anim, PARTICLE_NUM);
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleColSet(model, 255, 255, 255);
    Hu3DParticleTPLvlSet(model, 0.0f);
    Hu3DParticleBlendModeSet(model, 0);
    Hu3DParticleHookSet(model, Hook);
    Hu3DModelLayerSet(model, 6);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(model, 1);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_model = model;
}

CSmoke::~CSmoke()
{
    m_particle->work = NULL;
    Hu3DModelKill(m_model);
}

void CSmoke::init(HU3D_PARTICLE_DATA *data)
{
    data->time = STATE_FADEIN;
    data->parManId = (CRandom::irandom() & 0xF) + 4;
    data->pos.x = m_pos.x + CRandom::frandom(-50.0f, 50.0f);
    data->pos.y = m_pos.y;
    data->pos.z = m_pos.z + CRandom::frandom(-50.0f, 50.0f);
    data->scale = 100.0f * (0.6f + CRandom::frandom(0.0f, 0.3f));
    data->zRot = MTXDegToRad(CRandom::frandom(0.0f, 360.0f));
    s32 no = CRandom::irandom(); /* the steam picks a color with it */
    data->color = s_smokeColor;
}

void CSmoke::hook(MtxPtr mtx)
{
    if (!m_startF) {
        return;
    }
    HU3D_MODEL *modelP = &Hu3DData[m_model];
    HU3D_PARTICLE *particle = m_particle;
    bool endF = true;
    HU3D_PARTICLE_DATA *data;
    int i;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == STATE_END) {
            if (m_stopF) {
                continue;
            }
            init(data);
        }
        if (data->time == STATE_FADEIN) {
            data->color.a += 16;
            if (data->color.a > 238) {
                data->color.a = 255;
                data->time++;
            }
        } else {
            data->color.a -= data->parManId;
            if (data->color.a < 20) {
                data->color.a = 0;
                data->time = STATE_END;
            }
        }
        data->zRot += MTXDegToRad(1.0f);
        endF = false;
    }
    if (endF == true) {
        m_stopF = true;
        Hu3DModelAttrSet(m_model, 1);
    }
}

void CSmoke::setPos(const Vec *pos)
{
    if (m_startF) {
        m_pos.x = pos->x;
        m_pos.y = pos->y;
        m_pos.z = pos->z;
    }
}

void CSmoke::setVel(const Vec *vel)
{
    m_vel.x = vel->x;
    m_vel.y = vel->y;
    m_vel.z = vel->z;
}

void CSmoke::start(const Vec *pos)
{
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    HU3D_PARTICLE *particle = m_particle;
    HU3D_PARTICLE_DATA *data = particle->data;
    m_startF = true;
    m_stopF = false;
    for (int i = 0; i < particle->maxCnt; i++, data++) {
        init(data);
    }
    Hu3DModelAttrReset(m_model, 1);
}

void CSmoke::stop()
{
    m_stopF = true;
}

CMark::CMark() : CHookObj(2)
{
    CWorld *world = CWorld::getInstance();
    m_anim = world->getAnim(1);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_tpLvl = 1.0f;
    m_scale = 1.0f;
    Hu3DModelAttrSet(static_cast<CModel *>(this)->id(), 1);
    setLayer(1);
}

void CMark::setDisp(bool dispF)
{
    if (dispF == true) {
        Hu3DModelAttrReset(static_cast<CModel *>(this)->id(), 1);
    } else {
        Hu3DModelAttrSet(static_cast<CModel *>(this)->id(), 1);
    }
}

void CMark::on_update() {}

static const GXColor s_markColor = { 0, 0, 64, 128 };

void CMark::draw(Mtx *mtx)
{
    Mtx m;

    PSMTXTrans(m, m_pos.x, m_pos.y, m_pos.z);
    mtxScaleCat(m, m_scale, 1.0f, m_scale);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXColor color = s_markColor;
    color.a = color.a * m_tpLvl;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-125.0f, 0.0f, -125.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(125.0f, 0.0f, -125.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(125.0f, 0.0f, 125.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-125.0f, 0.0f, 125.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

CLightDown::CLightDown() : CHookObj(3)
{
    setLayer(0);
}

void CLightDown::on_update() {}

void CLightDown::draw(Mtx *mtx)
{
    static Vec pos = { 0.0f, 400.0f, 0.0f };
    static Vec dir = { 0.0f, 1.0f, 0.0f };

    CWorld *world = CWorld::getInstance();
    HU3D_LIGHTID light = world->getLight();
    Hu3DGLightPosSetV(light, &pos, &dir);
}

CLightUp::CLightUp() : CHookObj(3)
{
    setLayer(4);
}

void CLightUp::on_update() {}

void CLightUp::draw(Mtx *mtx)
{
    static Vec pos = { 0.0f, 400.0f, 0.0f };
    static Vec dir = { 0.0f, -1.0f, 0.1f };

    CWorld *world = CWorld::getInstance();
    HU3D_LIGHTID light = world->getLight();
    Hu3DGLightPosSetV(light, &pos, &dir);
}

} // namespace m671
