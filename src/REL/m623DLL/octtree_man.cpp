/* octtree_man.cpp */
#include "REL/m623DLL/octtree_man.h"
#include "REL/m623DLL/hu_archive.h"

static const char rcsid[] = "$Id: octtree_man.cpp,v 1.22 2004/09/09 12:24:38 saf Exp $";

template <class T>
inline T GetValue(IArchive *archive, const char *name)
{
    return *(T *)archive->getData(name);
}

COctTreeMan::COctTreeMan(IArchive *archive) : m_archive(archive)
{
    IArchive *p = m_archive.get();
    m_tri = (Tri *)p->getData("TriangleTable");
    m_triNum = GetValue<int>(p, "TriangleCount");
    m_vtx = (Vec *)p->getData("VertexTable");
    m_vtxNum = GetValue<int>(p, "VertexCount");
    m_node = (OctNode *)p->getData("OctTable");
    m_triIdx = (u16 *)p->getData("TriIdxTable");
    RelocateOctree(m_node, GetValue<int>(p, "OctCount"));
    printf("vtx:%d tri:%d\n", m_vtxNum, m_triNum);
}

void CTriIterator::set(const COctTreeMan *man, const OctNode *node)
{
    m_triTable = man->tri();
    m_vtxTable = man->vtx();
    const u16 *idx = man->triIdx();
    idx += node->first;
    m_idx = idx;
    idx += node->count;
    m_idxEnd = idx;
}

bool CTriIterator::next()
{
    if (m_idx >= m_idxEnd) {
        return false;
    }
    const Tri *tri = &m_triTable[*m_idx++];
    m_vtx[0] = &m_vtxTable[tri->vtx[0]];
    m_vtx[1] = &m_vtxTable[tri->vtx[1]];
    m_vtx[2] = &m_vtxTable[tri->vtx[2]];
    m_attr = tri->attr;
    return true;
}
