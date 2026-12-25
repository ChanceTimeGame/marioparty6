#ifndef M677DLL_COM_H
#define M677DLL_COM_H

#include "REL/m677DLL/game.h"

namespace m677 {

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

/* Size 0x8 */
class CComHuman : public CCom {
public:
    CComHuman(CPlayer *player) : CCom(player) {}
    virtual ~CComHuman();
    virtual void on_update();
};

/* Size 0xC */
class CComPlayer : public CCom {
public:
    CComPlayer(CPlayer *player);
    virtual ~CComPlayer();
    virtual void on_start();
    virtual void on_update();

    int m_level; /* 0x8 */
};

} // namespace m677

#endif
