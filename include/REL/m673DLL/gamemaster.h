/* gamemaster.h -- m673::CGameMaster (gamemaster.cpp): the root object of the minigame. Size 0x360. */
#ifndef M673DLL_GAMEMASTER_H
#define M673DLL_GAMEMASTER_H

#include "REL/m673DLL/minigame.h"
#include "REL/m673DLL/event.h"
#include "REL/m673DLL/subthread.h"
#include "REL/m673DLL/timer.h"
#include <memory>

namespace m673 {

struct CManagers;

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void on_close();
    virtual void thread_exec(int param);

private:
    bool isGameEnd();
    bool isResultReady();
    int countDead();

    std::auto_ptr<CTimer> m_timer;       /* 0x358 */
    std::auto_ptr<CManagers> m_managers; /* 0x35C */
};

} // namespace m673

#endif
