/* ev_dossun.h -- m677::CEvDossun (ev_dossun.cpp): a Thwomp drops on the player. The names are guesses. Size 0x28. */
#ifndef M677DLL_EV_DOSSUN_H
#define M677DLL_EV_DOSSUN_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {

class CEvDossun : public CGameEvent {
public:
    typedef void (CEvDossun::*ProcFunc)();

    CEvDossun();
    virtual ~CEvDossun();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procFall();
    void procWait();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    std::auto_ptr<CModel> m_model; /* 0x10 */
    Vec m_pos;                     /* 0x14 */
    float m_time;                  /* 0x20 of the fall, in seconds */
    CCountDown m_timer;            /* 0x24 */
};

} // namespace m677

#endif
