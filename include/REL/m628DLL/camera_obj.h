/* camera_obj.h -- m628::CCameraObj (camera_obj.cpp): the game camera, which moves in from the side at the start. Size 0xD0 */
#ifndef M628DLL_CAMERA_OBJ_H
#define M628DLL_CAMERA_OBJ_H

#include "REL/m628DLL/camera.h"
#include "REL/m628DLL/event_hm.h"
#include "REL/m628DLL/game_object.h"
#include "REL/m628DLL/model.h"
#include "REL/m628DLL/util.h"

namespace m628 {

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
    void procFollow();
    void procIntro();
    void procIdle();
    void onIntro(const CEvent *event);
    void follow(float rate);

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    CGoalCamera m_camera; /* 0x10 */
    CGoalCamera m_start;  /* 0x60 its goal is the view of the game */
    CModel m_model;       /* 0xB0 holds the view of the game */
    float m_time;         /* 0xB4 seconds since the start of procIntro() */
    int m_step;           /* 0xB8 of procIntro() */
    ProcFunc m_proc;      /* 0xBC */
    CEventHM m_event;     /* 0xC8 of channel 1 */
};

} // namespace m628

#endif
