/* effect.h -- m605's dust (effect.cpp). The names are guesses. */
#ifndef M605DLL_EFFECT_H
#define M605DLL_EFFECT_H

#include "REL/m605DLL/game_object.h"
#include "REL/m605DLL/particle.h"

namespace m605 {

/* the dust that the ball throws up on both sides. Size 0x20 */
class CBallDust : public CGameObj {
public:
    CBallDust(ANIMDATA *stoneAnim, ANIMDATA *smokeAnim);
    virtual ~CBallDust();
    void setPos(const Vec *pos);
    virtual void on_update();

private:
    enum { STONE_MAX = 32, SMOKE_MAX = 128 };
    static void InitStone(HU3D_PARTICLE_DATA *data);
    static void StoneHook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    static void InitSmoke(HU3D_PARTICLE_DATA *data);
    static void SmokeHook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    CParticle m_stone; /* 0x10 */
    CParticle m_smoke; /* 0x18 */
};

/* a ring of dust; deletes itself when it is over. Size 0x18 */
class CDust : public CGameObj {
public:
    CDust(ANIMDATA *anim, const Vec *pos);
    virtual ~CDust();
    virtual void on_update();

private:
    enum { PARTICLE_MAX = 32 };
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    CParticle m_particle; /* 0x10 */
};

} // namespace m605

#endif
