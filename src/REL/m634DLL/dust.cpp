/* dust.cpp -- the particles. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/dust.h"
#include "REL/m634DLL/random.h"
#include "REL/m634DLL/util.h"

namespace m634 {

#define FRAME_TIME (1.0 / 60.0)

/* cm per second squared, and per frame squared; neither is used here */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

/* not used */
static Vec s_zero[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

CParticleObj::CParticleObj(ANIMDATA *anim, const Vec *pos, int num) : m_endF(false)
{
    const HU3D_MODELID model = Hu3DParticleCreate(anim, num);
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(model, 7);
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelCameraSet(model, HU3D_CAM1);
    m_model = model;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_time = 0.0f;
    m_30 = 0;
    m_frame = 0;
}

CParticleObj::~CParticleObj()
{
    m_particle->work = NULL;
    Hu3DModelKill(m_model);
}

void CParticleObj::procIdle() {}

void CParticleObj::procBlink()
{
    if (m_time > 0.5f) {
        if ((m_frame & 7) == 0) {
            Hu3DModelAttrReset(m_model, HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(m_model, HU3D_ATTR_DISPOFF);
        }
        if (m_time > 1.0f) {
            Hu3DModelAttrReset(m_model, HU3D_ATTR_DISPOFF);
            setBaseProc(&CParticleObj::procShow);
        }
    }
    m_time += FRAME_TIME;
}

void CParticleObj::procShow() {}

void CParticleObj::procEnd() {}

void CParticleObj::onGame(int type)
{
    switch (type) {
        case GAME_FADEIN:
            m_time = 0.0f;
            m_30 = 0;
            setBaseProc(&CParticleObj::procBlink);
            break;
        case GAME_FINISH:
            setBaseProc(&CParticleObj::procEnd);
            break;
    }
}

void CDust::init(HU3D_PARTICLE_DATA *data)
{
    static const GXColor s_color[] = {
        { 0x66, 0x66, 0x44, 0xAA },
        { 0x88, 0x88, 0x66, 0xAA },
        { 0xAA, 0xAA, 0x88, 0xAA },
        { 0xCC, 0xCC, 0xAA, 0xAA },
        { 0xEE, 0xEE, 0xCC, 0xAA },
        { 0x66, 0x66, 0x66, 0xAA },
        { 0x88, 0x88, 0x88, 0xAA },
        { 0xAA, 0xAA, 0xAA, 0xAA },
        { 0xCC, 0xCC, 0xCC, 0xAA },
        { 0xEE, 0xEE, 0xEE, 0xAA },
    };
    static Vec s_vel = { 0.0f, 0.0f, 0.0f };

    data->time = 0;
    data->parManId = (CRandom::irandom() & 15) + 5;
    data->pos.x = CRandom::frandom(-5.0f, 5.0f);
    data->pos.y = CRandom::frandom(0.0f, 80.0f);
    data->pos.z = CRandom::frandom(-5.0f, 5.0f);
    s_vel.x = FRAME_TIME * (CRandom::frandom(-400.0f, 400.0f));
    s_vel.y = FRAME_TIME * (CRandom::frandom(0.0f, 100.0f));
    s_vel.z = FRAME_TIME * (CRandom::frandom(-400.0f, 400.0f));
    if (s_vel.x >= 0.0f && s_vel.x <= 1.5f) {
        s_vel.x += 2.0f;
    }
    if (s_vel.x < 0.0f && s_vel.x >= -1.5f) {
        s_vel.x -= 2.0f;
    }
    if (s_vel.y >= 0.0f && s_vel.y <= 0.2f) {
        s_vel.y += 1.5f;
    }
    if (s_vel.z >= 0.0f && s_vel.z <= 0.5f) {
        s_vel.z += 1.0f;
    }
    if (s_vel.z < 0.0f && s_vel.z >= -1.5f) {
        s_vel.z -= 2.0f;
    }
    data->vel.x = s_vel.x;
    data->vel.y = s_vel.y;
    data->vel.z = s_vel.z;
    data->color = s_color[CRandom::irandom() % 10];
    data->scale = 70.0f;
    data->zRot = MTXDegToRad(CRandom::frandom(360.0f));
}

CDust::CDust(ANIMDATA *anim, const Vec *pos, int num, int layer) : CParticleObj(anim, pos, num)
{
    const HU3D_MODELID model = m_model;
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DModelLayerSet(model, layer);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 20.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, HU3D_CAM1);
    HU3D_PARTICLE_DATA *data = m_particle->data;
    HU3D_PARTICLE_DATA *end = m_particle->data + m_particle->maxCnt;
    for (int i = 0; data != end; data++, i++) {
        init(data);
    }
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_time = 0.0f;
    m_30 = 0;
    m_frame = 0;
    setProc(&CDust::procIdle);
}

CDust::~CDust() {}

void CDust::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    if (m_endF == true) {
        delete this;
    }
    m_frame++; /* after the delete */
}

void CDust::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CDust *dust = (CDust *)particle->work;
    dust->hook(modelP, particle, mtx);
}

void CDust::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    for (; data != end; data++) {
        data->pos.x += data->vel.x;
        data->pos.y += data->vel.y;
        data->pos.z += data->vel.z;
        if (data->color.r < 255) {
            data->color.r++;
            data->color.g++;
            data->color.b++;
        }
        data->color.a -= 2;
        data->scale += 0.2f;
        if (data->color.a < 166) {
            data->vel.x *= 0.9f;
            data->vel.y -= 1.0 / 30.0;
            data->vel.z *= 0.9f;
        }
        if (data->color.a < 2) {
            m_endF = true;
        }
    }
}

