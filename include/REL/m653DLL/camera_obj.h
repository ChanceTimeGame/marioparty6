/* camera_obj.h -- m653::CCameraObj (camera_obj.cpp): the game camera. It plays the intro's camera motion, stays on the
 * field and shakes when the giant dossun lands. Size 0xA0 */
#ifndef M653DLL_CAMERA_OBJ_H
#define M653DLL_CAMERA_OBJ_H

#include "REL/m653DLL/camera.h"
#include "REL/m653DLL/event.h"
#include "REL/m653DLL/game_object.h"
#include "REL/m653DLL/lerp.h"

namespace m653 {

class CCameraObj : public CGameObj, public CEventListener {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    void procIntro();
    void procGame();
    void procResult();
    void setProc(ProcFunc proc) { m_proc = proc; }

private:
    void createMotion();
    void killMotion();

    ProcFunc m_proc;            /* 0x14 */
    CCamera m_camera;           /* 0x20 */
    CDebugCamera m_debugCamera; /* 0x44 */
    CCameraView m_unk6C;        /* 0x6C not used */
    s16 m_motModel;             /* 0x88 the model that moves the camera, -1 for none */
    s16 m_motion;               /* 0x8A */
    CLerp<float> m_shake;       /* 0x8C the shake's width */
};

} // namespace m653

#endif
