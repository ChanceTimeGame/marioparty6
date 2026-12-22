/* gamemaster.cpp -- the course of the game. The file name is ours: retail has no Id string here.
 * The order of the first four headers decides the order of the singletons' pointers in .bss. */
#include "REL/m655DLL/minigame.h"
#include "REL/m655DLL/camera_obj.h"
#include "REL/m655DLL/goal.h"
#include "REL/m655DLL/gamemaster.h"
#include "REL/m655DLL/haze.h"
#include "REL/m655DLL/heiho.h"
#include "REL/m655DLL/m655.h"
#include "REL/m655DLL/player.h"
#include "REL/m655DLL/random.h"
#include "REL/m655DLL/rope.h"
#include "REL/m655DLL/sound3d.h"

namespace m655 {

CGameMaster::CGameMaster()
    : CSubThread(0x8000), m_work(new CWork)
{
}

CGameMaster::~CGameMaster()
{
}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    m_work->m_goal.init();
    new CCameraObj;
    new CHaze;
    CPlayer::Create();
    CRope::Create();
    CHeiho::Create();
    listen(0);
    InitSndPan(0);
    SetSndVolParam(32, 110, 1500.0f, 500.0f);
}

void CGameMaster::onSetupEnd()
{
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
    int bgm = HuAudBGMPlay(0x56);
    StartFadeIn();
    while (WipeCheckIn()) {
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(0);
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(1);
    CPlayer::SelectAll();
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }

    play();

    SendEvent(0, 6, 0.0f);
    CGameObject::SetObjExecMode(3);
    StartFinishGameMes();
    HuAudSStreamFadeOut(bgm, 100);
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }
    CPlayer::ResultAll();
    CGameObject::SetObjExecMode(4);
    StartWinnerGameMes();
    HuAudJinglePlay(CPlayer::GetLandNum() > 0 ? 0x43 : 0x45);
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

/* the ropes are chosen, the Shy Guys let go of them one after the other, and the players swing */
void CGameMaster::play()
{
    CTimer &timer = m_work->m_timer;

    CGameObject::SetObjExecMode(2);
    CPlayer::StartAll();
    timer.setParam(s_gameTime, 0, 0);
    timer.setModeOn(1);
    while (!m_work->m_endF && !timer.checkDone()) {
        sleepThread(0);
    }
    timer.stopTimer();
    SendEvent(0, 2, 0.0f);
    while (!CPlayer::IsIdleAll()) {
        sleepThread(0);
    }
    for (int i = 0; i < SecToFrame(2); i++) {
        sleepThread(0);
    }
    SendEvent(0, 3, 0.0f);
    for (int i = 0; i < CRope::NUMBEROF_ROPE; i++) {
        SendEvent(i + 1, 3, 2.5f);
    }
    while (!CPlayer::IsIdleAll()) {
        sleepThread(0);
    }
    if (CPlayer::GetLandNum() > 0) {
        SendEvent(0, 5, 2.0f);
    } else {
        for (int i = 0; i < SecToFrame(2); i++) {
            sleepThread(0);
        }
        new CHeihoHelp;
        while (!(CPlayer::GetLandNum() > 0 && CPlayer::IsIdleAll())) {
            sleepThread(0);
        }
    }
}

void CGameMaster::on_event(const CEvent *event)
{
    if (event->type == 1) {
        m_work->m_endF = true;
    }
}

void CGameMaster::on_close()
{
    CGameObject::Close();
}

} // namespace m655
