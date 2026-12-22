/* world.h -- m673::CWorld (world.cpp): makes the scene and owns its pictures. */
#ifndef M673DLL_WORLD_H
#define M673DLL_WORLD_H

#include "REL/m673DLL/event.h"
#include "REL/m673DLL/model.h"
#include "REL/m673DLL/singleton.h"
#include <vector>

namespace m673 {

class CWorld : public CSingleton<CWorld>, public CEventListener {
public:
    enum { ANIM_FLAME = 0, ANIM_DUST = 2, ANIM_LIGHT = 3, ANIM_BOSS_LIGHT = 4 };

    CWorld();
    virtual ~CWorld();
    virtual void on_event(const CEvent *event);
    ANIMDATA *getAnim(int no) { return m_anim.at(no); }

    std::vector<ANIMDATA *> m_anim; /* 0x04 */
    std::vector<CModel *> m_model;  /* 0x10 */
};

} // namespace m673

#endif
