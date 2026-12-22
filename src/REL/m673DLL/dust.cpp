/* dust.cpp -- the dust where the boss lands. The file name is ours: retail has no Id string here. */
#include "REL/m673DLL/dust.h"
#include "REL/m673DLL/random.h"

namespace m673 {

#define FRAME_TIME (1.0 / 60.0)

/* cm per second squared, and per frame squared; neither is used here */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

static const GXColor s_color = { 250, 250, 230, 128 };

CDust::CDust(ANIMDATA *anim, const Vec *pos) : CGameObj(4), m_particle(Hook, anim, PARTICLE_NUM)
{
    ((CModel &)m_particle).setPos(pos);
    ((CModel &)m_particle).setLayer(2);
    m_particle.setScale(0.0f);
    m_particle.setTPLvl(0.0f);
    Hu3DParticleBlendModeSet(m_particle.id(), 0);
    HU3D_PARTICLE *particle = m_particle.getParticle();
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    for (; data != end; data++) {
        float angle = CRandom::frandom(-(float)M_PI, (float)M_PI);
        data->vel.x = 14.0 * cos(angle);
        data->vel.y = 1.0f / 3.0f;
        data->vel.z = 14.0 * sin(angle);
        data->pos.x = 2.0f * data->vel.x;
        data->pos.y = 100.0f * CRandom::frandom(0.0f, 0.5f);
        data->pos.z = 2.0f * data->vel.z;
        data->color = s_color;
        data->time = STATE_FADEIN;
        data->parManId = (CRandom::irandom() & 3) + 2;
        data->scale = 150.0f;
    }
    particle->dataCnt = 1;
}

CDust::~CDust()
{
}

void CDust::on_update()
{
    HU3D_PARTICLE *particle = m_particle.getParticle();
    if (particle->dataCnt <= 0) {
        delete this;
    }
}

void CDust::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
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

} // namespace m673
