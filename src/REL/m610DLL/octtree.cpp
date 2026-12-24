/* octtree.cpp -- the octree: indices to pointers, and the leaf around a point. The assert sits on line 75. */
#include "REL/m610DLL/octtree.h"
#include "REL/m610DLL/assert.h"

static const char rcsid[] = "$Id: octtree.cpp,v 1.22 2004/09/09 12:24:38 saf Exp $";

void RelocateOctree(OctNode *nodes, int count)
{
    OctNode *node = nodes;
    OctNode *end = nodes + count;
    for (; node != end; node++) {
        for (int i = 0; i < 8; i++) {
            if ((u32)node->child[i] == 0xFFFFFFFF) {
                node->child[i] = 0;
            } else {
                node->child[i] = &nodes[(u32)node->child[i]];
            }
        }
    }
}

bool AABB::contains(float x, float y, float z) const
{
    if (min.x > x) {
        return false;
    }
    if (min.y > y) {
        return false;
    }
    if (min.z > z) {
        return false;
    }
    if (max.x < x) {
        return false;
    }
    if (max.y < y) {
        return false;
    }
    if (max.z < z) {
        return false;
    }
    return true;
}

#line 59
OctNode *FindLeaf(OctNode *p, float x, float y, float z)
{
    if (!p->box.contains(x, y, z)) {
        return 0;
    }
    while (p->child[0]) {
        OctNode *parent = p;
        for (int i = 0; i < 8; i++) {
            OctNode *child = p->child[i];
            if (child->box.contains(x, y, z)) {
                p = child;
                break;
            }
        }

        /* a node's children cover its box */
        assert(p != parent);
    }
    return p;
}
