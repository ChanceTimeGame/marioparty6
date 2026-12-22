/* world.h -- m671::CWorld (world.cpp): creates the game's objects and owns the stage and the textures of the effects.
 * Size 0x20 */
#ifndef M671DLL_WORLD_H
#define M671DLL_WORLD_H

#include "REL/m671DLL/event.h"
#include "REL/m671DLL/model.h"
#include "REL/m671DLL/singleton.h"
#include <vector>

namespace m671 {

class CWorld : public CSingleton<CWorld>, public CEventListener {
public:
    CWorld();
    virtual ~CWorld();
    void create()
    {
        createStage();
        createPlayer();
        createBoss();
        createSteam();
        createOther();
    }
    ANIMDATA *getAnim(int no) { return m_anim.at(no); }
    HU3D_LIGHTID getLight() { return m_light; }

private:
    void createStage();
    void createPlayer();
    void createBoss();
    void createSteam();
    void createOther(); /* nothing */
    virtual void on_event(const CEvent *event);
    void onGameEvent(const CEvent *event); /* nothing */
    void onEffectEvent(const CEvent *event);

    HU3D_LIGHTID m_light;           /* 0x04 the stage's light */
    std::vector<ANIMDATA *> m_anim; /* 0x08 the flame, the dust */
    std::vector<CModel *> m_model;  /* 0x14 the stage, its collision, the floor */
};

} // namespace m671

#endif
