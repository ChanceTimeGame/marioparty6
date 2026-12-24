/* effect.h -- m610::CSmoke (effect.cpp): the smoke of a cart's engine. */
#ifndef M610DLL_EFFECT_H
#define M610DLL_EFFECT_H

#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/model.h"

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
    HU3D_MODELID m_model;      /* 0x10 */
    int m_unk14;               /* 0x14 */
    HU3D_PARTICLE *m_particle; /* 0x18 */
    Vec m_pos;                 /* 0x1C */
    Vec m_vel;                 /* 0x28 */
    float m_level;             /* 0x34 0 for no smoke */
};

} // namespace m610

#endif
