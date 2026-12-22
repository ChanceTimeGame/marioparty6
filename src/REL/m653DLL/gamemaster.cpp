#include "REL/m653DLL/gamemaster.h"
#include "REL/m653DLL/camera_obj.h"
#include "REL/m653DLL/cart.h"
#include "REL/m653DLL/hit.h"
#include "REL/m653DLL/player.h"
#include "REL/m653DLL/ctrl_point.h"
#include "REL/m653DLL/field.h"
#include "REL/m653DLL/game_object_man.h"
#include "REL/m653DLL/m653.h"
#include "REL/m653DLL/random.h"
#include "REL/m653DLL/scene_shadow.h"
#include "REL/m653DLL/sound3d.h"
#include "REL/m653DLL/world.h"

namespace m653 {

#define GAME_TIME 30

CPlayer *g_player[2];
bool g_playF;
bool g_endF;

/* what the game master owns. Size 0xD8 */
struct CManagers {
    CManagers();

    CEventManager event;  /* 0x00 */
    CGameObjMan object;   /* 0x04 */
    CWorld world;         /* 0x34 */
    CCtrlPoint point[4];  /* 0x54 the corners that the camera keeps in view */
    CModel stage;         /* 0xC4 */
    CModel stage2;        /* 0xC6 */
    CModel block1;        /* 0xC8 the blocks that fall, in stages; they get the shadows */
    CModel block2;        /* 0xCA */
    CModel block3;        /* 0xCC */
    CModel block4;        /* 0xCE */
    CModel block0;        /* 0xD0 */
    CModel intro1;        /* 0xD2 the carts' paths before the start */
    CModel intro2;        /* 0xD4 */
};

static inline void SetPoint(CCtrlPoint &point, float x, float y, float z)
{
    point.x = x;
    point.y = y;
    point.z = z;
}

CManagers::CManagers()
    : stage(0x700000), stage2(0x700001), block1(0x700002), block2(0x700003), block3(0x700004), block4(0x700005),
      block0(0x700007), intro1(0x700008), intro2(0x700009)
{
    SetPoint(point[0], -800.0f, 0.0f, -1600.0f);
    SetPoint(point[1], 800.0f, 0.0f, -1600.0f);
    SetPoint(point[2], -800.0f, 0.0f, -1000.0f);
    SetPoint(point[3], 800.0f, 0.0f, -1000.0f);
    block1.setAttr(HU3D_MOTATTR_SHAPE_PAUSE);
    block2.setAttr(HU3D_MOTATTR_SHAPE_PAUSE);
    block3.setAttr(HU3D_MOTATTR_SHAPE_PAUSE);
    block4.setAttr(HU3D_MOTATTR_SHAPE_PAUSE);
    block0.setAttr(HU3D_MOTATTR_SHAPE_PAUSE);
    block1.setShadowMap();
    block2.setShadowMap();
    block3.setShadowMap();
    block4.setShadowMap();
    block0.setShadowMap();
    stage.setLightInfo(false);
}

CGameMaster::CGameMaster() : CSubThread(0x10000), m_timer(0)
{
    CRandom::setSeed(OSGetTick());
    m_managers.reset(new CManagers);
    CModel::SetInitAttr4000();
    m_blockNo = 0;
    listen(0);
    listen(3);
    FieldInit();
    g_endF = false;
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    static const Vec s_shadowDir = { 0.0f, -1.0f, 0.0f };

    new CCameraObj;
    CWorld::getInstance()->create();
    new CSceneShadow(1, &s_shadowDir, 12.0f, 100);
}

static void HitProc(int typeA, void *a, int typeB, void *b);

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    if (g_playF) {
        CHitObj::Check(HitProc);
    }
    FieldUpdate();
}

static void HitProc(int typeA, void *a, int typeB, void *b)
{
    switch (typeA) {
        case 0:
            if (typeB == 0) {
                ((CCart *)a)->hit((CCart *)b);
                PlaySe(0x815);
                return;
            }
            break;
    }
}

