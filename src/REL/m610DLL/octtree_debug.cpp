/* octtree_debug.cpp -- draws the triangles of the leaves that were searched in this frame. */
#include "REL/m610DLL/octtree_man.h"
#include "REL/m610DLL/model.h"
#include <set>
#include <algorithm>

static const char rcsid[] = "$Id: octtree_debug.cpp,v 1.22 2004/09/09 12:24:38 saf Exp $";

class CNodeSet : public std::set<OctNode *> {
};

/* a line colour for each triangle attribute */
static const GXColor s_attrColor[] ATTRIBUTE_ALIGN(32) = {
    { 0xFF, 0x00, 0x00, 0xFF }, { 0xCC, 0xCC, 0xCC, 0xFF }, { 0xCC, 0xCC, 0x00, 0xFF }, { 0x88, 0x00, 0x00, 0xFF },
    { 0x00, 0xFF, 0x00, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF }, { 0x00, 0xFF, 0xFF, 0xFF }, { 0x00, 0x00, 0xFF, 0xFF },
    { 0xCC, 0x00, 0xCC, 0xFF }, { 0xFF, 0x00, 0xFF, 0xFF }, { 0x00, 0xFF, 0xFF, 0xFF }, { 0x66, 0x00, 0x00, 0xFF },
    { 0x66, 0x00, 0x66, 0xFF }, { 0x00, 0x66, 0x00, 0xFF }, { 0x00, 0x00, 0x66, 0xFF },
};
static const GXColor s_matColor = { 0xFF, 0xFF, 0xFF, 0x00 };
static const GXColor s_ambColor = { 0xC0, 0xC0, 0xC0, 0x00 };

void COctTreeMan::initDebug()
{
    if (m_model.get() == 0) {
        m_model.reset(new CModel(DrawHook));
        m_model->setHookData(this);
        m_drawNode.reset(new CNodeSet);
    }
}

void COctTreeMan::addDebug(OctNode *node)
{
    CNodeSet *set = m_drawNode.get();
    if (set) {
        set->insert(node);
    }
}

void COctTreeMan::addDebug(const Vec *pos)
{
    addDebug(FindLeaf(m_node, *pos));
}

void COctTreeMan::DrawHook(HU3D_MODEL *model, Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX8);
    GXSetArray(GX_VA_CLR0, (void *)s_attrColor, sizeof(GXColor));
    GXSetNumChans(1);
    GXSetChanAmbColor(GX_COLOR0, s_ambColor);
    GXSetChanMatColor(GX_COLOR0, s_matColor);
    GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);

    COctTreeMan *man = (COctTreeMan *)model->hookData;
    CNodeSet &set = *man->m_drawNode;
    std::for_each(set.begin(), set.end(), std::bind1st(std::mem_fun(&COctTreeMan::drawNode), man));
    set.clear();
}

inline void DrawVtx(const Vec *pos, u16 color)
{
    GXPosition3f32(pos->x, pos->y, pos->z);
    GXColor1x8(color);
}

void COctTreeMan::drawNode(OctNode *node) const
{
    if (node) {
        CTriIterator it(this, node);
        while (it.next()) {
            u16 attr = it.m_attr;
            GXBegin(GX_LINESTRIP, GX_VTXFMT0, 4);
            DrawVtx(it.vtx(0), attr);
            DrawVtx(it.vtx(2), attr);
            DrawVtx(it.vtx(1), attr);
            DrawVtx(it.vtx(0), attr);
        }
    }
}
