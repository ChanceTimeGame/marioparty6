/* com_info.cpp -- what the computer players know. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/com_info.h"
#include "REL/m634DLL/act_player.h"
#include "REL/m634DLL/furniture.h"
#include "REL/m634DLL/game_object_man.h"
#include "REL/m634DLL/util.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

namespace m634 {

CComInfo::CComInfo() : CGameObj(0x90), m_rate1(0.0f), m_rate3(0.0f)
{
    initFurniture();
    initPlayer();
    initRoute();
    for (int i = 0; i < PLAYER_NUM; i++) {
        m_target[i] = -1;
    }
}

CComInfo::~CComInfo() {}

void CComInfo::on_update()
{
    updateRate();
}

static const Vec s_goal1[] = {
    { -380.0f, 0.0f, -367.0f },
    { -190.0f, 0.0f, -390.0f },
    { -370.0f, 0.0f, -206.0f },
    { -457.0f, 0.0f, -30.0f },
};

static const Vec s_goal3[] = {
    { -170.0f, 0.0f, 135.0f },
    { -359.0f, 0.0f, 254.0f },
    { -540.0f, 0.0f, 286.0f },
    { 314.0f, 0.0f, -356.0f },
    { 332.0f, 0.0f, 384.0f },
    { 599.0f, 0.0f, -48.0f },
    { 457.0f, 0.0f, 52.0f },
    { -500.0f, 0.0f, 413.0f },
    { 551.0f, 0.0f, -161.0f },
    { 192.0f, 0.0f, 78.0f },
    { 163.0f, 0.0f, 96.0f },
    { -4.0f, 0.0f, 5.0f },
};

void CComInfo::initFurniture()
{
    std::vector<CGameObj *> list1;
    std::vector<CGameObj *> list3;

    CGameObjMan::GetObjs(OBJ_FURNITURE_1, list1);
    CGameObjMan::GetObjs(OBJ_FURNITURE_3, list3);
    int num1 = list1.size();
    int num3 = list3.size();
    for (int i = 0; i < num1; i++) {
        CFurniture *furniture = static_cast<CFurniture *>(list1[i]);
        m_furniture1.push_back(furniture);
        m_pos1.push_back(furniture->getPos());
        m_goal1.push_back(s_goal1[i]);
    }
    for (int i = 0; i < num3; i++) {
        CFurniture *furniture = static_cast<CFurniture *>(list3[i]);
        m_furniture3.push_back(furniture);
        m_pos3.push_back(furniture->getPos());
        m_goal3.push_back(s_goal3[i]);
    }
    m_num1 = num1;
    m_num3 = num3;
}

void CComInfo::initPlayer()
{
    std::vector<CGameObj *> list;

    CGameObjMan::GetObjs(0x40, list);
    int num = list.size();
    for (int i = 0; i < num; i++) {
        m_player.push_back((CActPlayer *&)list[i]);
    }
}

void CComInfo::initRoute()
{
    const Vec node[] = {
        { -491.0f, 0.0f, 352.0f },
        { -317.0f, 0.0f, 352.0f },
        { -185.0f, 0.0f, 333.0f },
        { -24.0f, 0.0f, 374.0f },
        { 197.0f, 0.0f, 377.0f },
        { 310.0f, 0.0f, 215.0f },
        { 433.0f, 0.0f, 38.0f },
        { 549.0f, 0.0f, -108.0f },
        { 409.0f, 0.0f, -279.0f },
        { 299.0f, 0.0f, -320.0f },
        { 191.0f, 0.0f, -212.0f },
        { 105.0f, 0.0f, -68.0f },
        { -96.0f, 0.0f, 99.0f },
        { -158.0f, 0.0f, 208.0f },
        { -365.0f, 0.0f, 254.0f },
        { 163.0f, 0.0f, 96.0f },
    };
    for (int i = 0; i < 16; i++) {
        m_node.push_back(node[i]);
    }

    const int route[ROUTE_NUM][16] = {
        { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, -1 },
        { 0, 1, 2, 3, 4, 15, 11, 12, 13, 14, -1 },
        { 5, 6, 7, 8, 9, 10, 11, 15, -1 },
        { 0, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, -1 },
        { 0, 14, 13, 12, 11, 15, 4, 3, 2, 1, -1 },
        { 5, 15, 11, 10, 9, 8, 7, 6, -1 },
    };
    for (int i = 0; i < ROUTE_NUM; i++) {
        for (int j = 0; j < 16; j++) {
            int no = route[i][j];
            if (no == -1) {
                break;
            }
            m_route[i].push_back(no);
        }
    }
}

void CComInfo::updateRate()
{
    int num1 = 0;
    int num3 = 0;
    for (int i = 0; i < m_num1; i++) {
        CFurniture *furniture = m_furniture1.at(i);
        if (furniture->isClean() != false) {
            num1++;
        }
    }
    for (int i = 0; i < m_num3; i++) {
        CFurniture *furniture = m_furniture3.at(i);
        if (furniture->isClean() != false) {
            num3++;
        }
    }
    m_rate1 = (float)num1 / (float)m_num1;
    m_rate3 = (float)num3 / (float)m_num3;
}

CActPlayer *CComInfo::getPlayer(int no)
{
    int i = no - 1;
    if (i >= 3) {
        return NULL;
    }
    return m_player.at(i);
}

Vec CComInfo::getPlayerPos(int no)
{
    return m_player.at(no - 1)->getPos();
}

int CComInfo::getFurnitureNum1()
{
    return m_num1;
}

int CComInfo::getFurnitureNum3()
{
    return m_num3;
}

bool CComInfo::isBroken1(int no)
{
    int num = m_furniture1.size();
    if (no > num - 1) {
        return false;
    }
    CFurniture *furniture = m_furniture1.at(no);
    return furniture->isClean();
}

bool CComInfo::isBroken3(int no)
{
    int num = m_furniture3.size();
    if (no > num - 1) {
        return false;
    }
    CFurniture *furniture = m_furniture3.at(no);
    return furniture->isClean();
}

Vec CComInfo::getFurniturePos1(int no)
{
    return m_pos1.at(no);
}

Vec CComInfo::getFurniturePos3(int no)
{
    return m_pos3.at(no);
}

Vec CComInfo::getGoal1(int no)
{
    return m_goal1.at(no);
}

Vec CComInfo::getGoal3(int no)
{
    return m_goal3.at(no);
}

int CComInfo::getTarget(int player)
{
    return m_target[player];
}

void CComInfo::setTarget(int player, int no)
{
    m_target[player] = no;
}

bool CComInfo::Find(const int *list, int num, int value)
{
    for (int i = 0; i < num; i++) {
        if (value == list[i]) {
            return true;
        }
    }
    return false;
}

Vec CComInfo::getNodePos(int node)
{
    return m_node.at(node);
}

int CComInfo::getNode(int route, int *index)
{
    if (route > ROUTE_NUM - 1) {
        return -1;
    }
    int num = m_route[route].size();
    *index %= num;
    return m_route[route].at(*index);
}

void CComInfo::nextRoute(int *route, int *index, int node)
{
    *route += 3;
    *route %= ROUTE_NUM;
    int num = m_route[*route].size();
    for (int i = 0; i < num; i++) {
        if (node == m_route[*route].at(i)) {
            *index = ABS(i + 1) % num;
            break;
        }
    }
}

int CComInfo::findRoute(const Vec *pos, int *route, int *index, int no)
{
    int num = m_node.size();
    float min = 1000.0f;
    int start = 0;
    float dist = 0.0f;
    Vec d;
    for (int i = 0; i < num; i++) {
        Vec node = m_node.at(i);
        PSVECSubtract(&node, pos, &d);
        d.y = 0.0f;
        dist = Length(d);
        if (min < dist) {
            continue;
        }
        min = dist;
        start = i;
    }
    Vec goal = getGoal3(no);
    int end = 0;
    min = 1000.0f;
    for (int i = 0; i < num; i++) {
        Vec node = m_node.at(i);
        PSVECSubtract(&node, &goal, &d);
        d.y = 0.0f;
        dist = Length(d);
        if (min < dist) {
            continue;
        }
        min = dist;
        end = i;
    }
    int unused = 0; /* set here and never read */
    for (int i = 0; i < ROUTE_NUM; i++) {
        int num = m_route[i].size();
        int count = 0;
        for (int j = 0; j < num; j++) {
            if (start == m_route[i].at(j)) {
                *index = j;
                count++;
            }
            if (end == m_route[i].at(j)) {
                count++;
            }
        }
        if (count == 2) {
            *route = i;
            return end;
        }
    }
    return -1;
}

