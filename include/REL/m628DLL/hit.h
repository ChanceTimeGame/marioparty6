/* hit.h -- hit.cpp: the shapes that touch each other: the players and the beams. The names are guesses. */
#ifndef M628DLL_HIT_H
#define M628DLL_HIT_H

#include "REL/m628DLL/game.h"
#include <vector>

namespace m628 {

enum {
    HIT_NONE = -1,
    HIT_BEAM = 0,  /* touches a beam */
    HIT_SPHERE = 1 /* touches a sphere of type 0 */
};

/* Size 0x24 */
class CHitObj {
public:
    enum { SHAPE_BEAM = 0, SHAPE_SPHERE = 1 };

    CHitObj(int shape) : m_shape(shape) {}

    int getShape() const { return m_shape; }
    int getHit() const { return m_hit; }
    Mtx *getMtx() const { return m_mtx; }
    int getType() const { return m_type; }
    const bool isEnable() const { return m_enable; }

    static std::vector<CHitObj *> s_list; /* all of them */

    Vec m_pos;     /* 0x00 */
    int m_shape;   /* 0x0C */
    int m_hit;     /* 0x10 what it touches, HIT_NONE for nothing */
    Mtx *m_mtx;    /* 0x14 a beam's rotation, its owner's */
    int m_type;    /* 0x18 */
    bool m_enable; /* 0x1C */

    virtual ~CHitObj() {} /* declared here: the virtual table's pointer comes after the data, at 0x20 */
};

/* Size 0x28 */
class CHitSphere : public CHitObj {
public:
    CHitSphere(float radius) : CHitObj(SHAPE_SPHERE), m_radius(radius) {}
    float getRadius() const { return m_radius; }

    float m_radius; /* 0x24 */
};

/* the round end of a beam, 660 before its owner. Size 0x2C */
class CHitBeam : public CHitObj {
public:
    CHitBeam(float radius, float width) : CHitObj(SHAPE_BEAM), m_radius(radius), m_width(width) {}
    float getRadius() const { return m_radius; }
    float getWidth() const { return m_width; }

    float m_radius; /* 0x24 */
    float m_width;  /* 0x28 along the beam */
};

bool HitCheck(const CHitSphere *a, const CHitSphere *b);
bool HitCheck(const CHitSphere *sphere, const CHitBeam *beam);
void HitCheckAll(); /* once a frame */

} // namespace m628

#endif
