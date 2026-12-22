/* enemy.h -- enemy.cpp: m624::CEnemy, a walker that drops onto the last platform and sways when a player touches it, and
 * m624::CEnemyMan, which makes them. The names are ours. */
#ifndef M624DLL_ENEMY_H
#define M624DLL_ENEMY_H

#include "REL/m624DLL/game.h"
#include "REL/m624DLL/lerp.h"
#include "REL/m624DLL/model_obj.h"
#include "REL/m624DLL/singleton.h"
#include <vector>

namespace m624 {

/* Size 0x1C */
class CEnemyMan : public CSingleton<CEnemyMan> {
public:
    CEnemyMan();
    ~CEnemyMan();
    void create();
    std::vector<u32> *getHandles(); /* without those of dead enemies */

    int m_num;                   /* 0x00 */
    std::vector<Vec> m_pos;      /* 0x04 the places left */
    std::vector<u32> m_handle;   /* 0x10 */
};

/* Size 0x50 */
class CEnemy : public CModelObj {
public:
    typedef void (CEnemy::*ProcFunc)();

    Vec *getPos(Vec *pos);
    CEnemy(const Vec &pos, int param, unsigned int dataNum);
    virtual ~CEnemy();
    virtual void on_update();
    void procMain();
    bool isGround();
    static int NarrowHook(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
    virtual void on_start();

    ProcFunc m_proc;      /* 0x14 */
    CModel m_model;       /* 0x20 */
    MGACTOR *m_actor;     /* 0x24 */
    Vec m_startPos;       /* 0x28 */
    bool m_killF;         /* 0x34 */
    bool m_groundF;       /* 0x35 */
    CLerp<float> m_sway;  /* 0x38 degrees */
    float m_swayAngle;    /* 0x4C */
};

} // namespace m624

#endif
