/* torch.h -- m623::CTorch: a flame. Size 0x18. The names are guesses. */
#ifndef M623DLL_TORCH_H
#define M623DLL_TORCH_H

#include "REL/m623DLL/game_object.h"
#include "REL/m623DLL/particle.h"

namespace m623 {

class CTorch : public CGameObj, public CParticle {
public:
    CTorch(ANIMDATA *anim);
    virtual ~CTorch();
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
};

} // namespace m623

#endif
