/* field.h -- m671::CField (field.cpp): where the players and the balls are, for the computer players. Size 0xA0 */
#ifndef M671DLL_FIELD_H
#define M671DLL_FIELD_H

#include "REL/m671DLL/game_object.h"
#include "REL/m671DLL/singleton.h"

namespace m671 {

class CField : public CGameObj, public CSingleton<CField> {
public:
    enum { PLAYER_MAX = 4, BALL_MAX = 3 };

    CField();
    virtual ~CField();
    virtual void on_update();

    Vec getPlayerPos(int no) const { return m_playerPos[no]; }
    Vec getBallPos(int no) const { return m_ballPos[no]; }
    Vec getBallVel(int no) const { return m_ballVel[no]; }
    float getBallSpeed(int no) const { return m_ballSpeed[no]; }
    int getBallNum() const { return m_ballNum; }

    void setPlayer(int no, bool aliveF) { m_playerF[no] = aliveF; }
    void countBall(bool moveF)
    {
        if (moveF) {
            m_ballNum++;
        }
    }
    void initPlayer(); /* not called */
    void initBall();
    void updatePlayer();
    void updateBall();

    Vec m_playerPos[PLAYER_MAX];  /* 0x10 */
    bool m_playerF[PLAYER_MAX];   /* 0x40 still in the game */
    Vec m_ballPos[BALL_MAX];      /* 0x44 */
    Vec m_ballVel[BALL_MAX];      /* 0x68 */
    float m_ballSpeed[BALL_MAX];  /* 0x8C */
    int m_ballMax;                /* 0x98 */
    int m_ballNum;                /* 0x9C on the field */
};

} // namespace m671

#endif
