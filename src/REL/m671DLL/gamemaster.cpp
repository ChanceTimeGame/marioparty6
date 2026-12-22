#include "REL/m671DLL/gamemaster.h"
#include "REL/m671DLL/boss.h"
#include "REL/m671DLL/camera_obj.h"
#include "REL/m671DLL/hit_obj.h"
#include "REL/m671DLL/field.h"
#include "REL/m671DLL/player.h"
#include "REL/m671DLL/random.h"
#include "REL/m671DLL/util.h"

namespace m671 {

typedef std::vector<CGameObj *> ObjList;

CGameMaster::CGameMaster() : CSubThread(0x10000), m_managers(new CManagers)
{
    CRandom::setSeed(OSGetTick());
    m_lastF = false;
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    new CCameraObj;
    CWorld::getInstance()->create();
    new CField;
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    MgActorExec();
    UpdateHit();
}

void CGameMaster::thread_exec(int param)
{
    StartFadeIn();
    int bgm = HuAudBGMPlay(0x58);
    SendEvent(0, 0, 0.0f);
    for (int i = 0; i < ToFrame(2); i++) {
        sleepThread(0);
    }
    SendEvent(0, 1, 0.0f);
    for (int i = 0; i < ToFrame(1.5); i++) {
        sleepThread(0);
    }
    StartStartGameMes();
    SendEvent(0, 2, 0.0f);
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    SendEvent(0, 3, 0.0f);
    while (!checkEnd()) {
        sleepThread(0);
    }
    HuAudSStreamFadeOut(bgm, 100);
    StartFinishGameMes();
    SendEvent(0, 5, 0.0f);
    for (int i = 0; i < ToFrame(2); i++) {
        sleepThread(0);
    }
    SendEvent(0, 6, 0.0f);
    while (!isIdleAll()) {
        sleepThread(0);
    }
    bool clearF = isClear();
    HuAudJinglePlay(clearF == true ? 0x43 : 0x45);
    SendEvent(0, 7, &clearF, 0.0f);
    for (int i = 0; i < ToFrame(3.0); i++) {
        sleepThread(0);
    }
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

bool CGameMaster::checkEnd()
{
    static float time = 0.0f;

    time += 1.0 / 60.0;
    if (time >= 25.0f) {
        return true;
    }
    if (!m_lastF && time >= 20.0f) {
        SendEvent(0, 4, 0.0f);
        m_lastF = true;
    }
    ObjList list;
    CGameObjMan::GetObjs(0, list);
    int num = list.size();
    int deadNum = 0;
    for (int i = 0; i < num; i++) {
        CPlayer *player = (CPlayer *)list[i];
        if (!player->m_aliveF) {
            deadNum++;
        }
    }
    if (deadNum == 4) {
        return true;
    }
    return false;
}

void CGameMaster::on_close() {}

bool CGameMaster::isClear()
{
    ObjList list;
    CGameObjMan::GetObjs(0, list);
    int num = list.size();
    int aliveNum = 0;
    for (int i = 0; i < num; i++) {
        CPlayer *player = (CPlayer *)list[i];
        if (player->m_aliveF) {
            aliveNum++;
        }
    }
    return aliveNum != 0;
}

bool CGameMaster::isIdleAll()
{
    ObjList player;
    CGameObjMan::GetObjs(0, player);
    int playerNum = player.size();
    for (int i = 0; i < playerNum; i++) {
        CPlayer *p = (CPlayer *)player[i];
        if (!p->m_endF) {
            return false;
        }
    }
    ObjList boss;
    CGameObjMan::GetObjs(4, boss);
    int bossNum = boss.size();
    for (int i = 0; i < bossNum; i++) {
        CBoss *p = (CBoss *)boss[i];
        if (!p->m_endF) {
            return false;
        }
    }
    return true;
}

} // namespace m671
