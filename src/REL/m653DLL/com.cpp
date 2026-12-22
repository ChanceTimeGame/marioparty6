/* com.cpp -- the computer players */
#include "REL/m653DLL/field.h"
#include "REL/m653DLL/m653.h"
#include "REL/m653DLL/player.h"
#include "REL/m653DLL/random.h"
#include "REL/m653DLL/sec.h"

namespace m653 {

static inline float SqrtF(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

/* on the floor; returns the length */
float NormalizeXZ(const Vec *in, Vec *out)
{
    float x = in->x;
    float z = in->z;
    float len = SqrtF(x * x + z * z);

    if (len > 0.0f) {
        float scale = 1.0f / len;
        x *= scale;
        z *= scale;
    }
    out->x = x;
    out->y = 0.0f;
    out->z = z;
    return len;
}

float DotXZ(const Vec *a, const Vec *b)
{
    return a->x * b->x + a->z * b->z;
}

CCom::CCom(int level, int team, CPlayer *player)
    : m_level(level), m_skill((level + 1) / 4.0f), m_player(player), m_state(STATE_THINK), m_team(team)
{
}

void CPlayer::updateCom()
{
    if (m_com.get() == NULL) {
        m_com.reset(new CCom(m_info->getComDif(), m_info->getGrpNo(), this));
    }
    m_com->update();
}

void CCom::updateInfo()
{
    m_player->getPos(&m_pos);
    m_player->getFront(&m_front);
    m_player->getSide(&m_side);
    g_player[m_team ^ 1]->getPos(&m_enemyPos);
    m_pos.y = 0.0f;
    m_enemyPos.y = 0.0f;
    NormalizeXZ(&m_front, &m_front);
    NormalizeXZ(&m_side, &m_side);
    m_wallDist = FieldGetWall(m_pos.x, m_pos.z, &m_wallNormal);
}

void CCom::update()
{
    updateInfo();
    if (m_wallDist < 200.0f) {
        setState(STATE_WALL);
    }
    switch (m_state) {
        case STATE_THINK:
            think();
            break;
        case STATE_WALL:
            leaveWall();
            break;
        case STATE_CHASE:
            chase();
            break;
        case STATE_ATTACK:
            attack();
            break;
        case STATE_TURN:
            turn();
            break;
    }
}

void CCom::setState(int state)
{
    m_state = state;
    if (state == STATE_WALL) {
        m_unk58 = false;
        m_wallTime.set((1.0f - m_skill) * SecToFrame(CRandom::frandom(0.2f, 0.8f)));
    }
}

/* back to the choice when the state's time is over */
inline void CCom::checkTime()
{
    if (m_stateTime.update()) {
        setState(STATE_THINK);
    }
}

/* straight on for some time */
inline void CCom::startGo()
{
    if (m_goTime.get() == 0) {
        m_goTime.set(SecToFrame(CRandom::frandom(0.5f, 1.0f)));
    }
    m_player->move(1.0f, 1.0f);
}

void CCom::think()
{
    if (CRandom::frandom(0.0f, 1.0f) < 0.5) {
        m_stateTime.set(SecToFrame(CRandom::frandom(0.5f, 1.5f)));
        setState(STATE_CHASE);
    } else if (CRandom::frandom(0.0f, 1.0f) < 0.5) {
        m_stateTime.set(SecToFrame(CRandom::frandom(1.0f, 2.0f)));
        setState(STATE_TURN);
    } else {
        m_stateTime.set(m_skill * SecToFrame(CRandom::frandom(3.0f, 4.0f)));
        setState(STATE_ATTACK);
    }
}

/* turns to the middle of the field, and drives when it looks at the wall or away from it */
void CCom::leaveWall()
{
    if (m_wallDist > 300.0f) {
        setState(STATE_THINK);
        return;
    }
    FieldGetCorner(m_pos.x, m_pos.z, &m_wallNormal, 300.0f);
    Vec center;
    Vec dir;
    center.x = 0.0f;
    center.z = 243.14915f;
    center.y = 0.0f;
    PSVECSubtract(&center, &m_pos, &dir);
    NormalizeXZ(&dir, &dir);
    turnTo(&center);
    float dot = DotXZ(&m_front, &m_wallNormal);
    float speed = 1.0f - m_skill;
    speed = 1.0f - speed * speed;
    if (dot > 0.6f) {
        m_player->move(speed, speed);
    }
    if (dot < -0.6f) {
        m_player->move(-speed, -speed);
    }
}

void CCom::chase()
{
    checkTime();
    Vec dir;
    PSVECSubtract(&m_enemyPos, &m_pos, &dir);
    float dot = DotXZ(&m_front, &dir);
    if (dot > 0.6f) {
        m_player->move(1.0f, 1.0f);
    } else {
        turnTo(&m_enemyPos);
    }
}

static inline float VecLen(const Vec *v)
{
    return PSVECMag(v);
}

static inline float VecDot(const Vec *a, const Vec *b)
{
    return PSVECDotProduct(a, b);
}

void CCom::attack()
{
    checkTime();
    Vec front;
    Vec target;
    Vec pos;
    Vec dir;
    m_player->getPos(&pos);
    m_player->getFront(&front);
    PSVECSubtract(&m_enemyPos, &pos, &dir);
    dir.y = 0.0f;
    float len = VecLen(&dir);
    if (len <= 20.0f) {
        return;
    }
    PSVECScale(&dir, &dir, 1.0f / len);
    float dot = VecDot(&front, &dir);
    if (dot > 0.5f + 0.48f * m_skill || m_goTime.get() != 0) {
        startGo();
    } else {
        turnTo(&target); /* retail never sets it */
    }
    m_goTime.update();
}

void CCom::turn()
{
    checkTime();
    turnTo(&m_enemyPos);
}

void CCom::turnTo(const Vec *pos)
{
    float own = DotXZ(&m_side, &m_pos);
    float goal = DotXZ(&m_side, pos);

    if (goal > own) {
        m_player->move(1.0f, -1.0f);
    } else {
        m_player->move(-1.0f, 1.0f);
    }
}

} // namespace m653
