/* This file uses math.h itself: sqrtf's two static constants open its .rodata (see game.h). They stay apart from
 * sound3d.cpp's in retail, so sqrtf has C++ linkage here, while cos has C linkage. */
#define M648DLL_MATH_H
extern "C" double cos(double x);
#include <math.h>
#include "REL/m652DLL/com.h"
#include "REL/m652DLL/man_map.h"
#include "REL/m652DLL/player.h"
#include "REL/m652DLL/random.h"

namespace m652 {

/* by computer level */
static const struct {
    float rangeMin;  /* 0x00 metres */
    float rangeMax;  /* 0x04 */
    float slope;     /* 0x08 degrees; it jumps up a steeper one */
    float jumpWait;  /* 0x0C seconds */
    float startWait; /* 0x10 seconds */
    int startNum;    /* 0x14 */
} s_level[4] = {
    { 1.2f, 2.2f, 40.0f, 1.0f, 1.5f, 5 },
    { 1.2f, 2.0f, 38.0f, 0.8f, 0.8f, 3 },
    { 1.0f, 1.6f, 35.0f, 0.6f, 0.4f, 2 },
    { 1.0f, 1.4f, 30.0f, 0.3f, 0.1f, 0 },
};

static CComFall s_fall[2] = {
    { 0, 6, 9, MeterToCm(-18.0) },
    { 1, 7, 11, MeterToCm(-43.0) },
};

CComNone::~CComNone() {}

CComPlayer::CComPlayer(CPlayer *player)
    : CCom(player), m_level(player->getComDif()), m_startNum(-1), m_area(0), m_step(0), m_range(1.4f), m_jumpWait(0),
      m_wait(0), m_groundF(true), m_fall(2), m_pad((u16)m_player->m_camBit, M_PI)
{
}

CComPlayer::~CComPlayer() {}

void CComPlayer::on_start()
{
    m_pad.reset(M_PI);
    m_area = m_player->m_laneF ? 1 : 0;
    m_step = 0;
    m_jumpWait.set(0);
    setWait();
    m_fall.clear();
    if (m_level >= 3) {
        for (int i = 0; i < 2; i++) {
            const CComFall &fall = s_fall[i];
            if (m_area <= fall.area && CRandom::randomMantissa() < 0.6) {
                m_fall.push_back(fall);
            }
        }
    } else {
        const int &startNum = s_level[m_level].startNum;
        if (++m_startNum >= startNum) {
            m_level++;
        }
    }
}

void CComPlayer::setWait()
{
    m_wait.set(CRandom::frandom(SecToFrame(s_level[m_level].startWait)));
}

/* dir is normalized too */
static inline float NormalDot(Vec &dir, const Vec &normal)
{
    PSVECNormalize(&dir, &dir);
    return Dot(dir, normal);
}

void CComPlayer::on_update()
{
    m_wait.update();
    if (m_wait.m_frame > 0) {
        return;
    }
    MGPLAYER *player = m_player->m_player;
    MGACTOR *actor = player->actor;
    Vec pos = m_player->m_pos;
    bool fallF = !m_fall.empty();
    if (fallF) {
        const CComFall &fall = *m_fall.begin();
        if (m_area != fall.area || m_step != fall.step) {
            fallF = false;
        }
    }
    Vec move;
    if (!fallF) {
        getMove(&pos, &move);
    } else {
        SetVec(&move, 0.0f, 0.0f, MeterToCm(-6.0));
    }
    bool ground = m_player->isGround();
    if (ground) {
        if (m_jumpWait.update()) {
            m_pad.pressDownA();
        }
        if (m_jumpWait.m_frame <= 0) {
            Vec normal;
            if (MgActorColNormalGet(actor, &normal)) {
                const float &slope = s_level[m_level].slope;
                const float &jumpWait = s_level[m_level].jumpWait;
                Vec dir = { 0.0f, 0.0f, 0.0f };
                dir.x = move.x;
                dir.z = move.z;
                float rad = M_PI * slope / 180.0;
                bool slopeF = normal.y < cos(rad) && NormalDot(dir, normal) < 0.0f;
                bool startF = m_area != 0 && m_step == 0;
                if (slopeF) {
                    m_jumpWait.set(CRandom::frandom(SecToFrame(jumpWait)));
                }
                if (startF) {
                    m_jumpWait.set(1);
                }
                if (fallF) {
                    m_jumpWait.set(SecToFrame(0.2));
                }
                if (m_level >= 2 && m_player->isWall()) {
                    m_jumpWait.set(0);
                    m_pad.pressDownA();
                }
            }
        }
        if (fallF) {
            CComFall *fall = m_fall.begin();
            if (pos.z < fall->z) {
                m_step = fall->next;
                m_fall.erase(fall);
            }
        }
        if (!m_groundF) {
            m_wait.set(CRandom::frandom(SecToFrame(s_level[m_level].startWait)));
        }
    } else {
        m_pad.pressA();
    }
    m_groundF = ground;
    if (Length(move) > 0.0f) {
        PSVECAdd(&move, &pos, &pos);
        moveTo(&pos, 1.0f);
    }
    m_pad.apply(player);
}

void CComPlayer::getMove(const Vec *pos, Vec *move)
{
    static Vec s_goal[2] = {
        { MeterToCm(0.0), MeterToCm(3.62), MeterToCm(-27.0) },
        { MeterToCm(0.0), MeterToCm(2.8), MeterToCm(-51.0) },
    };
    const float &rangeMin = s_level[m_level].rangeMin;
    const float &rangeMax = s_level[m_level].rangeMax;
    if (CRandom::frandom(SecToFrame(0.4)) < 1.0) {
        m_range = CRandom::frandom(rangeMin, rangeMax);
    }
    Vec goal;
    bool found = CMap::getInstance()->getPoint(m_area, m_step, &goal);
    float range = MeterToCm(found ? m_range : 3.5);
    if (!found) {
        goal = s_goal[Clamp(m_area, 0, 1)];
    }
    PSVECSubtract(&goal, pos, move);
    Vec dir = { 0.0f, 0.0f, 0.0f };
    dir.x = move->x;
    dir.z = move->z;
    if (Length(dir) < range) {
        if (found) {
            m_step++;
        } else {
            m_area++;
            m_step = 0;
        }
    }
}

static int s_unused; /* never read; it keeps the .bss layout */

bool CComPlayer::moveTo(const Vec *pos, float speed)
{
    float step = 10.0f * Clamp(speed, 0.0f, 1.0f);
    const Vec &now = m_player->m_pos;
    Vec dir;
    SetVec(&dir, pos->x - now.x, 0.0f, pos->z - now.z);
    float dist = Length(dir);
    if (dist < step) {
        return true;
    }
    PSVECScale(&dir, &dir, step / dist);
    m_pad.steer(&dir, 0.1f);
    return false;
}

} // namespace m652
