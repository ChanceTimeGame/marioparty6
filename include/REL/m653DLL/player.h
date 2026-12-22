/* player.h -- m653::CPlayer (player.cpp): a player's cart, its wheels, its driver and its smoke. Size 0x138 */
#ifndef M653DLL_PLAYER_H
#define M653DLL_PLAYER_H

#include "REL/m653DLL/cart.h"
#include "REL/m653DLL/com.h"
#include "REL/m653DLL/ctrl_point.h"
#include "REL/m653DLL/effect.h"
#include "REL/m653DLL/event_hm.h"
#include "REL/m653DLL/game_object.h"
#include "REL/m653DLL/model.h"
#include "REL/m653DLL/p_info.h"
#include <memory>

namespace m653 {

/* sets the empty functions around the update of the players */
void PlayerInit();

class CPlayer : public CGameObj {
public:
    enum { WHEEL_NUM = 6 };

    /* the player owns all of them */
    CPlayer(CModel *body, CModel *wheel, CCartWork *work, CPlayerInfo *info, CSmoke *smoke);
    void getPos(Vec *pos) const;
    void getFront(Vec *front) const;
    void getSide(Vec *side) const;
    void stop(); /* nothing */
    bool isDead() const;
    void setPos(const Vec &pos);
    virtual void on_update();
    void setIntroMtx(Mtx mtx);
    void move(float left, float right); /* the speeds of the two sides, -1 to 1 */
    virtual ~CPlayer();

private:
    void updateMtx();
    void updateModel();
    void onStart(const CEvent *event);
    void onFinish(const CEvent *event);
    void updateInput();
    void updateCom(); /* com.cpp */

    bool m_playF;                             /* 0x010 */
    bool m_fallSeF;                           /* 0x011 */
    Mtx m_mtx;                                /* 0x014 */
    float m_leftSpeed;                        /* 0x044 */
    float m_rightSpeed;                       /* 0x048 */
    float m_leftAngle;                        /* 0x04C the wheels' angles, degrees */
    float m_rightAngle;                       /* 0x050 */
    CCtrlPoint m_point[WHEEL_NUM];            /* 0x054 */
    std::auto_ptr<CModel> m_body;             /* 0x0FC */
    std::auto_ptr<CModel> m_wheel[WHEEL_NUM]; /* 0x100 the last three are on the right */
    std::auto_ptr<CCartWork> m_work;          /* 0x118 NULL */
    std::auto_ptr<CPlayerInfo> m_info;        /* 0x11C */
    std::auto_ptr<CModel> m_driver;           /* 0x120 */
    std::auto_ptr<CCart> m_cart;              /* 0x124 */
    CEventHM m_event;                         /* 0x128 */
    std::auto_ptr<CCom> m_com;                /* 0x130 */
    std::auto_ptr<CSmoke> m_smoke;            /* 0x134 */
};

} // namespace m653

#endif
