/* splash.cpp -- CSplash: a burst of particles. */
#include "REL/m604DLL/splash.h"
#include "REL/m604DLL/effect.h"
extern "C" {
#include "game/frand.h"
}

namespace m604 {

/* fall per frame at 60 frames a second, in cm */
#define GRAVITY (9.80665 * 100.0 / 60 / 60)

void CSplash::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    CSplash *splash = (CSplash *)particleP->work;

    splash->draw(mtx);
}

/* no: the player whose camera shows it */
CSplash::CSplash(int no)
{
    static const s16 s_cameraBit[4] = { 1, 2, 4, 8 };
    static const GXColor s_color[2] = { { 0xF8, 0xFA, 0xAF, 0xFF }, { 0xD1, 0xD1, 0x97, 0xFF } };
    CEffect *effect = CEffect::getInstance();
    HU3D_MODELID id = Hu3DParticleCreate(effect->getAnim(0), 12);

    m_particle = (HU3D_PARTICLE *)Hu3DData[(int)id].hookData;
    m_particle->work = this;
    int time = GWMgTimeGet();
    Hu3DParticleHookSet((int)id, Hook);
    Hu3DModelCameraSet((int)id, s_cameraBit[no]);
    Hu3DParticleColSet((int)id, s_color[time].r, s_color[time].g, s_color[time].b);
    Hu3DParticleTPLvlSet((int)id, 0.0f);
    Hu3DParticleBlendModeSet((int)id, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DModelLayerSet((int)id, 5);
    Hu3DModelPosSet((int)id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet((int)id, 0.0f, 0.0f, 0.0f);
    m_id = (int)id;
    m_end = true;
    init(m_particle);
    Hu3DModelDispOff((int)id);
}

CSplash::~CSplash()
{
    m_particle->work = NULL;
    Hu3DModelKill(m_id);
}

void CSplash::start(Vec *pos)
{
    if (m_end) {
        Hu3DModelPosSet(m_id, pos->x, pos->y, pos->z);
        Hu3DParticleTPLvlSet(m_id, 0.0f);
        m_end = false;
        Hu3DModelDispOn(m_id);
    }
}

void CSplash::init(HU3D_PARTICLE *particle)
{
    int i;
    HU3D_PARTICLE_DATA *data;

    for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
        data->vel.x = 0.6f * sin((float)(M_PI / 180.0) * (360.0f * i / particle->maxCnt));
        data->vel.y = data->accel.y = 1.5 * (GRAVITY * (30.0f + 10.0f * ((1.0f / 65536) * (frand() & 0xFFFF))));
        data->vel.z = 0.6f * cos((float)(M_PI / 180.0) * (360.0f * i / particle->maxCnt));
        data->scale = 80.0f;
        data->pos.x = 100.0f * (0.02f * ((frand() & 63) - 31.0f));
        data->pos.y = -100.0f;
        data->pos.z = 100.0f * (0.02f * ((frand() & 63) - 31.0f));
        data->color.a = 0;
        data->time = 0;
        data->parManId = (frand() & 15) + 15;
        data->zRot = (float)(M_PI / 180.0) * (360.0f * ((1.0f / 65536) * (frand() & 0xFFFF)));
    }
}

/* time 0: fade in; 1: fade out; 2: done. When all are done the burst is set up again and hidden. */
void CSplash::draw(Mtx mtx)
{
    if (!m_end) {
        HU3D_MODEL *modelP = &Hu3DData[m_id];
        HU3D_PARTICLE *particle = m_particle;
        bool end = true;
        int i;
        HU3D_PARTICLE_DATA *data;

        for (data = particle->data, i = 0; i < particle->maxCnt; i++, data++) {
            if (data->time == 2) {
                continue;
            }
            if (data->time == 0) {
                data->color.a += data->parManId;
                if (data->color.a >= 200) {
                    data->color.a = 200;
                    data->time++;
                }
            } else if (data->color.a > 6) {
                data->color.a -= 4;
            } else {
                data->color.a = 0;
                data->time++;
            }
            data->scale += 100.0 / 60;
            float velY = data->vel.y;
            data->vel.y += -1.5 * GRAVITY;
            float ofsY = 0.5f * (velY + data->vel.y);
            data->pos.x += 1.0 / 60 * (100.0f * (2.0f * data->vel.x));
            data->pos.y += ofsY;
            data->pos.z += 1.0 / 60 * (100.0f * (2.0f * data->vel.z));
            end = false;
        }
        m_end = end;
        if (m_end) {
            init(particle);
            Hu3DModelDispOff(m_id);
        }
    }
}

} // namespace m604
