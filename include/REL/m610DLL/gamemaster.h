/* gamemaster.h -- m610::CGameMaster (gamemaster.cpp): the minigame's root. The names are guesses. */
#ifndef M610DLL_GAMEMASTER_H
#define M610DLL_GAMEMASTER_H

#include "REL/m610DLL/minigame.h"
#include "REL/m610DLL/ctrl_point.h"
#include "REL/m610DLL/event.h"
#include "REL/m610DLL/game_object_man.h"
#include "REL/m610DLL/subthread.h"
#include "REL/m610DLL/timer.h"
#include "REL/m610DLL/world.h"
#include <memory>

namespace m610 {

/* what lives as long as the game. Size 0xC4 */
struct CManagers {
    enum { POINT_MAX = 4 };
    CManagers();

    CEventManager m_event;         /* 0x00 */
    CGameObjMan m_object;          /* 0x04 */
    CWorld m_world;                /* 0x34 */
    CCtrlPoint m_point[POINT_MAX]; /* 0x54 the corners of the finish */
};

/* counts down to 0. Size 4 */
class CCountDown {
public:
    CCountDown(int n) : m_n(n) {}
    bool isEnd() const { return m_n <= 0; }
    bool update() /* true on the frame that it reaches 0 */
    {
        bool end = false;
        if (m_n > 0 && --m_n == 0) {
            end = true;
        }
        return end;
    }

private:
    int m_n; /* 0x0 */
};

/* Size 0x368 */
class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    void drawGrid(); /* never called */
    virtual void on_update();
    virtual void thread_exec(int param);
    virtual void on_close();

private:
    CCountDown m_timerWait;              /* 0x358 frames until the timer starts */
    CTimer m_timer;                      /* 0x35C */
    std::auto_ptr<CManagers> m_managers; /* 0x360 */
};

} // namespace m610

#endif