void CComInfo::findFurniture(const Vec *pos, int *list, int *num)
{
    float last = 0.0f;
    int no = 0;
    int count = 0;
    for (int i = 0; i < m_num3; i++) {
        if (isBroken3(i) == true) {
            continue;
        }
        float min = 1000.0f;
        for (int j = 0; j < m_num3; j++) {
            if (isBroken3(j) == true) {
                continue;
            }
            Vec d;
            Vec goal = getGoal3(j);
            PSVECSubtract(pos, &goal, &d);
            d.y = 0.0f;
            float dist = Length(d);
            if (min < dist) {
                continue;
            }
            if (last >= dist) {
                continue;
            }
            min = dist;
            no = j;
        }
        list[count] = no;
        last = min;
        count++;
    }
    *num = count;
}

bool CComInfo::isRouteOk(int route, int index, int node)
{
    int now = getNode(route, &index);
    int num = m_route[route].size();
    int count = 0;
    for (int i = 0; i < num; i++, count++) {
        if (node == getNode(route, &index)) {
            break;
        }
    }
    route += 3; /* past the last route for 3 to 5 */
    int num2 = m_route[route].size();
    for (int i = 0; i < num2; i++) {
        if (node == m_route[route].at(i)) {
            index = ABS(i % num2);
            break;
        }
    }
    int count2 = 0;
    for (int i = 0; i < num; i++, count2++) {
        if (node == getNode(route, &index)) {
            break;
        }
    }
    if (count > count2) {
        return false;
    }
    return true;
}

} // namespace m634
