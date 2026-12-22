/* effect.h -- m622::CEffect (effect.cpp): an object that does nothing. Size 0x14 */
#ifndef M622DLL_EFFECT_H
#define M622DLL_EFFECT_H

#include "REL/m622DLL/gameobject.h"
#include "REL/m622DLL/singleton.h"

namespace m622 {

class CEffect : public CGameObject, public CSingleton<CEffect> {
public:
    CEffect();
    virtual ~CEffect();
    virtual void on_new_mode(int mode);
    virtual void on_update();
};

} // namespace m622

#endif
