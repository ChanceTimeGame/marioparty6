/* gamemaster.h -- m623::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the course of the game.
 * Size 0x360 */
#ifndef M623DLL_GAMEMASTER_H
#define M623DLL_GAMEMASTER_H

#include "REL/m623DLL/minigame.h"
#include "REL/m623DLL/event.h"
#include "REL/m623DLL/subthread.h"
#include <memory>

namespace m623 {

struct CManagers;

class CGameMaster : public CMinigameCore, public CSubThread, public CEventListener {
public:
    CGameMaster();
    virtual ~CGameMaster();
    static void CreatePlayers();
    static void KillPlayers();
    static void CreateResultPlayers();
    static void SetResult(); /* from the course to the ending */
    virtual void on_setup(HUPROCESS *om);
    virtual void on_event(const CEvent *event);
    virtual void on_update();
    virtual void thread_exec(int param);
    virtual void on_close();

private:
    std::auto_ptr<CManagers> m_managers; /* 0x35C */
};

} // namespace m623

#endif
