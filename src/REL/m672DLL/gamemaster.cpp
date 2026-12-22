/* gamemaster.cpp -- the course of the game. The file name is ours: retail has no Id string here. */
#include "REL/m672DLL/minigame.h"
#include "REL/m672DLL/gamemaster.h"
#include "REL/m672DLL/camera_obj.h"
#include "REL/m672DLL/hit.h"
#include "REL/m672DLL/player.h"
#include "REL/m672DLL/random.h"
#include "REL/m672DLL/referee.h"

namespace m672 {

CGameMaster::CGameMaster()
    : CSubThread(0x10000), m_timer(new CTimer(0)), m_work(new CWork)
{
    CRandom::setSeed(OSGetTick());
    CHitSphere::s_list.clear();
}

CGameMaster::~CGameMaster()
{
}

void CGameMaster::on_setup(HUPROCESS *om)
{
    new CCameraObj;
    CWorld::getInstance()->create();
    new CReferee;
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    MgActorExec();
}

void CGameMaster::thread_exec(int param)
{
    StartFadeIn();
    int bgm = HuAudBGMPlay(0x58);
    SendEvent(0, 0, 0.0f);
    for (int i = 0; i < 3.0 * 60; i++) {
        sleepThread(0);
    }
    SendEvent(1, 1, 0.0f);
    for (int i = 0; i < 0.5 * 60; i++) {
        sleepThread(0);
    }
    StartStartGameMes();
    SendEvent(0, 1, 0.0f);
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    SendEvent(0, 2, 0.0f);
    m_timer->setParam(1800, 0, 0);
    m_timer->setPos(50.0f, 63.0f);
    m_timer->setModeOn(1);
    while (!isEnd()) {
        sleepThread(0);
    }
    HuAudSStreamFadeOut(bgm, 100);
    SendEvent(0, 3, 0.0f);
    m_timer->stopTimer();
    StartFinishGameMes();
    int num = getAliveNum();
    for (int i = 0; i < 2 * 60; i++) {
        sleepThread(0);
    }
    while (!isPlayerEnd()) {
        sleepThread(0);
    }
    HuAudJinglePlay(num != 4 ? 0x43 : 0x45);
    SendEvent(0, 4, &num, 0.0f);
    for (int i = 0; i < 3.0 * 60; i++) {
        sleepThread(0);
    }
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

bool CGameMaster::isEnd()
{
    if (m_timer->checkDone()) {
        return true;
    }
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    int num = list.size();
    bool endF = true;
    for (int i = 0; i < num; i++) {
        CPlayer *player = static_cast<CPlayer *>(list[i]);
        if (!player->m_deadF) {
            endF = false;
        }
    }
    if (endF == true) {
        return true;
    }
    return false;
}

void CGameMaster::on_close() {}

bool CGameMaster::isPlayerEnd()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    int num = list.size();
    for (int i = 0; i < num; i++) {
        CPlayer *player = static_cast<CPlayer *>(list[i]);
        if (!player->m_endF) {
            return false;
        }
    }
    return true;
}

int CGameMaster::getAliveNum()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    int num = list.size();
    int alive = 0;
    for (int i = 0; i < num; i++) {
        CPlayer *player = static_cast<CPlayer *>(list[i]);
        if (!player->m_deadF) {
            alive++;
        }
    }
    return alive;
}

} // namespace m672
