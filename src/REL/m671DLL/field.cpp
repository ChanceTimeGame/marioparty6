#include "REL/m671DLL/field.h"
#include "REL/m671DLL/ball.h"
#include "REL/m671DLL/game_object_man.h"
#include "REL/m671DLL/player.h"
#include "REL/m671DLL/util.h"

namespace m671 {

CField::CField() : CGameObj(3)
{
    initBall();
}

CField::~CField() {}

void CField::initPlayer()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(0, list);
    for (int i = 0; i < PLAYER_MAX; i++) {
        CPlayer *player = (CPlayer *)list[i];
        player->getPos(&m_playerPos[i]);
        m_playerF[i] = true;
    }
}

void CField::initBall()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    m_ballMax = list.size();
    m_ballNum = 0;
    for (int i = 0; i < m_ballMax; i++) {
        CBall *ball = (CBall *)list[i];
        CopyVec(m_ballPos[i], ball->getPos());
        CopyVec(m_ballVel[i], ball->getVel());
    }
}

void CField::on_update()
{
    updatePlayer();
    updateBall();
}

void CField::updatePlayer()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(0, list);
    for (int i = 0; i < PLAYER_MAX; i++) {
        CPlayer *player = (CPlayer *)list[i];
        player->getPos(&m_playerPos[i]);
        m_playerF[i] = player->isAlive();
    }
}

void CField::updateBall()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    m_ballMax = list.size();
    m_ballNum = 0;
    for (int i = 0; i < m_ballMax; i++) {
        CBall *ball = (CBall *)list[i];
        CopyVec(m_ballPos[i], ball->getPos());
        CopyVec(m_ballVel[i], ball->getVel());
        m_ballSpeed[i] = ball->getSpeed();
        if (ball->isMove() != false) {
            m_ballNum++;
        }
    }
}

} // namespace m671
