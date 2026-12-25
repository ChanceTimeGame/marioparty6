/* ev_golden_koopa.h -- m677::CEvGoldenKoopa (ev_golden_koopa.cpp): a golden Koopa falls on the player. The names are guesses. Size 0x18. */
#ifndef M677DLL_EV_GOLDEN_KOOPA_H
#define M677DLL_EV_GOLDEN_KOOPA_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {

class CEvGoldenKoopa : public CGameEvent {
public:
    typedef void (CEvGoldenKoopa::*ProcFunc)();

    CEvGoldenKoopa();
    virtual ~CEvGoldenKoopa();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procShow();
    void procFall();
    void procHit();
    void procWait();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    std::auto_ptr<CModel> m_model; /* 0x10 */
    CCountDown m_timer;            /* 0x14 */
};

} // namespace m677

#endif
