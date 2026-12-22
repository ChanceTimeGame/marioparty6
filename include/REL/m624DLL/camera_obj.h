/* camera_obj.h -- m624::CCameraObj, as CMapMan uses it (provisional). */
#ifndef M624DLL_CAMERA_OBJ_H
#define M624DLL_CAMERA_OBJ_H

#include "REL/m624DLL/gameobject.h"
#include "REL/m624DLL/singleton.h"

namespace m624 {

class CCameraObj : public CGameObject, public CSingleton<CCameraObj> {
public:
    void startQuake(float level); /* 0 to 1 */
};

} // namespace m624

#endif
