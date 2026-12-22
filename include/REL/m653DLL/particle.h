/* particle.h -- CParticle (particle.cpp): a particle model with a hook of its own. Size 8. */
#ifndef M653DLL_PARTICLE_H
#define M653DLL_PARTICLE_H

#include "REL/m653DLL/model.h"

class CParticle : public CModelHandle {
public:
    CParticle(HU3D_PARTICLE_HOOK hook, ANIMDATA *anim, int max);
    ~CParticle();
    HU3D_PARTICLE *getParticle();
    HU3D_PARTICLE_DATA *begin();
    HU3D_PARTICLE_DATA *end();
    static void Hook(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
    CModel &model() { return *(CModel *)this; } /* for CModel's functions */
    void setScale(float scale);
    void setTPLvl(float tpLvl);

private:
    HU3D_PARTICLE_HOOK m_hook; /* 0x4 called before the data is written back */
};

#endif
