/* com_info.h -- m634::CComInfo (com_info.cpp): what the computer players know: the furniture, the players and the routes
 * between the points of the team's room. Also how much of each room is clean. The names are guesses. */
#ifndef M634DLL_COM_INFO_H
#define M634DLL_COM_INFO_H

#include "REL/m634DLL/game.h"
#include "REL/m634DLL/game_object.h"
#include "REL/m634DLL/singleton.h"
#include <vector>

namespace m634 {

class CActPlayer;
class CFurniture;

/* Size 0xD8. "1" is the single player's room, "3" the team's; a "broken" piece of furniture is clean */
class CComInfo : public CGameObj, public CSingleton<CComInfo> {
public:
    enum { PLAYER_NUM = 4, ROUTE_NUM = 6 };

    CComInfo();
    virtual ~CComInfo();
    virtual void on_update();

    CActPlayer *getPlayer(int no); /* 1 to 3 */
    Vec getPlayerPos(int no);
    int getFurnitureNum1();
    int getFurnitureNum3();
    bool isBroken1(int no);
    bool isBroken3(int no);
    Vec getFurniturePos1(int no);
    Vec getFurniturePos3(int no);
    Vec getGoal1(int no); /* where to stand for the furniture */
    Vec getGoal3(int no);
    int getTarget(int player);
    void setTarget(int player, int no);
    static bool Find(const int *list, int num, int value);
    Vec getNodePos(int node);
    int getNode(int route, int *index);
    void nextRoute(int *route, int *index, int node); /* turns back at node */
    /* the route that has the node nearest pos and the one nearest the goal; returns the latter, -1 for no route */
    int findRoute(const Vec *pos, int *route, int *index, int no);
    void findFurniture(const Vec *pos, int *list, int *num); /* what is left, the nearest first */
    bool isRouteOk(int route, int index, int node);          /* the way on is no longer than the way back */

    float getRate1() const { return m_rate1; }
    float getRate3() const { return m_rate3; }

private:
    void initFurniture();
    void initPlayer();
    void initRoute();
    void updateRate();

    float m_rate1;                           /* 0x10 what part is clean */
    float m_rate3;                           /* 0x14 */
    int m_num1;                              /* 0x18 */
    int m_num3;                              /* 0x1C */
    int m_target[PLAYER_NUM];                /* 0x20 the furniture that each player goes for */
    std::vector<CFurniture *> m_furniture1;  /* 0x30 */
    std::vector<CFurniture *> m_furniture3;  /* 0x3C */
    std::vector<Vec> m_pos1;                 /* 0x48 */
    std::vector<Vec> m_pos3;                 /* 0x54 */
    std::vector<Vec> m_goal1;                /* 0x60 */
    std::vector<Vec> m_goal3;                /* 0x6C */
    std::vector<CActPlayer *> m_player;      /* 0x78 the team */
    std::vector<Vec> m_node;                 /* 0x84 */
    std::vector<int> m_route[ROUTE_NUM];     /* 0x90 the nodes; 3 to 5 are 0 to 2 backwards */
};

} // namespace m634

#endif
