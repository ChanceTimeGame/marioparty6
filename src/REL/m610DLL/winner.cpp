/* winner.cpp -- the winner on its cart, shown after the end of the game. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/winner.h"

namespace m610 {

static inline void TransApply(Mtx src, Mtx dst, float x, float y, float z)
{
    PSMTXTransApply(src, dst, x, y, z);
}

static inline void TransApply(Mtx src, Mtx dst, const Vec &v)
{
    TransApply(src, dst, v.x, v.y, v.z);
}

static inline float MeterToCm(float m)
{
    return 100.0f * m;
}

CWinner::CWinner(CModel *body, CModel *wheel, CPlayerChara *chara)
    : CGameObj(0), m_point(0), m_body(body), m_chara(chara)
{
    m_wheel[0].reset(wheel);
    m_wheel[1].reset(new CModel(*wheel));
    m_wheel[2].reset(new CModel(*wheel));
    m_wheel[3].reset(new CModel(*wheel));
    m_wheel[4].reset(new CModel(*wheel));
    m_wheel[5].reset(new CModel(*wheel));
    for (int i = 0; i < NUMBEROF_WHEEL; i++) {
        m_wheel[i]->setShadow();
        m_wheel[i]->setLayer(5);
    }
    PSMTXIdentity(m_mtx);
    m_chara->add(0x930006);
    m_chara->shift(0x930006, 10.0f, 0.0f, 0);
}

void CWinner::setPos(const Vec &pos)
{
    Vec cartPos = pos;
    Vec charaPos = pos;
    cartPos.x -= 80.0f;
    cartPos.z -= 120.00001f;
    charaPos.z += 120.00001f;
    Mtx rot;
    PSMTXRotRad(rot, 'Y', MTXDegToRad(-60.0f));
    TransApply(rot, m_mtx, cartPos);
    m_chara->setPos(&charaPos);
    m_point.setPos(pos);
    m_point.setW(MeterToCm(4.0f));
}

/* where the wheels are on the cart */
static const Vec s_wheelPos[6] = {
    { 84.0f, 40.0f, 98.0f },
    { 84.0f, 40.0f, 6.0f },
    { 84.0f, 40.0f, -82.0f },
    { -84.0f, 40.0f, 98.0f },
    { -84.0f, 40.0f, 6.0f },
    { -84.0f, 40.0f, -82.0f },
};

void CWinner::on_update()
{
    for (int i = 0; i < NUMBEROF_WHEEL; i++) {
        Mtx m;
        PSMTXRotRad(m, 'Y', MTXDegToRad(i >= 3 ? 180 : 0));
        TransApply(m, m, s_wheelPos[i]);
        PSMTXConcat(m_mtx, m, m);
        m_wheel[i]->setMatrix(m);
    }
    m_body->setMatrix(m_mtx);
}

CWinner::~CWinner() {}

} // namespace m610
