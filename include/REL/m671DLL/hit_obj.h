/* hit_obj.h -- m671::CHitObj (hit_obj.cpp): what a player and an iron ball show to the others for the touch test, and
 * the test of the whole game. */
#ifndef M671DLL_HIT_OBJ_H
#define M671DLL_HIT_OBJ_H

#include "REL/m671DLL/game.h"
#include "REL/m671DLL/util.h"

namespace m671 {

/* what a CHitObj belongs to */
enum { HIT_NONE = -1, HIT_PLAYER = 0, HIT_BALL = 1 };

/* Size 0x24 */
class CHitObj {
public:
    CHitObj() : m_owner(NULL), m_hit(HIT_NONE), m_type(HIT_NONE), m_enable(false) {}

    Vec &getPos() { return m_pos; }
    void setPos(const Vec &pos)
    {
        Vec *dst = &m_pos;
        CopyVec(*dst, pos);
    }
    int getHit() const { return m_hit; }
    int getType() const { return m_type; }
    bool isEnable() { return m_enable; }

    Vec m_pos;      /* 0x00 */
    void *m_owner;  /* 0x0C never used; the name is a guess */
    int m_hit;      /* 0x10 the type of what it has touched */
    MtxPtr m_mtx;   /* 0x14 */
    int m_type;     /* 0x18 */
    bool m_enable;  /* 0x1C */

    virtual ~CHitObj() {} /* declared here: the virtual table's pointer comes after the data, at 0x20 */
};

/* a sphere; joins the list of the touch test. Size 0x28 */
class CHitSphere : public CHitObj {
public:
    CHitSphere(float radius);
    virtual ~CHitSphere() {}
    float getRadius() const { return m_radius; }

    float m_radius; /* 0x24 */
};

void UpdateHit(); /* once a frame */

} // namespace m671

#endif
