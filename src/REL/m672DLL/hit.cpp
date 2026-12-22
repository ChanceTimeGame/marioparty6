/* hit.cpp -- the places that hit a player */
#include "REL/m672DLL/hit.h"

namespace m672 {

std::vector<CHitSphere *> CHitSphere::s_list;

CHitSphere::CHitSphere(float radius) : m_radius(radius)
{
    s_list.push_back(this);
}

} // namespace m672
