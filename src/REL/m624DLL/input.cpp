/* input.cpp -- the computer player: it follows the points of the course and keeps away from the obstacles. The file name
 * is ours: retail has no Id string here. */
#include "REL/m624DLL/frame.h"
#include "REL/m624DLL/input.h"
#include "REL/m624DLL/angle.h"
#include "REL/m624DLL/map.h"
#include "REL/m624DLL/object.h"
#include "REL/m624DLL/obstacle.h"
#include "REL/m624DLL/player.h"
#include "REL/m624DLL/random.h"
#include "REL/m624DLL/util.h"

namespace m624 {

struct Point {
    Vec pos;      /* 0x00 */
    float radius; /* 0x0C */
    int next[5];  /* 0x10 the next point: the difficulty, plus 0 or 1 */
};

enum { POINT_MAX = 11 };

/* by difficulty: the longest time that it stands after it landed, in seconds */
static const float s_wait[4] = { 2.0f, 0.8f, 0.2f, 0.0f };

static Point s_point[POINT_MAX] = {
    { { -699.26f, 298.29f, -248.6f }, MeterToUnit(3.1), { 1, 1, 2, 2, 3 } },
    { { -763.9f, 222.85f, 212.83f }, MeterToUnit(1.2), { 2, 2, 2, 2, 2 } },
    { { -574.38f, 145.17f, 336.39f }, MeterToUnit(1.2), { 5, 5, 5, 3, 3 } },
    { { -264.08f, 173.17f, 38.19f }, MeterToUnit(0.83), { 4, 4, 4, 4, 4 } },
    { { 36.7f, 220.55f, 5.27f }, MeterToUnit(0.75), { 6, 6, 8, 8, 8 } },
    { { -492.25f, 145.17f, 536.65f }, MeterToUnit(0.6), { 6, 6, 6, 6, 6 } },
    { { 94.77f, 145.79f, 540.38f }, MeterToUnit(1.9), { 7, 7, 7, 7, 8 } },
    { { 399.89f, 135.35f, 457.79f }, MeterToUnit(0.9), { 8, 8, 8, 8, 8 } },
    { { 701.0f, 129.0f, 86.91f }, MeterToUnit(2.5), { 9, 9, 9, 9, 9 } },
    { { 753.25f, 397.95f, -465.7f }, MeterToUnit(1.5), { 10, 10, 10, 10, 10 } },
    { { 800.0f, 525.0f, -900.0f }, MeterToUnit(2.0), { 10, 10, 10, 10, 10 } },
};

CInputPad::~CInputPad() {}

void CInputPad::update() {}

CInputCom::CInputCom(CPlayerRunner *player)
    : CInput(player), m_comDif(player->m_comDif), m_point(0), m_groundF(true), m_pad(1, 0.0f), m_timer(0)
{
}

CInputCom::~CInputCom() {}

void CInputCom::reset()
{
    m_pad.reset(0.0f);
    m_point = 0;
    m_timer = 0;
}

void CInputCom::update()
{
    bool end = false;
    if (m_timer > 0 && --m_timer == 0) {
        end = true;
    }
    if (m_timer <= 0) {
        MGPLAYER *mgPlayer = m_player->m_mgPlayer;
        MGACTOR *actor = mgPlayer->actor;
        Vec pos = m_player->m_pos;
        Vec dir;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        updateCourse(&pos, &dir);
        bool groundF = m_player->isGrounded();
        if (groundF) {
            u32 code = 0;
            MgActorColCodeGet(actor, &code);
            if (code & 0x80) {
                m_pad.pressDownA();
            } else {
                Vec normal;
                if (MgActorColNormalGet(actor, &normal) && normal.y < cos(DEG_TO_RAD(10.0))) {
                    m_pad.pressDownA();
                }
            }
            if (!m_groundF) {
                setTimer(SecToFrame(CRandom::frandom(s_wait[m_comDif])));
            }
        } else {
            m_pad.pressA();
        }
        m_groundF = groundF;
        bool &touchF = m_player->m_touchF;
        const Vec &touchPos = m_player->m_touchPos;
        if (touchF) {
            touchF = false;
            Vec away;
            PSVECSubtract(&pos, &touchPos, &away);
            VecAdd(&VecNormalize(&away), &dir, &dir);
        }
        Vec obstacle;
        if (getObstaclePos(&obstacle, 150.0f)) {
            Vec away;
            PSVECSubtract(&pos, &obstacle, &away);
            VecAdd(&VecNormalize(&away), &dir, &dir);
        }
        float mag = PSVECMag(&dir);
        if (mag > 0.0f) {
            PSVECNormalize(&dir, &dir);
            VecAdd(&VecScale(&dir, 100.0f), &pos, &pos);
            moveTo(&pos, 1.0f);
        }
        m_pad.apply(mgPlayer);
    }
}

void CInputCom::updateCourse(const Vec *pos, Vec *dir)
{
    if (m_point < POINT_MAX) {
        const Point *point = &s_point[m_point];
        PSVECSubtract(&point->pos, pos, dir);
        if (m_player->isGrounded()) {
            float mag = PSVECMag(dir);
            if (mag < point->radius) {
                m_point = point->next[m_comDif + (CRandom::randomMantissa() < 0.5 ? 0 : 1)];
            }
        }
        if (Square(dir->x) + Square(dir->z) < Square(0.5 * point->radius)) {
            dir->x = 0.0f;
            dir->y = 0.0f;
            dir->z = 0.0f;
        } else {
            PSVECNormalize(dir, dir);
        }
    }
}

bool CInputCom::getObstaclePos(Vec *pos, float radius)
{
    std::vector<unsigned int> *handle = CObstacleMan::getInstance()->getHandle();
    std::vector<unsigned int>::iterator it = handle->begin();
    std::vector<unsigned int>::iterator end = handle->end();
    bool ret = false;
    int num = 0;
    Vec *playerPos = &m_player->m_pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    for (; it != end; ++it) {
        CObstacle *obstacle = static_cast<CObstacle *>(CObject::GetHandlePtr(*it));
        Vec obstaclePos;
        obstacle->getPos(&obstaclePos);
        Vec d;
        SetVec(&d, obstaclePos.x - playerPos->x, 0.0f, obstaclePos.z - playerPos->z);
        if (VecMag(&d) <= radius) {
            PSVECAdd(&obstaclePos, pos, pos);
            num++;
            ret = true;
        }
    }
    if (num > 0) {
        PSVECScale(pos, pos, 1.0 / num);
    }
    return ret;
}

bool CInputCom::moveTo(const Vec *pos, float speed)
{
    float level;
    if (speed < 0.0f) {
        level = 0.0f;
    } else if (speed > 1.0f) {
        level = 1.0f;
    } else {
        level = speed;
    }
    float step = 10.0f * level;
    Vec *playerPos = &m_player->m_pos;
    Vec d;
    SetVec(&d, pos->x - playerPos->x, 0.0f, pos->z - playerPos->z);
    float mag = VecMag(&d);
    if (mag < step) {
        return true;
    }
    PSVECScale(&d, &d, step / mag);
    m_pad.steer(&d, 0.1f);
    return false;
}

} // namespace m624
