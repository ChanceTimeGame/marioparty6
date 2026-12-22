/* camera_obj.h -- m604::CCameraObj (camera_obj.cpp): one camera per player on a split screen. By day the
 * minigame opens on player 1's full screen, which then narrows to its quarter. Size 0x16C */
#ifndef M604DLL_CAMERA_OBJ_H
#define M604DLL_CAMERA_OBJ_H

#include "REL/m604DLL/camera.h"
#include "REL/m604DLL/game.h"
#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CCameraObj : public CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*ProcFunc)();

    /* Size 0x50 */
    struct View {
        CCamera camera;      /* 0x00 */
        Vec pos;             /* 0x24 the eye the camera moves to */
        Vec target;          /* 0x30 the look-at point it moves to */
        float unk3C[4];      /* 0x3C */
        bool unk4C;          /* 0x4C */
    };

    CCameraObj();
    void procPlay();
    void procIntroDay();
    void procIntroNight();
    void procFinish();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void setView(int no, const Vec *target, const Vec *pos);
    Vec getPos(int no) const;
    void moveView(int no, float div);
    float getYaw(int no) const;
    virtual ~CCameraObj();
    void setProc(ProcFunc proc) { m_proc = proc; }

    View m_view[4];  /* 0x010 */
    float m_time;    /* 0x150 seconds */
    bool m_lock;     /* 0x154 setView does nothing */
    int m_night;     /* 0x158 */
    ProcFunc m_proc; /* 0x15C */
    int m_unk168;    /* 0x168 never used; the allocation is 0x16C */
};

} // namespace m604

#endif
