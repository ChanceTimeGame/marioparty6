/* spring.cpp -- keeps two points at a distance. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/spring.h"

namespace m610 {

CSpring::CSpring(CMassPoint *a, CMassPoint *b) : m_a(a), m_b(b)
{
    m_length = getLength();
}

double CSpring::getLength() const
{
    return (m_a->m_pos - m_b->m_pos).length();
}

void CSpring::update()
{
    CVector3 way = m_a->m_pos - m_b->m_pos;
    real length = way.length();
    real massA = m_a->getMass();
    real massB = m_b->getMass();
    real rate = 1.0f / (massA + massB);
    massA *= rate;
    massB *= rate;
    m_a->push(way * (m_length - length) * 0.0005f * massB);
    m_b->push(way * (length - m_length) * 0.0005f * massA);
}

} // namespace m610
