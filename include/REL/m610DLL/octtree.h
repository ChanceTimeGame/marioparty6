/* octtree.h -- the octree of a collision mesh (octtree.cpp). */
#ifndef M610DLL_OCTTREE_H
#define M610DLL_OCTTREE_H

#include "REL/m610DLL/game.h"

struct AABB {
    bool contains(float x, float y, float z) const;

    Vec min; /* 0x0 */
    Vec max; /* 0xC */
};

/* A leaf has no children and lists the triangles that touch its box. Size 0x40. */
struct OctNode {
    u32 first;         /* 0x00 in the triangle index table */
    s32 count;         /* 0x04 */
    AABB box;          /* 0x08 */
    OctNode *child[8]; /* 0x20 an index in the file, -1 for none */
};

void RelocateOctree(OctNode *nodes, int count);
OctNode *FindLeaf(OctNode *node, float x, float y, float z);

inline OctNode *FindLeaf(OctNode *node, Vec pos)
{
    return FindLeaf(node, pos.x, pos.y, pos.z);
}

#endif
