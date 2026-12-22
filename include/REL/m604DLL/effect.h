/* effect.h -- m604::CEffect (effect.cpp): the textures of the particle effects. Size 0x14 */
#ifndef M604DLL_EFFECT_H
#define M604DLL_EFFECT_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CEffect : public CGameObject, public CSingleton<CEffect> {
public:
    enum { ANIM_NUM = 1 };

    CEffect();
    virtual ~CEffect();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    ANIMDATA *getAnim(int no) { return m_anim[no]; }

    ANIMDATA *m_anim[ANIM_NUM]; /* 0x10 */
};

} // namespace m604

#endif
