/* effect.cpp -- the effects of the game. The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/effect.h"
#include "REL/m623DLL/random.h"
#include "REL/m623DLL/util.h"

namespace m623 {

TLinkList<CSparkEffect> CSparkEffect::list;
TLinkList<CGetEffect> CGetEffect::list;
TLinkList<CRunEffect> CRunEffect::list;

static const unsigned int s_animData[CEffect::ANIM_MAX] = { 0x520033, 0x520036, 0x520035 };

CEffect::CEffect()
{
    for (int i = 0; i < ANIM_MAX; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(s_animData[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(m_anim[i]);
    }
}

CEffect::~CEffect()
{
    CSparkEffect::DeleteAll();
    CGetEffect::DeleteAll();
    CRunEffect::DeleteAll();
    for (int i = 0; i < ANIM_MAX; i++) {
        HuSprAnimKill(m_anim[i]);
    }
}

ANIMDATA *CEffect::GetAnim(int no)
{
    return getInstance()->m_anim[no];
}

void CEffect::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CEffect::on_update()
{
    CSparkEffect::UpdateAll();
    CGetEffect::UpdateAll();
    CRunEffect::UpdateAll();
}

CSparkEffect::CSparkEffect(const Vec *pos, int no)
{
    insertBack(&list);
    Vec sparkPos = *pos;
    sparkPos.z += 100.0f * CRandom::frandom(-1.0f, 1.0f);
    sparkPos.x += 100.0f * CRandom::frandom(-1.0f, 1.0f);
    ANIMDATA *anim = CEffect::GetAnim(CEffect::ANIM_SPARK);
    m_model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(m_model, &sparkPos);
    Hu3DModelLayerSet(m_model, 7);
    Hu3DParticleScaleSet(m_model, 100.0f);
    Hu3DParticleHookSet(m_model, Hook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unkC = 0;
    Hu3DModelCameraSet(m_model, no == 0 ? 1 : 2);
}

CSparkEffect::~CSparkEffect()
{
    Hu3DModelKill(m_model);
}

void CSparkEffect::DeleteAll()
{
    while (!list.isEmpty()) {
        CSparkEffect *effect = list.last();
        delete effect;
    }
}

void CSparkEffect::UpdateAll()
{
    TLinkList<CSparkEffect>::exec(&list, Update);
}

/* deletes the effect once its hook has marked the particle as finished */
void CSparkEffect::Update(CSparkEffect *effect)
{
    HU3D_PARTICLE *particle = (HU3D_PARTICLE *)Hu3DData[effect->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete effect;
    }
}

void CSparkEffect::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    int count;
    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            data->vel.x = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            data->vel.y = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            data->vel.z = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            data->color.r = 128;
            data->color.g = 255;
            data->color.b = 255;
            data->color.a = 128;
        }
    }
    count = 0;
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        PSVECScale(&data->vel, &data->vel, 0.8f);
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        data->color.r = 255;
        int g = data->color.g;
        g += 32;
        if (g > 255) {
            g = 255;
        }
        data->color.g = g;
        int b = data->color.b;
        b += 32;
        if (b > 255) {
            b = 255;
        }
        data->color.b = b;
        int a = data->color.a;
        a -= 8;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        count++;
    }
    particle->emitCnt = count;
}

