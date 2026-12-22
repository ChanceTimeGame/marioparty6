/* boss.h -- m673::CBoss (boss.cpp): the enemy that walks about in the dark and breathes fire. Size 0x124. */
#ifndef M673DLL_BOSS_H
#define M673DLL_BOSS_H

#include "REL/m673DLL/event_hm.h"
#include "REL/m673DLL/flame.h"
#include "REL/m673DLL/game_object.h"
#include "REL/m673DLL/hit.h"
#include "REL/m673DLL/light.h"
#include "REL/m673DLL/model_motion.h"
#include "REL/m673DLL/singleton.h"
#include <memory>
#include <vector>

namespace m673 {

class CBoss : public CGameObj, public CModelMotion, public CSingleton<CBoss> {
public:
    typedef void (CBoss::*ProcFunc)();

    enum { STATE_NONE = 0, STATE_WALK = 1, STATE_TURN = 2, STATE_DASH = 3, STATE_FLAME = 4 };
    enum { POINT_NUM = 16 };

    CBoss(unsigned int dataNum, const Vec &pos, float rotY);
    virtual ~CBoss();
    virtual void on_update();
    void changeMotion(unsigned int dataNum, bool loopF);
    void procEnd();
    void procIntro();
    void procPlay();
    void actTurnWalk();
    void actWalk();
    void actTurnDash();
    void actDash();
    void actTurnFlame();
    void actFlame();
    void actSelect();
    void actTurn();
    void setNextGoal();
    void procFinish();
    void procIdle();
    void onStart(const CEvent *event);
    void onReady(const CEvent *event);
    void onPlay(const CEvent *event);
    void onFinish(const CEvent *event);
    void onResult(const CEvent *event);
    bool turn(float &angle, float goal);
    void setProc(ProcFunc proc) { m_proc = proc; }
    void setAct(ProcFunc act) { m_act = act; }
    float getRotY() const { return m_rotY; }
    const bool isEnd() const { return m_endF; }
    int getState() const { return m_state; }

    CHitSphere m_hit;                 /* 0x024 */
    Vec m_dir;                        /* 0x04C */
    float m_rotY;                     /* 0x058 degrees */
    Vec m_goal;                       /* 0x05C */
    float m_goalRotY;                 /* 0x068 */
    int m_state;                      /* 0x06C */
    Vec m_lightPos;                   /* 0x070 */
    float m_lightOfs;                 /* 0x07C */
    float m_lightLevel;               /* 0x080 */
    bool m_endF;                      /* 0x084 the show is over */
    float m_fallSpeed;                /* 0x088 */
    int m_introCount;                 /* 0x08C */
    int m_riseCount;                  /* 0x090 */
    Vec m_vel;                        /* 0x094 */
    float m_finishTime;               /* 0x0A0 seconds */
    float m_time;                     /* 0x0A4 seconds left */
    unsigned int m_walkCount;         /* 0x0A8 */
    unsigned int m_dashCount;         /* 0x0AC */
    int m_flameSe;                    /* 0x0B0 */
    std::auto_ptr<CModel> m_carrier;  /* 0x0B4 what brings it */
    Vec m_carrierPos;                 /* 0x0B8 */
    int m_goalNo;                     /* 0x0C4 */
    std::vector<Vec> m_goalList;      /* 0x0C8 */
    unsigned int m_motNo;             /* 0x0D4 data number */
    std::auto_ptr<CFlame> m_flame;    /* 0x0D8 */
    std::auto_ptr<CLight> m_light;    /* 0x0DC */
    CEventHM m_event;                 /* 0x0E0 */
    CEventHM m_sceneEvent;            /* 0x0E8 */
    ProcFunc m_proc;                  /* 0x0F0 */
    unsigned int m_nextMotNo;         /* 0x0FC the motion of m_nextAct */
    ProcFunc m_act;                   /* 0x100 */
    ProcFunc m_nextAct;               /* 0x10C after the turn */
    int m_flameCount;                 /* 0x118 */
    int m_flameRate;                  /* 0x11C percent */
    int m_dashRate;                   /* 0x120 percent */
};

} // namespace m673

#endif
