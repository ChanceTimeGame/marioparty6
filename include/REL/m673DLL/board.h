/* board.h -- m673::CBoard (board.cpp): what the computer players know: where the players, the lights and the boss are.
 * Size 0x70. */
#ifndef M673DLL_BOARD_H
#define M673DLL_BOARD_H

#include "REL/m673DLL/game_object.h"
#include "REL/m673DLL/singleton.h"
#include <vector>

namespace m673 {

class CPlayer;

class CBoard : public CGameObj, public CSingleton<CBoard> {
public:
    enum { PLAYER_NUM = 4 };

    CBoard();
    virtual ~CBoard();
    virtual void on_update();
    CPlayer *getPlayer(int no) { return m_player.at(no); }

    std::vector<CPlayer *> m_player; /* 0x10 */
    Vec m_playerPos[PLAYER_NUM];     /* 0x1C */
    bool m_aliveF[PLAYER_NUM];       /* 0x4C */
    std::vector<Vec> m_lightPos;     /* 0x50 */
    Vec m_bossPos;                   /* 0x5C */
    float m_bossRotY;                /* 0x68 */
    int m_bossState;                 /* 0x6C -1 before the first update */

private:
    void initPlayer();
    void initLight();
    void initBoss();
    void updatePlayer();
    void updateBoss();
};

} // namespace m673

#endif
