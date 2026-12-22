/* the order of the first four decides the order of the singletons' pointers in .bss */
#include "REL/m654DLL/minigame.h"
#include "REL/m654DLL/camera_obj.h"
#include "REL/m654DLL/man_map.h"
#include "REL/m654DLL/gamemaster.h"
#include "REL/m654DLL/param.h"
#include "REL/m654DLL/player.h"
#include "REL/m654DLL/random.h"
#include "REL/m654DLL/sound3d.h"

namespace m654 {

CGameMaster::CGameMaster() : CSubThread(0x8000), m_work(new Work) {}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    new CCameraObj;
    new CMapMan;
    CPlayer::Create();
    InitSndPan(0);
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
    CTimer &timer = m_work->timer;
    CMinigameCore::StartFadeIn();
    while (WipeCheckIn()) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x56);
    CPlayer::EnterAll(0);
    while (!CPlayer::IsIdleAll()) {
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(0);
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(1);
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }
    CPlayer::EnterAll(1);
    while (!CPlayer::IsIdleAll()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(2);
    CMinigameCore::StartStartGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(3);
    CPlayer::StartAll();
    timer.setPos(288.0f, 416.0f);
    timer.setParam(s_gameTime, 0, 0);
    timer.setModeOn(1);
    while (!checkEnd()) {
        sleepThread(0);
    }
    timer.stopTimer();

    CGameObject::SetObjExecMode(4);
    CPlayer::FinishAll();
    CMinigameCore::StartFinishGameMes();
    HuAudSStreamFadeOut(bgm, 100);
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }
    while (!CPlayer::IsIdleAll()) {
        sleepThread(0);
    }
    CPlayer::ResultAll();

    CGameObject::SetObjExecMode(5);
    CMinigameCore::StartWinnerGameMes();
    HuAudJinglePlay(CPlayer::GetClearNum() > 0 ? 0x43 : 0x45);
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
    if (CPlayer::GetClearNum() > 0) {
        return true;
    }
    return m_work->timer.checkDone();
}

void CGameMaster::on_close()
{
    CGameObject::Close();
}

} // namespace m654
