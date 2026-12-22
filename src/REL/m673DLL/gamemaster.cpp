/* gamemaster.cpp -- the game's flow */
#include "REL/m673DLL/gamemaster.h"
#include "REL/m673DLL/boss.h"
#include "REL/m673DLL/camera_obj.h"
#include "REL/m673DLL/com_info.h"
#include "REL/m673DLL/game_object_man.h"
#include "REL/m673DLL/hit.h"
#include "REL/m673DLL/player.h"
#include "REL/m673DLL/random.h"
#include "REL/m673DLL/sound3d.h"
#include "REL/m673DLL/util.h"
#include "REL/m673DLL/world.h"
#include "game/actman.h"

namespace m673 {

#define GAME_TIME 30
#define SEC_TO_FRAME(sec) (60 * (sec))

/* what the game master owns. Size 0x50 */
struct CManagers {
    CEventManager event; /* 0x00 */
    CGameObjMan object;  /* 0x04 */
    CWorld world;        /* 0x34 */
};

CGameMaster::CGameMaster() : CSubThread(0x10000), m_timer(new CTimer(0)), m_managers(new CManagers)
{
    CRandom::setSeed(OSGetTick());
    SetSoundCamera(1, 32, 96, 1.2f);
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    new CCameraObj;
    CWorld *world = CWorld::getInstance();
    world->create();
    new CComInfo;
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    MgActorExec();
    CHitSphere::Update();
}

void CGameMaster::thread_exec(int param)
{
    StartFadeIn();
    int bgm = HuAudBGMPlay(0x58);
    SendEvent(0, 0, 0.0f);
    for (int i = 0; i < SEC_TO_FRAME(2.0); i++) {
        sleepThread(0);
    }
    SendEvent(1, 5, 0.0f);
    for (int i = 0; i < SEC_TO_FRAME(1.0); i++) {
        sleepThread(0);
    }
    SendEvent(1, 8, 0.0f);
    for (int i = 0; i < SEC_TO_FRAME(0.5); i++) {
        sleepThread(0);
    }
    StartStartGameMes();
    SendEvent(0, 1, 0.0f);
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    SendEvent(0, 2, 0.0f);
    m_timer->setParam(SEC_TO_FRAME(GAME_TIME), SEC_TO_FRAME(0), 0);
    m_timer->setPos(526.0f, 63.0f);
    m_timer->setModeOn(1);
    while (!isGameEnd()) {
        sleepThread(0);
    }
    HuAudSStreamFadeOut(bgm, 100);
    SendEvent(0, 4, 0.0f);
    SendEvent(1, 6, 0.0f);
    SendEvent(1, 7, 0.0f);
    m_timer->stopTimer();
    StartFinishGameMes();
    int num = countDead();
    for (int i = 0; i < SEC_TO_FRAME(2); i++) {
        sleepThread(0);
    }
    while (!isResultReady()) {
        sleepThread(0);
    }
    HuAudJinglePlay(num != CComInfo::PLAYER_NUM ? 0x43 : 0x45);
    SendEvent(0, 5, &num, 0.0f);
    for (int i = 0; i < SEC_TO_FRAME(3.0); i++) {
        sleepThread(0);
    }
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

bool CGameMaster::isGameEnd()
{
    static float s_time = 0.0f; /* seconds; nothing reads it */
    s_time += 1.0 / 60.0;
    if (m_timer->checkDone()) {
        return true;
    }
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    int num = list.size();
    int dead = 0;
    for (int i = 0; i < num; i++) {
        CPlayer *player = static_cast<CPlayer *>(list[i]);
        if (!player->isAlive()) {
            dead++;
        }
    }
    if (dead == CComInfo::PLAYER_NUM) {
        return true;
    }
    return false;
}

void CGameMaster::on_close() {}

/* has everyone come to the end of what they do last? */
bool CGameMaster::isResultReady()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    int num = list.size();
    for (int i = 0; i < num; i++) {
        CPlayer *player = static_cast<CPlayer *>(list[i]);
        if (!player->isEnd()) {
            return false;
        }
    }
    std::vector<CGameObj *> bossList;
    CGameObjMan::GetObjs(2, bossList);
    CBoss *boss = static_cast<CBoss *>(bossList[0]);
    if (!boss->isEnd()) {
        return false;
    }
    return true;
}

int CGameMaster::countDead()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    int num = list.size();
    int dead = 0;
    for (int i = 0; i < num; i++) {
        CPlayer *player = static_cast<CPlayer *>(list[i]);
        if (!player->isAlive()) {
            dead++;
        }
    }
    return dead;
}

} // namespace m673