static const GXColor s_lightColor[] = {
    { 0xCC, 0xCC, 0x22, 0x16 },
    { 0xCC, 0xCC, 0x88, 0x08 },
    { 0x88, 0xCC, 0x88, 0x88 },
    { 0x88, 0x88, 0xCC, 0x88 },
};

/* a particle's data: accel.x is the distance from the middle, accel.y the angle, vel.z is 1 when it is out; of a light,
 * vel.x is the alpha where it stops, vel.y is 1 after that */
void CRing::initLight(HU3D_PARTICLE_DATA *data, HU3D_MODELID model, int no)
{
    u8 i = no;
    Hu3DModelAttrReset(model, HU3D_ATTR_DISPOFF);
    data->time = i;
    data->parManId = 0;
    if (data->time <= RING_NUM - 1) {
        data->accel.y = i * 10;
        data->accel.x = 50.0f;
        data->pos.x = data->accel.x * cos(M_PI * data->accel.y / 180.0);
        data->pos.y = 0.0f;
        data->pos.z = data->accel.x * sin(M_PI * data->accel.y / 180.0);
        data->color = s_lightColor[0];
        data->scale = 50.0f;
        data->zRot = MTXDegToRad(CRandom::frandom(360.0f));
    } else {
        data->vel.x = CRandom::frandom(34.0f, 68.0f);
        data->vel.y = 0.0f;
        data->accel.x = 50.0f;
        data->accel.y = (i - RING_NUM) * 30;
        data->pos.x = data->accel.x * cos(M_PI * data->accel.y / 180.0);
        data->pos.y = 0.0f;
        data->pos.z = data->accel.x * sin(M_PI * data->accel.y / 180.0);
        data->color = s_lightColor[1];
        data->scale = 50.0f;
    }
    data->vel.z = 0.0f;
    i++;
    if (i >= RING_NUM + LIGHT_NUM) {
        i = 0;
    }
}

CRing::CRing(ANIMDATA *anim, const Vec *pos, int num, int layer, int no, float delay)
    : CParticleObj(anim, pos, num), m_wait(0.0f), m_delay(delay), m_no(no), m_num(num), m_startF(false)
{
    const HU3D_MODELID model = m_model;
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(model, layer);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    float rot = CRandom::frandom(0.0f, 360.0f);
    Hu3DModelRotSet(model, 20.0f, rot, 0.0f);
    Hu3DModelCameraSet(model, HU3D_CAM1);
    HU3D_PARTICLE_DATA *data = m_particle->data;
    HU3D_PARTICLE_DATA *end = m_particle->data + m_particle->maxCnt;
    for (int i = 0; data != end; data++, i++) {
        initLight(data, model, i);
    }
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_time = 0.0f;
    m_30 = 0;
    m_frame = 0;
    setProc(&CRing::procIdle);
}

CRing::~CRing() {}

void CRing::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    if (m_num == 0) {
        delete this;
    }
    m_frame++; /* after the delete */
    m_wait += FRAME_TIME;
    if (m_delay > m_wait) {
        return;
    }
    m_startF = true;
    Hu3DModelAttrReset(m_model, HU3D_ATTR_DISPOFF);
}

void CRing::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CRing *ring = (CRing *)particle->work;
    ring->hook(modelP, particle, mtx);
}

void CRing::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    if (m_startF == true) {
        for (; data != end; data++) {
            if (data->time <= RING_NUM - 1) {
                updateRing(data);
            } else {
                updateLight(data);
            }
        }
    }
}

void CRing::updateRing(HU3D_PARTICLE_DATA *data)
{
    if (1.0f != data->vel.z) {
        switch (data->parManId) {
            case 0:
                if (data->color.a >= 1) {
                    data->color.a--;
                }
                if (data->accel.x <= 400.0f) {
                    data->accel.x += 10.0f;
                } else if (0.0f == data->vel.z) {
                    data->color.a = 0;
                    data->vel.z = 1.0f;
                    m_num--;
                }
                break;
        }
        if (data->accel.y >= 360.0f) {
            data->accel.y = 0.0f;
        }
        data->pos.x = data->accel.x * cos(M_PI * data->accel.y / 180.0);
        data->pos.z = data->accel.x * sin(M_PI * data->accel.y / 180.0);
    }
}

void CRing::updateLight(HU3D_PARTICLE_DATA *data)
{
    if (1.0f != data->vel.z) {
        if (0.0f == data->vel.y) {
            data->color.a += 8;
            if (data->color.a >= data->vel.x) {
                data->vel.y = 1.0f;
            }
        } else if (1.0f == data->vel.y) {
            data->color.a -= 2;
            if (data->color.a <= 2) {
                data->vel.z = 1.0f;
                data->color.a = 0;
                m_num--;
            }
        }
        if (data->accel.x <= 400.0f) {
            data->accel.x += 4.0f;
        }
        if (data->parManId == 0) {
            data->scale += 20.0f;
            if (data->scale >= 100.0f) {
                data->parManId = 1;
            }
        }
        if (data->parManId == 1) {
            data->scale -= 20.0f;
            if (data->scale <= 50.0f) {
                data->parManId = 0;
            }
        }
        data->pos.x = data->accel.x * cos(M_PI * data->accel.y / 180.0);
        data->pos.z = data->accel.x * sin(M_PI * data->accel.y / 180.0);
    }
}

} // namespace m634
