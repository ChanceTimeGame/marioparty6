/* rod.cpp -- keeps two points at a distance. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/rod.h"

namespace m610 {

CRod::CRod(CPointMass *a, CPointMass *b) : m_a(a), m_b(b)
{
    m_length = getDistance();
}

double CRod::getDistance() const
{
    return (*m_a - *m_b).length();
}

void CRod::update()
{
    CVector3 way = *m_a - *m_b;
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
