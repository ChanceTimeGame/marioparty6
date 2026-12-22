/* camera_obj.h -- m671::CCameraObj (camera_obj.cpp): the game camera, which shakes when a ball lands. Size 0xCC */
#ifndef M671DLL_CAMERA_OBJ_H
#define M671DLL_CAMERA_OBJ_H

#include "REL/m671DLL/camera.h"
#include "REL/m671DLL/event_hm.h"
#include "REL/m671DLL/game_object.h"
#include "REL/m671DLL/model.h"
#include "REL/m671DLL/util.h"

namespace m671 {

/* a camera that follows its goal. Size 0x50 */
struct CGoalCamera {
    CCamera m_camera; /* 0x00 */
    Vec m_goalPos;    /* 0x24 */
    Vec m_goalTarget; /* 0x30 */
    Vec m_3C;         /* 0x3C never used */
    int m_48;         /* 0x48 never used */
    bool m_4C;        /* 0x4C never read */
};

class CCameraObj : public CGameObj {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj() {}
    virtual void on_update();
    void procIdle();
    void procShake();
    void onShake(const CEvent *event);
    void follow(float rate);

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    CModel m_model;       /* 0x10 holds the start position */
    CGoalCamera m_camera; /* 0x14 */
    CGoalCamera m_start;  /* 0x64 */
    float m_shake;        /* 0xB4 1 to 0 */
    CEventHM m_event;     /* 0xB8 of channel 1 */
    ProcFunc m_proc;      /* 0xC0 */
};

} // namespace m671

#endif
