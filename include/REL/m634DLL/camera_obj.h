/* camera_obj.h -- m634::CCameraObj (camera_obj.cpp): the game camera: it plays the opening motion, follows its goal and
 * turns to the winners. Size 0xC8 */
#ifndef M634DLL_CAMERA_OBJ_H
#define M634DLL_CAMERA_OBJ_H

#include "REL/m634DLL/camera.h"
#include "REL/m634DLL/event_hm.h"
#include "REL/m634DLL/game_object.h"
#include "REL/m634DLL/singleton.h"
#include "REL/m634DLL/util.h"

namespace m634 {

/* a camera that follows its goal. Size 0x50 */
struct CGoalCamera {
    CCamera m_camera; /* 0x00 */
    Vec m_goalPos;    /* 0x24 */
    Vec m_goalTarget; /* 0x30 */
    Vec m_3C;         /* 0x3C never used */
    int m_48;         /* 0x48 never used */
    bool m_4C;        /* 0x4C never read */
};

class CCameraObj : public CGameObj, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj() {}
    void procFollow();
    void procOpening();
    void procIdle();
    virtual void on_update();
    void follow(float rate);
    void onWinner(const CEvent *event);
    float getRotY();

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    CGoalCamera m_camera;  /* 0x10 */
    CGoalCamera m_start;   /* 0x60 where the opening motion begins */
    HU3D_MOTIONID m_motion; /* 0xB0 the opening motion */
    ProcFunc m_proc;       /* 0xB4 */
    CEventHM m_event;      /* 0xC0 of channel 1 */
};

} // namespace m634

#endif
