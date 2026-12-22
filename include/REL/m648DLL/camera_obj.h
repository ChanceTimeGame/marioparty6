/* camera_obj.h -- m648::CCameraObj (camera_obj.cpp): the game camera and the listener of the 3D sounds. Size 0x78 */
#ifndef M648DLL_CAMERA_OBJ_H
#define M648DLL_CAMERA_OBJ_H

#include "REL/m648DLL/camera.h"
#include "REL/m648DLL/game.h"
#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/singleton.h"

namespace m648 {

class CPlayer;

class CCameraObj : public CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*ProcFunc)();

    static void GetPosDir(Vec *pos, Vec *dir);
    CCameraObj();
    virtual ~CCameraObj();
    void procIntro();
    void procWait();
    void procIdle();
    void procPlay();
    void procWinner();
    void startWinnerZoom(CPlayer *player);
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void startMotion();
    void killMotion();
    void setProc(ProcFunc proc) { m_proc = proc; }

    CCamera m_camera;           /* 0x10 */
    int m_frame;                /* 0x34 */
    int m_wait;                 /* 0x38 frames from the players' first jump to the end of the intro */
    ProcFunc m_proc;            /* 0x3C */
    CPlayer *m_target;          /* 0x48 */
    HU3D_MODELID m_cameraModel; /* 0x4C */
    bool m_listenerF;           /* 0x4E */
    CDebugCamera m_debugCamera; /* 0x50 */
};

} // namespace m648

#endif
