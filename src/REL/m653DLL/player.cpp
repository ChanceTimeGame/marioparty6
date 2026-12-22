/* player.cpp -- the players: their carts and what is drawn of them */
#include "REL/m653DLL/game_object_man.h"
#include "REL/m653DLL/player.h"
#include "REL/m653DLL/m653.h"
#include "REL/m653DLL/sound3d.h"
#include "REL/m653DLL/util.h"
#include <functional>

namespace m653 {

static int s_unused; /* nothing uses it; retail has its four bytes */

/* the scream of a character that falls */
void PlayFallSe(int charNo)
{
    static const int s_se[14] = {
        0x240, 0x228, 0x2B8, 0x318, 0x2E8, 0x1E0, 0x300, 0x1F8, 0x2D0, 0x288, 0x210, 0x2A0, 0x270, 0x258,
    };

    PlaySe(s_se[charNo]);
}

/* an event handler that calls a function object */
template <class Func>
class CFuncHandler : public CEventHandler {
public:
    CFuncHandler(const Func &func) : m_func(func) {}
    virtual void exec(const CEvent *event) { m_func(event); }

private:
    Func m_func;
};

template <class Func>
void AddHandler(CEventHM &hm, const Func &func, int type)
{
    hm.add(new CFuncHandler<Func>(func), type);
}

CPlayer::CPlayer(CModel *body, CModel *wheel, CCartWork *work, CPlayerInfo *info, CSmoke *smoke)
    : CGameObj(0), m_body(body), m_work(work), m_info(info), m_cart(new CCart(work, info)), m_event(2), m_smoke(smoke)
{
    m_wheel[0].reset(wheel);
    m_wheel[1].reset(new CModel(*wheel));
    m_wheel[2].reset(new CModel(*wheel));
    m_wheel[3].reset(new CModel(*wheel));
    m_wheel[4].reset(new CModel(*wheel));
    m_wheel[5].reset(new CModel(*wheel));
    for (int i = 0; i < WHEEL_NUM; i++) {
        m_wheel[i]->setShadow();
        m_wheel[i]->setLayer(2);
    }
    AddHandler(m_event, std::bind1st(std::mem_fun(&CPlayer::onStart), this), 2);
    AddHandler(m_event, std::bind1st(std::mem_fun(&CPlayer::onFinish), this), 3);
    m_playF = false;
    m_driver.reset(new CModel(0x700012 + m_info->getCharNo()));
    m_body->setLayer(2);
    m_driver->setLayer(2);
    m_leftAngle = 0.0f;
    m_rightAngle = 0.0f;
    move(0.0f, 0.0f);
    m_fallSeF = false;
}

static void PreUpdate();
static void PostUpdate();

void PlayerInit()
{
    CGameObjMan::SetPreFunc(0, PreUpdate);
    CGameObjMan::SetPostFunc(0, PostUpdate);
}

static void PreUpdate() {}

static void PostUpdate() {}

void CPlayer::getPos(Vec *pos) const
{
    pos->x = m_mtx[0][3];
    pos->y = m_mtx[1][3];
    pos->z = m_mtx[2][3];
}

void CPlayer::getFront(Vec *front) const
{
    front->x = m_mtx[0][2];
    front->y = m_mtx[1][2];
    front->z = m_mtx[2][2];
}

void CPlayer::getSide(Vec *side) const
{
    side->x = -m_mtx[0][0];
    side->y = -m_mtx[1][0];
    side->z = -m_mtx[2][0];
}

void CPlayer::stop()
{
    m_cart->stop();
}

bool CPlayer::isDead() const
{
    return m_cart->m_fallF;
}

void CPlayer::setPos(const Vec &pos)
{
    m_cart->setPos(pos);
}

void CPlayer::on_update()
{
    if (!m_fallSeF && isDead()) {
        m_fallSeF = true;
        PlayFallSe(m_info->getCharNo());
    }
    if (g_playF) {
        updateInput();
    }
    {
        CCart *cart = m_cart.get();
        cart->addLeftSpeed(6.0f * m_leftSpeed);
        cart->addRightSpeed(6.0f * m_rightSpeed);
        cart->update();
    }
    updateMtx();
    updateModel();
    Vec pos;
    VecSet(&pos, Meter(0.45), Meter(1.7), Meter(-1.3));
    PSMTXMultVec(m_mtx, &pos, &pos);
    m_smoke->setPos(pos);
    float level = 0.1f + 0.9f * (Abs(m_leftSpeed) + Abs(m_rightSpeed)) / 2.0f;
    m_smoke->setLevel(level);
    CCart *cart = m_cart.get();
    if (g_playF) {
        if (level <= 0.11f) {
            cart->stopEngine();
        } else {
            cart->setEngine(level);
        }
    } else {
        cart->setEngine(0.2f);
    }
    Vec vel;
    getFront(&vel);
    PSVECScale(&vel, &vel, -1.0f);
    vel.y += 0.6f;
    PSVECNormalize(&vel, &vel);
    m_smoke->setVel(vel);
}

void CPlayer::setIntroMtx(Mtx mtx)
{
    m_cart->setMtx(mtx);
    m_leftAngle += 5.0f;
    m_rightAngle += 5.0f;
}

void CPlayer::updateMtx()
{
    m_cart->getMtx(m_mtx);
    m_body->setMatrix(m_mtx);
    Vec pos;
    getPos(&pos);
}

void CPlayer::updateModel()
{
    static const Vec s_wheelPos[WHEEL_NUM] = {
        { 84.0f, 40.0f, 98.0f },   { 84.0f, 40.0f, 6.0f },  { 84.0f, 40.0f, -82.0f },
        { -84.0f, 40.0f, 98.0f }, { -84.0f, 40.0f, 6.0f }, { -84.0f, 40.0f, -82.0f },
    };
    Mtx rotY;
    Mtx rotX;
    Mtx mtx;

    for (int i = 0; i < WHEEL_NUM; i++) {
        MtxRotDeg(rotY, 'Y', i >= 3 ? 180 : 0);
        MtxRotDeg(rotX, 'X', i >= 3 ? -m_rightAngle : m_leftAngle);
        PSMTXConcat(rotY, rotX, mtx);
        MtxTransApply(mtx, s_wheelPos[i]);
        PSMTXConcat(m_mtx, mtx, mtx);
        m_wheel[i]->setMatrix(mtx);
        ((Vec *)&m_point[i])->x = 0.0f;
        ((Vec *)&m_point[i])->y = 0.0f;
        ((Vec *)&m_point[i])->z = 0.0f;
        PSMTXMultVec(mtx, (Vec *)&m_point[i], (Vec *)&m_point[i]);
        m_point[i].setW(Meter(1.5f));
    }
    MtxRotDeg(mtx, 'Y', 0.0f);
    MtxTransApply(mtx, 0.0f, Meter(0.61f), Meter(0.0f));
    PSMTXConcat(m_mtx, mtx, mtx);
    if (m_driver.get() != NULL) {
        m_driver->setMatrix(mtx);
    }
}

void CPlayer::onStart(const CEvent *event)
{
    m_playF = true;
}

void CPlayer::onFinish(const CEvent *event)
{
    m_playF = false;
    m_cart->onFinish();
}

void CPlayer::move(float left, float right)
{
    m_leftSpeed = left;
    m_rightSpeed = right;
    m_leftAngle += 5.0f * left;
    m_rightAngle += 5.0f * right;
    m_leftAngle = fmod(m_leftAngle, 360.0);
    m_rightAngle = fmod(m_rightAngle, 360.0);
}

/* a stick for each side */
void CPlayer::updateInput()
{
    move(0.0f, 0.0f);
    if (m_info->isCom()) {
        updateCom();
    } else {
        move(m_info->getStkY(), m_info->getSubStkY());
    }
}

CPlayer::~CPlayer() {}

} // namespace m653
