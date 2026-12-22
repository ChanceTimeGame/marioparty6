/* com_info.cpp -- what the computer players know. The file name is ours: retail has no Id string here. */
#include "REL/m673DLL/com_info.h"
#include "REL/m673DLL/boss.h"
#include "REL/m673DLL/dark.h"
#include "REL/m673DLL/game_object_man.h"
#include "REL/m673DLL/player.h"

namespace m673 {

CComInfo::CComInfo() : CGameObj(5)
{
    initPlayer();
    initLight();
    initBoss();
}

CComInfo::~CComInfo()
{
}

void CComInfo::initPlayer()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    for (int i = 0; i < PLAYER_NUM; i++) {
        CPlayer *player = static_cast<CPlayer *>(list[i]);
        player->getPos(&m_playerPos[i]);
        m_aliveF[i] = true;
        m_player.push_back(player);
    }
}

void CComInfo::initLight()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(3, list);
    int num = list.size();
    for (int i = 0; i < num; i++) {
        CLampLight *light = static_cast<CLampLight *>(list[i]);
        Vec pos = light->m_pos;
        m_lightPos.push_back(pos);
    }
}

void CComInfo::initBoss()
{
    m_bossPos.x = 0.0f;
    m_bossPos.y = 0.0f;
    m_bossPos.z = 0.0f;
    m_bossRotY = 0.0f;
    m_bossState = -1;
}

void CComInfo::on_update()
{
    updatePlayer();
    updateBoss();
}

void CComInfo::updatePlayer()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    for (int i = 0; i < PLAYER_NUM; i++) {
        CPlayer *player = static_cast<CPlayer *>(list[i]);
        player->getPos(&m_playerPos[i]);
        m_aliveF[i] = player->isAlive();
    }
}

void CComInfo::updateBoss()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(2, list);
    CBoss *boss = static_cast<CBoss *>(*list.begin());
    Vec pos = boss->m_hit.m_pos;
    m_bossPos.x = pos.x;
    m_bossPos.y = pos.y;
    m_bossPos.z = pos.z;
    m_bossRotY = boss->getRotY();
    m_bossState = boss->getState();
}

} // namespace m673
