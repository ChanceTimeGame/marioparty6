/* camera_obj.h -- m673::CCameraObj (camera_obj.cpp): the game camera, which stands where the camera of model 0x840004 is
 * and shakes when the boss lands. Size 0xF4. */
#ifndef M673DLL_CAMERA_OBJ_H
#define M673DLL_CAMERA_OBJ_H

#include "REL/m673DLL/camera.h"
#include "REL/m673DLL/event_hm.h"
#include "REL/m673DLL/game_object.h"
#include "REL/m673DLL/model.h"
#include "REL/m673DLL/util.h"

namespace m673 {

/* a camera that goes to its goal little by little. Size 0x50 */
struct CGoalCamera {
    CCamera m_camera; /* 0x00 */
    Vec m_goalPos;    /* 0x24 */
    Vec m_goalTarget; /* 0x30 */
    Vec m_3C;         /* 0x3C not read or written */
    int m_48;         /* 0x48 the same */
    bool m_4C;        /* 0x4C written, never read */
};

class CCameraObj : public CGameObj {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_update();
    void procIdle();
    void procShake();
    void onLand(const CEvent *event);
    void approach(float t);
    void setProc(ProcFunc proc) { m_proc = proc; }

private:
    CModel m_model;             /* 0x10 its camera is the game's */
    CGoalCamera m_camera;       /* 0x14 */
    CGoalCamera m_startCamera;  /* 0x64 */
    CDebugCamera m_debugCamera; /* 0xB4 */
    float m_shake;              /* 0xDC */
    CEventHM m_event;           /* 0xE0 */
    ProcFunc m_proc;            /* 0xE8 */
};

} // namespace m673

#endif
