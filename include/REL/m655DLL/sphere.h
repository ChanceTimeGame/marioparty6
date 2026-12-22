/* sphere.h -- CSphere and its collision tests (sphere.cpp). Size 0x10. */
#ifndef M655DLL_SPHERE_H
#define M655DLL_SPHERE_H

#include "REL/m655DLL/game.h"

class CSphere {
public:
    CSphere() {}
    CSphere(const Vec &pos, float radius) : m_pos(pos), m_radius(radius) {}
    float radius() const { return m_radius; }
    void setRadius(float radius) { m_radius = radius; }
    void setPos(const Vec &pos)
    {
        m_pos.x = pos.x;
        m_pos.y = pos.y;
        m_pos.z = pos.z;
    }

    Vec m_pos;      /* 0x0 */
    float m_radius; /* 0xC */
};

bool HitCheckSphere(CSphere *a, CSphere *b);
bool HitPushSphere(CSphere *a, CSphere *b, float ratio, float k);
bool HitMoveSphere(float *time, CSphere *aFrom, CSphere *aTo, CSphere *bFrom, CSphere *bTo);

#endif
