/* ev_taru.h -- m677::CEvTaru (ev_taru.cpp): a barrel falls over the player and breaks up. The names are guesses. Size 0x38. */
#ifndef M677DLL_EV_TARU_H
#define M677DLL_EV_TARU_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <vector>
#include "REL/m677DLL/lerp.h"
#include <memory>

namespace m677 {

class CEvTaru : public CGameEvent {
public:
    typedef void (CEvTaru::*ProcFunc)();

    CEvTaru();
    virtual ~CEvTaru();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procFall();
    void procHit();
    void procShrink();
    void procRoll();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    std::auto_ptr<CModel> m_model; /* 0x10 */
    CLerp<float> m_scale;          /* 0x14 the player's */
    CCountDown m_timer;            /* 0x28 */
    std::vector<int> m_seFrame;    /* 0x2C */
};

} // namespace m677

#endif
