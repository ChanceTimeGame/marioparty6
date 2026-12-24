/* gamemaster.cpp -- the course of the minigame. The file name is ours: retail has no Id string here. */
#include "REL/m628DLL/gamemaster.h"
#include "REL/m628DLL/camera_obj.h"
#include "REL/m628DLL/com_info.h"
#include "REL/m628DLL/hit.h"
#include "REL/m628DLL/player.h"
#include "REL/m628DLL/random.h"
#include "REL/m628DLL/util.h"

namespace m628 {

typedef std::vector<CGameObj *> ObjList;

CGameMaster::CGameMaster() : CSubThread(0x10000), m_managers(new CManagers), m_timer(new CTimer(0))
{
    CRandom::setSeed(OSGetTick());
    CHitObj::s_list.clear();
    m_winF = false;
    m_aliveNum = 0;
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    new CCameraObj;
    CComInfo *info = new CComInfo;
    CWorld::getInstance()->create();
    info->init();
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    MgActorExec();
    HitCheckAll();
}

void CGameMaster::thread_exec(int param)
{
    SendEvent(1, 0, 0.0f);
    StartFadeIn();
    for (int i = 0; i < ToFrame(4.0f); i++) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x4A);
    SendEvent(1, 1, 0.0f);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    SendEvent(1, 2, 0.0f);
    m_timer->setParam(1800, 0, 0);
    m_timer->setModeOn(1);
    while (!checkEnd()) {
        sleepThread(0);
    }
    HuAudSStreamFadeOut(bgm, 100);
    SendEvent(1, 3, &m_aliveNum, 0.0f);
    m_timer->stopTimer();
    StartFinishGameMes();
    while (!isReadyAll()) {
        sleepThread(0);
    }
    for (int i = 0; i < SecToFrame(2); i++) {
        sleepThread(0);
    }
    SendEvent(1, 4, &m_winF, 0.0f);
    HuAudJinglePlay(0x43);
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
    if (m_timer->checkDone()) {
        return true;
    }
    ObjList list;
    CGameObjMan::GetObjs(0x40, list);
    int num = list.size();
    m_aliveNum = 0;
    bool endF = true;
    for (int i = 0; i < num; i++) {
        CPlayer *player = (CPlayer *)list[i];
        if (player->isDead() != true) {
            endF = false;
            m_aliveNum++;
        }
    }
    if (endF == true) {
        m_winF = true;
        return endF;
    }
    return false;
}

bool CGameMaster::isReadyAll()
{
    ObjList list;
    CGameObjMan::GetObjs(0x40, list);
    int num = list.size();
    for (int i = 0; i < num; i++) {
        CPlayer *player = (CPlayer *)list[i];
        if (!player->m_readyF) {
            return false;
        }
    }
    return true;
}

void CGameMaster::on_close() {}

} // namespace m628
