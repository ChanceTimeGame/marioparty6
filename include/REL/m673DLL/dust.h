/* dust.h -- m673::CDust (dust.cpp): the ring of dust where the boss lands. It deletes itself. Size 0x18. */
#ifndef M673DLL_DUST_H
#define M673DLL_DUST_H

#include "REL/m673DLL/game_object.h"
#include "REL/m673DLL/particle.h"

namespace m673 {

class CDust : public CGameObj {
public:
    enum { PARTICLE_NUM = 64 };
    enum { STATE_FADEIN = 0, STATE_FADEOUT = 1, STATE_END = 2 }; /* a particle's time */

    CDust(ANIMDATA *anim, const Vec *pos);
    virtual ~CDust();
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

private:
    CParticle m_particle; /* 0x10 */
};

} // namespace m673

#endif
