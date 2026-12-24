/* camera_obj.h -- m605::CCameraObj (camera_obj.cpp): the game camera, which follows the control points of curve 0.
 * Size 0x11C. */
#ifndef M605DLL_CAMERA_OBJ_H
#define M605DLL_CAMERA_OBJ_H

#include "REL/m605DLL/camera.h"
#include "REL/m605DLL/camera_ut0.h"
#include "REL/m605DLL/event.h"
#include "REL/m605DLL/gameobject.h"
#include "REL/m605DLL/lerp.h"
#include "REL/m605DLL/singleton.h"

namespace m605 {

class CCameraObj : public CGameObject, public CSingleton<CCameraObj>, public CEventListener {
public:
    CCameraObj();
    virtual ~CCameraObj() {}
    void shake(float level, float sec); /* to that level in that time */
    virtual void on_new_mode(int mode);
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    static void StartChange(); /* slides over from the present picture when the players in it change */

private:
    int m_resultTime;           /* 0x014 */
    bool m_resultF;             /* 0x018 the ball has reached the end of the course */
    bool m_pitchF;              /* 0x019 */
    CLerp<float> m_pitch;       /* 0x01C a half turn */
    CLerp<float> m_shake;       /* 0x030 */
    CCamera m_camera;           /* 0x044 */
    CCameraView m_resultView;   /* 0x068 */
    CCameraFrame m_frame;       /* 0x084 */
    CCameraFrame m_frame2;      /* 0x0A0 not used */
    CCamera m_from;             /* 0x0BC */
    CLerp<float> m_change;      /* 0x0E0 */
    CDebugCamera m_debugCamera; /* 0x0F4 */
};

} // namespace m605

#endif
