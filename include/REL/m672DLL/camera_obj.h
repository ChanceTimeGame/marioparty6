/* camera_obj.h -- m672::CCameraObj (camera_obj.cpp): the camera of the scenery's model, which event 0 of channel 1 shakes.
 * Size 0xCC. */
#ifndef M672DLL_CAMERA_OBJ_H
#define M672DLL_CAMERA_OBJ_H

#include "REL/m672DLL/camera.h"
#include "REL/m672DLL/event_hm.h"
#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/model.h"

namespace m672 {

class CCameraObj : public CGameObj {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual void on_update();
    void procIdle();
    void procShake();
    void onShake(const CEvent *event);
    void approach(float rate); /* moves toward the goal */

private:
    /* a camera and where it goes. Size 0x50 */
    class CGoalCamera {
    public:
        CCamera m_look;   /* 0x00 */
        Vec m_goalPos;    /* 0x24 */
        Vec m_goalTarget; /* 0x30 */
        Vec m_unk3C;      /* 0x3C never set */
        int m_unk48;      /* 0x48 never set */
        bool m_flag;      /* 0x4C not used */
    };

    void setProc(ProcFunc proc) { m_proc = proc; }

    CModel m_model;       /* 0x10 only its camera is shown */
    CGoalCamera m_camera; /* 0x14 */
    CGoalCamera m_home;   /* 0x64 */
    float m_power;        /* 0xB4 */
    CEventHM m_event;     /* 0xB8 of channel 1 */
    ProcFunc m_proc;      /* 0xC0 */
};

} // namespace m672

#endif
