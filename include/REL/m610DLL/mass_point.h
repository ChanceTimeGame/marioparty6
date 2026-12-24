/* mass_point.h -- m610::CMassPoint: a point whose speed is what it moved by in the last frame; CSpring: holds two of
 * them at their first distance. The names are guesses. */
#ifndef M610DLL_MASS_POINT_H
#define M610DLL_MASS_POINT_H

#include "REL/m610DLL/game.h"

namespace m610 {

/* Size 0x2C */
class CMassPoint {
public:
    CMassPoint() : m_mass(1.0f), m_invMass(1.0f) {}
    void damp(float rate); /* takes that part of its speed */
    Vec getMove() const;   /* since the last frame */
    void stop();
    void move();   /* by its speed */
    void update(); /* its speed from its move */
    void setMass(float mass)
    {
        m_mass = mass;
        m_invMass = 1.0f / mass;
    }

    Vec m_pos;       /* 0x00 */
    Vec m_prev;      /* 0x0C */
    Vec m_vel;       /* 0x18 */
    float m_mass;    /* 0x24 */
    float m_invMass; /* 0x28 */
};

/* Size 0xC */
class CSpring {
public:
    CSpring(CMassPoint *a, CMassPoint *b);
    float getLength() const;
    void update();

    CMassPoint *m_a; /* 0x0 */
    CMassPoint *m_b; /* 0x4 */
    float m_length;  /* 0x8 */
};

} // namespace m610

#endif
