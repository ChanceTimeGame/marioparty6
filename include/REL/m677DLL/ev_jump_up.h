/* ev_jump_up.h -- m677::CEvJumpUp (ev_jump_up.cpp): a spring throws the player into the sky, who comes down as a star. The names are guesses. Size 0x1C. */
#ifndef M677DLL_EV_JUMP_UP_H
#define M677DLL_EV_JUMP_UP_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {

class CEvJumpUp : public CGameEvent {
public:
    typedef void (CEvJumpUp::*ProcFunc)();

    CEvJumpUp();
    virtual ~CEvJumpUp();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procFly();
    void procWait();
    void procEnd();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    CCountDown m_timer;            /* 0x10 */
    std::auto_ptr<CModel> m_model; /* 0x14 */
    int m_seNo;                    /* 0x18 the character's voice */
};

} // namespace m677

#endif
