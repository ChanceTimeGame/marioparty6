#include "REL/m639DLL/game_master.h"
#include "REL/m639DLL/camera_obj.h"
#include "REL/m639DLL/charger.h"
#include "REL/m639DLL/event.h"
#include "REL/m639DLL/game_object_man.h"
#include "REL/m639DLL/gauge.h"
#include "REL/m639DLL/judge.h"
#include "REL/m639DLL/man_map.h"
#include "REL/m639DLL/param.h"
#include "REL/m639DLL/player.h"
#include "REL/m639DLL/random.h"
#include "REL/m639DLL/scene_light.h"
#include "REL/m639DLL/sound3d.h"
#include "REL/m639DLL/timer.h"

namespace m639 {



























/* Size 0x44 */
struct CGameWork {
    CGameWork() : m_timer(0), m_countWait(s_maxTime - s_countTime)
    {
        int timer_total = m_countWait;
        assert(timer_total > 0);
    }

    CEventManager m_eventMan; /* 0x00 */
    CGameObjMan m_objMan;     /* 0x04 */
    CTimer m_timer;           /* 0x34 */
    int m_countWait;          /* 0x38 until m_timer is shown */
    CJudge m_judge;           /* 0x3C */
};

CGameMaster::CGameMaster() : CSubThread(0x8000), m_work(new CGameWork) {}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    new CCameraObj;
    new CMap;
    CPlayer::Create();
    new CGauge;
    Vec dir;
    CreateShadow(CMap::getInstance()->getLightDir(&dir));
    InitSndPan(0);
    PlaySe(0x771);
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    CGameObject::UpdateAll();
}

void CGameMaster::thread_exec(int param)
{
    int &countWait = m_work->m_countWait;
    CTimer &timer = m_work->m_timer;
    CMinigameCore::StartFadeIn();
    while (WipeCheckIn()) {
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(0);
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }

    int bgm = HuAudBGMPlay(0x4E);
    CGameObject::SetObjExecMode(1);
    CMinigameCore::StartStartGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(2);
    CPlayer::StartAll();
    while (!checkEnd()) {
        if (CountDown(countWait)) {
            timer.setPos(288.0f, 72.0f);
            timer.setParam(s_countTime, 0, 0);
            timer.setModeOn(1);
        }
        sleepThread(0);
    }
    SendEvent(0, 2, 0.0f);
    CJudge::getInstance()->getWinner();
    if (countWait <= 0) {
        timer.stopTimer();
    } else {
        timer.resetTimer();
    }

    CGameObject::SetObjExecMode(3);
    CPlayer::FinishAll();
    CMinigameCore::StartFinishGameMes();
    HuAudSStreamFadeOut(bgm, 100);
    for (int i = 0; i < SecToFrame(3) || !CGameObject::CheckObjExec(); i++) {
        sleepThread(0);
    }

    CPlayer::ResultAll();
    CGameObject::SetObjExecMode(4);
    CMinigameCore::StartWinnerGameMes();
    HuAudJinglePlay(CJudge::getInstance()->getWinner() != -1 ? 0x43 : 0x45);
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }
    CMinigameCore::ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

bool CGameMaster::checkEnd()
{
    bool timeUp = IsCountEnd(m_work->m_countWait) && m_work->m_timer.checkDone();
    bool full = CCharger::getInstance()->isTeamFull(0) || CCharger::getInstance()->isTeamFull(1);
    return timeUp || full;
}

void CGameMaster::on_close()
{
    CGameObject::Close();
}

} // namespace m639
