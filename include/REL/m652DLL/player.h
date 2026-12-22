/* player.h -- m652::CPlayer (player.cpp): a player on its lane, and the calls to both players. Size 0xA0. */
#ifndef M652DLL_PLAYER_H
#define M652DLL_PLAYER_H

#include "REL/m652DLL/chara_motion.h"
#include "REL/m652DLL/com.h"
#include "REL/m652DLL/ctrl_point.h"
#include "REL/m652DLL/game_object.h"
#include "REL/m652DLL/p_info.h"
#include "game/actman.h"
#include <memory>
#include <vector>

namespace m652 {

class CPlayer : public CPlayerInfo, public CCharaMotion, public CGameObj {
public:
    typedef void (CPlayer::*ProcFunc)();

    static void Create();
    static void StartAll();
    static void FinishAll();
    static void ResultAll();
    static bool IsIdleAll();
    void procIdle();
    static int GetGoalNum();
    static void CallAll(ProcFunc proc);

    CPlayer(int playerNo, int no, const Vec *pos);
    virtual ~CPlayer();
    virtual void on_update();
    void start();
    void procPlay();
    bool checkFall();
    u32 getColCode();
    void checkLane();
    bool checkGoal();
    void fall();
    void procFall();
    void procLand();
    void finish();
    void goal();
    void procGoal();
    void turn();
    void procTurn();
    void result();
    void updatePos();
    bool isGround();
    bool isWall();
    void showShadow();
    void hideShadow();
    void updateShadow();
    void setVisible(bool visibleF);
    void startCarry();
    void procCarry();
    void setHookPos(const Vec *pos);
    void endCarry();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;           /* 0x2C */
    int m_no;                  /* 0x38 its lane at the start */
    const u16 m_camBit;        /* 0x3C */
    MGPLAYER *m_player;        /* 0x40 */
    bool m_deadF : 1;          /* 0x44 it falls or is carried back */
    bool m_finishF : 1;        /* the game is over */
    bool m_goalF : 1;          /* it has reached the goal */
    bool m_laneF : 1;          /* it has reached the second lane */
    Vec m_pos;                 /* 0x48 */
    Vec m_vel;                 /* 0x54 */
    float m_rotY;              /* 0x60 */
    CCtrlPoint m_camPoint;     /* 0x64 what the camera shows */
    CCtrlPoint m_shadowPoint;  /* 0x80 for the shadow camera */
    std::auto_ptr<CCom> m_com; /* 0x9C */
};

} // namespace m652

#endif
