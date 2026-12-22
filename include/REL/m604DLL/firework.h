/* firework.h -- m604::CFireworkMgr (fn_1_42D4), declared here until its own header is merged. Size 0x24 */
#ifndef M604DLL_FIREWORK_H
#define M604DLL_FIREWORK_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CFireworkMgr : public CGameObject, public CSingleton<CFireworkMgr> {
public:
    CFireworkMgr();
    virtual ~CFireworkMgr();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    int m_unk10[5]; /* 0x10 */
};

} // namespace m604

#endif
