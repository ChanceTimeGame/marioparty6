/* player.h -- m672::CPlayer (player.cpp) */
#ifndef M672DLL_PLAYER_H
#define M672DLL_PLAYER_H

#include "REL/m672DLL/com.h"
#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/model.h"

namespace m672 {

/* Size 0xB0 */
class CPlayer : public CGameObj, public CModel {
public:
    CPlayer(int no, const Vec *pos);
    virtual ~CPlayer();
    virtual void on_update();

    int getNo() const { return m_no; }
    MGPLAYER *getPlayer() { return m_player; }
    Vec getPos() const { return m_pos; }

    int m_no;           /* 0x14 */
    MGPLAYER *m_player; /* 0x18 */
    int m_1C;           /* 0x1C */
    Vec m_pos;          /* 0x20 */
    int m_2C[7];        /* 0x2C */
    bool m_deadF;       /* 0x48 */
    int m_4C[2];        /* 0x4C */
    bool m_endF;        /* 0x54 */
    int m_58[22];       /* 0x58 */
};

} // namespace m672

#endif
