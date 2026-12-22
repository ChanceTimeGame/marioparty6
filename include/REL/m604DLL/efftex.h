/* efftex.h -- m604::CEffTex: the texture the players' dust shares. */
#ifndef M604DLL_EFFTEX_H
#define M604DLL_EFFTEX_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CEffTex : public CGameObject, public CSingleton<CEffTex> {
public:
    CEffTex();
    virtual ~CEffTex();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    ANIMDATA *m_anim[1]; /* 0x10 */
};

} // namespace m604

#endif
