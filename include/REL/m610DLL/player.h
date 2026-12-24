/* player.h -- m610::CPlayer (player.cpp): a player's cart, its wheels, its driver and its smoke. Size 0x13C */
#ifndef M610DLL_PLAYER_H
#define M610DLL_PLAYER_H

#include "REL/m610DLL/cart.h"
#include "REL/m610DLL/tri_colli.h"
#include "REL/m610DLL/ctrl_point.h"
#include "REL/m610DLL/effect.h"
#include "REL/m610DLL/event_hm.h"
#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/model.h"
#include "REL/m610DLL/p_info.h"
#include <memory>

namespace m610 {

class CCom; /* com.h; player.cpp does not know its size (retail): it frees a CCom without its destructor */

/* sets the empty functions around the update of the players */
void PlayerInit();

class CPlayer : public CGameObj {
public:
    enum { WHEEL_NUM = 6 };

    /* the player owns all of them */
    CPlayer(CModel *body, CModel *wheel, CTriColli *colli, CPlayerInfo *info, CSmoke *smoke);
    bool isGoal(); /* true for ever when it has been there */
    void getPos(Vec *pos) const;
    void getFront(Vec *front) const;
    void getSide(Vec *side) const;
    void stop();
    void setPos(const Vec &pos);
    virtual void on_update();
    void move(float left, float right); /* the speeds of the two sides, -1 to 1 */
    virtual ~CPlayer();

private:
    void updateMtx();
    void updateModel();
    void updateSmoke();
    void onStart(const CEvent *event);
    void onFinish(const CEvent *event);
    bool turnFront();
    void updateInput();
    void updateCom(); /* com.cpp */

    bool m_playF;                             /* 0x010 */
    bool m_goalF;                             /* 0x011 */
    int m_introTime;                          /* 0x014 frames */
    Mtx m_mtx;                                /* 0x018 */
    float m_leftSpeed;                        /* 0x048 */
    float m_rightSpeed;                       /* 0x04C */
    float m_leftAngle;                        /* 0x050 the wheels' angles, degrees */
    float m_rightAngle;                       /* 0x054 */
    CCtrlPoint m_point[WHEEL_NUM];            /* 0x058 */
    std::auto_ptr<CModel> m_body;             /* 0x100 */
    std::auto_ptr<CModel> m_wheel[WHEEL_NUM]; /* 0x104 the last three are on the right */
    std::auto_ptr<CTriColli> m_colli;         /* 0x11C */
    std::auto_ptr<CPlayerInfo> m_info;        /* 0x120 */
    std::auto_ptr<CModel> m_driver;           /* 0x124 */
    std::auto_ptr<CCart> m_cart;              /* 0x128 */
    CEventHM m_event;                         /* 0x12C */
    std::auto_ptr<CCom> m_com;                /* 0x134 */
    std::auto_ptr<CSmoke> m_smoke;            /* 0x138 */
};

} // namespace m610

#endif
