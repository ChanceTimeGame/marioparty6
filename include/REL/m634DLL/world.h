/* world.h -- m634::CWorld (world.cpp): creates the game's objects, owns the stage and the textures of the effects, and
 * starts the effects. Size 0x24 */
#ifndef M634DLL_WORLD_H
#define M634DLL_WORLD_H

#include "REL/m634DLL/event.h"
#include "REL/m634DLL/model.h"
#include "REL/m634DLL/singleton.h"
#include "REL/m634DLL/sparkle.h"
#include <memory>
#include <vector>

namespace m634 {

class CWorld : public CSingleton<CWorld>, public CEventListener {
public:
    CWorld();
    virtual ~CWorld();
    void create()
    {
        createStage();
        createFurniture();
        createPlayer();
        createEffect();
    }

private:
    void createStage();
    void createFurniture();
    void createPlayer();
    void createEffect();
    virtual void on_event(const CEvent *event);
    void onGameEvent(const CEvent *event);
    void onEffectEvent(const CEvent *event);

    std::vector<ANIMDATA *> m_anim;     /* 0x04 */
    std::vector<CModel *> m_model;      /* 0x10 the stage */
    std::auto_ptr<CSparkle> m_sparkle1; /* 0x1C the single player's room */
    std::auto_ptr<CSparkle> m_sparkle3; /* 0x20 the team's */
};

} // namespace m634

#endif
