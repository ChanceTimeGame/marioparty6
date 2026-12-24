/* mass_point.cpp -- a point that moves by Verlet integration. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/mass_point.h"

namespace m610 {

void CMassPoint::setPos(const CVector3 &newPos)
{
    CVector3 &pos = m_pos;
    m_prev += pos - newPos;
    pos = newPos;
}

void CMassPoint::damp(real rate)
{
    CVector3 &pos = m_pos;
    pos -= getMove() * rate;
}

CVector3 CMassPoint::getMove() const
{
    const CVector3 &pos = m_pos;
    return pos - m_prev;
}

CVector3 CMassPoint::getVel(real time) const
{
    return getMove() / time;
}

void CMassPoint::stop()
{
    const CVector3 &pos = m_pos;
    m_prev = pos;
    m_vel.clear();
}

void CMassPoint::move()
{
    CVector3 &pos = m_pos;
    pos += m_vel;
}

void CMassPoint::update()
{
    CVector3 &pos = m_pos;
    m_vel = pos - m_prev;
    m_vel *= 0.9999f;
    m_prev = pos;
}

} // namespace m610
