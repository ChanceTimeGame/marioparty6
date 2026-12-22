/* gamemaster.h -- m604::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow
 * (thread_exec), woken once a frame. Size 0x378 */
#ifndef M604DLL_GAMEMASTER_H
#define M604DLL_GAMEMASTER_H

#include "REL/m604DLL/patapata.h"
#include "REL/m604DLL/minigame.h"
#include "REL/m604DLL/subthread.h"
#include "REL/m604DLL/timer.h"
#include <memory>

namespace m604 {

struct CObjSet;

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    void playLoseVoice();
    virtual void on_close();
    bool checkEnd();
    bool isAllIdle();
    void finishAll();
    void stopAll();
    void startAll();
    void closeAll();
    void checkWinner();
    void setScore();
    void setResult();

    std::auto_ptr<CObjSet> m_set;  /* 0x358 */
    std::auto_ptr<CTimer> m_timer; /* 0x35C */
    int m_mgTime;                  /* 0x360 0 day (a race up), 1 night (a race down) */
    int m_winner;                  /* 0x364 -1: nobody */
    int m_best;                    /* 0x368 */
    int m_frame;                   /* 0x36C */
    bool m_timerF;                 /* 0x370 the timer is shown */
    int m_decaF;                   /* 0x374 */
};

} // namespace m604

#endif
