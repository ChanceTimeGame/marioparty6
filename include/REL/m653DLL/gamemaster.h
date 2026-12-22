/* gamemaster.h -- m653::CGameMaster (gamemaster.cpp): the minigame's root. The sub-thread runs the game flow and sends its
 * events; the field's blocks fall as they arrive. Size 0x368 */
#ifndef M653DLL_GAMEMASTER_H
#define M653DLL_GAMEMASTER_H

#include "REL/m653DLL/event.h"
#include "REL/m653DLL/minigame.h"
#include "REL/m653DLL/model.h"
#include "REL/m653DLL/subthread.h"
#include "REL/m653DLL/timer.h"
#include <memory>

namespace m653 {

struct CManagers;

class CGameMaster : public CMinigameCore, public CSubThread, public CEventListener {
public:
    CGameMaster();
    virtual ~CGameMaster();
    virtual void on_setup(HUPROCESS *om);
    virtual void on_update();
    virtual void thread_exec(int param);
    void waitIntro();
    CModel *getBlock(int no);
    void hideBlock(int no);
    void dropBlock(int no);
    virtual void on_event(const CEvent *event);
    virtual void on_close();

private:
    std::auto_ptr<CManagers> m_managers; /* 0x35C */
    CTimer m_timer;                      /* 0x360 */
    int m_blockNo;                       /* 0x364 the next blocks to fall */
};

} // namespace m653

#endif
