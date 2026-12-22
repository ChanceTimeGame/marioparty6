/* com.h -- m653::CCom (com.cpp): the computer player of a cart. Size 0x64 */
#ifndef M653DLL_COM_H
#define M653DLL_COM_H

#include "REL/m653DLL/game.h"

namespace m653 {

class CPlayer;

/* a number of frames that runs out */
class CCountDown {
public:
    CCountDown() : m_count(0) {}
    void set(int count) { m_count = count; }
    int get() const { return m_count; }
    /* true on the frame that it reaches 0 */
    bool update()
    {
        bool end = false;
        if (m_count > 0 && --m_count == 0) {
            end = true;
        }
        return end;
    }

private:
    int m_count;
};

class CCom {
public:
    CCom(int level, int team, CPlayer *player);
    void updateInfo();
    void update();

private:
    enum {
        STATE_THINK, /* chooses one of the last three */
        STATE_WALL,  /* leaves the field's walls */
        STATE_CHASE,
        STATE_ATTACK,
        STATE_TURN
    };

    void setState(int state);
    void checkTime();
    void startGo();
    void think();
    void leaveWall();
    void chase();
    void attack();
    void turn();
    void turnTo(const Vec *pos);

    int m_level;            /* 0x00 */
    float m_skill;          /* 0x04 0.25 to 1.0 */
    CPlayer *m_player;      /* 0x08 */
    Vec m_pos;              /* 0x0C on the floor, as the next */
    Vec m_enemyPos;         /* 0x18 */
    Vec m_front;            /* 0x24 */
    Vec m_side;             /* 0x30 */
    Vec m_wallNormal;       /* 0x3C */
    float m_wallDist;       /* 0x48 */
    CCountDown m_stateTime; /* 0x4C */
    CCountDown m_goTime;    /* 0x50 */
    CCountDown m_wallTime;  /* 0x54 set, but not used */
    bool m_unk58;           /* 0x58 not used */
    int m_state;            /* 0x5C */
    int m_team;             /* 0x60 */
};

} // namespace m653

#endif
