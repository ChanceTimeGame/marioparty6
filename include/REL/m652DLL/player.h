/* player.h -- m652::CPlayer: only what the other files use; its own file is not decompiled yet. */
#ifndef M652DLL_PLAYER_H
#define M652DLL_PLAYER_H

#include "REL/m652DLL/p_info.h"

namespace m652 {

class CPlayer : public CPlayerInfo {
public:
    static void Create();
    static void StartAll();
    static void FinishAll();
    static void ResultAll();
    static int GetGoalNum();
    bool isGround();
    bool isWall();
    void startCarry();
    void setHookPos(const Vec *pos);
    void endCarry();
    bool isLane() { return m_laneF; }
    bool isGoal() { return m_goalF; }

    u8 pad4[0x3C - 4];
    u16 m_camBit;       /* 0x3C */
    MGPLAYER *m_player; /* 0x40 */
    bool m_deadF : 1;     /* 0x44 */
    bool m_goalF : 1;
    bool m_flag20 : 1;
    bool m_laneF : 1;
    Vec m_pos;          /* 0x48 */
};

} // namespace m652

#endif
