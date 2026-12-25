/* gamemaster.h -- m677::CGameMaster (gamemaster.cpp): the root object of the minigame. Size 0x360. */
#ifndef M677DLL_GAMEMASTER_H
#define M677DLL_GAMEMASTER_H

#include "REL/m677DLL/minigame.h"
#include "REL/m677DLL/event.h"
#include "REL/m677DLL/game_object_man.h"
#include "REL/m677DLL/subthread.h"
#include "REL/m677DLL/timer.h"
#include "REL/m677DLL/world.h"
#include <memory>

namespace m677 {

class CGameMaster : public CMinigameCore, public CSubThread, public CEventListener {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    virtual void on_close();
    virtual void on_event(const CEvent *event);

private:
    /* what lives as long as the game. Size 0x40 */
    struct CWork {
        CWork() : m_timer(0) {}
        CEventManager m_event; /* 0x00 */
        CGameObjMan m_objMan;  /* 0x04 */
        CWorld m_world;        /* 0x34 */
        CTimer m_timer;        /* 0x38 */
        int m_mess;            /* 0x3C the announcement of the event */
    };

    void createEvent();
    void opening();
    void play();
    void announce();
    void ending();

    std::auto_ptr<CWork> m_work; /* 0x35C */
};

} // namespace m677

#endif
