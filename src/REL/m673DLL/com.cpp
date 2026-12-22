/* com.cpp -- what steers a player: a pad or the computer. The order of the includes is the order of .bss, reversed. */
#include "REL/m673DLL/com.h"
#include "REL/m673DLL/event.h"
#include "REL/m673DLL/com_info.h"
#include "REL/m673DLL/boss.h"
#include "REL/m673DLL/player.h"
#include "REL/m673DLL/random.h"
#include "REL/m673DLL/util.h"

namespace m673 {

/* half the size of the field */
#define FIELD_X (100.0f * 5.3f)
#define FIELD_Z (100.0f * 4.3f)

float GetRange(int level);
float GetMarginX(int level);
float GetMarginZ(int level);
float GetStopTime(int level);
float GetSegmentDist(const Vec *pos, const Vec *start, const Vec *end, Vec *near);
void Sort(float *data, int num);

void CInput::update()
{
    m_data.x = 0.0f;
    m_data.y = 0.0f;
    m_data.mag = 0.0f;
    on_update(&m_data);
}

CPadInput::CPadInput(CPlayer *player) : CInput(player)
{
    m_padNo = GwPlayerConf[player->getPlayerNo()].padNo;
}

void CPadInput::on_update(CInputData *data)
{
    int padNo = m_padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    double mag = sqrt(x * x + y * y);

    data->x = x;
    data->y = y;
    data->mag = mag;
    data->btnDown = HuPadBtnDown[padNo];
    data->btn = HuPadBtn[padNo];
}

CComInput::CComInput(CPlayer *player, int level)
    : CInput(player), m_level(level), m_range(GetRange(level)), m_marginX(GetMarginX(level)),
      m_marginZ(GetMarginZ(level)), m_stopTime(GetStopTime(level)), m_speed(0.0f), m_wallF(0), m_newGoalF(true)
{
    SetVec(&m_move, 0, 0, 0);
    SetVec(&m_goal, 0, 0, 0);
    setProc(&CComInput::procMove);
}

CComInput::~CComInput() {}

void CComInput::on_update(CInputData *data)
{
    CComInfo *info = CComInfo::getInstance();
    Vec pos;

    m_player->getPos(&pos);
    m_pad.apply(m_player->getPlayer());
    if (m_proc) {
        (this->*m_proc)(data);
    }
}

void CComInput::procMove(CInputData *data)
{
    Vec dir;

    SetVec(&dir, 0, 0, 0);
    SetVec(&dir, think());
    dir.y = 0.0f;
    if (!IsZero(dir)) {
        PSVECNormalize(&dir, &m_move);
        m_speed = 560.0f / 60.0f;
    } else if (!IsZero(m_move)) {
        PSVECNormalize(&m_move, &m_move);
        m_speed += -m_speed / (60.0f * m_stopTime);
        if (Length(m_move) < 140.0f / 60.0f) {
            SetVec(&m_move, 0, 0, 0);
            m_wallF = 0;
        }
    }
    Scale(m_move, m_speed);
    m_pad.steer(&m_move, 0.15f);
}

/* a player as the boss sees it */
struct CThreat {
    Vec bossPos; /* 0x00 */
    Vec dir;     /* 0x0C the way that the boss faces */
    Vec bossDir; /* 0x18 from the boss to the player */
    Vec bossEnd; /* 0x24 where the boss will be in 2 seconds */
    Vec near;    /* 0x30 the nearest place on the boss's way */
    float speed; /* 0x3C */
    float dist;  /* 0x40 from it to the player, less than 0 when the player is not beside the way */
    int state;   /* 0x44 the boss's state */
};

Vec CComInput::think()
{
    CComInfo *info = CComInfo::getInstance();
    Vec unused = { 0.0f, 0.0f, 0.0f };
    float range = 100.0 + 0.3 * m_level;
    Vec pos;
    Vec move;
    CThreat threat;

    SetVec(&move, 0, 0, 0);
    m_player->getPos(&pos);
    pos.y = 0.0f;
    int playerNo = m_player->getPlayerNo();
    SetVec(&threat.dir, 0, 0, 0);
    SetVec(&threat.bossDir, 0, 0, 0);
    SetVec(&threat.bossEnd, 0, 0, 0);
    SetVec(&threat.near, 0, 0, 0);
    SetVec(&threat.bossPos, info->getBossPos());
    threat.bossPos.y = 0.0f;
    PSVECSubtract(&pos, &threat.bossPos, &threat.bossDir);
    float rot = info->getBossRot();
    threat.dir.x = sin(M_PI * rot / 180.0);
    threat.dir.z = cos(M_PI * rot / 180.0);
    PSVECNormalize(&threat.dir, &threat.dir);
    threat.state = info->getBossState();
    threat.speed = 400.0f / 60.0f;
    Vec step;
    PSVECScale(&threat.dir, &step, 400.0f / 60.0f);
    SetVec(&threat.bossEnd, threat.bossPos);
    Add(&threat.bossEnd, Scale(step, SecToFrame(2)));
    threat.dist = GetSegmentDist(&pos, &threat.bossPos, &threat.bossEnd, &threat.near);
    if (threat.state == 4) {
        if ((m_level == 2 || m_level == 3) && Length(threat.bossDir) > 700.0f && fabs(pos.x) < FIELD_X - m_marginX
            && fabs(pos.z) < FIELD_Z - m_marginZ) {
            return move;
        }
        Vec way;
        PSVECSubtract(&threat.near, &threat.bossPos, &way);
        if (threat.dist > 0.0f && threat.dist < Length(way)) {
            PSVECSubtract(&pos, &threat.near, &move);
            if (!IsZero(move)) {
                PSVECNormalize(&move, &move);
            }
        } else if (Length(threat.bossDir) < m_range && !IsZero(threat.bossDir)) {
            PSVECSubtract(&pos, &threat.bossPos, &move);
            if (!IsZero(move)) {
                PSVECNormalize(&threat.bossDir, &move);
            }
        }
    } else {
        if (Length(threat.bossDir) < m_range && !IsZero(threat.bossDir)) {
            m_newGoalF = true;
            PSVECNormalize(&threat.bossDir, &move);
        } else if (threat.dist < range && threat.dist > 0.0) {
            if (threat.state == 2) {
                return move;
            }
            PSVECSubtract(&pos, &threat.near, &move);
            if (!IsZero(move)) {
                PSVECNormalize(&move, &move);
            }
        }
    }

    bool wallF = false;
    if (pos.x > FIELD_X - m_marginX || pos.x < -(FIELD_X - m_marginX)
        || ((pos.z > FIELD_Z - m_marginZ || pos.z < -(FIELD_Z - m_marginZ)) && !IsZero(move))) {
        static const int s_rate[4] = { 2, 4, 8, 10 };

        wallF = true;
        if (m_wallF == 0) {
            m_wallF = 0;
            if (CRandom::irandom() % 10 < s_rate[m_level]) {
                m_wallF = 1;
            }
        }
    }
    if (wallF) {
        if (Length(threat.bossDir) < 500.0f) {
            /* it slides along the nearest wall, away from the boss */
            float dist[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
            dist[0] = fabs(FIELD_X + pos.x);
            dist[1] = fabs(pos.x - FIELD_X);
            dist[2] = fabs(FIELD_Z + pos.z);
            dist[3] = fabs(pos.z - FIELD_Z);
            float wall[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
            wall[0] = fabs(FIELD_X + pos.x);
            wall[1] = fabs(pos.x - FIELD_X);
            wall[2] = fabs(FIELD_Z + pos.z);
            wall[3] = fabs(pos.z - FIELD_Z);
            Sort(dist, 4);
            if (dist[0] == wall[0] || dist[0] == wall[1]) {
                if (dist[1] != wall[2] && pos.z > threat.bossPos.z) {
                    SetVec(&move, 0, 0, -1);
                } else if (dist[1] != wall[3] && pos.z < threat.bossPos.z) {
                    SetVec(&move, 0, 0, 1);
                } else {
                    return move;
                }
            } else {
                if (dist[1] != wall[0] && pos.x > threat.bossPos.x) {
                    SetVec(&move, 1, 0, 0);
                } else if (dist[1] != wall[1] && pos.x < threat.bossPos.x) {
                    SetVec(&move, -1, 0, 0);
                } else {
                    return move;
                }
            }
        } else {
            if (fabs(pos.x) > FIELD_X - m_marginX) {
                float x;
                pos.x > 0.0 ? x = FIELD_X - m_marginX : x = -(FIELD_X - m_marginX);
                Vec end;
                Vec near;
                SetVec(&end, x, pos.y, pos.z);
                SetVec(&near, 0, 0, 0);
                GetSegmentDist(&pos, &threat.bossPos, &end, &near);
                PSVECSubtract(&near, &pos, &move);
                PSVECNormalize(&move, &move);
            }
            if (fabs(pos.z) > FIELD_Z - m_marginZ) {
                float z;
                pos.z > 0.0 ? z = FIELD_Z - m_marginZ : z = -(FIELD_Z - m_marginZ);
                Vec end;
                Vec near;
                SetVec(&end, pos.x, pos.y, z);
                SetVec(&near, 0, 0, 0);
                GetSegmentDist(&pos, &threat.bossPos, &end, &near);
                PSVECSubtract(&near, &pos, &move);
                PSVECNormalize(&move, &move);
            }
        }
    }
    if (IsZero(move)) {
        Vec way;
        if (m_newGoalF) {
            SetVec(&m_goal, 0, 0, 0);
            do {
                m_goal.x = CRandom::frandom(FIELD_X - m_marginX, -(FIELD_X - m_marginX));
                m_goal.z = CRandom::frandom(FIELD_Z - m_marginZ, -(FIELD_Z - m_marginZ));
                PSVECSubtract(&m_goal, &pos, &way);
            } while (Length(way) < 300.0f);
            m_newGoalF = false;
        } else {
            PSVECSubtract(&m_goal, &pos, &way);
            if (Length(way) > 50.0f) {
                PSVECNormalize(&way, &move);
            } else {
                m_newGoalF = true;
            }
        }
        if (m_player->getWallTime() > SecToFrame(1.2f - 0.3 * m_level) + m_player->getPlayerNo() * 10) {
            m_player->resetWallTime();
            PSVECScale(&m_goal, &m_goal, -1.0f);
        }
    } else {
        m_newGoalF = true;
    }
    return move;
}

float GetRange(int level)
{
    static const float s_range[4] = { 2.0f, 2.5f, 2.5f, 3.0f };
    return 100.0f * s_range[level];
}

float GetMarginX(int level)
{
    static const float s_margin[4] = { -1.0f, -1.0f, 1.5f, 2.0f };
    return 100.0f * s_margin[level];
}

float GetMarginZ(int level)
{
    static const float s_margin[4] = { -1.5f, -1.5f, 2.0f, 2.5f };
    return 100.0f * s_margin[level];
}

float GetStopTime(int level)
{
    static const float s_time[4] = { 0.1f, 0.3f, 0.3f, 0.3f };
    return s_time[level];
}

/* the distance from pos to the segment, -1 when pos is not beside it; near is the foot of the perpendicular */
float GetSegmentDist(const Vec *pos, const Vec *start, const Vec *end, Vec *near)
{
    Vec way;
    Vec dir;

    PSVECSubtract(end, start, &way);
    PSVECSubtract(pos, start, &dir);
    float len = PSVECDotProduct(&way, &way);
    float dot = PSVECDotProduct(&way, &dir);
    double t = dot / len;
    if (t < 0.0 || t > 1.0) {
        return -1.0f;
    }
    Vec foot;
    Vec out;
    PSVECScale(&way, &foot, t);
    PSVECAdd(start, &foot, near);
    PSVECSubtract(&foot, &dir, &out);
    return PSVECMag(&out);
}

/* in rising order */
void Sort(float *data, int num)
{
    if (num > 0) {
        for (int i = 0; i < num - 1; i++) {
            for (int j = i + 1; j < num; j++) {
                if (data[i] > data[j]) {
                    float temp = data[j];
                    data[j] = data[i];
                    data[i] = temp;
                }
            }
        }
    }
}

} // namespace m673
