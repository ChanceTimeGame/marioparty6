/* octtree_man.h -- COctTreeMan: a collision mesh read from an archive (octtree_man.cpp), with a debug display of
 * the leaves that were searched (octtree_debug.cpp). */
#ifndef M623DLL_OCTTREE_MAN_H
#define M623DLL_OCTTREE_MAN_H

#include "REL/m623DLL/octtree.h"
#include <memory>

class IArchive;
class CModel;
class CNodeSet;

struct Tri {
    u16 vtx[3]; /* 0x0 */
    u16 attr;   /* 0x6 */
};

/* Size 0x24. */
class COctTreeMan {
public:
    COctTreeMan(IArchive *archive);

    void initDebug();
    void addDebug(OctNode *node);
    void addDebug(const Vec *pos);
    static void DrawHook(HU3D_MODEL *model, Mtx *mtx);
    void drawNode(OctNode *node) const;

    OctNode *node() const { return m_node; }
    const Tri *tri() const { return m_tri; }
    const Vec *vtx() const { return m_vtx; }
    const u16 *triIdx() const { return m_triIdx; }

private:
    std::auto_ptr<IArchive> m_archive; /* 0x00 */
    OctNode *m_node;                   /* 0x04 */
    Tri *m_tri;                        /* 0x08 */
    int m_triNum;                      /* 0x0C */
    Vec *m_vtx;                        /* 0x10 */
    int m_vtxNum;                      /* 0x14 */
    u16 *m_triIdx;                     /* 0x18 */
    std::auto_ptr<CModel> m_model;     /* 0x1C the debug display's hook */
    std::auto_ptr<CNodeSet> m_drawNode; /* 0x20 */
};

/* the triangles of a leaf. Size 0x20. */
class CTriIterator {
public:
    CTriIterator(const COctTreeMan *man, const OctNode *node) { set(man, node); }
    void set(const COctTreeMan *man, const OctNode *node);
    bool next();
    const Vec *vtx(int no) const { return m_vtx[no]; }

    const Vec *m_vtx[3]; /* 0x00 */
    u16 m_attr;          /* 0x0C */

private:
    const u16 *m_idx;      /* 0x10 */
    const u16 *m_idxEnd;   /* 0x14 */
    const Tri *m_triTable; /* 0x18 */
    const Vec *m_vtxTable; /* 0x1C */
};

#endif
