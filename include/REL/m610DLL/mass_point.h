/* mass_point.h -- m610::CMassPoint (mass_point.cpp): a point that moves by Verlet integration: its velocity is the way
 * from its old place to its present one. Size 0x2C. The names are guesses. */
#ifndef M610DLL_MASS_POINT_H
#define M610DLL_MASS_POINT_H

#include "REL/m610DLL/vector3.h"

namespace m610 {

class CMassPoint {
public:
    CMassPoint() : m_mass(1.0f), m_invMass(1.0f) {}
    void setMass(real mass)
    {
        m_mass = mass;
        m_invMass = 1.0f / mass;
    }
    void setPos(const CVector3 &newPos);
    void damp(real rate);
    CVector3 getMove() const;
    CVector3 getVel(real time) const;
    void stop();
    void move();
    void update();

    const CVector3 &getPos() const { return m_pos; }
    const CVector3 &getPrev() const { return m_prev; }
    real getMass() const { return m_mass; }
    void push(const CVector3 &way)
    {
        CVector3 &pos = m_pos;
        pos += way * m_invMass;
    }

    CVector3 m_pos;   /* 0x00 */
    CVector3 m_prev;   /* 0x0C */
    CVector3 m_vel; /* 0x18 */
    real m_mass;      /* 0x24 */
    real m_invMass;     /* 0x28 1 divided by the mass */
};

} // namespace m610

#endif
