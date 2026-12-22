/* com_info.h -- m673::CComInfo (com_info.cpp): what the computer players know: where the players, the lights and the boss are.
 * Size 0x70. */
#ifndef M673DLL_COM_INFO_H
#define M673DLL_COM_INFO_H

#include "REL/m673DLL/game_object.h"
#include "REL/m673DLL/singleton.h"
#include <vector>

namespace m673 {

class CPlayer;

class CComInfo : public CGameObj, public CSingleton<CComInfo> {
public:
    enum { PLAYER_NUM = 4 };

    CComInfo();
    virtual ~CComInfo();
    virtual void on_update();
    CPlayer *getPlayer(int no) const { return m_player.at(no); }
    Vec getBossPos() const { return m_bossPos; }
    float getBossRot() const { return m_bossRotY; }
    int getBossState() const { return m_bossState; }

private:
    std::vector<CPlayer *> m_player; /* 0x10 */
    Vec m_playerPos[PLAYER_NUM];     /* 0x1C */
    bool m_aliveF[PLAYER_NUM];       /* 0x4C */
    std::vector<Vec> m_lightPos;     /* 0x50 */
    Vec m_bossPos;                   /* 0x5C */
    float m_bossRotY;                /* 0x68 */
    int m_bossState;                 /* 0x6C -1 before the first update */

    void initPlayer();
    void initLight();
    void initBoss();
    void updatePlayer();
    void updateBoss();
};

} // namespace m673

#endif
