/* camera_obj.h -- m610::CCameraObj (camera_obj.cpp): the game camera, which keeps the control points of curve 0 in the
 * picture. Size 0xC4. */
#ifndef M610DLL_CAMERA_OBJ_H
#define M610DLL_CAMERA_OBJ_H

#include "REL/m610DLL/camera.h"
#include "REL/m610DLL/camera_ut0.h"
#include "REL/m610DLL/event.h"
#include "REL/m610DLL/game_object.h"

namespace m610 {

/* 0 to 1, slow at both ends */
float Smooth(float t);

class CCameraObj : public CGameObj, public CEventListener {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    void procIntro();
    void procGame();
    void procResult();
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    virtual ~CCameraObj();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;            /* 0x14 */
    CCamera m_camera;           /* 0x20 */
    CCameraFrame m_frame;       /* 0x44 */
    CCameraFrame m_shadowFrame; /* 0x60 */
    CDebugCamera m_debugCamera; /* 0x7C */
    CCameraView m_view;         /* 0xA4 where procResult starts */
    int m_time;                 /* 0xC0 frames */
};

} // namespace m610

#endif
