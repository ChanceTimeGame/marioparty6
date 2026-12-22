/* referee.h -- m681::CReferee (referee.cpp): chooses the poses, times the rounds and counts the players left. Size 0x5C */
#ifndef M681DLL_REFEREE_H
#define M681DLL_REFEREE_H

#include "REL/m681DLL/event.h"
#include "REL/m681DLL/game_object.h"
#include "REL/m681DLL/pose.h"
#include "REL/m681DLL/singleton.h"

namespace m681 {

class CReferee : public CSingleton<CReferee>, public CGameObj, public CEventListener {
public:
    typedef void (CReferee::*ProcFunc)();

    CReferee();
    virtual ~CReferee();
    virtual void on_update();
    void procIdle();
    void procIntro();
    void procRound();
    void procTimeUp();
    void procJudge();
    void proc9();
    void procEnd();
    void procFinish();
    virtual void on_event(const CEvent *event);
    void selectPose();
    void debugDisp();
    void setProc(ProcFunc proc) { m_proc = proc; }
    int getAliveNum() const { return m_aliveNum; }
    int getWinner() const { return m_winner; }
    const CPose &getPose() const { return m_pose; }
    const CPose &getWrongPose() const { return m_wrongPose; }

    float m_time;      /* 0x14 seconds a player has for the pose */
    u32 m_frame;       /* 0x18 */
    CPose m_pose;      /* 0x1C */
    CPose m_wrongPose; /* 0x24 what a computer player that fails chooses */
    int m_aliveNum;    /* 0x2C */
    int m_prevAlive;   /* 0x30 */
    int m_winner;      /* 0x34 the last player left, or -1 */
    int m_judgeNum;    /* 0x38 players judged in this round */
    int m_unk3C;       /* 0x3C */
    float m_unk40;     /* 0x40 */
    float m_unk44;     /* 0x44 */
    float m_unk48;     /* 0x48 */
    int m_round;       /* 0x4C */
    ProcFunc m_proc;   /* 0x50 */
};

} // namespace m681

#endif
