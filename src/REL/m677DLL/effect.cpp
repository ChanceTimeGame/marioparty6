/* effect.cpp -- the particles. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/effect.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/random.h"

namespace m677 {

#define FRAME_TIME (1.0 / 60.0)

CParticleObj::CParticleObj(ANIMDATA *anim, const Vec *pos, int num) : CGameObj(10), m_endF(false)
{
    const HU3D_MODELID model = Hu3DParticleCreate(anim, num);
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    m_model = model;
    m_time = 0.0f;
    m_30 = 0;
    m_count = 0;
}

CParticleObj::~CParticleObj()
{
    m_particle->work = NULL;
    Hu3DModelKill(m_model);
}

void CParticleObj::procIdle()
{
}

void CParticleObj::procEnd()
{
}

CSmoke::CSmoke(ANIMDATA *anim, const Vec *pos, int num, float size, float speed, int fade) : CParticleObj(anim, pos, num)
{
    const HU3D_MODELID model = m_model;
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    m_num = num;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 10.0f, 0.0f, 0.0f);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_time = 0.0f;
    m_30 = 0;
    m_count = 0;
    m_size = size;
    m_speed = speed;
    m_fade = fade;
    HU3D_PARTICLE_DATA *data = m_particle->data;
    HU3D_PARTICLE_DATA *end = m_particle->data + m_particle->maxCnt;
    for (int i = 0; data != end; data++, i++) {
        init(data);
    }
    setProc(&CSmoke::procIdle);
}

CSmoke::~CSmoke()
{
}

void CSmoke::init(HU3D_PARTICLE_DATA *data)
{
    static const GXColor s_color = { 0x88, 0x88, 0x88, 0xAA };
    static Vec s_vel = { 0.0f, 0.0f, 0.0f };

    data->time = 0;
    data->parManId = 0;
    data->pos.x = CRandom::frandom(-5.0f, 5.0f);
    data->pos.y = 0.0f;
    data->pos.z = CRandom::frandom(-5.0f, 5.0f);
    s_vel.x = FRAME_TIME * CRandom::frandom(-MeterToCm(m_speed), MeterToCm(m_speed));
    s_vel.y = FRAME_TIME * CRandom::frandom(0.0f, 100.0f);
    s_vel.z = FRAME_TIME * CRandom::frandom(-MeterToCm(m_speed), MeterToCm(m_speed));
    if (s_vel.x >= 0.0f && s_vel.x <= 1.0) {
        s_vel.x += 2.0;
    }
    if (s_vel.x < 0.0f && s_vel.x >= -1.0) {
        s_vel.x -= 2.0;
    }
    if (s_vel.y >= 0.0f && s_vel.y <= 0.2f) {
        s_vel.y += 1.5f;
    }
    if (s_vel.z >= 0.0f && s_vel.z <= 1.0) {
        s_vel.z += 2.0;
    }
    if (s_vel.z < 0.0f && s_vel.z >= -1.0) {
        s_vel.z -= 2.0;
    }
    data->vel.x = s_vel.x;
    data->vel.y = s_vel.y;
    data->vel.z = s_vel.z;
    data->color = s_color;
    data->scale = MeterToCm(m_size);
    data->zRot = MTXDegToRad(CRandom::frandom(360.0f));
}

void CSmoke::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    if (m_count == m_num) {
        delete this;
    }
}

void CSmoke::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CSmoke *obj = (CSmoke *)particle->work;
    obj->hook(modelP, particle, mtx);
}

void CSmoke::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    for (; data != end; data++) {
        if (data->time == 0) {
            PSVECAdd(&data->pos, &data->vel, &data->pos);
            data->color.a -= m_fade;
            if (data->color.a < 162) {
                data->vel.x *= 0.96f;
                data->vel.y -= 1.0 / 120.0;
                data->vel.z *= 0.96f;
            }
            if (data->color.a <= m_fade) {
                data->time = 1;
                m_count++;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

CSpark::CSpark(ANIMDATA *anim, const Vec *pos, int num, float size, float speed) : CParticleObj(anim, pos, num)
{
    const HU3D_MODELID model = m_model;
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 20.0f, 0.0f, 0.0f);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_time = 0.0f;
    m_30 = 0;
    m_count = 0;
    m_size = size;
    m_speed = speed;
    HU3D_PARTICLE_DATA *data = m_particle->data;
    HU3D_PARTICLE_DATA *end = m_particle->data + m_particle->maxCnt;
    for (int i = 0; data != end; data++, i++) {
        init(data);
    }
    setProc(&CSpark::procIdle);
}

CSpark::~CSpark()
{
}

void CSpark::init(HU3D_PARTICLE_DATA *data)
{
    static const GXColor s_color[] = {
        { 0xFF, 0xFF, 0x22, 0xAA },
        { 0xFF, 0xFF, 0x44, 0xAA },
        { 0xFF, 0xFF, 0x66, 0xAA },
        { 0xFF, 0xFF, 0x88, 0xAA },
    };

    data->time = 0;
    data->parManId = (CRandom::irandom() & 15) + 5;
    SetVec(&data->pos, CRandom::frandom(-5.0f, 5.0f), CRandom::frandom(-5.0f, 5.0f), CRandom::frandom(-5.0f, 5.0f));
    Vec vel;
    SetVec(&vel, FRAME_TIME * CRandom::frandom(-MeterToCm(m_speed), MeterToCm(m_speed)), FRAME_TIME * CRandom::frandom(-MeterToCm(m_speed), MeterToCm(m_speed)),
        FRAME_TIME * CRandom::frandom(-MeterToCm(m_speed), MeterToCm(m_speed)));
    if (vel.x >= 0.0f && vel.x <= 1.5f) {
        vel.x += 1.0 / 30.0;
    }
    if (vel.x < 0.0f && vel.x >= -1.5f) {
        vel.x -= 1.0 / 30.0;
    }
    if (vel.y >= 0.0f && vel.y <= 1.5f) {
        vel.y += 1.0 / 30.0;
    }
    if (vel.y < 0.0f && vel.y >= -1.5f) {
        vel.y -= 1.0 / 30.0;
    }
    if (vel.z >= 0.0f && vel.z <= 1.5f) {
        vel.z += 1.0 / 30.0;
    }
    if (vel.z < 0.0f && vel.z >= -1.5f) {
        vel.z -= 1.0 / 30.0;
    }
    data->vel.x = vel.x;
    data->vel.y = vel.y;
    data->vel.z = vel.z;
    data->color = s_color[CRandom::irandom() % 4];
    data->scale = MeterToCm(m_size);
    data->zRot = MTXDegToRad(CRandom::frandom(360.0f));
}

void CSpark::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    if (m_endF == true) {
        delete this;
    }
    m_count++; /* after the delete */
}

