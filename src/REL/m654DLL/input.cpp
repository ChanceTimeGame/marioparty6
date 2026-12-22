/* input.cpp -- the computer player. The file name is ours: retail has no Id string here. */
/* one of two files here that use math.h itself (its sqrtf constants open .rodata); see game.h */
#define M654DLL_MATH_H
#include <math.h>
#include "REL/m654DLL/input.h"
#include "REL/m654DLL/param.h"
#include "REL/m654DLL/sec.h"
#include "REL/m654DLL/player.h"
#include "REL/m654DLL/random.h"
#include "REL/m654DLL/switch_panel.h"
#include <vector>

namespace m654 {

CInputPad::~CInputPad() {}

CInputCom::CInputCom(CPlayer *player)
    : CInput(player), m_proc(&CInputCom::procNone), m_dif(player->getComDif()), m_pad(1, 0.0f)
{
    m_pad.reset(0.0f);
}

void CInputCom::procNone() {}

CInputCom::~CInputCom() {}

void CInputCom::start()
{
    m_pad.reset(0.0f);
    nextTarget();
}

void CInputCom::update()
{
    if (m_player->m_despawnF) {
        nextTarget();
    } else {
        (this->*m_proc)();
    }
    m_pad.apply(m_player->m_mp);
}

static inline float Mag(const Vec &v)
{
    return VECMag(&v);
}

/* (1 - t) a + t b */
template <class T>
inline T Lerp(const T &a, const T &b, double t)
{
    return (1.0 - t) * a + t * b;
}

/* one of the closed panels at random. The panels that score are the first ones: the better the player, the fewer of the
 * others are drawn from. */
void CInputCom::nextTarget()
{
    std::vector<Vec> pos;
    int pointNum = CSwitchPanel::GetClosedPos(pos);
    int num = pos.size();
    double rate[4] = { 0.9, 0.7, 0.3, 0.1 };
    int max = Lerp(pointNum, num, rate[m_dif]);
    if (max <= 0) {
        return;
    }
    const int no = CRandom::irandom() % max;
    m_target = pos[no];
    setProc(&CInputCom::procRun);
}

void CInputCom::procRun()
{
    if (m_player->m_pushF) {
        nextTarget();
    }
    const Vec *pos = &m_player->m_mp->actor->pos;
    Vec dir;
    VECSubtract(&m_target, pos, &dir);
    dir.y = 0.0f;
    float mag = Mag(dir);
    if (mag > 100.0f) {
        VECScale(&dir, &dir, 10.0f / mag);
        m_pad.steer(&dir, 0.1f);
    } else {
        m_pad.pressDownA();
        setProc(&CInputCom::procJump);
    }
}

void CInputCom::procJump()
{
    m_pad.pressA();
    setProc(&CInputCom::procAir);
}

/* holds the button while the player rises */
void CInputCom::procAir()
{
    const Vec *pos = &m_player->m_mp->actor->pos;
    const Vec *vel = &m_player->m_vel;
    if (!m_player->isGround() && vel->y >= 0.0f) {
        m_pad.pressA();
    } else {
        m_pad.pressDownA();
        nextTarget();
    }
}

} // namespace m654
