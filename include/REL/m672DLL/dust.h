/* dust.h -- m672::CDust (dust.cpp): the dust where the gate falls; it deletes itself. Size 0x18. The names are guesses. */
#ifndef M672DLL_DUST_H
#define M672DLL_DUST_H

#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/particle.h"

namespace m672 {

class CDust : public CGameObj {
public:
    CDust(ANIMDATA *anim, const Vec *pos);
    virtual ~CDust();
    virtual void on_update();

private:
    enum { PARTICLE_NUM = 64 };
    enum { STATE_FADEIN, STATE_FADEOUT, STATE_END };

    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    CParticle m_particle; /* 0x10 */
};

} // namespace m672

#endif
