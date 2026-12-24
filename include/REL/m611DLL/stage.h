/* stage.h -- m611::CStage (stage.cpp): the two stage models, by day or by night, and the shadow. Size 0x14 */
#ifndef M611DLL_STAGE_H
#define M611DLL_STAGE_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/singleton.h"

namespace m611 {

class CStage : public CGameObject, public CSingleton<CStage> {
public:
    CStage(bool day);
    virtual void on_update();
    virtual void on_new_mode(int mode);
    static void DrawHook(HU3D_MODEL *modelP, Mtx *mtx); /* not used */
    void draw(Mtx *mtx);
    static void DrawRing();
    virtual ~CStage();

    CModel m_model;    /* 0x10 */
    CModel m_subModel; /* 0x12 */
};

} // namespace m611

#endif
