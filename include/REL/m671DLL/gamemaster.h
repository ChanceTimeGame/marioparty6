/* gamemaster.h -- m671::CGameMaster (gamemaster.cpp): the minigame's root. Size 0x360 */
#ifndef M671DLL_GAMEMASTER_H
#define M671DLL_GAMEMASTER_H

#include "REL/m671DLL/minigame.h"
#include "REL/m671DLL/event.h"
#include "REL/m671DLL/game_object_man.h"
#include "REL/m671DLL/subthread.h"
#include "REL/m671DLL/world.h"
#include <memory>

namespace m671 {

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    bool checkEnd(); /* the time is up, or every player is out */
    virtual void on_close();
    bool isClear();   /* a player is left */
    static bool isIdleAll(); /* the players and the boss have ended their last motions */

private:
    /* what lives as long as the game. Size 0x54 */
    struct CManagers {
        CEventManager m_event; /* 0x00 */
        CGameObjMan m_object;  /* 0x04 */
        CWorld m_world;        /* 0x34 */
    };

    std::auto_ptr<CManagers> m_managers; /* 0x358 */
    bool m_lastF;                        /* 0x35C event 4 is sent: the last seconds */
};

} // namespace m671

#endif
