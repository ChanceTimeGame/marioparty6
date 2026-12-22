/* com.h -- com.cpp: m652::CCom, what steers a player; CComNone, for a human player; CComPlayer, the computer player.
 * The names are guesses. */
#ifndef M652DLL_COM_H
#define M652DLL_COM_H

#include "REL/m652DLL/game.h"
#include "REL/m652DLL/com_pad.h"
#include "REL/m652DLL/util.h"
#include <vector>

namespace m652 {

class CPlayer;

/* Size 0x8 */
class CCom {
public:
    CCom(CPlayer *player) : m_player(player) {}
    virtual ~CCom() {}
    virtual void on_start() {} /* back on the course after a fall */
    virtual void on_update() = 0;

    CPlayer *m_player; /* 0x4 */
};

/* Size 0x8 */
class CComNone : public CCom {
public:
    CComNone(CPlayer *player) : CCom(player) {}
    virtual ~CComNone();
    virtual void on_update() {}
};

/* a place where the computer player walks straight off the platform. Size 0x10 */
struct CComFall {
    int area; /* 0x0 */
    int step; /* 0x4 */
    int next; /* 0x8 the step after it */
    float z;  /* 0xC where it ends */
};

/* Size 0x58 */
class CComPlayer : public CCom {
public:
    CComPlayer(CPlayer *player);
    virtual ~CComPlayer();
    virtual void on_start();
    void setWait();
    virtual void on_update();
    void getMove(const Vec *pos, Vec *move);     /* to the next point of the course */
    bool moveTo(const Vec *pos, float speed); /* true when it is there */

    int m_level;                  /* 0x08 the computer level, raised by falls */
    int m_startNum;               /* 0x0C */
    int m_area;                   /* 0x10 */
    int m_step;                   /* 0x14 */
    float m_range;                /* 0x18 how near a point has to be, in metres */
    CCountDown m_jumpWait;        /* 0x1C */
    CCountDown m_wait;            /* 0x20 */
    u8 m_groundF : 1;             /* 0x24 */
    std::vector<CComFall> m_fall; /* 0x28 */
    CComPad m_pad;                /* 0x34 */
};

} // namespace m652

#endif
