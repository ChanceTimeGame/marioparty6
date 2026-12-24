/* gamemaster.cpp -- the course of the minigame. The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/gamemaster.h"
#include "REL/m623DLL/stage.h"
#include "REL/m623DLL/coin.h"
#include "REL/m623DLL/effect.h"
#include "REL/m623DLL/score.h"
#include "REL/m623DLL/game_object_man.h"
#include "REL/m623DLL/shadow.h"
#include "REL/m623DLL/camera_obj.h"
#include "REL/m623DLL/ctrl_point.h"
#include "REL/m623DLL/hu_archive.h"
#include "REL/m623DLL/m623.h"
#include "REL/m623DLL/octtree_man.h"
#include "REL/m623DLL/p_chara.h"
#include "REL/m623DLL/player.h"
#include "REL/m623DLL/player_table_1vs3.h"
#include "REL/m623DLL/random.h"
#include "REL/m623DLL/scene_shadow.h"
#include "REL/m623DLL/sound3d.h"
#include "REL/m623DLL/tri_colli.h"
#include "REL/m623DLL/util.h"

namespace m623 {

#define GAME_TIME 20

CSceneShadow *g_shadow;
CPlayer *g_solo;
CPlayer *g_player[3];
bool g_finishF; /* never set */
int g_frame;    /* since the start of the game */
float g_soloX; /* never read or written */
float g_soloY;
float g_soloZ;
static CTriColli *s_colli;
static int s_playerNo[4];
static CPlayerChara *s_chara[4]; /* for the ending */

/* what the game master owns. Size 0x74 */
struct CManagers : public CSingleton<CManagers> {
    CManagers();

    CEventManager event; /* 0x00 */
    CGameObjMan object;  /* 0x04 */
    COctTreeMan octTree; /* 0x34 the course */
    CShadowMan shadow;   /* 0x58 */
};

CManagers::CManagers() : octTree(new CArchive(0x520022)) {}

CGameMaster::CGameMaster() : CSubThread(0x8000), m_managers(new CManagers) {}

CGameMaster::~CGameMaster()
{
    delete g_shadow;
    delete s_colli;
}

void CGameMaster::CreatePlayers()
{
    GetPlayerTable1vs3(s_playerNo);
    bool dayF = GWMgTimeGet() == 0;
    g_solo = new CPlayer(s_playerNo[0], dayF, 0);
    g_player[0] = new CPlayer(s_playerNo[1], dayF, 1);
    g_player[1] = new CPlayer(s_playerNo[2], dayF, 2);
    g_player[2] = new CPlayer(s_playerNo[3], dayF, 3);
    CGameObjMan::SetPostFunc(1, CPlayer::PostUpdate);
}

void CGameMaster::KillPlayers()
{
    delete g_solo;
    delete g_player[0];
    delete g_player[1];
    delete g_player[2];
    g_solo = NULL;
    g_player[0] = NULL;
    g_player[1] = NULL;
    g_player[2] = NULL;
}

static const unsigned int s_resultMot[] = { 0x930026, 0x930007 };

void CGameMaster::CreateResultPlayers()
{
    CharModelKill(-1);
    for (int i = 0; i < 4; i++) {
        int playerNo = s_playerNo[i];
        CPlayerChara *chara = new CPlayerChara(playerNo, 2);
        chara->add(s_resultMot, 2);
        SetResultPos(i, &(CModel &)*chara);
        s_chara[i] = chara;
        CCtrlPoint *point = new CCtrlPoint(0);
        point->setW(MeterToCm(2.0f));
        chara->getPos((Vec *)point);
    }
}

void CGameMaster::on_setup(HUPROCESS *om)
{
    bool dayF = GWMgTimeGet() == 0;
    CModel::SetInitAttr4000();
    CRandom::setSeed(OSGetTick());
    new CCameraObj;
    new CStage(dayF);
    new CEffect;
    new CCoinMan(CRandom::irandom(5));
    new CScore;
    CreatePlayers();
    Vec pos;
    Vec dir;
    GXColor color;
    Hu3DGLightParamGet(0, &pos, &dir, &color);
    dir.x = 0.5f;
    dir.y = -1.0f;
    dir.z = 0.0f;
    g_shadow = new CSceneShadow(3, &dir, 5.0f, 100);
    g_shadow->setId(0, 1);
    g_shadow->setId(1, 2);
    if (dayF) {
        g_shadow->setColor(32, 32, 128, 150);
    } else {
        g_shadow->setColor(16, 16, 80, 70);
    }
}

