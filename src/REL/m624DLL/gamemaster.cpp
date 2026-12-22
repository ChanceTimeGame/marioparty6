/* gamemaster.cpp -- the file name is ours: retail has no Id string here. */
#include "REL/m624DLL/gamemaster.h"
#include "REL/m624DLL/param.h"
#include "REL/m624DLL/attacker.h"
#include "REL/m624DLL/camera_obj.h"
#include "REL/m624DLL/map.h"
#include "REL/m624DLL/object.h"
#include "REL/m624DLL/player.h"
#include "REL/m624DLL/random.h"
#include "REL/m624DLL/sound3d.h"

namespace m624 {

CGameMaster::CGameMaster() : CSubThread(0x8000), m_timer(0), m_handleMan(CHandleMan::MAXCOUNT) {}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    new CObjectMan(&m_handleMan);
    new CCameraObj;
    new CMapMan;
    new CAttacker;
    CPlayerBase::CreateAll();
    InitSndPan(0);
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CPlayerBase::UpdateAll();
    CGameObject::UpdateAll();
    MgActorExec();
}

void CGameMaster::thread_exec(int param)
{
    CMinigameCore::StartFadeIn();
    while (WipeCheckIn()) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x56);

    CGameObject::SetObjExecMode(0);
    CPlayerBase::ReadyAll();
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(1);
    CMinigameCore::StartStartGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(2);
    CPlayerBase::GoAll();
    m_timer.setParam(s_timeLimit, 0, 0);
    m_timer.setModeOn(1);
    while (!checkEnd()) {
        sleepThread(0);
    }
    m_timer.stopTimer();

    CGameObject::SetObjExecMode(3);
    CPlayerBase::FinishAll();
    CMinigameCore::StartFinishGameMes();
    HuAudSStreamFadeOut(bgm, 100);
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }

    CPlayerBase::ResultAll();
    CGameObject::SetObjExecMode(4);
    CMinigameCore::StartWinnerGameMes();
    HuAudJinglePlay(CPlayerBase::GetWinnerNum() > 0 ? 0x43 : 0x45);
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
    if (CPlayerBase::GetWinnerNum() >= 1) {
        CCameraObj::getInstance()->startWinnerZoom();
        return true;
    }
    return m_timer.checkDone();
}

void CGameMaster::on_close()
{
    CPlayerBase::Close();
    CGameObject::Close();
}

} // namespace m624
