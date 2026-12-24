/* torch.h -- m605::CTorch: a flame. Size 0x18. The names are guesses. */
#ifndef M605DLL_TORCH_H
#define M605DLL_TORCH_H

#include "REL/m605DLL/game_object.h"
#include "REL/m605DLL/particle.h"

namespace m605 {

class CTorch : public CGameObj, public CParticle {
public:
    CTorch(ANIMDATA *anim);
    virtual ~CTorch();
    virtual void on_update();
};

} // namespace m605

#endif
