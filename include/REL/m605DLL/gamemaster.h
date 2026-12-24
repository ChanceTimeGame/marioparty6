/* gamemaster.h -- m605::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the course of the game.
 * Size 0x360 */
#ifndef M605DLL_GAMEMASTER_H
#define M605DLL_GAMEMASTER_H

#include "REL/m605DLL/event.h"
#include "REL/m605DLL/minigame.h"
#include "REL/m605DLL/subthread.h"
#include <memory>

namespace m605 {

struct CManagers;

class CGameMaster : public CMinigameCore, public CSubThread, public CEventListener {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_event(const CEvent *event);
    virtual void on_update();
    virtual void thread_exec(int param);
    virtual void on_close();

private:
    std::auto_ptr<CManagers> m_managers; /* 0x35C */
};

} // namespace m605

#endif
