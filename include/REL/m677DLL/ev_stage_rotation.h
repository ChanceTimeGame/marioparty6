/* ev_stage_rotation.h -- m677::CEvStageRotation (ev_stage_rotation.cpp): the stage turns with the player on it. The names are guesses. Size 0x18. */
#ifndef M677DLL_EV_STAGE_ROTATION_H
#define M677DLL_EV_STAGE_ROTATION_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {

class CEvStageRotation : public CGameEvent {
public:
    typedef void (CEvStageRotation::*ProcFunc)();

    CEvStageRotation();
    virtual ~CEvStageRotation();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procLid();
    void procTurn();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    float m_rot;                   /* 0x10 the lid's last angle */
    int m_seNo;                    /* 0x14 */
};

} // namespace m677

#endif
