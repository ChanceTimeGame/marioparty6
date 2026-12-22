/* player.h -- m654::CPlayer (player.cpp). Size 0x74 */
#ifndef M654DLL_PLAYER_H
#define M654DLL_PLAYER_H

#include "REL/m654DLL/event.h"
#include "REL/m654DLL/game.h"
#include "REL/m654DLL/game_object.h"
#include "REL/m654DLL/input.h"
#include "REL/m654DLL/chara_motion.h"
#include "REL/m654DLL/p_info.h"
#include <memory>
#include <vector>

namespace m654 {

class CScore;

/* where a player waits, and the two points of its way into the game */
struct CPlayerPos {
    Vec start;
    Vec path[2];
};

class CPlayer : public CPlayerInfo, public CCharaMotion /* 0x04 */, public CGameObj /* 0x18 */, public CEventListener /* 0x28 */ {
public:
    typedef void (CPlayer::*ProcFunc)();
    enum { entry_num = 2 };

    static void Create();
    static void EnterAll(int no);
    static void StartAll();
    static bool IsIdleAll();
    void procIdle() {}
    static void FinishAll();
    static void ResultAll();
    static int GetClearNum();
    CPlayer(int no, const CPlayerPos *pos);
    virtual ~CPlayer();
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    void enter();
    void procEnter();
    void enterStage();
    void procEnterStage();
    void start();
    void procPlay();
    void addPoint();
    void miss();
    void procMiss();
    void procMissWait();
    void procStun();
    void finish();
    void startResult();
    void procResultWalk();
    void procResultTurn();
    void result();
    void updatePos();
    bool isGround();
    void setDisp(bool on);
    void setShadow(bool on);
    static int NarrowHook(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
    bool isProc(ProcFunc proc) { return m_proc == proc; }
    void setProc(ProcFunc proc) { m_proc = proc; }

    static std::vector<CPlayer *> sm_players;

    /* 0x2C vptr */
    ProcFunc m_proc;               /* 0x30 */
    MGPLAYER *m_mp;                /* 0x3C */
    u8 m_despawnF : 1;             /* 0x40 the MGPLAYER is away */
    u8 m_pushF : 1;                /* the actors touched in this frame */
    u8 m_turnF : 1;                /* this player gives way when the actors touch */
    u8 m_finishF : 1;
    u8 m_clearF : 1;               /* all the points are made */
    CScore *m_score;               /* 0x44 */
    std::vector<Vec> m_path;       /* 0x48 */
    Vec m_pos;                     /* 0x54 */
    Vec m_vel;                     /* 0x60 */
    float m_rotY;                  /* 0x6C */
    std::auto_ptr<CInput> m_input; /* 0x70 */
};

} // namespace m654

#endif
