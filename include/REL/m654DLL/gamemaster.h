/* gamemaster.h -- m654::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow
 * (thread_exec), woken once a frame. Size 0x360. */
#ifndef M654DLL_GAMEMASTER_H
#define M654DLL_GAMEMASTER_H

#include "REL/m654DLL/minigame.h"
#include "REL/m654DLL/event.h"
#include "REL/m654DLL/game.h"
#include "REL/m654DLL/game_object_man.h"
#include "REL/m654DLL/subthread.h"
#include "REL/m654DLL/timer.h"
#include <memory>

namespace m654 {

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    /* Size 0x38 */
    struct Work {
        Work() : timer(0) {}

        CEventManager eventMan; /* 0x00 */
        CGameObjMan objMan;     /* 0x04 */
        CTimer timer;           /* 0x34 */
    };

    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    bool checkEnd();
    virtual void on_close();

    std::auto_ptr<Work> m_work; /* 0x358 */
};

} // namespace m654

#endif
