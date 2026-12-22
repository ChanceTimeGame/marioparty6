/* stage.h -- m648::CStage (stage.cpp): the two stage models, by day or by night, and the shadow. Size 0x14 */
#ifndef M648DLL_STAGE_H
#define M648DLL_STAGE_H

#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/model.h"
#include "REL/m648DLL/singleton.h"

namespace m648 {

class CStage : public CGameObject, public CSingleton<CStage> {
public:
    CStage(bool day);
    virtual void on_update();
    virtual void on_new_mode(int mode);
    virtual ~CStage();

    CModel m_model;    /* 0x10 */
    CModel m_subModel; /* 0x12 */
};

} // namespace m648

#endif
