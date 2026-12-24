/* effect.cpp -- the dust. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/effect.h"
#include "REL/m605DLL/random.h"
#include "REL/m605DLL/util.h"

namespace m605 {

CDust::CDust(ANIMDATA *anim, const Vec *pos) : CGameObj(0x10), m_particle(Hook, anim, PARTICLE_MAX)
{
    ((CModel &)m_particle).setPos(pos);
    ((CModel &)m_particle).setLayer(6);
    m_particle.setScale(0.0f);
    m_particle.setTPLvl(0.0f);
}

CDust::~CDust() {}

void CDust::on_update()
{
    HU3D_PARTICLE *particle = m_particle.getParticle();
    if (particle->dataCnt < 0) {
        delete this;
    }
}

void CDust::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];

    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            float angle = CRandom::frandom(-(float)M_PI, (float)M_PI);
            data->vel.x = Cos(angle);
            data->vel.y = 0.0f;
            data->vel.z = Sin(angle);
            data->pos.x = 100.0f * data->vel.x;
            data->pos.y = 50.0f;
            data->pos.z = 100.0f * data->vel.z;
            data->vel.x *= 10.0f;
            data->vel.z *= 10.0f;
            data->color.a = 128;
            data->scale = 150.0f;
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

CBallDust::CBallDust(ANIMDATA *stoneAnim, ANIMDATA *smokeAnim)
    : CGameObj(0x10), m_stone(StoneHook, stoneAnim, STONE_MAX), m_smoke(SmokeHook, smokeAnim, SMOKE_MAX)
{
    Hu3DModelLayerSet(m_stone.id(), 6);
    Hu3DModelLayerSet(m_smoke.id(), 6);
}

CBallDust::~CBallDust() {}

void CBallDust::setPos(const Vec *pos)
{
    Vec p = *pos;
    p.z += 350.0f;
    Hu3DModelPosSetV(m_stone, &p);
    Hu3DModelPosSetV(m_smoke, &p);
}

void CBallDust::on_update()
{
    HU3D_PARTICLE *particle = m_stone.getParticle();
    if (particle->dataCnt < 0) {
        delete this;
    }
}

/* starts at most num particles that are not in use */
typedef void (*ParticleInitFunc)(HU3D_PARTICLE_DATA *data);
static inline void Emit(HU3D_PARTICLE *particle, int num, ParticleInitFunc init)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = &data[particle->maxCnt];
    for (; data != end; data++) {
        if (data->scale > 0.0f) {
            continue;
        }
        init(data);
        if (--num < 0) {
            break;
        }
    }
}

void CBallDust::InitStone(HU3D_PARTICLE_DATA *data)
{
    data->vel.x = CRandom::frandom(-800.0f / 60.0f, 800.0f / 60.0f);
    data->vel.y = CRandom::frandom(800.0f / 60.0f, 1000.0f / 60.0f);
    data->vel.z = CRandom::frandom(200.0f / 60.0f, 300.0f / 60.0f);
    data->pos.x = CRandom::frandom(-300.0f, 300.0f);
    data->pos.y = 0.0f;
    data->pos.z = 0.0f;
    data->parManId = CRandom::frandom(-4.0f, 4.0f);
    data->scale = 32.0f;
}

void CBallDust::StoneHook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];

    ParticleInitFunc init = InitStone;
    Emit(particle, 2, init);
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        if (data->pos.y < -200.0f) {
            data->scale = 0.0f;
            continue;
        }
        data->vel.x *= 0.998f;
        data->vel.z *= 0.998f;
        data->vel.y += -100.0 / 60.0;
        data->zRot += 0.2f * data->parManId;
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void CBallDust::InitSmoke(HU3D_PARTICLE_DATA *data)
{
    data->vel.x = CRandom::frandom(-500.0f / 60.0f, 500.0f / 60.0f);
    data->vel.y = CRandom::frandom(300.0f / 60.0f, 400.0f / 60.0f);
    data->vel.z = -CRandom::frandom(1000.0f / 60.0f, 2000.0f / 60.0f);
    data->pos.x = CRandom::frandom(-300.0f, 300.0f);
    data->pos.y = 0.0f;
    data->pos.z = 0.0f;
    data->color.a = 192;
    data->parManId = CRandom::frandom(-4.0f, 4.0f);
    data->scale = 180.0f;
}

void CBallDust::SmokeHook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];

    ParticleInitFunc init = InitSmoke;
    Emit(particle, 2, init);
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        int alpha = data->color.a;
        alpha -= 4;
        if (alpha < 0) {
            data->scale = 0.0f;
            continue;
        }
        data->color.a = alpha;
        data->scale += 2.0f;
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        PSVECScale(&data->vel, &data->vel, 0.98f);
        data->zRot += 0.2f * data->parManId;
    }
}

} // namespace m605
