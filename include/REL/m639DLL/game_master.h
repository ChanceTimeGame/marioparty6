/* game_master.h -- m639::CGameMaster (game_master.cpp): the minigame's root. The sub-thread runs the game flow
 * (thread_exec), woken once a frame. Size 0x360. */
#ifndef M639DLL_GAME_MASTER_H
#define M639DLL_GAME_MASTER_H

#include "REL/m639DLL/game.h"
#include "REL/m639DLL/minigame.h"
#include "REL/m639DLL/subthread.h"
#include <memory>

namespace m639 {

struct CGameWork;

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    bool checkEnd();
    virtual void on_close();

    std::auto_ptr<CGameWork> m_work; /* 0x358 */
};

} // namespace m639

#endif
