#ifndef M623DLL_EFFECT_H
#define M623DLL_EFFECT_H

#include "REL/m623DLL/gameobject.h"
#include "REL/m623DLL/singleton.h"

namespace m623 {

/* Size 0x1C */
class CEffect : public CGameObject, public CSingleton<CEffect> {
public:
    enum { ANIM_FIRE, ANIM_GET, ANIM_RUN, ANIM_MAX };

    CEffect();
    virtual ~CEffect();
    static ANIMDATA *GetAnim(int no);
    virtual void on_new_mode(int mode);
    virtual void on_update();

private:
    ANIMDATA *m_anim[ANIM_MAX]; /* 0x10 */
};

} // namespace m623

#endif
