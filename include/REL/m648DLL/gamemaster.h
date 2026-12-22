/* gamemaster.h -- m648::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow
 * (thread_exec), woken once a frame. Size 0x370. */
#ifndef M648DLL_GAMEMASTER_H
#define M648DLL_GAMEMASTER_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/minigame.h"
#include "REL/m648DLL/subthread.h"
#include "REL/m648DLL/timer.h"

namespace m648 {

class CGameTimer;

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void on_draw();
    virtual void thread_exec(int param);
    bool updateRecord();
    void finish();
    void finishDecathlon();
    bool checkEnd();
    virtual void on_close();

    CGameTimer *m_gameTimer; /* 0x358 not created (and not set) in the Decathlon */
    CTimer m_timer;          /* 0x35C */
    int m_frame;             /* 0x360 */
    bool m_day;              /* 0x364 */
    u32 m_record;            /* 0x368 */
};

} // namespace m648

#endif
