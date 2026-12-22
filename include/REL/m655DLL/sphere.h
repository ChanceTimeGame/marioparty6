#ifndef M655DLL_SPHERE_H
#define M655DLL_SPHERE_H

#include "REL/m655DLL/game.h"

/* size 0x10 */
class CSphere {
public:
    CSphere(const Vec &pos, float r) : m_pos(pos), m_r(r) {}
    const Vec getPos() const { return m_pos; }

    Vec m_pos; /* 0x0 */
    float m_r; /* 0xC */
};

bool PushSphere(CSphere *a, CSphere *b, float rate, float power);

#endif
