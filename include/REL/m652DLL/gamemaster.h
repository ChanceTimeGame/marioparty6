/* gamemaster.h -- m652::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow
 * (thread_exec), woken once a frame. Size 0x360. */
#ifndef M652DLL_GAMEMASTER_H
#define M652DLL_GAMEMASTER_H

#include "REL/m652DLL/game.h"
#include "REL/m652DLL/minigame.h"
#include "REL/m652DLL/event.h"
#include "REL/m652DLL/subthread.h"
#include <memory>

namespace m652 {

struct CGameWork;

class CGameMaster : public CMinigameCore, public CSubThread, public CEventListener {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    virtual void thread_exec(int param);
    bool checkEnd();
    virtual void on_close();

    std::auto_ptr<CGameWork> m_work; /* 0x35C */
};

} // namespace m652

#endif
