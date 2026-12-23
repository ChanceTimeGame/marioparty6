/* gamemaster.h -- m634::CGameMaster (gamemaster.cpp): the minigame's root. Size 0x370 */
#ifndef M634DLL_GAMEMASTER_H
#define M634DLL_GAMEMASTER_H

#include "REL/m634DLL/minigame.h"
#include "REL/m634DLL/act_player.h"
#include "REL/m634DLL/event.h"
#include "REL/m634DLL/game_object_man.h"
#include "REL/m634DLL/subthread.h"
#include "REL/m634DLL/timer.h"
#include "REL/m634DLL/world.h"
#include <memory>

namespace m634 {

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    bool checkEnd(); /* a room is clean, or the time is up */
    void playLoseVoice(); /* never called */
    bool isReadyAll(); /* every player has ended its motion after the finish */
    virtual void on_close();

private:
    /* what lives as long as the game. Size 0x58 */
    struct CManagers {
        CEventManager m_event; /* 0x00 */
        CGameObjMan m_object;  /* 0x04 */
        CWorld m_world;        /* 0x34 */
    };

    std::auto_ptr<CManagers> m_managers; /* 0x358 */
    std::auto_ptr<CIntroPath> m_path;    /* 0x35C until the start */
    std::auto_ptr<CTimer> m_timer;       /* 0x360 */
    int m_frame;                         /* 0x364 since the start */
    bool m_timerF;                       /* 0x368 the timer runs: the last 30 seconds */
    bool m_finishF;                      /* 0x369 the touch tests have stopped */
    int m_winner;                        /* 0x36C the group: 0 is the single player, 1 the team, -1 nobody */
};

} // namespace m634

#endif
