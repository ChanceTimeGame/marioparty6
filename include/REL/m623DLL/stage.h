#ifndef M623DLL_STAGE_H
#define M623DLL_STAGE_H

#include "REL/m623DLL/gameobject.h"
#include "REL/m623DLL/model.h"
#include "REL/m623DLL/singleton.h"

namespace m623 {

class CStage : public CGameObject, public CSingleton<CStage> {
public:
    CStage(int dayF);
    virtual ~CStage();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    static CModel *StartResult();
    static void ShowGrid();
    u8 m_unk10[0x71AC - 0x10];
};

} // namespace m623

#endif
