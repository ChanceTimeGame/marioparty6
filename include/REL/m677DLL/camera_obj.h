/* camera_obj.h -- m677::CCameraObj (camera_obj.cpp): the game camera: it moves from view to view, and shakes. Size 0xBC. */
#ifndef M677DLL_CAMERA_OBJ_H
#define M677DLL_CAMERA_OBJ_H

#include "REL/m677DLL/camera.h"
#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/lerp.h"
#include "REL/m677DLL/singleton.h"

namespace m677 {

class CCameraObj : public CSingleton<CCameraObj>, public CGameObj, public CCamera {
public:
    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_update();
    void move(const CCameraView &view, float sec);
    void move(int no, float sec);
    bool isMoveEnd() const;
    void quake(float size, float sec); /* size in metres; it dies away */

private:
    void updateMove();
    void updateQuake();

    CCameraView m_from;         /* 0x34 */
    CCameraView m_to;           /* 0x50 */
    CLerp<float> m_rate;        /* 0x6C the way from m_from to m_to */
    CLerp<float> m_quake;       /* 0x80 */
    CDebugCamera m_debugCamera; /* 0x94 */
};

} // namespace m677

#endif
