/* boss.h -- m671::CBoss (boss.cpp): the boss over the stage, which throws the three balls. Size 0x9C */
#ifndef M671DLL_BOSS_H
#define M671DLL_BOSS_H

#include "REL/m671DLL/ball.h"
#include "REL/m671DLL/event_hm.h"
#include "REL/m671DLL/game_object.h"
#include "REL/m671DLL/model_motion.h"
#include "REL/m671DLL/singleton.h"
#include <memory>

namespace m671 {

class CBoss : public CGameObj, public CModelMotion, public CSingleton<CBoss> {
public:
    typedef void (CBoss::*ProcFunc)();

    enum { NUMBEROF_BALL = 3 };

    CBoss(unsigned int dataNum, const Vec *pos, const Vec *rot);
    virtual ~CBoss();
    void createBall();
    virtual void on_update();
    void changeMotion(unsigned int dataNum, bool loopF);
    void procEnd();
    void procNone();
    void swing(float rate); /* hangs down and comes up again; rate 0 to 1 */
    void holdBall(const Vec *pos);
    void dropBall(const Vec *pos);
    void procHold();
    Vec getHandPos();
    void procThrow();
    void onStart(const CEvent *event);
    void onThrow(const CEvent *event);
    void onFinish(const CEvent *event);
    void onResult(const CEvent *event);
    void onHit(const CEvent *event);
    void procHit();
    void procIntro();
    void procWait();
    void procTurn();

    void setProc(ProcFunc proc) { m_proc = proc; }
    Vec getPos() const { return m_pos; }
    Vec getOffset() const { return m_ofs; }
    bool isEnd() const { return m_endF; }

    Vec m_pos;                       /* 0x24 */
    Vec m_rot;                       /* 0x30 */
    Vec m_ofs;                       /* 0x3C only y is used: the swing */
    HU3D_LLIGHTID m_light;           /* 0x48 */
    CBall *m_ball[NUMBEROF_BALL];    /* 0x4C */
    bool m_throwF[NUMBEROF_BALL];    /* 0x58 */
    int m_ballNo;                    /* 0x5C the next one */
    std::auto_ptr<CModel> m_base;    /* 0x60 what the boss stands on */
    std::auto_ptr<CModel> m_shadow;  /* 0x64 the same model, for the shadow only */
    float m_time;                    /* 0x68 seconds */
    int m_count;                     /* 0x6C frames of the intro */
    bool m_endF;                     /* 0x70 */
    unsigned int m_motionNo;         /* 0x74 */
    bool m_finishF;                  /* 0x78 */
    CEventHM m_event;                /* 0x7C of channel 0 */
    ProcFunc m_proc;                 /* 0x84 */
    ProcFunc m_nextProc;             /* 0x90 after procHit */
};

} // namespace m671

#endif
