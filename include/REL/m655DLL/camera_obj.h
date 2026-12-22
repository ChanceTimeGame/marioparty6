/* camera_obj.h -- m655::CCameraObj (camera_obj.cpp): the game camera, which follows the control points of curve 1. Size 0x78. */
#ifndef M655DLL_CAMERA_OBJ_H
#define M655DLL_CAMERA_OBJ_H

#include "REL/m655DLL/camera.h"
#include "REL/m655DLL/event.h"
#include "REL/m655DLL/gameobject.h"
#include "REL/m655DLL/singleton.h"

namespace m655 {

class CCameraObj : public CSingleton<CCameraObj>, public CGameObject, public CCamera, public CEventListener {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    void procIntro();
    void procIdle();
    void procZoom();
    void procFollow();
    void procResult();
    bool follow();  /* turns around the points; true when their number has changed */
    bool fitView(); /* moves so that the points are in the picture; true when their number has changed */
    void startMotion();
    void killMotion();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;            /* 0x38 */
    HU3D_MODELID m_cameraModel; /* 0x44 not used */
    int m_pointNum;             /* 0x48 */
    int m_frame;                /* 0x4C */
    CDebugCamera m_debugCamera; /* 0x50 */
};

} // namespace m655

#endif
