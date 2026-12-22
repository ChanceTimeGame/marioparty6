/* camera_obj.h -- m624::CCameraObj (camera_obj.cpp): the game camera. Size 0x74 */
#ifndef M624DLL_CAMERA_OBJ_H
#define M624DLL_CAMERA_OBJ_H

#include "REL/m624DLL/camera.h"
#include "REL/m624DLL/game.h"
#include "REL/m624DLL/gameobject.h"
#include "REL/m624DLL/singleton.h"

namespace m624 {

class CCameraObj : public CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void startQuake(float level); /* 0 to 1 */
    void procIntro();
    void procIdle();
    void updateQuake();
    void startWinnerZoom();
    void procWinnerZoom();
    void startMotion();
    void killMotion();
    void setQuakeTimer(int timer) { m_quakeTimer = timer; }
    int getQuakeTimer() { return m_quakeTimer; }
    void setProc(ProcFunc proc) { m_proc = proc; }

    CCamera m_camera;           /* 0x10 */
    ProcFunc m_proc;            /* 0x34 */
    HU3D_MODELID m_cameraModel; /* 0x40 not used */
    int m_frame;                /* 0x44 */
    int m_quakeTimer;           /* 0x48 */
    CDebugCamera m_debugCamera; /* 0x4C */
};

} // namespace m624

#endif
