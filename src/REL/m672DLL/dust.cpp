/* dust.cpp -- the dust of the gate. The file name is ours: retail has no Id string here. */
#include "REL/m672DLL/dust.h"
#include "REL/m672DLL/random.h"

namespace m672 {

#define FRAME_TIME (1.0 / 60.0)

/* cm per second squared, and per frame squared; not used here */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

CDust::CDust(ANIMDATA *anim, const Vec *pos) : CGameObj(3), m_particle(Hook, anim, PARTICLE_NUM)
{
    ((CModel &)m_particle).setPos(pos);
    ((CModel &)m_particle).setLayer(2);
    m_particle.setScale(0.0f);
    m_particle.setTPLvl(0.0f);
    Hu3DParticleBlendModeSet(m_particle.id(), 0);
}

CDust::~CDust() {}

void CDust::on_update()
{
    HU3D_PARTICLE *particle = m_particle.getParticle();
    if (particle->dataCnt <= 0) {
        delete this;
    }
}

void CDust::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    static const GXColor color = { 250, 250, 230, 128 };
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            float angle = CRandom::frandom(-(float)M_PI, (float)M_PI);
            data->vel.x = 10.0 * cos(angle);
            data->vel.y = 0.33333334f;
            data->vel.z = 10.0 * sin(angle);
            data->pos.x = 100.0f * CRandom::frandom(-2.5f, 2.5f);
            data->pos.y = 100.0f * CRandom::frandom(0.0f, 0.5f);
            data->pos.z = 100.0f * CRandom::frandom(0.0f, 0.5f);
            data->color = color;
            data->time = STATE_FADEIN;
            data->parManId = (CRandom::irandom() & 3) + 1;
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
        data->scale += 10.0 / 60.0;
        int alpha = data->color.a;
        if (data->time == STATE_FADEIN) {
            alpha += 8;
            if (alpha > 128) {
                alpha = 128;
                data->time++;
            }
        } else if (data->time == STATE_FADEOUT) {
            alpha -= data->parManId;
            if (alpha < 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time++;
            }
        }
        data->color.a = alpha;
        count++;
    }
    particle->dataCnt = count;
}

} // namespace m672
