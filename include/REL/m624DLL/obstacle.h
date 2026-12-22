/* obstacle.h -- m624::CObstacle (obstacle.cpp), a model on the last floor that a runner bumps into, and
 * m624::CObstacleMan, which makes them. The names are ours: retail has no Id string here. */
#ifndef M624DLL_OBSTACLE_H
#define M624DLL_OBSTACLE_H

#include "REL/m624DLL/game.h"
#include "REL/m624DLL/lerp.h"
#include "REL/m624DLL/model.h"
#include "REL/m624DLL/object.h"
#include "REL/m624DLL/singleton.h"
#include <vector>

namespace m624 {

/* Size 0x1C */
class CObstacleMan : public CSingleton<CObstacleMan> {
public:
    CObstacleMan();
    ~CObstacleMan();
    void start();                  /* puts one on every place */
    std::vector<unsigned int> *getHandle(); /* without the handles of the dead ones */

    int m_num;                 /* 0x00 */
    std::vector<Vec> m_pos;    /* 0x04 the places left */
    std::vector<unsigned int> m_handle; /* 0x10 */
};

/* Size 0x50 */
class CObstacle : public CObject {
public:
    typedef void (CObstacle::*ProcFunc)();

    Vec *getPos(Vec *pos);
    CObstacle(const Vec &pos, int param, unsigned int dataNum);
    virtual ~CObstacle();
    virtual void update();
    void procMain();
    bool isGrounded();
    static int NarrowHook(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
    virtual void onStart();

    ProcFunc m_proc;     /* 0x14 */
    CModel m_model;      /* 0x20 */
    MGACTOR *m_actor;    /* 0x24 */
    Vec m_startPos;      /* 0x28 */
    bool m_killF;        /* 0x34 */
    u8 m_groundF;        /* 0x35 */
    CLerp<float> m_sway; /* 0x38 degrees */
    float m_swayAngle;   /* 0x4C radians */
};

} // namespace m624

#endif
