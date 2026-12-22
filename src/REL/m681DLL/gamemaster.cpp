#include "REL/m681DLL/gamemaster.h"
#include "REL/m681DLL/game_object_man.h"
#include "REL/m681DLL/pose.h"
#include "REL/m681DLL/random.h"
#include "REL/m681DLL/referee.h"
#include "REL/m681DLL/unit.h"
#include "REL/m681DLL/world.h"

namespace m681 {

/* seconds between two players' entries */
#define INTRO_TIME 2.4f

/* what the game master owns; the world is the last to be made and the first to go. Size 0x38 */
struct CManagers {
    CEventManager event; /* 0x00 */
    CGameObjMan object;  /* 0x04 */
    CWorld world;        /* 0x34 */
};

CGameMaster::CGameMaster() : CSubThread(0x8000), m_endF(false), m_managers(new CManagers)
{
    listen(0);
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    CWorld::getInstance()->create();
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
}

void CGameMaster::thread_exec(int param)
{
    StartFadeIn();
    while (WipeCheckIn()) {
        sleepThread(0);
    }
    SendEvent(0, EVENT_INTRO0, 0.0f);
    SendEvent(0, EVENT_INTRO1, INTRO_TIME);
    SendEvent(0, EVENT_INTRO2, INTRO_TIME * 2);
    SendEvent(0, EVENT_INTRO3, INTRO_TIME * 3);
    for (int i = 0; i < SecToFrame(INTRO_TIME * 3 + 1.0); i++) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x54);
    SendEvent(0, EVENT_START_MES, 0.0f);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    SendEvent(0, EVENT_ROUND, 0.0f);
    while (!isEnd()) {
        sleepThread(0);
    }
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }
    StartFinishGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    SendEvent(0, EVENT_FINISH, 0.0f);
    HuAudSStreamFadeOut(bgm, 100);
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }
    SendEvent(0, EVENT_RESULT, 0.0f);
    int aliveNum = CReferee::getInstance()->m_aliveNum;
    HuAudJinglePlay(aliveNum > 0 ? 0x43 : 0x45);
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

bool CGameMaster::isEnd()
{
    if (m_endF == true) {
        return true;
    }
    return false;
}

void CGameMaster::on_close() {}

void CGameMaster::on_event(const CEvent *event)
{
    switch (event->type) {
        case EVENT_END:
            m_endF = true;
            break;
    }
}

} // namespace m681
