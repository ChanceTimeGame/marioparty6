/* camera_obj.h -- m681::CCameraObj (camera_obj.cpp): the game camera, which moves to the winner at the end. Size 0x70 */
#ifndef M681DLL_CAMERA_OBJ_H
#define M681DLL_CAMERA_OBJ_H

#include "REL/m681DLL/camera.h"
#include "REL/m681DLL/event.h"
#include "REL/m681DLL/game_object.h"

namespace m681 {

class CCameraObj : public CGameObj, public CEventListener {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_update();
    void procIdle();
    void procIntro();
    void procGame();
    void procFinish();
    void procResult();
    virtual void on_event(const CEvent *event);
    void setProc(ProcFunc proc) { m_proc = proc; }

private:
    CCamera m_camera;           /* 0x14 */
    CDebugCamera m_debugCamera; /* 0x38 */
    int m_frame;                /* 0x60 */
    ProcFunc m_proc;            /* 0x64 */
};

} // namespace m681

#endif
