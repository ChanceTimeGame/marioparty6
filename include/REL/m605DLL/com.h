/* com.h -- m605::CCom: how a computer player runs. The names are guesses. */
#ifndef M605DLL_COM_H
#define M605DLL_COM_H

#include "REL/m605DLL/game.h"

namespace m605 {

class CPlayer;

class CCountDown {
public:
    CCountDown() : m_n(0) {}
    bool update() { return m_n > 0 && --m_n == 0; } /* true once, when it is over */
    void set(int n) { m_n = n; }
    bool isEnd() const { return m_n <= 0; }

    int m_n;
};

/* Size 0x1C */
class CCom {
public:
    CCom(CPlayer *player);
    void wander(CPlayer *player);
    void run(CPlayer *player);
    void update(CPlayer *player);
    void steer(CPlayer *player); /* back to the middle of the road */
    bool avoid(CPlayer *player); /* false: there is nothing in its way */

    CCountDown m_turn;  /* 0x00 until it picks another direction */
    CCountDown m_blind; /* 0x04 it sees no obstacles (never counted down) */
    CCountDown m_rush;  /* 0x08 it runs at full speed (never counted down) */
    CCountDown m_tire;  /* 0x0C until it gives up */
    bool m_tireF;       /* 0x10 */
    float m_dirX;       /* 0x14 */
    float m_level;      /* 0x18 0.25 to 1.0 by the difficulty */
};

void ComUpdate(CPlayer *player);

} // namespace m605

#endif
