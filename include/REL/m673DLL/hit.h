/* hit.h -- m673::CHitCircle (hit.cpp): a circle on the floor that can touch the others. Size 0x28. */
#ifndef M673DLL_HIT_H
#define M673DLL_HIT_H

#include "REL/m673DLL/game.h"

namespace m673 {

/* what HitCheck reads. Size 0x20 */
class CHitInfo {
public:
    CHitInfo() : m_C(0), m_hitType(-1), m_type(-1), m_enableF(false) {}

    Vec m_pos;      /* 0x00 */
    int m_C;        /* 0x0C */
    int m_hitType;  /* 0x10 the type of what it has touched, -1 when nothing */
    int m_14;       /* 0x14 */
    int m_type;     /* 0x18 0: a player, 1: the boss, 2: the fire */
    bool m_enableF; /* 0x1C */
};

/* Size 0x24 */
class CHit : public CHitInfo {
public:
    virtual ~CHit() {}
};

class CHitCircle : public CHit {
public:
    CHitCircle(float radius);
    virtual ~CHitCircle() {}

    float m_radius; /* 0x24 */
};

} // namespace m673

#endif
