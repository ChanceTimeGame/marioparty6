/* referee.cpp -- the poses and the rounds */
#include "REL/m681DLL/referee.h"
#include "REL/m681DLL/monitor.h"
#include "REL/m681DLL/random.h"
#include "REL/m681DLL/unit.h"

namespace m681 {

template <class T>
static inline T Max(T a, T b)
{
    return a > b ? a : b;
}

CReferee::CReferee()
    : CGameObj(2), m_aliveNum(4), m_prevAlive(4), m_winner(-1), m_judgeNum(0), m_unk3C(0), m_unk40(0.0f), m_unk44(0.0f),
      m_unk48(0.0f), m_round(0)
{
    listen(0);
    setProc(&CReferee::procIdle);
    m_pose.left = DIR_NONE;
    m_pose.right = DIR_NONE;
    m_wrongPose.left = DIR_NONE;
    m_wrongPose.right = DIR_NONE;
    m_time = 2.4f;
    m_frame = 0;
}

CReferee::~CReferee() {}

void CReferee::on_update()
{
    (this->*m_proc)();
    if (m_prevAlive > m_aliveNum) {
        m_prevAlive = m_aliveNum;
        SendEvent(1, 0, 0.0f);
    }
    debugDisp();
}

void CReferee::procIdle() {}

void CReferee::procIntro() {}

void CReferee::procRound()
{
    m_frame++;
    if (m_frame >= SecToFrame(m_time)) {
        SendEvent(0, EVENT_TIME_UP, 0.0f);
        m_frame = 0;
    }
}

/* the next round is a little faster */
void CReferee::procTimeUp()
{
    m_frame++;
    if (m_frame > SecToFrame(m_time)) {
        m_time = Max(0.2f, m_time - 0.1f);
        m_frame = 0;
        SendEvent(0, EVENT_JUDGE, 0.0f);
    }
}

void CReferee::procJudge() {}

void CReferee::proc9() {}

void CReferee::procEnd() {}

void CReferee::procFinish() {}

void CReferee::on_event(const CEvent *event)
{
    switch (event->type) {
        case EVENT_INTRO1:
            selectPose();
            CMonitor::getInstance()->setPose(m_pose, 2.4f);
            setProc(&CReferee::procIntro);
            break;
        case EVENT_ROUND:
            selectPose();
            CMonitor::getInstance()->setPose(m_pose, m_time);
            m_round++;
            setProc(&CReferee::procRound);
            break;
        case EVENT_TIME_UP:
            setProc(&CReferee::procTimeUp);
            break;
        case EVENT_JUDGE:
            setProc(&CReferee::procJudge);
            break;
        case EVENT_9:
            setProc(&CReferee::proc9);
            break;
        case EVENT_END:
            setProc(&CReferee::procEnd);
            break;
        case EVENT_FINISH:
            setProc(&CReferee::procFinish);
            break;
        default:
            setProc(&CReferee::procIdle);
            break;
    }
}

void CReferee::selectPose()
{
    static const int s_dir[2][4] = { { DIR_UP, DIR_LEFT, DIR_DOWN, DIR_NONE }, { DIR_UP, DIR_RIGHT, DIR_DOWN, DIR_NONE } };

    m_pose.left = s_dir[0][CRandom::irandom() % 3];
    m_pose.right = s_dir[1][CRandom::irandom() % 3];
    m_wrongPose.left = s_dir[0][CRandom::irandom() % 4];
    m_wrongPose.right = s_dir[1][CRandom::irandom() % 4];
    /* never both hands down */
    if (m_pose.right == DIR_DOWN && m_pose.left == DIR_DOWN) {
        if (CRandom::irandom() % 2) {
            m_pose.left = s_dir[0][CRandom::irandom() % 2];
        } else {
            m_pose.right = s_dir[1][CRandom::irandom() % 2];
        }
    }
}

void CReferee::debugDisp() {}

} // namespace m681
