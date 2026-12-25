/* ev_pitfall.h -- m677::CEvPitfall (ev_pitfall.cpp): the floor opens and the player falls out of the stage. The names are guesses. Size 0x14. */
#ifndef M677DLL_EV_PITFALL_H
#define M677DLL_EV_PITFALL_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {

class CEvPitfall : public CGameEvent {
public:
    typedef void (CEvPitfall::*ProcFunc)();

    CEvPitfall();
    virtual ~CEvPitfall();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procOpen();
    void procDrop();
    void procFall();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    CCountDown m_timer; /* 0x10 */
};

} // namespace m677

#endif
