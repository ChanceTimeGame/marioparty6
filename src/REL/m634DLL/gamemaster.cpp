/* gamemaster.cpp -- the course of the minigame. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/gamemaster.h"
#include "REL/m634DLL/camera_obj.h"
#include "REL/m634DLL/com_info.h"
#include "REL/m634DLL/effect_obj.h"
#include "REL/m634DLL/hit.h"
#include "REL/m634DLL/random.h"
#include "REL/m634DLL/sound3d.h"
#include "REL/m634DLL/util.h"

namespace m634 {

typedef std::vector<CGameObj *> ObjList;

CGameMaster::CGameMaster() : CSubThread(0x10000), m_managers(new CManagers), m_timer(new CTimer(0))
{
    CRandom::setSeed(OSGetTick());
    CHitObj::s_list.clear();
    m_timerF = false;
    m_frame = 0;
    m_winner = -1;
    m_finishF = false;
    SetSoundCamera(HU3D_CAM1, 32, 96, 1.2f);
    SetSoundCamera(HU3D_CAM0, 32, 96, 1.2f);
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    new CCameraObj;
    CWorld::getInstance()->create();
    new CComInfo;
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    MgActorExec();
    if (m_finishF != true) {
        HitCheckAll();
    }
}

void CGameMaster::thread_exec(int param)
{
    m_path.reset(new CIntroPath);
    SendEvent(1, GAME_FADEIN, 0.0f);
    StartFadeIn();
    for (int i = 0; i < ToFrame(0.5f); i++) {
        sleepThread(0);
    }
    int se;
    if (GWMgTimeGet() == 0) {
        se = HuAudFXPlay(0x741);
    } else {
        se = HuAudFXPlay(0x742);
    }
    for (int i = 0; i < ToFrame(2.5f); i++) {
        sleepThread(0);
    }
    HuAudFXStop(se);
    int bgm = HuAudBGMPlay(0x49);
    SendEvent(1, GAME_READY, 0.0f);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    SendEvent(1, GAME_START, 0.0f);
    m_timer->setParam(1800, 0, 0);
    m_path.reset();
    while (!checkEnd()) {
        sleepThread(0);
    }
    HuAudSStreamFadeOut(bgm, 100);
    SendEvent(1, GAME_FINISH, 0.0f);
    m_finishF = true;
    if (m_timerF == true) {
        m_timer->stopTimer();
    }
    StartFinishGameMes();
    while (!isReadyAll()) {
        sleepThread(0);
    }
    for (int i = 0; i < SecToFrame(2); i++) {
        sleepThread(0);
    }
    if (m_winner != -1) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 60);
        for (int i = 0; i < 60; i++) {
            sleepThread(0);
        }
        SendEvent(1, GAME_WINNER, &m_winner, 0.0f);
    }
    if (m_winner != -1) {
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 60);
        for (int i = 0; i < 60; i++) {
            sleepThread(0);
        }
    }
    SendEvent(1, GAME_RESULT, &m_winner, 0.0f);
    HuAudJinglePlay(m_winner != -1 ? 0x43 : 0x45);
    StartWinnerGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

bool CGameMaster::checkEnd()
{
    int num = 0;
    if (m_timerF == true) {
        if (m_timer->checkDone()) {
            return true;
        }
    }
    CComInfo *info = CComInfo::getInstance();
    if (1.0f == info->getRate1()) {
        m_winner = 0;
        num++;
    }
    if (1.0f == info->getRate3()) {
        m_winner = 1;
        num++;
    }
    if (num != 0) {
        if (num == 2) {
            m_winner = CRandom::irandom() & 1;
        }
        return true;
    }
    if (m_timerF == false) {
        if (m_frame == 16200) {
            m_timer->setModeOn(1);
            m_timerF = true;
        }
        m_frame++;
    }
    return false;
}

void CGameMaster::playLoseVoice()
{
    ObjList list1;
    CGameObjMan::GetObjs(0x30, list1);
    ObjList list3;
    CGameObjMan::GetObjs(0x40, list3);
    s16 charNo[GW_PLAYER_MAX];
    for (int i = 0; i < 1; i++) {
        CActPlayer *player = (CActPlayer *)list1[i];
        charNo[i] = player->getCharNo();
    }
    for (int i = 0; i < 3; i++) {
        CActPlayer *player = (CActPlayer *)list3[i];
        charNo[i + 1] = player->getCharNo();
    }
    CharLoseVoicePlay(charNo[0], charNo[1], charNo[2], charNo[3]);
}

bool CGameMaster::isReadyAll()
{
    ObjList list1;
    CGameObjMan::GetObjs(0x30, list1);
    ObjList list3;
    CGameObjMan::GetObjs(0x40, list3);
    for (int i = 0; i < 1; i++) {
        CActPlayer *player = (CActPlayer *)list1[i];
        if (!player->m_endF) {
            return false;
        }
    }
    for (int i = 0; i < 3; i++) {
        CActPlayer *player = (CActPlayer *)list3[i];
        if (!player->m_endF) {
            return false;
        }
    }
    return true;
}

void CGameMaster::on_close() {}

} // namespace m634
