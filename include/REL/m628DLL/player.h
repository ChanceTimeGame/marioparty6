/* player.h -- m628::CPlayer (act_player.cpp): one of the three players that run from the light. Size 0xDC */
#ifndef M628DLL_PLAYER_H
#define M628DLL_PLAYER_H

#include "REL/m628DLL/event_hm.h"
#include "REL/m628DLL/game_object.h"
#include "REL/m628DLL/model.h"

namespace m628 {

class CPlayer : public CGameObj {
public:
    CPlayer(int playerNo, int no);
    virtual ~CPlayer();
    virtual void on_update();

    Vec getPos() { return m_pos; }
    const bool isDead() const { return m_deadF; }

public:
    u8 m_10[0x28];
    Vec m_pos; /* 0x38 */
    u8 m_44[0x34];
    bool m_deadF;  /* 0x78 */
    bool m_readyF; /* 0x79 */
    u8 m_7A[0x62];
};

} // namespace m628

#endif
