/* gamemaster.h -- m622::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow
 * (thread_exec), woken once a frame. Size 0x368. */
#ifndef M622DLL_GAMEMASTER_H
#define M622DLL_GAMEMASTER_H

#include "REL/m622DLL/game.h"
#include "REL/m622DLL/minigame.h"
#include "REL/m622DLL/subthread.h"
#include "REL/m622DLL/timer.h"

namespace m622 {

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
    int m_unk360;   /* 0x360 */
    int m_unk364;   /* 0x364 */
};

} // namespace m622

#endif
