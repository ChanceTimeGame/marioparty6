#include "REL/m652DLL/gamemaster.h"
#include "REL/m652DLL/m652.h"
#include "REL/m652DLL/camera_obj.h"
#include "REL/m652DLL/man_map.h"
#include "REL/m652DLL/game_object_man.h"
#include "REL/m652DLL/player.h"
#include "REL/m652DLL/random.h"
#include "REL/m652DLL/sound3d.h"
#include "REL/m652DLL/timer.h"

namespace m652 {

/* Size 0x48 */
struct CGameWork {
    CGameWork() : m_countWait(s_maxTime - s_countTime), m_record(GWRecordGet((GW_RECORD_NO)6)), m_goalF(false) {}

    void createTimer()
    {
        m_countTimer.reset(new CTimer(0));
        m_countTimer->setPos(288.0f, 416.0f);
        m_countTimer->setParam(s_countTime, 0, 0);
        m_timer.reset(new CTimer(1));
        m_timer->setParam(0, s_maxTime, m_record);
        m_timer->recordDispOn();
    }

    bool updateRecord()
    {
        if (!m_goalF) {
            return false;
        }
        int time = m_timer->getValue();
        if (time >= m_record) {
            return false;
        }
        m_record = time;
        GWRecordSet((GW_RECORD_NO)6, time);
        m_timer->setRecord(-1);
        CMinigameCore::StartRecordGameMes(time);
        return true;
    }

    void setGoal() { m_goalF = true; }

    CEventManager m_eventMan;           /* 0x00 */
    CGameObjMan m_objMan;               /* 0x04 */
    int m_countWait;                    /* 0x34 until m_countTimer is shown */
    std::auto_ptr<CTimer> m_countTimer; /* 0x38 */
    std::auto_ptr<CTimer> m_timer;      /* 0x3C */
    int m_record;                       /* 0x40 */
    bool m_goalF;                       /* 0x44 a player has reached the goal */
};

CGameMaster::CGameMaster() : CSubThread(0x8000), m_work(new CGameWork)
{
    listen(0);
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    new CCameraMan;
    for (int i = 0; i < NUMBEROF_CAMERA; i++) {
        new CCameraObj(i);
    }
    new CMap;
    CPlayer::Create();
    InitSndPan(2);
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObject::UpdateAll();
    CGameObjMan::Update();
    MgActorExec();
}

void CGameMaster::thread_exec(int param)
{
    m_work->createTimer();
    int &countWait = m_work->m_countWait;
    CTimer &countTimer = *m_work->m_countTimer;
    CTimer &timer = *m_work->m_timer;
    int bgm = HuAudBGMPlay(0x56);
    CMinigameCore::StartFadeIn();
    while (WipeCheckIn()) {
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(0);
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(1);
    CMinigameCore::StartStartGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(2);
    CPlayer::StartAll();
    timer.setModeOn(0);
    while (!checkEnd()) {
        if (CountDown(countWait)) {
            countTimer.setModeOn(1);
        }
        sleepThread(0);
    }
    timer.setModeOff();
    if (countWait <= 0) {
        countTimer.stopTimer();
    } else {
        countTimer.resetTimer();
    }

    CGameObject::SetObjExecMode(3);
    CPlayer::FinishAll();
    CMinigameCore::StartFinishGameMes();
    HuAudSStreamFadeOut(bgm, 100);
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }
    if (m_work->updateRecord()) {
        while (!CMinigameCore::CheckGameMes()) {
            sleepThread(0);
        }
    }

    CPlayer::ResultAll();
    CGameObject::SetObjExecMode(4);
    CMinigameCore::StartWinnerGameMes();
    HuAudJinglePlay(CPlayer::GetGoalNum() > 0 ? 0x43 : 0x45);
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }
    CMinigameCore::ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

void CGameMaster::on_event(const CEvent *event)
{
    if (event->type == 1) {
        m_work->setGoal();
    }
}

bool CGameMaster::checkEnd()
{
    if (CPlayer::GetGoalNum() >= 1) {
        return true;
    }
    return m_work->m_timer->checkDone();
}

void CGameMaster::on_close()
{
    CGameObject::Close();
}

} // namespace m652
