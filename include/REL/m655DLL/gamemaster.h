/* gamemaster.h -- m655::CGameMaster (gamemaster.cpp): the root object of the minigame. Size 0x360. */
#ifndef M655DLL_GAMEMASTER_H
#define M655DLL_GAMEMASTER_H

#include "REL/m655DLL/minigame.h"
#include "REL/m655DLL/event.h"
#include "REL/m655DLL/game_object_man.h"
#include "REL/m655DLL/goal.h"
#include "REL/m655DLL/man_map.h"
#include "REL/m655DLL/subthread.h"
#include "REL/m655DLL/timer.h"
#include <memory>

namespace m655 {

class CGameMaster : public CMinigameCore, public CSubThread, public CEventListener {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    void onSetupEnd(); /* not called; the name is a guess */
    virtual void thread_exec(int param);
    virtual void on_event(const CEvent *event);
    virtual void on_close();

private:
    /* what lives as long as the game. Size 0x70 */
    struct CWork {
        CWork() : m_timer(0), m_endF(false) {}

        CEventManager m_event; /* 0x00 */
        CGameObjMan m_objMan;  /* 0x04 */
        CTimer m_timer;        /* 0x34 */
        CGoal m_goal;          /* 0x38 */
        CMap m_map;            /* 0x6C */
        u8 m_endF : 1;         /* 0x6E event 1 has come */
    };

    void play();

    std::auto_ptr<CWork> m_work; /* 0x35C */
};

} // namespace m655

#endif
