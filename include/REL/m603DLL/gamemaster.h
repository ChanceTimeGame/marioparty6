/* gamemaster.h -- m603::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow
 * (thread_exec), woken once a frame. Size 0x368. */
#ifndef M603DLL_GAMEMASTER_H
#define M603DLL_GAMEMASTER_H

#include "REL/m603DLL/game.h"
#include "REL/m603DLL/minigame.h"
#include "REL/m603DLL/subthread.h"
#include "REL/m603DLL/timer.h"

namespace m603 {

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void on_draw();
    virtual void thread_exec(int param);
    void finish();
    void intro();
    void result();
    bool checkEnd();
    virtual void on_close();

    CTimer m_timer; /* 0x358 */
    int m_frame;    /* 0x35C */
    int m_unk360;   /* 0x360 not used */
    bool m_unk364;  /* 0x364 not used */
    bool m_day;     /* 0x365 */
};

} // namespace m603

#endif
