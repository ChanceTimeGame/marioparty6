/* stage.h -- m604::CStage. */
#ifndef M604DLL_STAGE_H
#define M604DLL_STAGE_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CStage : public CGameObject, public CSingleton<CStage> {
public:
    CStage();
    virtual ~CStage();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    int m_unk10[0x35];
};

} // namespace m604

#endif
