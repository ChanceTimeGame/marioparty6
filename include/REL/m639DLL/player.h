/* player.h -- m639::CPlayer (player.cpp): a player on its machine. Size 0x98. */
#ifndef M639DLL_PLAYER_H
#define M639DLL_PLAYER_H

#include "REL/m639DLL/game_object.h"
#include "REL/m639DLL/p_chara.h"

namespace m639 {

class CPlayer : public CPlayerChara, public CGameObj {
public:
    static void Create();
    static void StartAll();
    static void FinishAll();
    static void ResultAll();
    static int GetCharNo(int id);
    void setPower(float power); /* -1 to 1 */
};

} // namespace m639

#endif
