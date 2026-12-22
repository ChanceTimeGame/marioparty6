/* stage.h -- m622::CStage (stage.cpp): the two stage models. Size 0x14 */
#ifndef M622DLL_STAGE_H
#define M622DLL_STAGE_H

#include "REL/m622DLL/gameobject.h"
#include "REL/m622DLL/model.h"
#include "REL/m622DLL/singleton.h"

namespace m622 {

class CStage : public CGameObject, public CSingleton<CStage> {
public:
    CStage();
    virtual void on_update();
    void startMotion();
    void stopMotion();
    virtual void on_new_mode(int mode);
    virtual ~CStage();

    CModel m_model;     /* 0x10 */
    CModel m_beltModel; /* 0x12 */
};

} // namespace m622

#endif
