/* ev_bubble.h -- m677::CEvBubble (ev_bubble.cpp): drops of lava jump round the player, who catches fire. The names are guesses. Size 0x18. */
#ifndef M677DLL_EV_BUBBLE_H
#define M677DLL_EV_BUBBLE_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {

class CEvBubble : public CGameEvent {
public:
    typedef void (CEvBubble::*ProcFunc)();

    CEvBubble();
    virtual ~CEvBubble();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procRun();
    void procBurn();
    void procWait();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    std::auto_ptr<CModel> m_model; /* 0x10 */
    CCountDown m_timer;            /* 0x14 */
};

} // namespace m677

#endif
