#include "REL/m611DLL/gamemaster.h"
#include "REL/m611DLL/stage.h"
#include "REL/m611DLL/water.h"
#include "REL/m611DLL/effect.h"
#include "REL/m611DLL/camera_obj.h"
#include "REL/m611DLL/score.h"
#include "REL/m611DLL/watereff.h"
#include "REL/m611DLL/fish.h"
#include "REL/m611DLL/bird.h"
#include "REL/m611DLL/treasure.h"
#include "REL/m611DLL/player.h"
#include "REL/m611DLL/random.h"
#include "REL/m611DLL/sound3d.h"

namespace m611 {

CGameMaster::CGameMaster() : CSubThread(0x8000), m_timer(0) {}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    m_day = GWMgTimeGet() == 0;
    new CWater;
    new CEffect;
    new CStage(m_day);
    new CCameraObj;
    new CScore;
    new CTreasure;
    new CWaterEff;
    new CFishMan(m_day);
    if (m_day) {
        new CBirdMan;
    }
    CharEffectLayerSet(4);
    for (int i = 0; i < 4; i++) {
        int type = i * 2 + (GWMgTimeGet() != 0);
        new CPlayer(i, type, m_day);
    }
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    CPlayer::UpdateAll();
}

void CGameMaster::thread_exec(int param)
{
    SetSoundCamera(HU3D_CAM0, 48, 80, 1.2f);
    SetSndVolParam(64, 127, 10000.0f, 1119.0f);
    CGameObject::SetObjExecMode(0);
    CMinigameCore::StartFadeIn();
    int seaSe = HuAudFXPlay(0x688);
    int daySe = -1;
    int nightSe = -1;
    if (GWMgTimeGet() == 1) {
        nightSe = HuAudFXPlay(0x697);
    } else {
        daySe = HuAudFXPlay(0x689);
    }
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x4C);

    CGameObject::SetObjExecMode(1);
    CMinigameCore::StartStartGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(2);
    m_timer.setParam(2700, 0, 0);
    m_timer.setModeOn(1);
    m_timer.setPos(286.0f, 416.0f);
    while (!checkEnd()) {
        sleepThread(0);
    }
    m_timer.stopTimer();
    HuAudSStreamFadeOut(bgm, 100);
    CPlayer::FinishAll();
    CMinigameCore::StartFinishGameMes();
    while (CPlayer::IsBusy() || !CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(3);
    CPlayer::SetWinner();

    CGameObject::SetObjExecMode(4);
    bool draw = CPlayer::ResultAll();
    HuAudJinglePlay(draw ? 0x45 : 0x43);
    CMinigameCore::StartWinnerGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }
    HuAudFXFadeOut(seaSe, 100);
    if (daySe >= 0) {
        HuAudFXFadeOut(daySe, 100);
    }
    if (nightSe >= 0) {
        HuAudFXFadeOut(nightSe, 100);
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

} // namespace m611
