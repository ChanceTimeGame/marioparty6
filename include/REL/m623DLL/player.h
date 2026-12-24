/* player.h -- m623::CPlayer (player.cpp): the names are guesses. */
#ifndef M623DLL_PLAYER_H
#define M623DLL_PLAYER_H

#include "REL/m623DLL/body.h"
#include "REL/m623DLL/com.h"
#include "REL/m623DLL/ctrl_point.h"
#include "REL/m623DLL/game_object.h"
#include "REL/m623DLL/lerp.h"
#include "REL/m623DLL/p_chara.h"
#include "REL/m623DLL/shadow.h"
#include <memory>

namespace m623 {

/* Size 0x90 */
class CPlayer : public CGameObj {
public:
    CPlayer(int playerNo, int charNo, int no); /* no: 0 is the player who is alone */
    virtual ~CPlayer();
    virtual void on_update();
    void updateCom(); /* com.cpp */
    void updateModel();
    void move(float x, float y);
    void updateHit();
    void die();
    static void PostUpdate();

    CPlayerInfo m_info;                   /* 0x10 */
    int m_side;                           /* 0x14 0: alone, 1: the three */
    bool m_dieF;                          /* 0x18 */
    int m_stun;                           /* 0x1C frames */
    std::auto_ptr<CBody> m_body;          /* 0x20 */
    std::auto_ptr<CPlayerChara> m_chara;  /* 0x24 */
    std::auto_ptr<CModel> m_board;        /* 0x28 */
    CCtrlPoint m_point;                   /* 0x2C */
    CCtrlPoint m_pointHigh;               /* 0x48 */
    CLerp<float> m_shake;                 /* 0x64 */
    std::auto_ptr<CCom> m_com;            /* 0x78 */
    CShadow *m_shadow;                    /* 0x7C */
    float m_rotY;                         /* 0x80 */
    float m_goalRotY;                     /* 0x84 */
    int m_seNo;                           /* 0x88 */
    float m_motRate;                      /* 0x8C */
};

extern CPlayer *g_player[3];

} // namespace m623

#endif
