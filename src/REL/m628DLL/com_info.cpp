/* com_info.cpp -- what the computer players know. The file name is ours: retail has no Id string here. */
#include "REL/m628DLL/com_info.h"
#include "REL/m628DLL/player.h"
#include "REL/m628DLL/game_object_man.h"
#include "REL/m628DLL/light_player.h"

namespace m628 {

typedef std::vector<CGameObj *> ObjList;

CComInfo::CComInfo() : CGameObj(0x70)
{
    for (int i = 0; i < 4; i++) {
        ((float *)&m_pos[i])[0] = 0.0f;
        ((float *)&m_pos[i])[1] = 0.0f;
        ((float *)&m_pos[i])[2] = 0.0f;
        m_deadF[i] = false;
    }
    for (int i = 0; i < 4; i++) {
        ((float *)&m_corner[i])[0] = 0.0f;
        ((float *)&m_corner[i])[1] = 0.0f;
        ((float *)&m_corner[i])[2] = 0.0f;
        m_rank[i] = 0;
    }
    m_changeF = false;
    float left = -340.0f;
    float top = -340.0f;
    float right = -left;
    float bottom = -top;
    m_corner[0].x = left;
    m_corner[0].z = top;
    m_corner[1].x = right;
    m_corner[1].z = top;
    m_corner[2].x = left;
    m_corner[2].z = bottom;
    m_corner[3].x = right;
    m_corner[3].z = bottom;
    m_move.x = 0.0f;
    m_move.y = 0.0f;
    m_move.z = 0.0f;
}

CComInfo::~CComInfo() {}

void CComInfo::init()
{
    ObjList list;
    CGameObjMan::GetObjs(0x40, list);
    int num = list.size();
    for (int i = 0; i < num; i++) {
        m_player.push_back((CPlayer *)list[i]);
    }
}

CPlayer *CComInfo::getPlayer(int no)
{
    int index = no - 1;
    if (index >= 3) {
        return NULL;
    }
    return m_player.at(index);
}

void CComInfo::on_update()
{
    updatePos();
    updateRank();
}

void CComInfo::updateRank()
{
    int rank[4];
    for (int i = 0; i < 4; i++) {
        rank[i] = 0;
    }
    float half = 400.0f;
    float size = 2.0f * half; /* not used */
    Vec pos = m_pos[0];
    pos.x += half;
    pos.z += half;
    float area[4];
    area[0] = pos.x * pos.z;
    area[1] = pos.z * (2.0f * half - pos.x);
    area[2] = pos.x * (2.0f * half - pos.z);
    area[3] = (2.0f * half - pos.x) * (2.0f * half - pos.z);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (i != j && area[i] < area[j]) {
                rank[i]++;
            }
        }
    }
    m_changeF = false;
    for (int i = 0; i < 4; i++) {
        if (m_rank[i] != rank[i]) {
            m_changeF = true;
        }
        m_rank[i] = rank[i];
    }
    Vec move = m_move;
    if (0.0f == move.x && 0.0f == move.y && 0.0f == move.z) {
        m_moveArea = -1;
    } else {
        m_moveArea = calcMoveArea(move);
    }
}

int CComInfo::calcMoveArea(const Vec &move)
{
    if (move.x < 0.0f) {
        if (move.z < 0.0f) {
            return 0;
        } else {
            return 2;
        }
    } else {
        if (move.z < 0.0f) {
            return 1;
        } else {
            return 3;
        }
    }
}

int CComInfo::calcArea(const Vec &pos)
{
    Vec center = m_pos[0];
    if (pos.x < center.x) {
        if (pos.z < center.z) {
            return 0;
        } else {
            return 2;
        }
    } else {
        if (pos.z < center.z) {
            return 1;
        } else {
            return 3;
        }
    }
}

void CComInfo::updatePos()
{
    ObjList list1;
    CGameObjMan::GetObjs(0x30, list1);
    int num1 = list1.size();
    for (int i = 0; i < num1; i++) {
        CLightPlayer *player = (CLightPlayer *)list1[i];
        const Vec &pos = player->getLightPos();
        ((float *)&m_pos[i])[0] = pos.x;
        ((float *)&m_pos[i])[1] = pos.y;
        ((float *)&m_pos[i])[2] = pos.z;
        const Vec &move = player->getMove();
        m_move.x = move.x;
        m_move.y = move.y;
        m_move.z = move.z;
    }
    ObjList list3;
    CGameObjMan::GetObjs(0x40, list3);
    int num3 = list3.size();
    for (int i = 0; i < num3; i++) {
        CPlayer *player = (CPlayer *)list3[i];
        Vec pos = player->m_pos;
        ((float *)&m_pos[i + 1])[0] = pos.x;
        ((float *)&m_pos[i + 1])[1] = pos.y;
        ((float *)&m_pos[i + 1])[2] = pos.z;
        m_deadF[i + 1] = player->isDead();
    }
}

} // namespace m628
