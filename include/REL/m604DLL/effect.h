/* effect.h -- m604::CEffect: the texture the players' dust shares. */
#ifndef M604DLL_EFFECT_H
#define M604DLL_EFFECT_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CEffect : public CGameObject, public CSingleton<CEffect> {
public:
    CEffect();
    virtual ~CEffect();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    ANIMDATA *m_anim[1]; /* 0x10 */
};

} // namespace m604

#endif
