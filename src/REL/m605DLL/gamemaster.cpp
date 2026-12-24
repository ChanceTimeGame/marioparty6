/* gamemaster.cpp -- the course of the minigame. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/gamemaster.h"
#include "REL/m605DLL/ball.h"
#include "REL/m605DLL/camera_obj.h"
#include "REL/m605DLL/game_object_man.h"
#include "REL/m605DLL/m605.h"
#include "REL/m605DLL/player.h"
#include "REL/m605DLL/random.h"
#include "REL/m605DLL/stage.h"
#include "REL/m605DLL/world.h"

namespace m605 {

#define GAME_TIME 60

COctTreeMan *g_octTree;
CBall *g_ball;
float g_ballZ;
float g_cameraZ;
float g_time;
u32 g_frame;

/* what the game master owns; the world is the last to be made and the first to go. Size 0x48 */
struct CManagers {
    CEventManager event; /* 0x00 */
    CGameObjMan object;  /* 0x04 */
    CWorld world;        /* 0x34 */
};

CGameMaster::CGameMaster() : CSubThread(0x8000), m_managers(new CManagers)
{
    g_frame = 0;
    g_time = 0.0f;
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CModel::SetInitAttr4000();
    CRandom::setSeed(OSGetTick());
    new CStage;
    new CBall;
    for (int i = 0; i < GW_PLAYER_MAX; i++) {
        m_managers->world.createPlayer(i);
    }
    listen(1);
    listen(0);
    new CCameraObj;
}

void CGameMaster::on_event(const CEvent *event) {}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    CGameObject::UpdateAll();
    g_time = FrameToSec(++g_frame);
    g_octTree->addDebug(g_octTree->node());
}

void CGameMaster::thread_exec(int param)
{
    CGameObject::SetObjExecMode(0);
    SendEvent(0, 2, 0.0f);
    StartFadeIn();
    CCameraObj *camera = CCameraObj::getInstance();
    camera->shake(5.0f, 2.0f);
    SendEvent(0, 0, 2.0f);
    for (int i = 0; i < SecToFrame(3.5f); i++) {
        sleepThread(0);
    }
    SendEvent(0, 3, 0.0f);
    CGameObject::SetObjExecMode(1);
    StartStartGameMes();
    int bgm = HuAudSStreamPlay(0x4A);
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    bool loseF = false;
    CGameObject::SetObjExecMode(2);
    int time = SecToFrame(GAME_TIME);
    for (;;) {
        if (CPlayer::IsAllDead()) {
            loseF = true;
            break;
        }
        if (CPlayer::IsGoal()) {
            CPlayer::SetWinner();
            break;
        }
        if (--time < 0) {
            loseF = true;
            break;
        }
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(3);
    HuAudSStreamFadeOut(bgm, 100);
    StartFinishGameMes();
    for (int i = 0; i < SecToFrame(2); i++) {
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(4);
    HuAudJinglePlay(loseF ? 0x45 : 0x43);
    if (!loseF) {
        SendEvent(0, 4, 0.0f);
    }
    StartWinnerGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

void CGameMaster::on_close()
{
    CGameObject::Close();
}

} // namespace m605

float FrameToSec(float frame)
{
    return 1.0 / 60.0 * frame;
}