void CGameMaster::SetResult()
{
    KillPlayers();
    delete CEffect::getInstancePtr();
    delete CCoinMan::getInstancePtr();
    CModel *model = CStage::StartResult();
    CCameraObj::StartResult(model);
    CreateResultPlayers();
    Vec pos;
    Vec dir;
    GXColor color;
    Hu3DGLightParamGet(0, &pos, &dir, &color);
    dir.x = 0.0f;
    dir.y = -1.0f;
    dir.z = 0.3f;
    g_shadow->setDir(&dir);
}

void CGameMaster::on_event(const CEvent *event) {}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    CGameObject::UpdateAll();
    if (CGameObject::GetUpdateMode() >= 2) {
        g_frame++;
    }
}

void CGameMaster::thread_exec(int param)
{
    g_frame = 0;
    int se = PlaySe(0x6F8);
    CGameObject::SetObjExecMode(0);
    StartFadeIn();
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(1);
    StartStartGameMes();
    int bgm = HuAudSStreamPlay(0x4F);
    for (int i = 0; i < SecToFrame(2.0); i++) {
        sleepThread(0);
    }
    CStage::ShowGrid();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    bool endF = false;
    CGameObject::SetObjExecMode(2);
    g_finishF = false;
    int time = SecToFrame(GAME_TIME);
    while (!g_finishF) {
        sleepThread(0);
        if (--time < 0) {
            break;
        }
    }
    CGameObject::SetObjExecMode(3);
    HuAudSStreamFadeOut(bgm, 100);
    StartFinishGameMes();
    for (int i = 0; i < SecToFrame(2); i++) {
        sleepThread(0);
    }
    WipeColorSet(255, 255, 255);
    WipeCreate(2, 0, 60);
    for (int i = 0; i < 60; i++) {
        sleepThread(0);
    }
    SetResult();
    WipeCreate(1, 5, 60);
    for (int i = 0; i < 60; i++) {
        sleepThread(0);
    }
    CGameObject::SetObjExecMode(4);
    int coinSolo = CScore::Get(0);
    int coinTeam = CScore::Get(1);
    HuAudJinglePlay(coinSolo + coinTeam == 0 ? 0x45 : 0x43);
    for (int i = 0; i < 4; i++) {
        GWMgCoinSet(s_playerNo[i], i == 0 ? coinSolo : coinTeam);
    }
    for (int i = 0; i < 4; i++) {
        CPlayerChara *chara = s_chara[i];
        if (CScore::Get(i == 0 ? 0 : 1) > 0) {
            chara->shift(0x930026, 10.0f, 0.0f, 0);
        } else {
            chara->shift(0x930007, 10.0f, 0.0f, 0);
        }
    }
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }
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
    KillPlayers();
    CGameObject::Close();
}

COctTreeMan *GetOctTree()
{
    CManagers *managers = CManagers::getInstance();

    return &managers->octTree;
}

CTriColli *CreateTriColli()
{
    return new CTriColli(GetOctTree());
}

/* the height of the course; it is searched in steps from above */
float GetGroundY(float x, float z)
{
    float step = -100.0f;

    if (!s_colli) {
        s_colli = CreateTriColli();
    }
    Vec from;
    Vec to;
    to.x = from.x = x;
    to.z = from.z = z;
    for (int i = 0;; i++) {
        float ofs = step * i;
        from.y = 3500.0f + ofs;
        to.y = from.y + 1.05f * step;
        if (to.y < 240.0f) {
            break;
        }
        if (s_colli->check(&from, &to)) {
            goto hit;
        }
    }
    return -1.0f;
hit:
    return from.y + (to.y - from.y) * s_colli->getTime();
}

/* where the course has come to; not used */
float GetCourseX()
{
    float start = -4859.523f;
    float t = (float)g_frame / SecToFrame(GAME_TIME);
    t = start + t * (51731.28f - start);
    return t;
}

float GetMaxX()
{
    float start = -4859.523f;
    float t = (float)g_frame / SecToFrame(GAME_TIME);
    t = start + t * (51731.28f - start);
    return t;
}

float GetMinX()
{
    return GetMaxX() - 1000.0f;
}

} // namespace m623
