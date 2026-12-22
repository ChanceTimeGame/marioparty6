/* camera_obj.h -- camera_obj.cpp: m652::CCameraMan, the split of the screen between the two players' cameras, and
 * m652::CCameraObj, a player's camera. */
#ifndef M652DLL_CAMERA_OBJ_H
#define M652DLL_CAMERA_OBJ_H

#include "REL/m652DLL/camera.h"
#include "REL/m652DLL/event.h"
#include "REL/m652DLL/game_object.h"
#include "REL/m652DLL/gameobject.h"
#include "REL/m652DLL/singleton.h"
#include <vector>

namespace m652 {

#define NUMBEROF_CAMERA 2

/* Size 0x24 */
class CCameraMan : public CGameObj, public CSingleton<CCameraMan> {
public:
    CCameraMan();
    virtual ~CCameraMan();
    void setRight(unsigned int no, int right);
    void setSpace(int space);
    virtual void on_update();

    bool m_changeF : 1;       /* 0x10 */
    std::vector<int> m_right; /* 0x14 the right edge of each view; the first starts at 0 */
    int m_space;              /* 0x20 half of the bar between the views */
};

/* Size 0x94 */
class CCameraObj : public CGameObject, public CCamera, public CEventListener {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj(int no);
    virtual ~CCameraObj();
    virtual void on_new_mode(int mode);
    virtual void on_event(const CEvent *event);
    virtual void on_update();
    void procIntro();
    void procIdle();
    void procPlay();
    void getPlayView(CCameraView *view); /* the view that fits the player's control points */
    void procResult();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;      /* 0x38 */
    int m_no;             /* 0x44 */
    u16 m_camBit;         /* 0x48 */
    CCameraView m_from;   /* 0x4C */
    int m_frame;          /* 0x68 */
    CDebugCamera m_debug; /* 0x6C */
};

} // namespace m652

#endif
