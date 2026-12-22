/* com.cpp */
#include "REL/m671DLL/com.h"
#include "REL/m671DLL/field.h"
#include "REL/m671DLL/player.h"
#include "REL/m671DLL/util.h"

namespace m671 {

static float CalcSegmentDist(const Vec *p, const Vec *a, const Vec *b, Vec *near);

void CCom::update()
{
    m_pad.x = 0.0f;
    m_pad.y = 0.0f;
    m_pad.len = 0.0f;
    on_update(&m_pad);
}

CComHuman::CComHuman(CPlayer *player) : CCom(player)
{
    m_padNo = GwPlayerConf[player->getNo()].padNo;
}

void CComHuman::on_update(CPadInput *pad)
{
    int padNo = m_padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    double len = sqrt(x * x + y * y);

    pad->x = x;
    pad->y = y;
    pad->len = len;
    pad->btnDown = HuPadBtnDown[padNo];
    pad->btn = HuPadBtn[padNo];
}

CComPlayer::CComPlayer(CPlayer *player, int level) : CCom(player)
{
    m_level = level;
    m_ballRange = getBallRange(level);
    m_avoidRange = getAvoidRange(level);
    m_wallRange = getWallRange(level);
    m_playerRange = getPlayerRange(level);
    m_stopTime = getStopTime(level);
    m_speed = 0.0f;
    m_dir.x = 0.0f;
    m_dir.y = 0.0f;
    m_dir.z = 0.0f;
    setProc(&CComPlayer::procMove);
}

CComPlayer::~CComPlayer()
{
}

void CComPlayer::on_update(CPadInput *pad)
{
    CField *field = CField::getInstance();
    Vec pos;
    m_player->getPos(&pos);
    m_comPad.apply(m_player->getPlayer());
    if (m_proc) {
        (this->*m_proc)(pad);
    }
}

void CComPlayer::procMove(CPadInput *pad)
{
    Vec dir;

    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    CopyVec(dir, calcDir());
    if (0.0f != dir.x || 0.0f != dir.z) {
        PSVECNormalize(&dir, &dir);
        m_dir.x = dir.x;
        m_dir.y = dir.y;
        m_dir.z = dir.z;
        m_speed = SpeedToFrame(560.0f);
    } else if (0.0f != m_dir.x || 0.0f != dir.z) {
        PSVECNormalize(&m_dir, &m_dir);
        m_speed += -m_speed / (60.0f * m_stopTime);
    }
    Scale(m_dir, m_speed);
    m_comPad.steer(&m_dir, 0.15f);
}

/* the way to walk, zero to stand still */
Vec CComPlayer::calcDir()
{
    CField *field = CField::getInstance();
    Vec center = { 0.0f, 0.0f, 0.0f };
    int num = 0;
    int ballNum = 0;
    float distMin = m_ballRange;
    int playerNum = 0;
    int wallNum = 0;
    int minNo;
    Vec pos;
    m_player->getPos(&pos);
    int no = m_player->getNo();
    Vec dir, dist;
    PSVECSubtract(&center, &pos, &dist);
    float wallDist = Length(dist);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    Vec playerSum, ballSum, wallDir;
    ballSum.x = 0.0f;
    ballSum.y = 0.0f;
    ballSum.z = 0.0f;
    playerSum.x = 0.0f;
    playerSum.y = 0.0f;
    playerSum.z = 0.0f;
    wallDir.x = 0.0f;
    wallDir.y = 0.0f;
    wallDir.z = 0.0f;
    int ballMax = field->getBallNum();
    for (int i = 0; i < ballMax; i++) {
        Vec ballPos = field->getBallPos(i);
        ballPos.y = 0.0f;
        Vec d;
        PSVECSubtract(&ballPos, &pos, &d);
        if (Length(d) > m_ballRange) {
            continue;
        }
        if (distMin > Length(d)) {
            distMin = Length(d);
            minNo = i;
        }
        PSVECAdd(&ballPos, &ballSum, &ballSum);
        ballNum++;
    }
    for (int i = 0; i < CField::PLAYER_MAX; i++) {
        if (field->m_playerF[i] && i != no) {
            Vec playerPos = field->getPlayerPos(i);
            Vec d;
            PSVECSubtract(&playerPos, &pos, &d);
            if (Length(d) > m_playerRange) {
                continue;
            }
            PSVECAdd(&playerPos, &playerSum, &playerSum);
            playerNum++;
        }
    }
    if (wallDist > 500.0f - m_wallRange) {
        PSVECSubtract(&pos, &center, &wallDir);
        if (0.0f != wallDir.x || 0.0f != wallDir.z) {
            PSVECNormalize(&wallDir, &wallDir);
            PSVECScale(&wallDir, &wallDir, 500.0f);
            wallNum = 1;
        }
    }
    num = wallNum + (ballNum + playerNum);
    if (num == 0 && wallNum == 0) {
        return dir;
    }
    if (wallNum == 1 && ballNum == 1) {
        CopyVec(dir, calcAvoidDir(&pos, &wallDir, distMin, minNo));
        if (0.0f != dir.x || 0.0f != dir.z) {
            PSVECNormalize(&dir, &dir);
        }
        return dir;
    }
    if (ballNum == 2) {
        PSVECScale(&ballSum, &ballSum, 1.0f / ballNum);
        PSVECSubtract(&pos, &ballSum, &dir);
        if (0.0f != dir.x || 0.0f != dir.z) {
            PSVECNormalize(&dir, &dir);
        }
        return dir;
    }
    if (wallNum == 1) {
        PSVECAdd(&playerSum, &wallDir, &playerSum);
    }
    PSVECAdd(&playerSum, &ballSum, &playerSum);
    Vec mean;
    PSVECScale(&playerSum, &mean, 1.0f / num);
    mean.y = 0.0f;
    PSVECSubtract(&pos, &mean, &dir);
    PSVECNormalize(&dir, &dir);
    return dir;
}

/* away from the way of the ball, zero when it does not come near */
Vec CComPlayer::calcAvoidDir(const Vec *pos, const Vec *wallDir, float dist, int ballNo)
{
    CField *field = CField::getInstance();
    Vec dir;
    Vec vel = field->getBallVel(ballNo);
    float speed = field->getBallSpeed(ballNo);
    Vec ballPos = field->getBallPos(ballNo);
    float range = m_avoidRange * (speed / SpeedToFrame(400.0f));
    if (range < 140.0f) {
        range = 140.0f;
    }
    ballPos.y = 0.0f;
    vel.y = 0.0f;
    Vec next = ballPos;
    Vec near;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    Add(next, Scale(vel, SecToFrame(1)));
    float d = CalcSegmentDist(pos, wallDir, &ballPos, &near);
    if (d < 0.0f) {
        return dir;
    }
    if (range < d) {
        return dir;
    }
    PSVECSubtract(pos, &near, &dir);
    if (0.0f == dir.x && 0.0f == dir.z) {
        return dir;
    }
    PSVECNormalize(&dir, &dir);
    return dir;
}

float CComPlayer::getBallRange(int level)
{
    switch (level) {
    case 0:
        return 200.0f;
    case 1:
        return 250.0f;
    case 2:
        return 300.0f;
    case 3:
        return 260.0f;
    }
    return 100.0f;
}

float CComPlayer::getAvoidRange(int level)
{
    switch (level) {
    case 0:
        return 180.0f;
    case 1:
        return 200.0f;
    case 2:
        return 250.0f;
    case 3:
        return 250.0f;
    }
    return 100.0f;
}

float CComPlayer::getWallRange(int level)
{
    switch (level) {
    case 0:
        return 200.0f;
    case 1:
        return 150.0f;
    case 2:
        return 100.0f;
    case 3:
        return 100.0f;
    }
    return 100.0f;
}

float CComPlayer::getPlayerRange(int level)
{
    switch (level) {
    case 0:
        return 250.0f;
    case 1:
        return 200.0f;
    case 2:
        return 170.0f;
    case 3:
        return 150.0f;
    }
    return 100.0f;
}

float CComPlayer::getStopTime(int level)
{
    switch (level) {
    case 0:
        return 0.8f;
    case 1:
        return 0.3f;
    case 2:
        return 0.3f;
    case 3:
        return 0.3f;
    }
    return 0.3f;
}

/* how far p is from the segment from a to b; near is the point of it next to p. -1 when p is beside its ends */
static float CalcSegmentDist(const Vec *p, const Vec *a, const Vec *b, Vec *near)
{
    Vec ab, ap, move, d;

    PSVECSubtract(b, a, &ab);
    PSVECSubtract(p, a, &ap);
    float len2 = PSVECDotProduct(&ab, &ab);
    float dot = PSVECDotProduct(&ab, &ap);
    double t = dot / len2;
    if (t < 0.0 || t > 1.0) {
        return -1.0f;
    }
    PSVECScale(&ab, &move, t);
    PSVECAdd(a, &move, near);
    PSVECSubtract(&move, &ap, &d);
    return PSVECMag(&d);
}

} // namespace m671
