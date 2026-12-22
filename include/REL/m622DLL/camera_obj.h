/* camera_obj.h -- m622::CCameraObj (camera_obj.cpp): the game camera. Size 0x74 */
#ifndef M622DLL_CAMERA_OBJ_H
#define M622DLL_CAMERA_OBJ_H

#include "REL/m622DLL/camera.h"
#include "REL/m622DLL/game.h"
#include "REL/m622DLL/gameobject.h"
#include "REL/m622DLL/singleton.h"

namespace m622 {

class CPlayer;

class CCameraObj : public CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj();
    void procIntro();
    void procNull();
    void procIdle();
    void procPlay();
    void procWinner();
    void startWinnerZoom(CPlayer *player);
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void startMotion();
    void killMotion();
    static s16 GetSePan(Vec *pos);
    static s16 GetSeVol(Vec *pos);
    static void PlaySe(Vec *pos, int seNo);
    void setProc(ProcFunc proc) { m_proc = proc; }

    CCamera m_camera;           /* 0x10 */
    int m_frame;                /* 0x34 */
    ProcFunc m_proc;            /* 0x38 */
    CPlayer *m_target;          /* 0x44 */
    HU3D_MODELID m_cameraModel; /* 0x48 */
    CDebugCamera m_debugCamera; /* 0x4C */
};

} // namespace m622

#endif
