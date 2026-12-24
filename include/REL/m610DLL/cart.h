/* cart.h -- m610::CCart (cart.cpp): the motion of a player's vehicle: a box of eight points held together by springs,
 * driven at its two sides. Size 0x1FC. */
#ifndef M610DLL_CART_H
#define M610DLL_CART_H

#include "REL/m610DLL/hit.h"
#include "REL/m610DLL/lerp.h"
#include "REL/m610DLL/mass_point.h"
#include "REL/m610DLL/spring.h"
#include "REL/m610DLL/p_info.h"
#include "REL/m610DLL/tri_colli.h"
#include <map>
#include <vector>

namespace m610 {

class CCart {
public:
    /* the first four are on the ground: left front, right front, left back, right back; the others are over them */
    enum { POINT_NUM = 8, GROUND_NUM = 4 };

    CCart(CTriColli *colli, CPlayerInfo *info);
    void push(const CSphere *sphere);
    void hitCapsule(const Vec *a, const Vec *b, float radius);
    void hit(CCart *other);
    void hitWall();
    void resetHeight();
    void setPos(const Vec &pos);
    void updateAxis();
    void unk89A4(); /* nothing */
    void move();
    void drawSpring();
    void setRumble(int type);
    void updateRumble();
    void update();
    int checkFloor(const Vec *from, const Vec *to, Vec *push);
    void hitFloor();
    static void SetSpeed(CMassPoint &point, const CVector3 &dir, float speed);
    void addLeftSpeed(float speed);
    void addRightSpeed(float speed);
    void stop();
    void damp(float rate);
    void playFallSe();
    void playSe(int se);
    void setEngine(float pitch);
    void stopEngine();
    bool isSpin() const { return m_spinF; }
    void getMtx(Mtx mtx);
    void getPos(Vec *pos);

    CMassPoint m_point[POINT_NUM];   /* 0x000 */
    bool m_groundF[GROUND_NUM];      /* 0x160 the point is off the ground */
    bool m_spinF;                    /* 0x164 */
    std::vector<CSpring> m_spring;   /* 0x168 */
    CTriColli *m_colli;              /* 0x174 */
    CPlayerInfo *m_info;             /* 0x178 */
    int m_rumble;                    /* 0x17C the wanted rumble, -1 for none */
    int m_rumbleOld;                 /* 0x180 */
    CHitObj m_hit;                   /* 0x184 */
    CVector3 m_side;                 /* 0x1A4 */
    CVector3 m_up;                   /* 0x1B0 */
    CVector3 m_front;                /* 0x1BC */
    float m_spin;                    /* 0x1C8 */
    CLerp<float> m_spinLerp;         /* 0x1CC */
    std::map<int, int> m_seList;     /* 0x1E0 the number of each sound effect that was played */
    int m_engineMuteF;               /* 0x1F0 */
    int m_engineSe;                  /* 0x1F4 */
    int m_unk1F8;                    /* 0x1F8 -1 */
};

} // namespace m610

#endif
