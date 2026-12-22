/* com.h -- com.cpp: m639::CCom, what turns a player's handle; CComNone, for a human player; CComPlayer, the computer
 * player. The names are guesses. */
#ifndef M639DLL_COM_H
#define M639DLL_COM_H

#include "REL/m639DLL/game.h"

namespace m639 {

class CPlayer;

/* Size 0x8 */
class CCom {
public:
    CCom(CPlayer *player) : m_player(player) {}
    virtual ~CCom() {}
    virtual void on_start() {}
    virtual void on_update() = 0;

    CPlayer *m_player; /* 0x4 */
};

/* the two triggers. Size 0x8 */
class CComNone : public CCom {
public:
    CComNone(CPlayer *player) : CCom(player) {}
    virtual ~CComNone();
    virtual void on_update();
};

/* Size 0x10 */
class CComPlayer : public CCom {
public:
    CComPlayer(CPlayer *player);
    virtual ~CComPlayer();
    virtual void on_start();
    virtual void on_update();

    int m_level;   /* 0x8 the computer level */
    float m_angle; /* 0xC of the wave it moves in */
};

} // namespace m639

#endif
