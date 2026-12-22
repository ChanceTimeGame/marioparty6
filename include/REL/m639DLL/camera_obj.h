/* camera_obj.h -- m639::CCameraObj (camera_obj.cpp): the game camera. Size 0x74 */
#ifndef M639DLL_CAMERA_OBJ_H
#define M639DLL_CAMERA_OBJ_H

#include "REL/m639DLL/camera.h"
#include "REL/m639DLL/game.h"
#include "REL/m639DLL/gameobject.h"
#include "REL/m639DLL/singleton.h"

namespace m639 {

class CCameraObj : public CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*ProcFunc)();

    /* the pictures of s_view */
    enum { VIEW_INTRO, VIEW_PLAY, VIEW_WINNER0, VIEW_WINNER1, NUMBEROF_VIEW };

    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void procIntro();
    void procIdle();
    void startWinnerZoom();
    void procWinnerZoom();
    void startMotion();
    void killMotion();
    void setProc(ProcFunc proc) { m_proc = proc; }

    CCamera m_camera;           /* 0x10 */
    ProcFunc m_proc;            /* 0x34 */
    HU3D_MODELID m_cameraModel; /* 0x40 not used */
    int m_frame;                /* 0x44 */
    int m_view;                 /* 0x48 the view the camera goes to at the end */
    CDebugCamera m_debugCamera; /* 0x4C */
};

} // namespace m639

#endif
