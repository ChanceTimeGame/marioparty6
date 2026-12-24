/* point_mass.cpp -- a point that moves by Verlet integration. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/point_mass.h"

namespace m610 {

void CPointMass::setPos(const CVector3 &pos)
{
    CVector3 &self = *this;
    m_old += self - pos;
    self = pos;
}

void CPointMass::addDamping(real rate)
{
    CVector3 &self = *this;
    self -= getMove() * rate;
}

CVector3 CPointMass::getMove() const
{
    const CVector3 &self = *this;
    return self - m_old;
}

CVector3 CPointMass::getVel(real time) const
{
    return getMove() / time;
}

void CPointMass::stop()
{
    const CVector3 &self = *this;
    m_old = self;
    m_accel.clear();
}

void CPointMass::move()
{
    CVector3 &self = *this;
    self += m_accel;
}

void CPointMass::update()
{
    CVector3 &self = *this;
    m_accel = self - m_old;
    m_accel *= 0.9999f;
    m_old = self;
}

} // namespace m610
