/* gamemaster.h -- m628::CGameMaster (gamemaster.cpp): the minigame's root. Size 0x368 */
#ifndef M628DLL_GAMEMASTER_H
#define M628DLL_GAMEMASTER_H

#include "REL/m628DLL/minigame.h"
#include "REL/m628DLL/event.h"
#include "REL/m628DLL/game_object_man.h"
#include "REL/m628DLL/subthread.h"
#include "REL/m628DLL/timer.h"
#include "REL/m628DLL/world.h"
#include <memory>

namespace m628 {

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    bool checkEnd();   /* nobody of the team is left, or the time is up */
    bool isReadyAll(); /* every player of the team has finished */
    virtual void on_close();

private:
    /* what lives as long as the game. Size 0x50 */
    struct CManagers {
        CEventManager m_event; /* 0x00 */
        CGameObjMan m_object;  /* 0x04 */
        CWorld m_world;        /* 0x34 */
    };

    std::auto_ptr<CManagers> m_managers; /* 0x358 */
    std::auto_ptr<CTimer> m_timer;       /* 0x35C */
    bool m_winF;                         /* 0x360 the single player won */
    int m_aliveNum;                      /* 0x364 of the team */
};

} // namespace m628

#endif
