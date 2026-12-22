/* gamemaster.h -- m624::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow
 * (thread_exec), woken once a frame. Size 0x368. */
#ifndef M624DLL_GAMEMASTER_H
#define M624DLL_GAMEMASTER_H

#include "REL/m624DLL/game.h"
#include "REL/m624DLL/handle.h"
#include "REL/m624DLL/minigame.h"
#include "REL/m624DLL/subthread.h"
#include "REL/m624DLL/timer.h"

namespace m624 {

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    bool checkEnd();
    virtual void on_close();

    CTimer m_timer;         /* 0x358 */
    CHandleMan m_handleMan; /* 0x35C */
};

} // namespace m624

#endif
