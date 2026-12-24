/* com.h -- m623::CCom (com.cpp): a computer player's stick. The names are guesses. */
#ifndef M623DLL_COM_H
#define M623DLL_COM_H

#include "REL/m623DLL/game.h"

namespace m623 {

class CPlayer;

/* Size 0x40 */
class CCom {
public:
    CCom();
    ~CCom();
    void find(int no, const Vec *pos);
    void avoidTogezo(const Vec *pos, int dif);
    void goCoin(const Vec *pos, int dif);
    void update(CPlayer *player);

    Vec m_stick;       /* 0x00 x to the side, z along the course */
    Vec m_smooth;      /* 0x0C the stick that the player gets */
    Vec m_coinPos;     /* 0x18 the nearest of each */
    Vec m_togezoPos;   /* 0x24 */
    bool m_coinF;      /* 0x30 */
    bool m_togezoF;    /* 0x31 */
    int m_time;        /* 0x34 frames until the next choice */
    float m_randZ;     /* 0x38 */
    float m_randX;     /* 0x3C */
};

} // namespace m623

#endif
