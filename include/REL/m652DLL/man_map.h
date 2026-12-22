/* man_map.h -- m652::CMap (man_map.cpp): the two lanes, their scenery and the points the computer players run to.
 * Size 0x54. */
#ifndef M652DLL_MAN_MAP_H
#define M652DLL_MAN_MAP_H

#include "REL/m652DLL/gameobject.h"
#include "REL/m652DLL/model.h"
#include "REL/m652DLL/singleton.h"
#include <memory>

namespace m652 {

class CMap : public CGameObject, public CSingleton<CMap> {
public:
    enum { NUMBEROF_LANE = 2, NUMBEROF_AREA = 3, NUMBEROF_AREA_MAX = 5, NUMBEROF_GOAL = 4, AREA_MOVE = 2 };

    CMap();
    virtual ~CMap();
    void initCol();
    bool getPoint(int area, int step, Vec *pos); /* false past the last point */
    void openGoal(int no);
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void updateCol();
    void updateSound();

    CModel m_model;                                                    /* 0x10 */
    CModel m_groundModel;                                              /* 0x12 */
    CModel m_colModel;                                                 /* 0x14 */
    std::auto_ptr<CModel> m_area[NUMBEROF_AREA_MAX][NUMBEROF_LANE]; /* 0x18 [AREA_MOVE] is the moving collision */
    std::auto_ptr<CModel> m_goalModel[NUMBEROF_GOAL];                  /* 0x40 one for each lane is used */
    float m_time;                                                      /* 0x50 the motion's time at the last update */
};

} // namespace m652

#endif
