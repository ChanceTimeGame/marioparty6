/* camera_obj.h -- m604::CCameraObj: the four split-screen cameras. */
#ifndef M604DLL_CAMERA_OBJ_H
#define M604DLL_CAMERA_OBJ_H

#include "REL/m604DLL/camera.h"
#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CCameraObj : public CGameObject, public CSingleton<CCameraObj> {
public:
    CCameraObj();
    virtual ~CCameraObj();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    Vec getPos(int no) const;

    int m_unk10[0x57];
};

} // namespace m604

#endif
