/* effect.cpp -- the particle effects. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/effect.h"
#include "REL/m610DLL/util.h"
#include "REL/m610DLL/random.h"

namespace m610 {

#define FRAME_TIME (1.0 / 60.0)
#define GRAVITY_MAX 3.0f

/* cm per second squared, and per frame squared */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

static const GXColor s_smokeColor = { 239, 255, 255, 0 };

int CSmoke::init(HU3D_PARTICLE_DATA *data)
{
    data->time = STATE_FADEIN;
    data->parManId = (CRandom::irandom() & 7) + 3;
    float speed = 3.0f * (0.5f + m_level);
    if (speed > 3.0f) {
        speed = 3.0f;
    }
    float x = m_vel.x * speed;
    float z = m_vel.z * speed;
    SetVec(&data->accel, x, 0.0f, z);
    data->vel.y = 4.0f * s_gravityFrame;
    data->pos.x = m_pos.x;
    data->pos.y = m_pos.y;
    data->pos.z = m_pos.z;
    data->scale = 100.0f * (0.2f + CRandom::frandom(0.2f));
    data->zRot = MTXDegToRad(CRandom::frandom(360.0f));
    data->color = s_smokeColor;
    return 0;
}

CSmoke::CSmoke(ANIMDATA *anim) : CGameObj(16)
{
    const HU3D_MODELID model = Hu3DParticleCreate(anim, PARTICLE_NUM);
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleColSet(model, 192, 80, 32);
    Hu3DParticleBlendModeSet(model, 0);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    m_model = model;
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 2000.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_level = 0.0f;
    HU3D_PARTICLE_DATA *data = m_particle->data;
    HU3D_PARTICLE_DATA *end = &m_particle->data[m_particle->maxCnt];
    for (int i = 0; data != end; data++, i++) {
        init(data);
    }
}

CSmoke::~CSmoke()
{
    m_particle->work = NULL;
    Hu3DModelKill(m_model);
}

void CSmoke::on_update() {}

void CSmoke::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CSmoke *smoke = (CSmoke *)particle->work;
    smoke->hook(modelP, particle, mtx);
}

void CSmoke::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    u8 alpha = 200.0f * m_level;
    if (alpha < 100) {
        alpha = 100;
    }
    for (; data != end; data++) {
        switch (data->time) {
            case STATE_FADEIN:
                data->color.a += 8;
                if (data->color.a < alpha) {
                    break;
                }
                data->color.a = alpha;
                data->time++;
            case STATE_FADEOUT:
                data->color.a -= data->parManId;
                if (data->color.a > 12) {
                    break;
                }
                data->color.a = 0;
                data->time++;
            case STATE_END:
                if (0.0f == m_level) {
                    continue;
                }
                init(data);
                continue;
        }
        data->zRot += MTXDegToRad(1.0f);
        data->scale += 3.0f;
        if (data->scale > 100.0f) {
            data->scale = 100.0f;
        }
        float vel = data->vel.y;
        data->vel.y += -s_gravityFrame;
        vel = 0.5f * (vel + data->vel.y);
        data->pos.y += vel;
        float minY = 0.2f * data->scale + m_pos.y;
        if (data->pos.y < minY) {
            data->pos.y = minY;
        }
        data->pos.x += data->accel.x;
        data->pos.z += data->accel.z;
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void CSmoke::setPos(const Vec &pos)
{
    m_pos.x = pos.x;
    m_pos.y = pos.y;
    m_pos.z = pos.z;
}

void CSmoke::setVel(const Vec &vel)
{
    m_vel.x = vel.x;
    m_vel.y = vel.y;
    m_vel.z = vel.z;
}

void CSmoke::setLevel(float level)
{
    m_level = level;
}

CHitEffect::CHitEffect(ANIMDATA *anim, const Vec *pos) : CGameObj(16), m_particle(Hook, anim, PARTICLE_NUM)
{
    ((CModel &)m_particle).setPos(pos);
    ((CModel &)m_particle).setLayer(4);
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

void CHitEffect::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            float angle = CRandom::frandom(-(float)M_PI, (float)M_PI);
            data->vel.x = cos(angle);
            data->vel.y = 0.0f;
            data->vel.z = sin(angle);
            data->pos.x = 100.0f * data->vel.x;
            data->pos.y = 50.0f;
            data->pos.z = 100.0f * data->vel.z;
            data->vel.x *= 20.0f;
            data->vel.z *= 20.0f;
            data->color.a = 128;
            data->scale = 300.0f;
        }
    }
    int count = 0;
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        if (data->scale <= 0.0f) {
            continue;
        }
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        data->vel.x *= 0.95;
        data->vel.y += 0.2;
        data->vel.z *= 0.95;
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

CDustEffect::CDustEffect(ANIMDATA *anim, const Vec *pos) : CGameObj(16), m_particle(Hook, anim, PARTICLE_NUM)
{
    ((CModel &)m_particle).setPos(pos);
    ((CModel &)m_particle).setLayer(4);
    m_particle.setScale(0.0f);
    m_particle.setTPLvl(0.0f);
    Hu3DParticleColSet(m_particle.id(), 240, 230, 130);
    init();
}

CDustEffect::~CDustEffect() {}

void CDustEffect::on_update()
{
    HU3D_PARTICLE *particle = m_particle.getParticle();
    if (particle->dataCnt <= 0) {
        delete this;
    }
}

void CDustEffect::init()
{
    HU3D_PARTICLE *particle = m_particle.getParticle();
    HU3D_PARTICLE_DATA *data = particle->data;
    for (int i = 0; i < particle->maxCnt; i++, data++) {
        data->vel.x = 0.6f * sin(M_PI * (360.0f * i / particle->maxCnt) / 180.0);
        data->vel.y = data->accel.y = 1.5f * (s_gravityFrame * (30.0f + CRandom::frandom(10.0f)));
        data->vel.z = 0.6f * cos(M_PI * (360.0f * i / particle->maxCnt) / 180.0);
        data->scale = 80.0f;
        data->pos.x = CRandom::frandom(-100.0f, 100.0f);
        data->pos.y = -100.0f;
        data->pos.z = CRandom::frandom(-100.0f, 100.0f);
        data->color.a = 0;
        data->time = STATE_FADEIN;
        data->parManId = (CRandom::irandom() & 15) + 15;
        data->zRot = M_PI * CRandom::frandom(360.0f) / 180.0;
        particle->dataCnt++;
    }
}

void CDustEffect::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    particle->dataCnt = 0;
    for (int i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time == STATE_END) {
            continue;
        }
        if (data->time == STATE_FADEIN) {
            data->color.a += data->parManId;
            if (data->color.a >= 160) {
                data->color.a = 160;
                data->time++;
            }
        } else if (data->color.a > 6) {
            data->color.a -= 4;
        } else {
            data->color.a = 0;
            data->time++;
        }
        data->scale += 100.0 / 60.0;
        float vel = data->vel.y;
        data->vel.y += -(1.5f * s_gravityFrame);
        float dy = 0.5f * (vel + data->vel.y);
        data->pos.x += FRAME_TIME * (100.0f * (2.0f * data->vel.x));
        data->pos.y += dy;
        data->pos.z += FRAME_TIME * (100.0f * (2.0f * data->vel.z));
        particle->dataCnt++;
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

} // namespace m610
