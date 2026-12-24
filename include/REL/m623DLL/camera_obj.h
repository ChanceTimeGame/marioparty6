/* camera_obj.h -- m623::CCameraObj (camera_obj.cpp): the cameras of both views: the one of the player who is alone and
 * the one of the three. */
#ifndef M623DLL_CAMERA_OBJ_H
#define M623DLL_CAMERA_OBJ_H

#include "REL/m623DLL/camera.h"
#include "REL/m623DLL/game_object.h"
#include "REL/m623DLL/lerp.h"
#include "REL/m623DLL/model.h"
#include "REL/m623DLL/singleton.h"

namespace m623 {

/* Size 0xFC */
class CCameraObj : public CGameObj, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*ProcFunc)();

    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_update();
    static void StartChange();              /* slides over when one of the three has dropped out */
    static void StartResult(CModel *model); /* one view, with the camera of that model */

private:
    void procMovie();
    void procPlay();
    void procResult();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;       /* 0x10 */
    CCamera m_solo;        /* 0x1C */
    CCamera m_team;        /* 0x40 */
    CCamera m_movie;       /* 0x64 */
    CDebugCamera m_debug;  /* 0x88 */
    CLerp<float> m_start;  /* 0xB0 from the opening's camera to the game's */
    CLerp<float> m_change; /* 0xC4 */
    CCamera m_from;        /* 0xD8 */
};

void SetResultPos(int no, CModel *model);

} // namespace m623

#endif
