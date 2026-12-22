/* gamemaster.h -- m672::CGameMaster (gamemaster.cpp): the root object of the minigame. Size 0x360. */
#ifndef M672DLL_GAMEMASTER_H
#define M672DLL_GAMEMASTER_H

#include "REL/m672DLL/minigame.h"
#include "REL/m672DLL/event.h"
#include "REL/m672DLL/game_object_man.h"
#include "REL/m672DLL/subthread.h"
#include "REL/m672DLL/timer.h"
#include "REL/m672DLL/world.h"
#include <memory>

namespace m672 {

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    virtual void on_close();

private:
    /* what lives as long as the game. Size 0x54 */
    struct CWork {
        CEventManager m_event; /* 0x00 */
        CGameObjMan m_objMan;  /* 0x04 */
        CWorld m_world;        /* 0x34 */
    };

    bool isEnd();       /* the time is up, or every player is out */
    bool isPlayerEnd(); /* every player has done what he does at the end */
    int getAliveNum();

    std::auto_ptr<CTimer> m_timer; /* 0x358 */
    std::auto_ptr<CWork> m_work;   /* 0x35C */
};

} // namespace m672

#endif
