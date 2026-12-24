/* state.cpp -- the states of a player. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/state.h"
#include "REL/m605DLL/ball.h"
#include "REL/m605DLL/minigame.h"
#include "REL/m605DLL/m605.h"
#include "REL/m605DLL/obstacle.h"
#include "REL/m605DLL/player.h"
#include "REL/m605DLL/util.h"
#include "REL/m605DLL/world.h"

namespace m605 {

#define MOT_IDLE 0x930000
#define MOT_WALK 0x930001
#define MOT_RUN 0x930002
#define MOT_JUMP 0x930003
#define MOT_FALL 0x930004
#define MOT_STUMBLE 0x930011
#define MOT_HIT 0x930012
#define MOT_STANDUP 0x930013
#define MOT_KYORO 0x930017
#define MOT_BIKKURI 0x930018

#define WALL_Z 48500.0f /* the end of the course, where the players walk */

static const char *s_name[] = { "STATE_IDLE", "STATE_KYORO", "STATE_BIKKURI", "STATE_JUMP", "STATE_FALL", "STATE_RUN", "STATE_HIT",
    "STATE_DIE", "STATE_STUMBLE", "STATE_STANDUP", "STATE_WALK", "STATE_VICTORY" };

const char *CState::getName()
{
    return s_name[m_no];
}

void CStateIdle::start(CPlayer *player)
{
    player->setMotion(MOT_IDLE, true);
}

void CStateIdle::update(CPlayer *player)
{
    if (player->isGround()) {
        player->m_vel.x = 0.0f;
        player->m_vel.y = 0.0f;
        player->m_vel.z = 0.0f;
    }
}

void CStateKyoro::start(CPlayer *player)
{
    player->setMotion(MOT_KYORO, true);
}

void CStateBikkuri::start(CPlayer *player)
{
    player->setMotion(MOT_BIKKURI, false);
    player->m_rot = player->m_rotTo = 180.0f;
}

void CStateJump::start(CPlayer *player)
{
    player->setMotion(MOT_JUMP, false);
}

void CStateJump::update(CPlayer *player)
{
    if (player->m_vel.y <= 0.0f) {
        player->setState(new CStateFall);
        return;
    }
}

void CStateFall::start(CPlayer *player)
{
    m_time = 5;
}

void CStateFall::update(CPlayer *player)
{
    if (player->isGround()) {
        player->setMotion(MOT_FALL, false);
        if (--m_time <= 0) {
            if (player->m_pos.m_pos.z > WALL_Z) {
                player->setState(new CStateWalk);
            } else {
                player->setState(new CStateRun);
            }
        }
    }
}

void CStateRun::start(CPlayer *player)
{
    player->setMotion(MOT_RUN, true);
    m_groundTime = g_time;
}

void CStateRun::update(CPlayer *player)
{
    if (player->m_pos.m_pos.z > WALL_Z) {
        player->setState(new CStateWalk);
        return;
    }
    if (player->isGround()) {
        if (player->m_jumpF && player->m_pos.m_pos.z < 46000.0f) {
            player->m_vel.y = 0.0f;
            player->m_push.y += 1600.0 / 60.0;
            player->setState(new CStateJump);
            return;
        }
        Vec pos;
        Vec from;
        from.x = player->m_pos.m_pos.x;
        from.y = player->m_pos.m_pos.y;
        from.z = player->m_pos.m_pos.z;
        from.y += 20.0f;
        Vec to;
        to.x = from.x;
        to.y = from.y;
        to.z = from.z;
        to.z += 80.0f;
        CTriColli *colli = player->m_colli.get();
        bool hitF = false;
        if (colli->check(&pos, &from, &to)) {
            hitF = colli->getAttr() == 0;
        }
        if (!hitF) {
            hitF = CObstacle::Check(&player->m_pos);
        }
        if (hitF) {
            player->setState(new CStateStumble);
            return;
        }
        m_groundTime = g_time;
    } else {
        float time = g_time - m_groundTime;
        if (time > 0.12345f) {
            float t = (player->m_pos.m_pos.z - 35700.0f) / 1200.0f;
            if (t < -0.4f || t > 1.4f) {
                player->setState(new CStateJump);
                return;
            }
        }
    }
    player->m_vel.z = 15.0f;
    Vec dir = player->m_dir;
    if (player->m_pos.m_pos.z > 46000.0f) {
        dir.x = 0.0f;
        dir.z = 1.0f;
    }
    PSVECScale(&dir, &dir, 5.0f);
    PSVECAdd(&dir, &player->m_vel, &player->m_vel);
    player->m_vel.x = Clamp(player->m_vel.x, -5.0f, 5.0f);
    if (0.0f == player->m_dir.x) {
        player->m_vel.x *= 0.8f;
    }
}

