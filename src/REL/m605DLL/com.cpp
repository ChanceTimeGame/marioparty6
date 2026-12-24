/* com.cpp -- how a computer player runs. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/com.h"
#include "REL/m605DLL/obstacle.h"
#include "REL/m605DLL/m605.h"
#include "REL/m605DLL/player.h"
#include "REL/m605DLL/random.h"
#include "REL/m605DLL/util.h"

namespace m605 {

template <class T>
inline T Abs(T x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

CCom::CCom(CPlayer *player)
{
    m_level = (1.0f + player->m_chara->getComDif()) / 4.0f;
    m_tireF = false;
    m_turn.set(10);
    switch (player->m_chara->getComDif()) {
    case 0:
        m_tire.set(SecToFrame(23));
        break;
    case 1:
        m_tire.set(SecToFrame(38));
        break;
    case 2:
        m_tire.set(SecToFrame(50));
        m_turn.set(SecToFrame(10));
        break;
    }
}

void CCom::wander(CPlayer *player)
{
    player->m_dir.z = 0.8f;
    if (m_turn.update()) {
        m_dirX = CRandom::frandom(-1.0f, 1.0f);
        m_turn.set(SecToFrame(CRandom::frandom(0.3f, 1.5f)));
    } else {
        player->m_dir.x = m_dirX;
        m_dirX *= 0.95f;
    }
}

void CCom::run(CPlayer *player)
{
    player->m_dir.z = 1.0f;
    if (!avoid(player)) {
        steer(player);
    }
}

void CCom::update(CPlayer *player)
{
    if (player->m_chara->getComDif() == 3) {
        run(player);
        return;
    }
    float dist = player->m_pos.m_pos.z - g_ballZ;
    if (m_tire.update()) {
        m_tireF = true;
    }
    if (m_tireF) {
        wander(player);
        return;
    }
    if (m_rush.isEnd()) {
        if (dist < 800.0f) {
            m_rush.set(m_level * SecToFrame(5));
        }
        player->m_dir.z = 0.5f * m_level;
    } else {
        player->m_dir.z = 1.0f;
    }
    if (m_blind.isEnd() && avoid(player)) {
        return;
    }
    if (m_turn.update()) {
        m_dirX = CRandom::frandom(-1.0f, 1.0f);
        m_turn.set(SecToFrame(CRandom::frandom(2.0f, 3.0f)));
    } else {
        player->m_dir.x = m_dirX;
        m_dirX *= 0.95f;
    }
    steer(player);
}

void CCom::steer(CPlayer *player)
{
    if (player->m_pos.m_pos.z > 21500.0f && player->m_pos.m_pos.z < 26000.0f) {
        if (Abs(player->m_pos.m_pos.x) > 100.0f) {
            player->m_dir.x = Clamp(-player->m_pos.m_pos.x / 100.0f, -1.0f, 1.0f);
        }
    } else if (Abs(player->m_pos.m_pos.x) > 250.0f) {
        player->m_dir.x = Clamp(-player->m_pos.m_pos.x / 100.0f, -1.0f, 1.0f);
    }
}

bool CCom::avoid(CPlayer *player)
{
    if (player->m_pos.m_pos.z > 47010.0f) {
        return false;
    }
    float level = m_level * CRandom::frandom(0.5f, 1.0f);
    if (level < 0.1875f) {
        m_blind.set(SecToFrame(CRandom::frandom(1.0f, 2.0f)));
    }
    CTriColli *colli = player->m_colli.get();
    Vec out;
    Vec from;
    CopyVec(from, player->m_pos.m_pos);
    from.y += 20.0f;
    Vec to;
    CopyVec(to, from);
    to.z += 150.0f;
    for (int i = -1; i < 2; i++) {
        from.x = to.x = player->m_pos.m_pos.x + i * MeterToCm(0.4f);
        if (colli->check(&out, &from, &to)) {
            player->m_jumpF = true;
            player->m_vel.x = 0.0f;
            if (Abs(player->m_pos.m_pos.x) > 250.0f) {
                player->m_dir.x = Clamp(-player->m_pos.m_pos.x / 100.0f, -1.0f, 1.0f);
            }
            return true;
        }
    }
    CSphere sphere = player->m_pos;
    sphere.m_pos.z += 100.0f;
    if (CObstacle::Check(&sphere)) {
        player->m_jumpF = true;
        player->m_dir.x = 0.0f;
        return true;
    }
    return false;
}

void ComUpdate(CPlayer *player)
{
    if (player->m_com.get() == NULL) {
        player->m_com.reset(new CCom(player));
    }
    player->m_com->update(player);
}

} // namespace m605
