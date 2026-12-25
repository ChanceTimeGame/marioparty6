/* ev_meteor.h -- m677::CEvMeteor (ev_meteor.cpp): a meteor hits the ground beside the player. The names are guesses. Size 0x18. */
#ifndef M677DLL_EV_METEOR_H
#define M677DLL_EV_METEOR_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {

class CEvMeteor : public CGameEvent {
public:
    typedef void (CEvMeteor::*ProcFunc)();

    CEvMeteor();
    virtual ~CEvMeteor();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procHit();
    void procDown();
    void procWait();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    std::auto_ptr<CModel> m_model; /* 0x10 */
    CCountDown m_timer;            /* 0x14 */
};

} // namespace m677

#endif
