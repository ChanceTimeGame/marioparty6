/* hit.h -- m673::CHitSphere (hit.cpp): the spheres that can touch each other, on one global list. */
#ifndef M673DLL_HIT_H
#define M673DLL_HIT_H

#include "REL/m673DLL/game.h"
#include "REL/m673DLL/util.h"

namespace m673 {

/* what a sphere belongs to */
enum {
    HIT_NONE = -1,
    HIT_PLAYER = 0,
    HIT_BOSS = 1,
    HIT_ATTACK = 2
};

/* Size 0x24 */
class CHitObj {
public:
    CHitObj() : m_unk0C(0), m_hit(HIT_NONE), m_type(HIT_NONE), m_activeF(false) {}

    void setPos(const Vec &pos)
    {
        Vec *hitPos = &m_pos;
        SetVec(hitPos, pos);
    }
    int getType() const { return m_type; }
    int getHit() const { return m_hit; }
    bool isActive() { return m_activeF; }

    Vec m_pos;      /* 0x00 */
    int m_unk0C;    /* 0x0C */
    int m_hit;      /* 0x10 the type of what touches it, HIT_NONE for nothing */
    int m_unk14;    /* 0x14 never set */
    int m_type;     /* 0x18 */
    bool m_activeF; /* 0x1C */

    virtual ~CHitObj() {}
};

/* Size 0x28 */
class CHitSphere : public CHitObj {
public:
    CHitSphere(float radius);
    virtual ~CHitSphere() {}
    static void Update();

    float getRadius() const { return m_radius; }
    void setRadius(float radius) { m_radius = radius; }

    float m_radius; /* 0x24 */
};

} // namespace m673

#endif
