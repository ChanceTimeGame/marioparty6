#include "REL/m648DLL/gamemaster.h"
#include "REL/m648DLL/stage.h"
#include "REL/m648DLL/kuribo.h"
#include "REL/m648DLL/guide.h"
#include "REL/m648DLL/ball.h"
#include "REL/m648DLL/butterfly.h"
#include "REL/m648DLL/camera_obj.h"
#include "REL/m648DLL/effect.h"
#include "REL/m648DLL/player.h"
#include "REL/m648DLL/random.h"
#include "REL/m648DLL/score.h"

namespace m648 {

CGameMaster::CGameMaster() : CSubThread(0x8000), m_timer(0)
{
    m_record = GWRecordGet((GW_RECORD_NO)4);
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    m_day = GWMgTimeGet() == 0;
    new CEffectMan;
    new CCameraObj;
    new CScore;
    if (!_CheckFlag(FLAG_INST_DECA)) {
        m_raceTimer = new CRaceTimer(m_record, false);
    }
    new CGuideMan;
    new CKuriboMan;
    new CBallMan;
    if (m_day) {
        new CButterflyMan;
    }
    CharEffectLayerSet(3);
    for (int i = 0; i < 4; i++) {
        int motion = i * 2 + (GWMgTimeGet() != 0);
        printf("CPlayer %d %d\n", i, GwPlayerConf[i].charNo);
        new CPlayer(i, motion, m_day);
    }
    new CStage(m_day);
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
    if (m_day) {
        for (int i = 0; i < 12.0f; i++) {
            sleepThread(0);
        }
        HuAudFXPlay(0x7E0);
    } else {
        int seNo = HuAudFXPlay(0x7E1);
        for (int i = 0; i < 210.0f; i++) {
            sleepThread(0);
        }
        HuAudFXFadeOut(seNo, 400);
    }
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x4E);

    CGameObject::SetObjExecMode(1);
    CMinigameCore::StartStartGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    bool timerDisp = false;
    CGameObject::SetObjExecMode(2);
    m_timer.setParam(1800, 0, 0);
    if (!_CheckFlag(FLAG_INST_DECA)) {
        m_timer.setPos(286.0f, 416.0f);
    } else {
        m_timer.setModeOn(1);
        timerDisp = true;
    }
    m_frame = 0;
    while (!checkEnd()) {
        /* the last 30 seconds of the five minutes */
        if (!_CheckFlag(FLAG_INST_DECA) && !timerDisp && m_frame > 16200) {
            m_timer.setModeOn(1);
            timerDisp = true;
        }
        sleepThread(0);
    }
    if (timerDisp) {
        m_timer.stopTimer();
    }
    HuAudSStreamFadeOut(bgm, 100);
    if (!_CheckFlag(FLAG_INST_DECA)) {
        finish();
    } else {
        finishDecathlon();
    }
    CMinigameCore::ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

bool CGameMaster::updateRecord()
{
    bool ret = false;
    u32 time = CPlayer::GetBestTime();
    if (m_record > time) {
        m_record = time;
        ret = true;
    }
    return ret;
}

void CGameMaster::finish()
{
    CPlayer::DecideWinner();
    CPlayer::FinishAll();
    CMinigameCore::StartFinishGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }

    CGameObject::SetObjExecMode(3);
    if (updateRecord()) {
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            m_raceTimer->setRecord(m_record);
            GWRecordSet((GW_RECORD_NO)4, m_record);
            CMinigameCore::StartRecordGameMes(m_record);
            while (!CMinigameCore::CheckGameMes()) {
                sleepThread(0);
            }
        }
    }

    CGameObject::SetObjExecMode(4);
    bool draw = CPlayer::ResultAll();
    HuAudJinglePlay(draw ? 0x45 : 0x43);
    CMinigameCore::StartWinnerGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }
}

void CGameMaster::finishDecathlon()
{
    CPlayer::SetDecathlonScore();
    CPlayer::FinishAll();
    CMinigameCore::StartFinishGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }
}

bool CGameMaster::checkEnd()
{
    if (!_CheckFlag(FLAG_INST_DECA)) {
        m_frame++;
        return CPlayer::CheckGoal() || m_timer.checkDone();
    }
    return m_timer.checkDone();
}

void CGameMaster::on_draw() {}

void CGameMaster::on_close()
{
    CPlayer::Close();
    CGameObject::Close();
}

} // namespace m648
