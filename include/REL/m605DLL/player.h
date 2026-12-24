/* player.h -- m605::CPlayer (player.cpp): a player who runs before the ball. */
#ifndef M605DLL_PLAYER_H
#define M605DLL_PLAYER_H

#include "REL/m605DLL/ctrl_point.h"
#include "REL/m605DLL/event_hm.h"
#include "REL/m605DLL/game_object.h"
#include "REL/m605DLL/tri_colli.h"
#include "REL/m605DLL/p_chara.h"
#include "REL/m605DLL/sphere.h"
#include <memory>

namespace m605 {

class CState;

/* Size 0xB8 */
class CPlayer : public CGameObj {
public:
    CPlayer(CPlayerChara *chara, CTriColli *colli, int playerNo);
    virtual ~CPlayer();
    virtual void on_update();
    void setState(CState *state);
    void setMotion(unsigned int dataNum, bool loopF); /* hands over to it, once the present one is over if it is the same */
    static bool IsAllDead();
    static bool IsGoal();
    static void SetWinner();
    bool isGround() const { return m_groundF | m_slopeF; }

    int m_playerNo;                       /* 0x10 */
    u8 m_groundF : 1;                     /* 0x14 */
    u8 m_slopeF : 1;                      /* 0x14 */
    u8 m_flag20 : 1;
    u8 m_goalF : 1; /* it stands at its place in the goal */
    u8 m_jumpF : 1;
    u8 m_flag04 : 1;
    float m_goalX;                        /* 0x18 */
    int m_unk1C;
    float m_rot;                          /* 0x20 */
    float m_rotTo;                        /* 0x24 */
    CSphere m_pos;                        /* 0x28 */
    Vec m_prevPos;                        /* 0x38 */
    CCtrlPoint m_point;                   /* 0x44 */
    int m_unk60[4];
    Vec m_dir;                            /* 0x70 the stick */
    Vec m_vel;                            /* 0x7C */
    Vec m_push;                           /* 0x88 */
    CEventHM m_event1;                    /* 0x94 */
    CEventHM m_event0;                    /* 0x9C */
    unsigned int m_motion;                /* 0xA4 */
    std::auto_ptr<CState> m_state;        /* 0xA8 */
    std::auto_ptr<CPlayerChara> m_chara;  /* 0xAC */
    std::auto_ptr<CTriColli> m_colli;     /* 0xB0 */
    int m_unkB4;
};

} // namespace m605

#endif
