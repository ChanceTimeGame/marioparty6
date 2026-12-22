/* cart.h -- m653::CCart (cart.cpp): the motion of a player's cart: its two sides are driven on their own, and it is
 * pushed by the other cart, falls off the field and has the sound of an engine. Size 0xF0 */
#ifndef M653DLL_CART_H
#define M653DLL_CART_H

#include "REL/m653DLL/ctrl_point.h"
#include "REL/m653DLL/hit.h"
#include "REL/m653DLL/p_info.h"
#include <map>

namespace m653 {

/* nothing makes one */
struct CCartWork {
    int m_unk0;
};

class CCart {
public:
    CCart(CCartWork *work, CPlayerInfo *info);
    void push(const CSphere *sphere);
    void hit(CCart *other);
    void setPos(const Vec &pos);
    void update();
    void setRumble(int type);
    void updateRumble();
    void addLeftSpeed(float speed);
    void addRightSpeed(float speed);
    void stop(); /* nothing */
    void getMtx(Mtx mtx);
    void setMtx(Mtx mtx);
    void onFinish(); /* nothing */
    void playSe(int se);
    void setEngine(float pitch);
    void stopEngine();
    bool isFall() const { return m_fallF; }
    CHitObj &getHit() { return m_hit; }

    CCartWork *m_work;                 /* 0x00 NULL */
    CPlayerInfo *m_info;               /* 0x04 */
    int m_rumble;                      /* 0x08 the wanted rumble, -1 for none */
    int m_rumbleOld;                   /* 0x0C */
    CHitObj m_hit;                     /* 0x10 */
    CCtrlPoint m_point;                /* 0x30 */
    Mtx m_mtx;                         /* 0x4C */
    float m_angle;                     /* 0x7C degrees */
    Vec m_pos;                         /* 0x80 */
    float m_leftSpeed;                 /* 0x8C */
    float m_rightSpeed;                /* 0x90 */
    int m_unk94;                       /* 0x94 not used */
    bool m_fallF;                      /* 0x98 */
    Vec m_fallVel;                     /* 0x9C */
    Vec m_pushVel;                     /* 0xA8 */
    Quaternion m_rot;                  /* 0xB4 */
    Quaternion m_rotVel;               /* 0xC4 */
    std::map<int, int> m_seList;       /* 0xD4 the number of each sound effect that was played */
    int m_engineMuteF;                 /* 0xE4 */
    int m_engineSe;                    /* 0xE8 */
    int m_unkEC;                       /* 0xEC -1 */
};

} // namespace m653

#endif
