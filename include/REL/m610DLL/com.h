/* com.h -- m610::CCom (com.cpp): the computer player of a cart: it follows its team's path. Size 0x34 */
#ifndef M610DLL_COM_H
#define M610DLL_COM_H

#include "REL/m610DLL/game.h"
#include <queue>

namespace m610 {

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
    CCom(int level, int no, CPlayer *player);
    int follow(float speed);
    void update();

private:
    enum { STATE_GO, STATE_REST };
    enum { FOLLOW_REACHED, FOLLOW_GO, FOLLOW_TURN };

    std::queue<const Vec *> m_path; /* 0x00 the points that are left */
    CPlayer *m_player;              /* 0x1C */
    CCountDown m_stateTime;         /* 0x20 */
    int m_state;                    /* 0x24 */
    int m_level;                    /* 0x28 */
    float m_skill;                  /* 0x2C 0.25 to 1.0 */
    float m_unskill;                /* 0x30 1.0 - m_skill */
};

} // namespace m610

#endif
