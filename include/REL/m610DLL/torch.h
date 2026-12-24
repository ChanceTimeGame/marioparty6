/* torch.h -- m610::CTorch: a flame. Size 0x18. The names are guesses. */
#ifndef M610DLL_TORCH_H
#define M610DLL_TORCH_H

#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/particle.h"

namespace m610 {

class CTorch : public CGameObj, public CParticle {
public:
    CTorch(ANIMDATA *anim);
    virtual ~CTorch();
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
};

} // namespace m610

#endif
