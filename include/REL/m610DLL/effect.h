/* effect.h -- m610's particle effects (effect.cpp): CSmoke (dust that something leaves behind while it moves), CHitEffect
 * (a ring of sparks) and CDustEffect (a cloud of dust). The names are guesses. */
#ifndef M610DLL_EFFECT_H
#define M610DLL_EFFECT_H

#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/particle.h"

namespace m610 {

/* Size 0x38 */
class CSmoke : public CGameObj {
public:
    CSmoke(ANIMDATA *anim);
    virtual ~CSmoke();
    virtual void on_update();
    void setPos(const Vec &pos);
    void setVel(const Vec &vel);
    void setLevel(float level);

private:
    enum { PARTICLE_NUM = 16 };
    enum { STATE_FADEIN, STATE_FADEOUT, STATE_END };

    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    int init(HU3D_PARTICLE_DATA *data);

    HU3D_MODELID m_model;      /* 0x10 */
    int m_unk14;               /* 0x14 never used */
    HU3D_PARTICLE *m_particle; /* 0x18 */
    Vec m_pos;                 /* 0x1C */
    Vec m_vel;                 /* 0x28 */
    float m_level;             /* 0x34 0 for no smoke */
};

/* deletes itself when it is over. Size 0x18 */
class CHitEffect : public CGameObj {
public:
    CHitEffect(ANIMDATA *anim, const Vec *pos);
    virtual ~CHitEffect();
    virtual void on_update();

private:
    enum { PARTICLE_NUM = 32 };

    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    CParticle m_particle; /* 0x10 */
};

/* deletes itself when it is over. Size 0x18 */
class CDustEffect : public CGameObj {
public:
    CDustEffect(ANIMDATA *anim, const Vec *pos);
    virtual ~CDustEffect();
    virtual void on_update();

private:
    enum { PARTICLE_NUM = 32 };
    enum { STATE_FADEIN, STATE_FADEOUT, STATE_END };

    void init();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    CParticle m_particle; /* 0x10 */
};

} // namespace m610

#endif