void CSpark::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CSpark *obj = (CSpark *)particle->work;
    obj->hook(modelP, particle, mtx);
}

void CSpark::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    for (; data != end; data++) {
        PSVECAdd(&data->pos, &data->vel, &data->pos);
        data->color.a -= 2;
        data->scale += 0.01f;
        if (data->color.b < 255) {
            data->color.b++;
        }
        if (data->color.a < 162) {
            Scale(data->vel, 0.95f);
        }
        if (data->color.a < 2) {
            m_endF = true;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

CDust::CDust(ANIMDATA *anim, const Vec *pos, int num, float size, float speed, int fade) : CParticleObj(anim, pos, num)
{
    const HU3D_MODELID model = m_model;
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    m_num = num;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 20.0f, 20.0f, 0.0f);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_time = 0.0f;
    m_30 = 0;
    m_count = 0;
    m_size = size;
    m_speed = speed;
    m_fade = fade;
    HU3D_PARTICLE_DATA *data = m_particle->data;
    HU3D_PARTICLE_DATA *end = m_particle->data + m_particle->maxCnt;
    for (int i = 0; data != end; data++, i++) {
        init(data);
    }
    setProc(&CDust::procIdle);
}

CDust::~CDust()
{
}

void CDust::init(HU3D_PARTICLE_DATA *data)
{
    static const GXColor s_color[] = {
        { 0x88, 0x88, 0x66, 0xAA },
        { 0xAA, 0xAA, 0x88, 0xAA },
        { 0xCC, 0xCC, 0xAA, 0xAA },
    };

    data->time = 0;
    data->parManId = 0;
    SetVec(&data->pos, CRandom::frandom(-5.0f, 5.0f), CRandom::frandom(-5.0f, 5.0f), CRandom::frandom(-5.0f, 5.0f));
    Vec vel;
    SetVec(&vel, FRAME_TIME * CRandom::frandom(-MeterToCm(m_speed / 2), MeterToCm(m_speed / 2)), FRAME_TIME * CRandom::frandom(-MeterToCm(m_speed), MeterToCm(2.0f * m_speed)),
        FRAME_TIME * CRandom::frandom(-MeterToCm(m_speed / 2), MeterToCm(m_speed / 2)));
    if (vel.x >= 0.0f && vel.x <= 1.0) {
        vel.x += 2.0;
    }
    if (vel.x < 0.0f && vel.x >= -1.0) {
        vel.x -= 2.0;
    }
    if (vel.y >= 0.0f && vel.y <= 1.0) {
        vel.y += 2.0;
    }
    if (vel.y < 0.0f && vel.y >= -1.0) {
        vel.y -= 2.0;
    }
    if (vel.z >= 0.0f && vel.z <= 1.0) {
        vel.z += 2.0;
    }
    if (vel.z < 0.0f && vel.z >= -1.0) {
        vel.z -= 2.0;
    }
    data->vel.x = vel.x;
    data->vel.y = vel.y;
    data->vel.z = vel.z;
    data->color = s_color[CRandom::irandom() % 3];
    data->scale = MeterToCm(m_size);
    data->zRot = MTXDegToRad(CRandom::frandom(360.0f));
}

void CDust::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    if (m_count == m_num) {
        delete this;
    }
}

