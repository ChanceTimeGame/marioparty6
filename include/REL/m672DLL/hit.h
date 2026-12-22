/* hit.h -- CHit and CHitSphere (tu_0000.cpp): what a player can touch; all of them are in a list. */
#ifndef M672DLL_HIT_H
#define M672DLL_HIT_H

#include "REL/m672DLL/game.h"
#include "REL/m672DLL/util.h"
#include <vector>

/* Size 0x24 */
class CHit {
public:
    Vec m_pos;      /* 0x00 */
    int m_unk0C;    /* 0x0C */
    int m_unk10;    /* 0x10 */
    int m_unk14;    /* 0x14 */
    int m_type;     /* 0x18 */
    bool m_enableF; /* 0x1C */

    enum { TYPE_NONE = -1, TYPE_STATUE = 1, TYPE_FIRE = 2 };

    CHit() : m_unk0C(0), m_unk10(-1), m_type(TYPE_NONE), m_enableF(false) {}
    virtual ~CHit() {}

    Vec &getPos() { return m_pos; }
    void setPos(const Vec &pos) { CopyVec(getPos(), pos); }
    int getType() const { return m_type; }
    void setType(int type) { m_type = type; }
    bool isEnable() const { return m_enableF; }
    void setEnable(bool enableF) { m_enableF = enableF; }
};

/* Size 0x28 */
class CHitSphere : public CHit {
public:
    CHitSphere(float radius);
    virtual ~CHitSphere() {}
    float getRadius() const { return m_radius; }

    static std::vector<CHitSphere *> s_list;

    float m_radius; /* 0x24 */
};

#endif
