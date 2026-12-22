/* map.h -- m624::CMapMan (man_map.cpp): the clock tower's models, the speed of its gears, and the door. Size 0x68 */
#ifndef M624DLL_MAP_H
#define M624DLL_MAP_H

#include "REL/m624DLL/gameobject.h"
#include "REL/m624DLL/lerp.h"
#include "REL/m624DLL/model.h"
#include "REL/m624DLL/obstacle.h"
#include "REL/m624DLL/singleton.h"

namespace m624 {

class CMapMan : public CGameObject, public CSingleton<CMapMan> {
public:
    CMapMan();
    virtual ~CMapMan();
    void initGear();
    void initCol();
    bool openDoor(); /* false while the door is still moving */
    void setSpeed(float speed);
    void speedUp();
    float getSpeed();
    void reverse();
    void quake();
    void setGearPos(const Vec *pos);
    virtual void on_new_mode(int mode);
    virtual void on_update();

    CModel m_model;            /* 0x10 */
    CModel m_colModel;         /* 0x12 the still collision */
    CModel m_doorModel;        /* 0x14 */
    CModel m_floorModel;       /* 0x16 */
    CModel m_gearModel;        /* 0x18 the gears; the others are the same model for the shadows and the stars */
    CModel m_shadowModel;      /* 0x1A */
    CModel m_starModel;        /* 0x1C */
    CModel m_gearColModel;     /* 0x1E */
    CLerp<float> m_speed;      /* 0x20 */
    CLerp<float> m_posY;       /* 0x34 */
    bool m_speedUpF;           /* 0x48 speedUp() works; not while the gears turn round */
    CObstacleMan m_obstacle;   /* 0x4C */
};

} // namespace m624

#endif