static int s_winner = -1;

void CGameMaster::thread_exec(int param)
{
    g_playF = false;
    SendEvent(2, 0, 0.0f);
    StartFadeIn();
    int bgm = HuAudSStreamPlay(0x56);
    waitIntro();
    SendEvent(2, 1, 0.0f);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    m_timer.setParam(SecToFrame(GAME_TIME), SecToFrame(0), 0);
    m_timer.setModeOn(1);
    g_playF = true;
    bool drawF = false;
    SendEvent(2, 2, 0.0f);
    int time = 0;
    for (;;) {
        if (m_timer.checkDone() || g_player[0]->isDead() || g_player[1]->isDead()) {
            break;
        }
        sleepThread(0);
    }
    g_playF = false;
    drawF = (g_player[0]->isDead() && g_player[1]->isDead()) || m_timer.checkDone();
    if (!drawF) {
        int winner = g_player[0]->isDead() ? 1 : 0;
        AddWinner(GetPlayerNo(winner));
        s_winner = winner;
    }
    SendEvent(2, 3, 0.0f);
    HuAudSStreamFadeOut(bgm, 100);
    HuAudFadeOut(1000);
    g_endF = true;
    StartFinishGameMes();
    m_timer.stopTimer();
    for (int i = 0; i < SecToFrame(2); i++) {
        sleepThread(0);
    }
    WipeColorSet(255, 255, 255);
    if (!drawF) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
    }
    for (int i = 0; i < 60; i++) {
        sleepThread(0);
    }
    if (!drawF) {
        SendEvent(0, 1, 0.0f);
        for (int i = 0; i < 2; i++) {
            delete g_player[i];
        }
        CWorld *world = CWorld::getInstance();
        world->createWinner(s_winner);
    }
    if (!drawF) {
        WipeCreate(WIPE_MODE_IN, 5, 60);
    }
    SendEvent(2, 4, 0.0f);
    HuAudJinglePlay(drawF ? 0x45 : 0x43);
    StartWinnerGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

/* moves the carts along their paths */
void CGameMaster::waitIntro()
{
    for (;;) {
        int num = 0;
        CModel &intro1 = m_managers->intro1;
        CModel &intro2 = m_managers->intro2;
        if (!intro1.isMotEnd()) {
            Mtx m;
            Hu3DModelObjMtxGet(intro1.id(), "1p_triangle", m);
            g_player[0]->setIntroMtx(m);
            num++;
        }
        if (!intro2.isMotEnd()) {
            Mtx m;
            Hu3DModelObjMtxGet(intro2.id(), "2p_triangle", m);
            g_player[1]->setIntroMtx(m);
            num++;
        }
        if (num == 0) {
            break;
        }
        sleepThread(0);
    }
}

CModel *CGameMaster::getBlock(int no)
{
    switch (no) {
        case 0:
            return &m_managers->block0;
        case 1:
            return &m_managers->block1;
        case 2:
            return &m_managers->block2;
        case 3:
            return &m_managers->block3;
        case 4:
            return &m_managers->block4;
    }
    return NULL;
}

void CGameMaster::hideBlock(int no)
{
    CModel *block = getBlock(no);
    if (block) {
        block->setAttr(HU3D_ATTR_DISPOFF);
    }
}

void CGameMaster::dropBlock(int no)
{
    CModel *block = getBlock(no);
    if (block) {
        block->resetAttr(HU3D_MOTATTR_SHAPE_PAUSE);
        SendEvent(3, no, 3.0f);
        FieldSetStage(no);
    }
}

void CGameMaster::on_event(const CEvent *event)
{
    switch (event->ch) {
        case 0:
            switch (event->type) {
                case 0:
                    dropBlock(m_blockNo++);
                    PlaySe(0x816);
                    PlaySe(0x817);
                    break;
            }
            break;
        case 3:
            hideBlock(event->type);
            break;
    }
}

void CGameMaster::on_close() {}

} // namespace m653
