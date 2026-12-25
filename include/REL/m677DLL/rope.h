/* rope.h -- m677::CRope (rope.cpp): the four ropes that the player chooses from. */
#ifndef M677DLL_ROPE_H
#define M677DLL_ROPE_H

#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/model.h"
#include <vector>

namespace m677 {

/* a point of a rope. Size 0x24 */
struct CRopeNode {
    void set(const Vec *p); /* at rest */
    void update();          /* moves by the speed and the gravity */
    void settle();          /* the speed from the way the point has made */

    Vec pos;    /* 0x00 */
    Vec oldPos; /* 0x0C */
    Vec vel;    /* 0x18 */
};

/* Size 0x38 */
class CRope : public CGameObj {
public:
    enum { NUMBEROF_ROPE = 4 };

    static CRope *Get(int id);
    static void Clear();

    CRope(int id, const Vec *start, const Vec *end, float len, unsigned int dataNum);
    virtual ~CRope();
    /* moves the free end toward pos */
    void pull(const Vec *pos, float rate);
    void rise();
    virtual void on_update();
    void updateNode(CRopeNode *first, CRopeNode *last);
    void settleNode(CRopeNode *first, CRopeNode *last);
    void keepLength();
    void updateTop();
    static void DrawHook(HU3D_MODEL *modelP, Mtx *mtx);
    static void ShadowHook(HU3D_MODEL *modelP, Mtx *mtx);
    void initGX(Mtx *mtx);
    void setTev();
    void setShadowTev();
    static void MakeRing(const Vec *p, Vec *ring, const Vec *eye, float radius, int num);
    void drawRope(Mtx *mtx);

    CModel m_model;                /* 0x10 */
    CModel m_shadowModel;          /* 0x12 */
    ANIMDATA *m_anim;              /* 0x14 */
    float m_len;                   /* 0x18 */
    u8 m_holdF : 1;                /* 0x1C a player holds the end */
    std::vector<CRopeNode> m_node; /* 0x20 */
    Vec m_top;                     /* 0x2C where the fixed end is going */
};

} // namespace m677

#endif