CGetEffect::CGetEffect(const Vec *pos, int no)
{
    insertBack(&list);
    ANIMDATA *anim = CEffect::GetAnim(CEffect::ANIM_GET);
    m_model = Hu3DParticleCreate(anim, 16);
    Hu3DModelPosSetV(m_model, (Vec *)pos);
    Hu3DModelLayerSet(m_model, 7);
    Hu3DParticleScaleSet(m_model, 70.0f + 50.0f * CRandom::randomMantissa());
    Hu3DParticleHookSet(m_model, Hook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unkC = 0;
    Hu3DModelCameraSet(m_model, no == 0 ? 1 : 2);
}

CGetEffect::~CGetEffect()
{
    Hu3DModelKill(m_model);
}

void CGetEffect::DeleteAll()
{
    while (!list.isEmpty()) {
        CGetEffect *effect = list.last();
        delete effect;
    }
}

void CGetEffect::UpdateAll()
{
    TLinkList<CGetEffect>::exec(&list, Update);
}

/* deletes the effect once its hook has marked the particle as finished */
void CGetEffect::Update(CGetEffect *effect)
{
    HU3D_PARTICLE *particle = (HU3D_PARTICLE *)Hu3DData[effect->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete effect;
    }
}

static const Vec s_getVel = { 0.0f, 0.0f, 200.0f }; /* cm per second */

static const GXColor s_getColor[8] = {
    { 255, 255, 255, 255 },
    { 255, 255, 224, 255 },
    { 255, 224, 255, 255 },
    { 255, 224, 224, 255 },
    { 224, 255, 255, 255 },
    { 224, 255, 224, 255 },
    { 224, 224, 255, 255 },
    { 255, 255, 255, 255 },
};

void CGetEffect::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            Mtx rot;
            Mtx rotY;
            Vec vel;
            float frame = 1.0f / 60.0f;
            MTXRotDeg(rot, 'X', 180.0f * CRandom::randomMantissa() - 90.0f);
            MTXRotDeg(rotY, 'Y', 360.0f * CRandom::randomMantissa() - 180.0f);
            MTXConcat(rotY, rot, rot);
            MTXMultVec(rot, &s_getVel, &vel);
            data->vel.x = vel.x * frame;
            data->vel.y = vel.y * frame;
            data->vel.z = vel.z * frame;
            data->pos.x = vel.x;
            data->pos.y = vel.y;
            data->pos.z = vel.z;
            GXColor *color = (GXColor *)&s_getColor[CRandom::irandom() & 7];
            data->color.r = color->r;
            data->color.g = color->g;
            data->color.b = color->b;
            data->color.a = color->a;
            data->zRot = M_PI * (360.0f * CRandom::randomMantissa()) / 180.0;
        }
    }
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        int a = data->color.a;
        a -= particle->emitCnt;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        data->zRot = M_PI * (5.0 + 180.0 * (data->zRot / M_PI)) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

CRunEffect::CRunEffect(const Vec *pos, int no)
{
    insertBack(&list);
    ANIMDATA *anim = CEffect::GetAnim(CEffect::ANIM_RUN);
    m_model = Hu3DParticleCreate(anim, 8);
    Vec runPos = *pos;
    if (no == 0) {
        runPos.x -= 200.0f;
    } else {
        runPos.x -= 100.0f;
    }
    Hu3DModelPosSetV(m_model, &runPos);
    Hu3DModelLayerSet(m_model, 7);
    Hu3DParticleScaleSet(m_model, 20.0f + 20.0f * CRandom::randomMantissa());
    Hu3DParticleHookSet(m_model, Hook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unkC = 0;
    Hu3DModelCameraSet(m_model, no == 0 ? 1 : 2);
}

CRunEffect::~CRunEffect()
{
    Hu3DModelKill(m_model);
}

void CRunEffect::DeleteAll()
{
    while (!list.isEmpty()) {
        CRunEffect *effect = list.last();
        delete effect;
    }
}

void CRunEffect::UpdateAll()
{
    TLinkList<CRunEffect>::exec(&list, Update);
}

/* deletes the effect once its hook has marked the particle as finished */
void CRunEffect::Update(CRunEffect *effect)
{
    HU3D_PARTICLE *particle = (HU3D_PARTICLE *)Hu3DData[effect->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete effect;
    }
}

static const Vec s_runVel = { 0.0f, 0.0f, 75.0f }; /* not used */

static const GXColor s_runColor[8] = {
    { 255, 255, 255, 255 },
    { 255, 255, 255, 224 },
    { 255, 255, 255, 192 },
    { 255, 255, 255, 160 },
    { 255, 255, 255, 128 },
    { 255, 255, 255, 92 },
    { 255, 255, 255, 64 },
    { 255, 255, 255, 32 },
};

/* half of them to each side */
void CRunEffect::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    int i;
    if (particle->count == 0) {
        float unused = 10.0f + 30.0f * CRandom::randomMantissa();
        i = 0;
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++, i++) {
            static float frame = SpeedToFrame(1.0f);
            float side = (i & 1) == 0 ? 1.0f : -1.0f;
            data->vel.x = frame * (2500.0f + 500.0f * CRandom::randomMantissa());
            data->vel.y = frame * (400.0f + 200.0f * CRandom::randomMantissa());
            data->vel.z = side * (frame * (300.0f + 500.0f * CRandom::randomMantissa()));
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = side * (120.0 * (CRandom::randomMantissa() - 0.5));
            GXColor *color = (GXColor *)&s_runColor[CRandom::irandom() & 7];
            data->color.r = color->r;
            data->color.g = color->g;
            data->color.b = color->b;
            data->color.a = color->a;
            data->zRot = M_PI * (360.0f * CRandom::randomMantissa()) / 180.0;
        }
    }
    i = 0;
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++, i++) {
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        float side = (i & 1) == 0 ? 1.0f : -1.0f;
        int a = data->color.a;
        a -= particle->emitCnt;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        data->zRot = M_PI * (180.0 * (data->zRot / M_PI) - a * side / 10.0f) / 180.0;
    }
    particle->emitCnt++;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

} // namespace m623
