/* gamemaster.h -- m611::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow
 * (thread_exec), woken once a frame. Size 0x368. */
#ifndef M611DLL_GAMEMASTER_H
#define M611DLL_GAMEMASTER_H

#include "REL/m611DLL/game.h"
#include "REL/m611DLL/minigame.h"
#include "REL/m611DLL/subthread.h"
#include "REL/m611DLL/timer.h"

namespace m611 {

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void on_draw();
    virtual void thread_exec(int param);
    bool checkEnd();
    virtual void on_close();

    CTimer m_timer; /* 0x358 */
    bool m_day;     /* 0x35C */
    int m_unk360[2]; /* 0x360 not used */
};

} // namespace m611

#endif
