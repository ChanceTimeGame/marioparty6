#ifndef M611DLL_WATEREFF_H
#define M611DLL_WATEREFF_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/singleton.h"

namespace m611 {

class CWaterEff : public CGameObject, public CSingleton<CWaterEff> {
public:
    CWaterEff();
    virtual ~CWaterEff();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    u8 m_unk10[0x120];
};

} // namespace m611

#endif
