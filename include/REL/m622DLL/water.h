#ifndef M622DLL_WATER_H
#define M622DLL_WATER_H

#include "REL/m622DLL/gameobject.h"
#include "REL/m622DLL/singleton.h"

namespace m622 {

class CWater : public CGameObject, public CSingleton<CWater> {
public:
    CWater();
    virtual ~CWater();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    u8 m_data[0x5C]; /* 0x10 */
};

} // namespace m622

#endif
