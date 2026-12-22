/* man_map.h -- m639::CMap (man_map.cpp): the scenery and its lights. Size 0x1C. */
#ifndef M639DLL_MAN_MAP_H
#define M639DLL_MAN_MAP_H

#include "REL/m639DLL/gameobject.h"
#include "REL/m639DLL/model.h"
#include "REL/m639DLL/singleton.h"

namespace m639 {

class CMap : public CGameObject, public CSingleton<CMap> {
public:
    CMap();
    virtual ~CMap();
    Vec *getLightDir(Vec *dir); /* returns dir */
    virtual void on_new_mode(int mode);
    virtual void on_update();

    CModel m_model;        /* 0x10 */
    CModel m_screenModel;  /* 0x12 with CScreen's picture */
    CModel m_loopModel;    /* 0x14 */
    CModel m_finishModel;  /* 0x16 its motion runs from the finish */
    CModel m_machineModel; /* 0x18 the lights and the machines */
};

} // namespace m639

#endif
