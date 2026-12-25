/* player.h -- m677::CPlayer (player.cpp): the player's character. */
#ifndef M677DLL_PLAYER_H
#define M677DLL_PLAYER_H

#include "REL/m677DLL/p_chara.h"
#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/event_hm.h"
#include "REL/m677DLL/singleton.h"

namespace m677 {

class CPlayer : public CSingleton<CPlayer>, public CPlayerChara, public CGameObj, public CEventHM {
public:
    void setChargeEffect(float level);
    void movePlace(int dir);
    void decide();
    Vec &getPos() { return m_pos; }
    void procIdle();
    void setIdle() { m_proc = &CPlayer::procIdle; }

    typedef void (CPlayer::*ProcFunc)();
    ProcFunc m_proc; /* 0x38 */
    Vec m_pos;       /* 0x44 */
};

} // namespace m677

#endif
