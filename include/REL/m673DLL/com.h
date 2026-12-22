/* com.h -- m673::CCom (com.cpp): what moves a player: CComHuman, the pad; CComPlayer, the computer. */
#ifndef M673DLL_COM_H
#define M673DLL_COM_H

#include "REL/m673DLL/com_pad.h"

namespace m673 {

class CPlayer;

/* Size 0x44 */
class CCom {
public:
    CCom(CPlayer *player);
    virtual ~CCom();
    virtual void on_update(Vec *dir) = 0;
    virtual void on_start() {}
    void update();

    Vec m_dir;         /* 0x04 */
    Vec m_10;          /* 0x10 */
    CPlayer *m_player; /* 0x1C */
    CComPad m_pad;     /* 0x20 */
};

/* Size 0x48 */
class CComHuman : public CCom {
public:
    CComHuman(CPlayer *player);
    virtual ~CComHuman();
    virtual void on_update(Vec *dir);

    int m_padNo; /* 0x44 */
};

/* Size 0x88 */
class CComPlayer : public CCom {
public:
    CComPlayer(CPlayer *player, int level);
    virtual ~CComPlayer();
    virtual void on_update(Vec *dir);

    u8 m_work[0x44]; /* 0x44 */
};

} // namespace m673

#endif
