/* hit.h -- m672::CHit and CHitSphere (hit.cpp): the places that hit a player, all of them in CHitSphere::s_list. The names
 * are guesses. */
#ifndef M672DLL_HIT_H
#define M672DLL_HIT_H

#include "REL/m672DLL/util.h"
#include <vector>

namespace m672 {

/* Size 0x24. The data comes before the virtual functions, so the table's pointer is the last word. */
class CHit {
public:
    enum { TYPE_STATUE = 1, TYPE_GAS = 2 };

    Vec m_pos;  /* 0x00 */
    int m_0C;   /* 0x0C */
    int m_10;   /* 0x10 */
    int m_14;   /* 0x14 */
    int m_type; /* 0x18 */
    bool m_onF; /* 0x1C */

    CHit() : m_0C(0), m_10(-1), m_type(-1), m_onF(false) {}
    virtual ~CHit() {}

    void setPos(const Vec &pos)
    {
        Vec *dst = &m_pos;
        SetVec(dst, pos);
    }
    int getType() const { return m_type; }
    const bool isOn() const { return m_onF; }
    void on() { m_onF = true; }
    void off() { m_onF = false; }
};

/* Size 0x28 */
class CHitSphere : public CHit {
public:
    CHitSphere(float radius);
    virtual ~CHitSphere() {}

    static std::vector<CHitSphere *> s_list;

    float getRadius() const { return m_radius; }
    void setRadius(float radius) { m_radius = radius; }

    float m_radius; /* 0x24 */
};

} // namespace m672

#endif
