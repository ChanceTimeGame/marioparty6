/* body.h -- m623::CBody (body.cpp): what moves a player: a sphere on the course. The names are guesses. */
#ifndef M623DLL_BODY_H
#define M623DLL_BODY_H

#include "REL/m623DLL/game_object.h"
#include "REL/m623DLL/sphere.h"
#include "REL/m623DLL/tri_colli.h"
#include <memory>

namespace m623 {

/* Size 0x5C */
class CBody : public CGameObj {
public:
    typedef void (CBody::*MoveFunc)(float x, float y);

    CBody(bool soloF);
    virtual ~CBody();
    virtual void on_update();
    void setPos(const Vec *pos);
    void move(float x, float y); /* the stick */
    void jump();                 /* off the course */
    static void Push(CBody *a, CBody *b);
    const Vec &getPos() const { return m_sphere.m_pos; }
    const Vec &getMove() const { return m_move; }
    float getStick() const { return m_stick; }

private:
    void moveSolo(float x, float y);
    void moveTeam(float x, float y);
    void collide();

    MoveFunc m_proc;                  /* 0x10 */
    std::auto_ptr<CTriColli> m_colli; /* 0x1C */
    CSphere m_sphere;                 /* 0x20 */
    Vec m_prevPos;                    /* 0x30 */
    Vec m_vel;                        /* 0x3C */
    Vec m_move;                       /* 0x48 from the frame before */
    bool m_jumpF;                     /* 0x54 */
    bool m_soloF;                     /* 0x55 */
    float m_stick;                    /* 0x58 */
};

} // namespace m623

#endif