void CStateStumble::start(CPlayer *player)
{
    player->setMotion(MOT_STUMBLE, false);
    player->m_push.y += 700.0 / 60.0;
    m_time = SecToFrame(0.5f);
}

void CStateStumble::update(CPlayer *player)
{
    if (--m_time <= 0 && player->isGround()) {
        player->setState(new CStateStandup);
        player->m_chara->rumble(CPlayerInfo::RUMBLE_MIDDLE, 24);
        CWorld::CreateDust(&player->m_pos.m_pos);
        return;
    }
}

void CStateStandup::start(CPlayer *player)
{
    player->setMotion(MOT_STANDUP, false);
    player->m_vel.x = 0.0f;
    player->m_vel.y = 0.0f;
    player->m_vel.z = 0.0f;
    m_time = SecToFrame(0.5f);
}

void CStateStandup::update(CPlayer *player)
{
    if (--m_time <= 0) {
        player->setState(new CStateRun);
    }
}

void CStateHit::start(CPlayer *player)
{
    player->setMotion(MOT_HIT, false);
    player->m_chara->rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
    CharFXPlay(player->m_chara->getCharNo(), 0x24C);
}

void CStateHit::update(CPlayer *player)
{
    if (player->isGround() && player->m_chara->isEnd()) {
        player->setState(new CStateDie);
        return;
    }
    CSphere *pos = &player->m_pos;
    float radius = pos->radius();
    pos->m_pos.y += radius;
    g_ball->push(pos);
    pos->m_pos.y -= radius;
}

void CStateDie::start(CPlayer *player)
{
    m_scale = 1.0f;
    player->m_chara->rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
}

void CStateDie::update(CPlayer *player)
{
    player->m_vel.x = 0.0f;
    player->m_vel.y = 0.0f;
    player->m_vel.z = 0.0f;
    player->m_push.x = 0.0f;
    player->m_push.y = 0.0f;
    player->m_push.z = 0.0f;
    if (player->m_pos.m_pos.z < g_ballZ) {
        player->m_point.disable();
    }
    float range = 200.0f;
    float scaleY = (player->m_pos.m_pos.z - (g_ballZ + range)) / range;
    m_scale = Clamp(scaleY, 0.1f, 1.0f);
    Vec scale;
    SetVec(&scale, 1.0f, m_scale, 1.0f);
    player->m_chara->setScale(&scale);
}

void CStateWalk::start(CPlayer *player)
{
    player->setMotion(MOT_WALK, true);
}

void CStateWalk::update(CPlayer *player)
{
    Vec goal;
    SetVec(&goal, player->m_goalX, player->m_pos.m_pos.y, 49100.0f);
    Vec dir;
    PSVECSubtract(&goal, &player->m_pos.m_pos, &dir);
    float dist = Length(dir);
    if (dist < 500.0f / 60.0f) {
        SetCenter(&player->m_pos, goal);
        player->m_vel.x = 0.0f;
        player->m_vel.y = 0.0f;
        player->m_vel.z = 0.0f;
        player->m_rotTo = 0.0f;
        player->m_goalF = true;
        player->setState(new CStateIdle);
        return;
    }
    if (player->isGround()) {
        PSVECScale(&dir, &player->m_vel, 500.0f / 60.0f / dist);
        player->m_vel.y = 0.0f;
    }
}

} // namespace m605
