/* ev_kinoko.h -- m677::CEvKinoko (ev_kinoko.cpp): a mushroom falls on the player, who gets it. Size 0x38. */
#ifndef M677DLL_EV_KINOKO_H
#define M677DLL_EV_KINOKO_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {

class CEvKinoko : public CGameEvent {
public:
    typedef void (CEvKinoko::*ProcFunc)();

    CEvKinoko();
    virtual ~CEvKinoko();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procLook();
    void procFall();
    void procEnd();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    std::auto_ptr<CModel> m_model; /* 0x10 */
    Vec m_pos;                     /* 0x14 */
    Vec m_rot;                     /* 0x20 */
    float m_speed;                 /* 0x2C */
    int m_frame;                   /* 0x30 */
    CCountDown m_timer;            /* 0x34 */
};

} // namespace m677

#endif
