/* player.h -- m655::CPlayer (player.cpp): a player, which chooses a rope and swings from it onto the stage, and the calls to
 * both players. Size 0xE0. */
#ifndef M655DLL_PLAYER_H
#define M655DLL_PLAYER_H

#include "REL/m655DLL/cangle.h"
#include "REL/m655DLL/com.h"
#include "REL/m655DLL/ctrl_point.h"
#include "REL/m655DLL/event.h"
#include "REL/m655DLL/game_object.h"
#include "REL/m655DLL/icon.h"
#include "REL/m655DLL/lerp.h"
#include "REL/m655DLL/p_chara.h"
#include "REL/m655DLL/sphere.h"
#include <memory>
#include <vector>

namespace m655 {

class CPlayer : public CPlayerChara, public CGameObj, public CEventListener {
public:
    typedef void (CPlayer::*ProcFunc)();

    static void Create();
    static void SelectAll();
    static void StartAll();
    static bool IsIdleAll();
    static void ResultAll();
    static int GetReadyNum();
    static int GetLandNum();
    static int GetRandomNo(); /* a player that has chosen its rope, -1 when it is too early or too late for one */
    static CPlayer *GetPlayer(int no);
    static int GetSpheres(std::vector<CSphere *> &list);
    static void Push(CPlayer *a, CPlayer *b);

    CPlayer(int playerNo, int no, const Vec *pos);
    virtual ~CPlayer();
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    void start();
    void stop();
    void updateModel();
    void procIdle();
    void movePlace(int dir);
    void procSelect();
    void decide();
    void procWalk();
    void procTurn();
    void procWait();
    void jump();
    void procJump();
    void procSwing();
    void procLand();
    void procLandEnd();
    void procFall();
    void respawn();
    void setHookPos(const Vec *pos);
    void startLand();
    Vec *getHandPos(Vec *pos);
    void holdRope(bool fixF, float rate); /* fixF: the rope comes to the player, not the player to the rope */
    bool getLandPos(Vec *pos);            /* where a player that falls now lands */
    void result();
    void initMotion();
    Vec getPos() const { return m_sphere.getPos(); }
    bool isProc(ProcFunc proc) { return m_proc == proc; }
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;             /* 0x34 */
    int m_no;                    /* 0x40 */
    float m_height;              /* 0x44 */
    u8 m_decideF : 1;            /* 0x48 the rope is chosen */
    u8 m_landF : 1;              /* it is on the stage */
    CSphere m_sphere;            /* 0x4C the position, and the radius for the other player */
    Vec m_vel;                   /* 0x5C */
    CAngle<float> m_rotY;        /* 0x68 */
    CAngle<float> m_rotX;        /* 0x78 */
    CLerp<float> m_hold;         /* 0x88 how much the rope is pulled to the hand */
    int m_place;                 /* 0x9C the number of its rope */
    std::auto_ptr<CIcon> m_icon; /* 0xA0 */
    CCtrlPoint m_shadowPoint;    /* 0xA4 */
    CCtrlPoint m_camPoint;       /* 0xC0 what the camera shows */
    std::auto_ptr<CCom> m_com;   /* 0xDC */
};

} // namespace m655

#endif
