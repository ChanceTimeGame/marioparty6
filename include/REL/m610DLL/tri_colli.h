/* tri_colli.h -- CTriColli: a segment or a moving sphere against a collision mesh (tri_colli.cpp). */
#ifndef M610DLL_TRI_COLLI_H
#define M610DLL_TRI_COLLI_H

#include "REL/m610DLL/octtree_man.h"
#include "REL/m610DLL/plane.h"
#include <vector>

/* a plane the sphere touches, and its triangle's attribute. Size 0x14. */
class CTriHit {
public:
    CTriHit(const CPlane &plane, u16 attr) : m_plane(plane), m_attr(attr) {}

    CPlane m_plane; /* 0x00 */
    u16 m_attr;     /* 0x10 */
};

/* Size 0x34. */
class CTriColli {
public:
    CTriColli(COctTreeMan *man);
    bool check(const Vec *from, const Vec *to);
    bool checkNode(OctNode *node);
    bool check(Vec *out, const Vec *from, const Vec *to);
    void checkSphere(const Vec *from, const Vec *to, float radius, std::vector<CTriHit> *hit);

    u16 getAttr() const { return m_attr; }
    const CPlane &getPlane() const { return m_plane; }
    float getTime() const { return m_time; }

    CPlane m_plane;     /* 0x00 of the nearest hit */
    u16 m_attr;         /* 0x10 */
    CVec m_from;        /* 0x14 */
    Vec m_dir;          /* 0x20 */
    float m_time;       /* 0x2C of the nearest hit: 0 at m_from, 1 at m_from + m_dir */
    COctTreeMan *m_man; /* 0x30 */
};

bool InTriangle(const Vec *a, const Vec *b, const Vec *c, const Vec *pos, const Vec *normal);

#endif
