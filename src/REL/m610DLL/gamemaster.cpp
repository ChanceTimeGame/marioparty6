/* gamemaster.cpp -- the course of the minigame. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/gamemaster.h"
#include "REL/m610DLL/camera_obj.h"
#include "REL/m610DLL/colli_draw.h"
#include "REL/m610DLL/dossun.h"
#include "REL/m610DLL/bar.h"
#include "REL/m610DLL/geom.h"
#include "REL/m610DLL/m610.h"
#include "REL/m610DLL/player.h"
#include "REL/m610DLL/random.h"
#include "REL/m610DLL/util.h"
#include "REL/m610DLL/vector3.h"

namespace m610 {

CPlayer *g_player[4];
int g_view;
bool g_finishF;
int g_winner = -1;

template <class T>
T MinToFrame(T min)
{
    return SecToFrame(60 * min);
}

static inline void SetPoint(CCtrlPoint &point, float x, float y, float z)
{
    point.x = x;
    point.y = y;
    point.z = z;
}

CManagers::CManagers()
{
    SetPoint(m_point[0], -800.0f, 0.0f, -2600.0f);
    SetPoint(m_point[1], 800.0f, 0.0f, -2600.0f);
    SetPoint(m_point[2], -800.0f, 0.0f, -1000.0f);
    SetPoint(m_point[3], 800.0f, 0.0f, -1000.0f);
}

CGameMaster::CGameMaster()
    : CSubThread(0x10000), m_timerWait(MinToFrame(5) - SecToFrame(30)), m_timer(0)
{
    CRandom::setSeed(OSGetTick());
    m_managers.reset(new CManagers);
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    new CCameraObj;
    CWorld::getInstance()->create();
}

void CGameMaster::drawGrid()
{
    Vec a;
    Vec b;
    Vec c;
    Vec d;
    a.y = Meter(0.3f);
    b.y = Meter(0.3f);
    c.y = Meter(0.3f);
    d.y = Meter(0.3f);
    a.z = -5000.0f;
    b.z = 0.0f;
    c.x = -2500.0f;
    d.x = 2500.0f;
    for (int i = -12; i <= 12; i++) {
        float x = Meter(2.5) * i;
        a.x = x;
        b.x = x;
        CColliDraw::Line(&a, &b, 0xFF0000FF);
        float z = Meter(2.5) * -(i + 6);
        c.z = z;
        d.z = z;
        CColliDraw::Line(&c, &d, 0xFF0000FF);
    }
}

void OnHit(int typeA, void *a, int typeB, void *b);

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
    CHitObj::Check(OnHit);
}

static inline void ToFloor(CVector2 &out, const Vec &v)
{
    out.set(v.x, v.z);
}

/* flat for a moment, then it rises */
static inline void Crush(CCart *cart)
{
    if (!cart->isSpin()) {
        cart->playFallSe();
    }
    cart->m_spinLerp.set(cart->m_spin, 0);
    cart->m_spinLerp.set(0.0f, 4);
    cart->m_spinF = true;
}

/* a cart and the square under a Whomp */
bool HitCheckDossun(CCart *cart, CDossun *dossun)
{
    const Vec &pos = dossun->getPos();
    float size = 200.0f;
    CQuad square;
    square.m_point[0].set(pos.x - size, pos.z - size);
    square.m_point[1].set(pos.x + size, pos.z - size);
    square.m_point[2].set(pos.x + size, pos.z + size);
    square.m_point[3].set(pos.x - size, pos.z + size);
    CVector3 side = cart->m_point[0].m_pos - cart->m_point[1].m_pos;
    side /= side.length();
    CQuad quad;
    ToFloor(quad.m_point[0], cart->m_point[0].m_pos);
    ToFloor(quad.m_point[1], cart->m_point[1].m_pos);
    ToFloor(quad.m_point[2], cart->m_point[3].m_pos);
    ToFloor(quad.m_point[3], cart->m_point[2].m_pos);
    return HitCheckQuad(square, quad);
}

void OnHit(int typeA, void *a, int typeB, void *b)
{
    switch (typeA) {
        case HIT_PLAYER:
            if (typeB == HIT_PLAYER) {
                ((CCart *)a)->hit((CCart *)b);
            } else if (typeB == HIT_DOSSUN) {
                CCart *cart = (CCart *)a;
                CDossun *dossun = (CDossun *)b;
                if (HitCheckDossun(cart, dossun)) {
                    if (dossun->isFalling()) {
                        Crush(cart);
                    } else if (cart->isSpin()) {
                        Crush(cart);
                    } else {
                        cart->push(dossun->getHit());
                        cart->playSe(0x66E);
                    }
                }
            } else if (typeB == HIT_BAR) {
                CCart *cart = (CCart *)a;
                CBarHit *bar = (CBarHit *)b;
                cart->hitCapsule(&bar->m_start, &bar->m_end, 25.0f);
            }
            break;
        case HIT_DOSSUN:
            break;
    }
}

/* whether a player is at the goal */
bool CheckGoal()
{
    for (int i = 0; i < 4; i++) {
        if (g_player[i]->isGoal()) {
            g_player[i]->stop();
            CMinigameCore::AddWinner(i);
            g_winner = i;
            return true;
        }
    }
    return false;
}

void CGameMaster::thread_exec(int param)
{
    g_finishF = false;
    SendEvent(2, 0, 0.0f);
    StartFadeIn();
    int frame = 0;
    while (frame < SecToFrame(3)) {
        frame++;
        sleepThread(0);
    }
    SendEvent(2, 1, 0.0f);
    StartStartGameMes();
    int bgm = HuAudSStreamPlay(0x4D);
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    bool timeUpF = false;
    SendEvent(2, 2, 0.0f);
    for (;;) {
        if (CheckGoal()) {
            break;
        }
        if (m_timerWait.isEnd() && m_timer.checkDone()) {
            timeUpF = true;
            break;
        }
        if (m_timerWait.update()) {
            m_timer.setParam(SecToFrame(30), SecToFrame(0), 0);
            m_timer.setModeOn(1);
        }
        sleepThread(0);
    }
    if (m_timerWait.isEnd()) {
        m_timer.stopTimer();
    }
    SendEvent(2, 3, 0.0f);
    StartFinishGameMes();
    HuAudSStreamFadeOut(bgm, 100);
    HuAudFXAllStop();
    g_finishF = true;
    CPlayerInfo::SetRumble(false);
    for (int i = 0; i < SecToFrame(2); i++) {
        sleepThread(0);
    }
    if (!timeUpF) {
        WipeColorSet(255, 255, 255);
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        for (int i = 0; i < 60; i++) {
            sleepThread(0);
        }
        for (int i = 0; i < 4; i++) {
            delete g_player[i];
        }
        CWorld *world = CWorld::getInstance();
        world->createWinner(g_winner);
        g_view = 1;
        WipeCreate(WIPE_MODE_IN, 5, 60);
    }
    SendEvent(2, 4, 0.0f);
    HuAudJinglePlay(timeUpF ? 0x45 : 0x43);
    StartWinnerGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

void CGameMaster::on_close() {}

} // namespace m610