void CDust::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CDust *obj = (CDust *)particle->work;
    obj->hook(modelP, particle, mtx);
}

void CDust::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    for (; data != end; data++) {
        if (data->time == 0) {
            PSVECAdd(&data->pos, &data->vel, &data->pos);
            data->color.a -= m_fade;
            if (data->color.a < 162) {
                Scale(data->vel, 0.96f);
            }
            if (data->color.a <= m_fade) {
                data->time = 1;
                m_count++;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

CTwinkle::CTwinkle(ANIMDATA *anim, const Vec *pos, int num, float size) : CParticleObj(anim, pos, num)
{
    const HU3D_MODELID model = m_model;
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    m_num = num;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 10.0f, 0.0f, 0.0f);
    m_time = 0.0f;
    m_30 = 0;
    m_count = 0;
    m_size = MeterToCm(size);
    HU3D_PARTICLE_DATA *data = m_particle->data;
    HU3D_PARTICLE_DATA *end = m_particle->data + m_particle->maxCnt;
    for (int i = 0; data != end; data++, i++) {
        init(data);
    }
    setProc(&CTwinkle::procIdle);
}

CTwinkle::~CTwinkle()
{
}

void CTwinkle::init(HU3D_PARTICLE_DATA *data)
{
    static const GXColor s_color[] = {
        { 0xFF, 0xFF, 0x66, 0xAA },
        { 0xFF, 0xFF, 0x88, 0xAA },
        { 0xFF, 0xFF, 0xAA, 0xAA },
        { 0xFF, 0xFF, 0xCC, 0xAA },
    };

    data->time = 0;
    data->parManId = 0;
    SetVec(&data->pos, CRandom::frandom(-50.0f, 50.0f), CRandom::frandom(-50.0f, 50.0f), CRandom::frandom(-50.0f, 50.0f));
    SetVec(&data->vel, 0.0, FRAME_TIME * MeterToCm(0.5), 0.0);
    data->color = s_color[CRandom::irandom() % 4];
    data->scale = 5.0f;
    data->zRot = MTXDegToRad(CRandom::frandom(360.0f));
}

void CTwinkle::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    if (m_count >= m_num) {
        delete this;
    }
}

void CTwinkle::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CTwinkle *obj = (CTwinkle *)particle->work;
    obj->hook(modelP, particle, mtx);
}

void CTwinkle::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    for (; data != end; data++) {
        if (data->time <= 1) {
            data->pos.y += data->vel.y;
        }
        if (data->time == 0) {
            data->scale += 1.0;
            if (data->scale >= m_size) {
                data->time = 1;
            }
        }
        if (data->time == 1) {
            data->scale -= 1.0;
            if (data->scale <= 1.0) {
                data->time = 2;
                data->color.a = 0;
                m_count++;
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

} // namespace m677
