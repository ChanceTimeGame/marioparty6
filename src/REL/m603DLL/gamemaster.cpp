/* this file alone uses math.h itself (its sqrtf constants open .rodata); see game.h */
#define M603DLL_MATH_H
#include <math.h>
#include "REL/m603DLL/gamemaster.h"
#include "REL/m603DLL/camera_obj.h"
#include "REL/m603DLL/stage.h"
#include "REL/m603DLL/shutter.h"
#include "REL/m603DLL/zako.h"
#include "REL/m603DLL/ufo.h"
#include "REL/m603DLL/score.h"
#include "REL/m603DLL/player.h"
#include "REL/m603DLL/random.h"

namespace m603 {

CGameMaster::CGameMaster() : CSubThread(0x8000), m_timer(0) {}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    m_day = GWMgTimeGet() == 0;
    new CStage(m_day);
    new CCameraObj;
    new CZakoMan;
    new CScore;
    if (!m_day) {
        new CUfoMan;
    }
    for (int i = 0; i < 4; i++) {
        new CPlayer(i, m_day);
    }
    CPlayer::CreateNamePlate();
    new CShutterMan;
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    CPlayer::UpdateAll();
}

void CGameMaster::thread_exec(int param)
{
    CGameObject::SetObjExecMode(0);
    CMinigameCore::StartFadeIn();
    int bgm = HuAudBGMPlay(0x53);
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }
    intro();

    CGameObject::SetObjExecMode(1);
    CMinigameCore::StartStartGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(2);
    m_frame = 0;
    m_timer.setParam(600, 0, 0);
    m_timer.setPos(286.0f, 416.0f);
    m_timer.setModeOn(1);
    while (!checkEnd()) {
        sleepThread(0);
    }
    m_timer.stopTimer();

    CGameObject::SetObjExecMode(3);
    HuAudSStreamFadeOut(bgm, 100);
    finish();
    result();
    CMinigameCore::StartWinnerGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }
    CMinigameCore::ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

void CGameMaster::finish()
{
    CMinigameCore::StartFinishGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }
}

/* the subjects come in, then the screen fades to the four players' cameras */
void CGameMaster::intro()
{
    CZako::StartAll();
    for (int i = 0; i < 60; i++) {
        sleepThread(0);
    }
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 60);
    for (int i = 0; i < 60; i++) {
        sleepThread(0);
    }
    CCameraObj::getInstance()->startSplit();
    CPlayer::StartAll();
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 60);
    for (int i = 0; i < 60; i++) {
        sleepThread(0);
    }
    CNamePlate::getInstance()->setDispOff();
    for (int i = 0; i < 60; i++) {
        sleepThread(0);
    }
}

void CGameMaster::result()
{
    CPlayer::CreateScore();
    CZako::FinishAll();
    if (!m_day) {
        CUfo::SetFinish();
    }
    for (int i = 0; i < 120.0f; i++) {
        sleepThread(0);
    }
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 60);
    for (int i = 0; i < 60; i++) {
        sleepThread(0);
    }
    HuAudFadeOut(150);
    bool draw = CPlayer::SetWinner();
    CPlayer::ShowAll();
    CScore::getInstance()->setResultPos();
    CShutterMan::getInstance()->deleteFrame();

    CGameObject::SetObjExecMode(4);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 60);
    for (int i = 0; i < 120; i++) {
        sleepThread(0);
    }
    CPlayer::ResultAll();
    HuAudJinglePlay(draw ? 0x45 : 0x43);
    if (draw) {
        CPlayer::ResultDraw();
    }
}

bool CGameMaster::checkEnd()
{
    m_frame++;
    return m_timer.checkDone() || CPlayer::IsAllShot();
}

void CGameMaster::on_draw() {}

void CGameMaster::on_close()
{
    CPlayer::Close();
    CGameObject::Close();
}

} // namespace m603
