/* gamemaster.h -- m681::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow and sends
 * its events. Size 0x368 */
#ifndef M681DLL_GAMEMASTER_H
#define M681DLL_GAMEMASTER_H

#include "REL/m681DLL/event.h"
#include "REL/m681DLL/minigame.h"
#include "REL/m681DLL/subthread.h"
#include <memory>

namespace m681 {

struct CManagers;

class CGameMaster : public CMinigameCore, public CSubThread, public CEventListener {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void on_close();
    virtual void on_event(const CEvent *event);
    virtual void thread_exec(int param);

private:
    bool isEnd();

    bool m_endF;                         /* 0x35C */
    std::auto_ptr<CManagers> m_managers; /* 0x360 */
};

} // namespace m681

#endif
