/* com_info.h -- m628::CComInfo (com_info.cpp): what the computer players know: where the light and the players are and
 * how the four quarters of the stage rank by their distance from the light. Size 0xA4 */
#ifndef M628DLL_COM_INFO_H
#define M628DLL_COM_INFO_H

#include "REL/m628DLL/game_object.h"
#include "REL/m628DLL/singleton.h"
#include <vector>

namespace m628 {

class CPlayer;

class CComInfo : public CGameObj, public CSingleton<CComInfo> {
public:
    CComInfo();
    virtual ~CComInfo();
    void init(); /* call it when the players are there */
    CPlayer *getPlayer(int no); /* 1 to 3 */
    virtual void on_update();
    int calcArea(const Vec &pos); /* the quarter around the light: 0 to 3 */

    const Vec &getPos(int no) { return m_pos[no]; }
    const Vec &getCorner(int area) { return m_corner[area]; }
    int getNum(int area) { return m_rank[area]; }
    bool isOut(int no) const { return m_deadF[no]; }

private:
    void updateRank();
    int calcMoveArea(const Vec &move);
    void updatePos();

    Vec m_pos[4];       /* 0x10 the light, then the players */
    Vec m_move;         /* 0x40 of the light */
    bool m_deadF[4];    /* 0x4C */
    bool m_changeF;     /* 0x50 m_rank changed in this frame */
    int m_moveArea;     /* 0x54 the quarter that the light moves to, or -1 */
    Vec m_corner[4];    /* 0x58 */
    int m_rank[4];      /* 0x88 how many quarters are larger */
    std::vector<CPlayer *> m_player; /* 0x98 */
};

} // namespace m628

#endif
