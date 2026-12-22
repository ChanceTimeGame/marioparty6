/* man_map.h -- m654::CMapMan (man_map.cpp): the stage. Size 0x3C */
#ifndef M654DLL_MAN_MAP_H
#define M654DLL_MAN_MAP_H

#include "REL/m654DLL/ctrl_point.h"
#include "REL/m654DLL/game.h"
#include "REL/m654DLL/gameobject.h"
#include "REL/m654DLL/model.h"
#include "REL/m654DLL/singleton.h"
#include <vector>

namespace m654 {

class CMapMan : public CGameObject, public CSingleton<CMapMan> {
public:
    typedef void (CMapMan::*ProcFunc)();

    CMapMan();
    void procNone();
    virtual ~CMapMan();
    void startMotion();
    void startMiss();
    void initCol();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void startTurn();
    void procTurn();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;                   /* 0x10 */
    CModel m_model;                    /* 0x1C */
    CModel m_colModel;                 /* 0x1E the collision */
    CModel m_floorModel;               /* 0x20 turned by m_rotY, with its collision */
    CModel m_floorColModel;            /* 0x22 */
    float m_rotY;                      /* 0x24 */
    CModel m_missModel;                /* 0x28 plays once at a miss */
    std::vector<CCtrlPoint> m_points;  /* 0x2C what the shadow camera must see */
    int m_frame;                       /* 0x38 */
};

} // namespace m654

#endif
