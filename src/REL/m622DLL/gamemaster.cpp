/* this file alone uses math.h itself (its sqrtf constants open .rodata); see game.h */
#define M622DLL_MATH_H
#include <math.h>
#include "REL/m622DLL/gamemaster.h"
#include "REL/m622DLL/camera_obj.h"
#include "REL/m622DLL/stage.h"
#include "REL/m622DLL/effect.h"
#include "REL/m622DLL/belt.h"
#include "REL/m622DLL/water.h"
#include "REL/m622DLL/score.h"
#include "REL/m622DLL/player.h"
#include "REL/m622DLL/random.h"
#include "REL/m622DLL/sound3d.h"

namespace m622 {

CGameMaster::CGameMaster() : CSubThread(0x8000), m_timer(0) {}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    m_day = GWMgTimeGet() == 0;
    new CCameraObj;
    new CScore;
    new CWater;
    new CBelt;
    CharEffectLayerSet(3);
    for (int i = 0; i < 4; i++) {
        new CPlayer(i);
    }
    new CStage;
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    CPlayer::UpdateAll();
}

void CGameMaster::thread_exec(int param)
{
    SetSoundCamera(1, 48, 80, 1.2f);
    CGameObject::SetObjExecMode(0);
    CMinigameCore::StartFadeIn();
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x53);

    CGameObject::SetObjExecMode(1);
    CMinigameCore::StartStartGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(2);
    m_timer.setParam(1800, 0, 0);
    m_timer.setModeOn(1);
    while (!checkEnd()) {
        sleepThread(0);
    }
    m_timer.stopTimer();
    HuAudSStreamFadeOut(bgm, 100);
    CPlayer::FinishAll();

    CGameObject::SetObjExecMode(3);
    CMinigameCore::StartFinishGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }
    bool draw = CPlayer::ResultAll();
    HuAudJinglePlay(draw ? 0x45 : 0x43);
    int frame = 0;
    while (++frame < 240.0f) {
        sleepThread(0);
    }
    CMinigameCore::ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

bool CGameMaster::checkEnd()
{
    return m_timer.checkDone();
}

void CGameMaster::on_draw() {}

void CGameMaster::on_close()
{
    CPlayer::Close();
    CGameObject::Close();
}

} // namespace m622
