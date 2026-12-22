/* camera_obj.h -- m654::CCameraObj (camera_obj.cpp): the game camera. Size 0xB0 */
#ifndef M654DLL_CAMERA_OBJ_H
#define M654DLL_CAMERA_OBJ_H

#include "REL/m654DLL/camera.h"
#include "REL/m654DLL/event.h"
#include "REL/m654DLL/game.h"
#include "REL/m654DLL/gameobject.h"
#include "REL/m654DLL/singleton.h"

namespace m654 {

class CCameraObj : public CGameObject, public CSingleton<CCameraObj>, public CCamera /* 0x10 */, public CEventListener /* 0x34 */ {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    virtual void on_event(const CEvent *event); /* 4: zooms in on the position data points to */
    void procIdle();
    void startMove(const CCameraView &from, const CCameraView &to, int time);
    void procMove();
    void endMode(int mode) { m_execFlags &= ~(1 << mode); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;      /* 0x38 */
    int m_mode;           /* 0x44 */
    CCameraView m_from;   /* 0x48 */
    CCameraView m_to;     /* 0x64 */
    int m_time;           /* 0x80 frames of the move */
    int m_frame;          /* 0x84 */
    CDebugCamera m_debug; /* 0x88 */
};

} // namespace m654

#endif
