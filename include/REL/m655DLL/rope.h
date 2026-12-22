/* rope.h -- m655::CRope (rope.cpp): the three ropes that the players swing on. */
#ifndef M655DLL_ROPE_H
#define M655DLL_ROPE_H

#include "REL/m655DLL/game_object.h"
#include "REL/m655DLL/model.h"
#include <vector>

namespace m655 {

/* a point of a rope. Size 0x24 */
struct CRopeNode {
    CRopeNode() {}
    CRopeNode(const Vec &p) { set(&p); }
    void set(const Vec *p); /* at rest */
    void update();          /* moves by the speed and the gravity */
    void settle();          /* the speed from the way the point has made */

    Vec pos;    /* 0x00 */
    Vec oldPos; /* 0x0C */
    Vec vel;    /* 0x18 */
};

/* Size 0x2C */
class CRope : public CGameObj {
public:
    enum { NUMBEROF_ROPE = 3 };

    static void Create();
    static CRope *Get(int id);

    CRope(int id, const Vec *start, const Vec *end, float len, unsigned int dataNum);
    virtual ~CRope();
    /* moves the free end toward pos; false while the rope hangs loose, else out is where the end is */
    bool pull(const Vec *pos, Vec *out, float rate);
    virtual void on_update();
    void updateNode(CRopeNode *first, CRopeNode *last);
    void settleNode(CRopeNode *first, CRopeNode *last);
    void keepLength();
    static void DrawHook(HU3D_MODEL *modelP, Mtx *mtx);
    static void ShadowHook(HU3D_MODEL *modelP, Mtx *mtx);
    void initGX(Mtx *mtx);
    void setTev();
    void setShadowTev();
    static void MakeRing(Vec *ring, const Vec *eye, const CRopeNode *node, float radius, int num);
    void drawRope(Mtx *mtx);

    CModel m_model;                /* 0x10 */
    CModel m_shadowModel;          /* 0x12 */
    ANIMDATA *m_anim;              /* 0x14 */
    float m_len;                   /* 0x18 */
    u8 m_holdF : 1;                /* 0x1C a player holds the end */
    std::vector<CRopeNode> m_node; /* 0x20 */
};

} // namespace m655

#endif
