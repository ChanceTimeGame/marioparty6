/* world.h -- m628::CWorld (world.cpp): creates the game's objects and owns the stage and the textures. Size 0x1C */
#ifndef M628DLL_WORLD_H
#define M628DLL_WORLD_H

#include "REL/m628DLL/event.h"
#include "REL/m628DLL/model.h"
#include "REL/m628DLL/singleton.h"
#include <vector>

namespace m628 {

class CWorld : public CSingleton<CWorld>, public CEventListener {
public:
    CWorld();
    virtual ~CWorld();
    void create()
    {
        createStage();
        createPlayer();
        createObject();
    }

private:
    void createStage();
    void createPlayer();
    void createObject();
    virtual void on_event(const CEvent *event);

    std::vector<ANIMDATA *> m_anim; /* 0x04 */
    std::vector<CModel *> m_model;  /* 0x10 */
};

} // namespace m628

#endif
