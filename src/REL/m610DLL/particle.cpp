/* particle.cpp -- CParticle: a particle model with a hook of its own. */
#include "REL/m610DLL/particle.h"

static const char rcsid[] = "$Id: particle.cpp,v 1.22 2004/09/09 12:24:38 saf Exp $";

CParticle::CParticle(HU3D_PARTICLE_HOOK hook, ANIMDATA *anim, int max)
    : CModelHandle(Hu3DParticleCreate(anim, max)), m_hook(hook)
{
    Hu3DParticleHookSet(*this, Hook);
    Hu3DParticleBlendModeSet(*this, HU3D_PARTICLE_BLEND_NORMAL);
    HU3D_PARTICLE *particle = getParticle();
    particle->work = this;
}

CParticle::~CParticle()
{
    Hu3DModelKill(*this);
}

HU3D_PARTICLE *CParticle::getParticle()
{
    return (HU3D_PARTICLE *)Hu3DData[*this].hookData;
}

HU3D_PARTICLE_DATA *CParticle::begin()
{
    HU3D_PARTICLE *particle = getParticle();

    return particle->data;
}

HU3D_PARTICLE_DATA *CParticle::end()
{
    HU3D_PARTICLE *particle = getParticle();

    return particle->data + particle->maxCnt;
}

void CParticle::Hook(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    CParticle *p = (CParticle *)particle->work;

    p->m_hook(model, particle, mtx);
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void CParticle::setScale(float scale)
{
    Hu3DParticleScaleSet(*this, scale);
}

void CParticle::setTPLvl(float tpLvl)
{
    Hu3DParticleTPLvlSet(*this, tpLvl);
}
