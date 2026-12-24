/* point_mass.h -- m610::CPointMass (point_mass.cpp): a point that moves by Verlet integration: its velocity is the way
 * from its old place to its present one. Size 0x2C. The names are guesses. */
#ifndef M610DLL_POINT_MASS_H
#define M610DLL_POINT_MASS_H

#include "REL/m610DLL/vector3.h"

namespace m610 {

class CPointMass : public CVector3 {
public:
    void setPos(const CVector3 &pos);
    void addDamping(real rate);
    CVector3 getMove() const;
    CVector3 getVel(real time) const;
    void stop();
    void move();
    void update();

    real getMass() const { return m_mass; }
    void push(const CVector3 &way)
    {
        CVector3 &self = *this;
        self += way * m_stiff;
    }

    CVector3 m_old;   /* 0x0C */
    CVector3 m_accel; /* 0x18 */
    real m_mass;      /* 0x24 */
    real m_stiff;     /* 0x28 how much of a rod's pull it follows */
};

} // namespace m610

#endif
