#ifndef M611DLL_WATER_H
#define M611DLL_WATER_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/singleton.h"
#include "REL/m611DLL/tlink.h"

namespace m611 {

/* Size 0x20 */
class CWater : public CGameObject, public CSingleton<CWater> {
public:
    enum { NUMBEROF_ANIM = 4 };

    CWater();
    virtual ~CWater();
    static ANIMDATA *GetAnim(int no);
    virtual void on_new_mode(int mode);
    virtual void on_update();

    ANIMDATA *m_anim[NUMBEROF_ANIM]; /* 0x10 */
};

} // namespace m611

#endif
