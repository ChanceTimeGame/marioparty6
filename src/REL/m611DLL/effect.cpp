
#include "REL/m611DLL/effect.h"
#include "REL/m611DLL/minigame.h"
#include "REL/m611DLL/random.h"
#include "REL/m611DLL/water.h"

namespace m611 {

ANIMDATA *CEffect::anim;
TLinkList<CSplash> CSplash::list;

CEffect::CEffect()
{
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x460019, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(anim);
}

CEffect::~CEffect()
{
    CSplash::DeleteAll();
    HuSprAnimKill(anim);
}

void CEffect::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CEffect::on_update()
{
    CSplash::UpdateAll();
}

/* each splash also makes its ripple, which registers itself */
CSplash::CSplash(Vec *pos, int type)
{
    m_time = 0;
    insertBack(&list);
    m_model = Hu3DParticleCreate(CEffect::anim, 32);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 6);
    if (type == 0) {
        Hu3DParticleScaleSet(m_model, 20.0f);
        Hu3DParticleHookSet(m_model, HookSmall);
    } else {
        Hu3DParticleScaleSet(m_model, 30.0f);
        Hu3DParticleHookSet(m_model, HookBig);
    }
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    new CRipple(pos, type == 0 ? 200 : 400);
}

CSplash::~CSplash()
{
    Hu3DModelKill(m_model);
}

void CSplash::DeleteAll()
{
    while (!list.isEmpty()) {
        CSplash *splash = list.last();
        delete splash;
    }
}

void CSplash::UpdateAll()
{
    TLinkList<CSplash>::exec(&list, Update);
}

void CSplash::Update(CSplash *splash)
{
    if (++splash->m_time > MAX_TIME) {
        delete splash;
    }
}

/* a ring of drops that fall */
void CSplash::HookSmall(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    int a;
    int count = 0;
    if (particle->count == 0) {
        void *hookData = modelP->hookData; /* not used */
        float r = 10.0f;
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            float a = M_PI * (360.0f * CRandom::randomMantissa() - 180.0f) / 180.0;
            float c = cos(a);
            float s = sin(a);
            data->pos.x = c * r;
            data->pos.y = 10.0f;
            data->pos.z = s * r;
            data->vel.x = 3.0f * c;
            data->vel.y = 980.665 / 60.0 / 60.0 * 40.0 * (0.5 * CRandom::randomMantissa() + 0.5);
            data->vel.z = 3.0f * s;
            data->color.r = 0xE0;
            data->color.g = 0xF0;
            data->color.b = 0xFF;
            data->color.a = 0xFF;
        }
    }
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        data->vel.y = data->vel.y - 980.665 / 60.0 / 60.0;
        PSVECScale(&data->vel, &data->vel, 0.9f);
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        a = data->color.a;
        a -= 4;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
        }
        data->color.a = a;
        count++;
    }
    particle->emitCnt = count;
}

void CSplash::HookBig(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    int a;
    int count = 0;
    if (particle->count == 0) {
        float r = 30.0f;
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            float a = M_PI * (360.0f * CRandom::randomMantissa() - 180.0f) / 180.0;
            float c = cos(a);
            float s = sin(a);
            data->pos.x = c * r;
            data->pos.y = 15.0f;
            data->pos.z = s * r;
            data->vel.x = 3.0f * c;
            data->vel.y = 980.665 / 60.0 / 60.0 * 40.0 * (0.5 * CRandom::randomMantissa() + 0.5);
            data->vel.z = 3.0f * s;
            data->color.r = 0xE0;
            data->color.g = 0xF0;
            data->color.b = 0xFF;
            data->color.a = 0xFF;
        }
    }
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        data->vel.y = data->vel.y - 980.665 / 60.0 / 60.0;
        PSVECScale(&data->vel, &data->vel, 0.9f);
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        a = data->color.a;
        a -= 4;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
        }
        data->color.a = a;
        count++;
    }
    particle->emitCnt = count;
}

} // namespace m611
