/* map.h -- m652::CMap: only what the other files use; its own file is not decompiled yet. */
#ifndef M652DLL_MAP_H
#define M652DLL_MAP_H

#include "REL/m652DLL/gameobject.h"
#include "REL/m652DLL/singleton.h"

namespace m652 {

class CMap : public CGameObject, public CSingleton<CMap> {
public:
    CMap();
    virtual ~CMap();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    bool getPoint(int area, int step, Vec *pos);
    u8 pad[0x44];
};

} // namespace m652

#endif
