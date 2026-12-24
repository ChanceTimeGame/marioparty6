/* hu_archive.cpp -- CArchive: the archive is relocated in place, once. The assert sits on line 97. */
#include "REL/m610DLL/hu_archive.h"
#include "REL/m610DLL/assert.h"
extern "C" {
#include <string.h>
}

static const char rcsid[] = "$Id: hu_archive.cpp,v 1.22 2004/09/09 12:24:38 saf Exp $";

/* the value is a reference to a temporary, which goes into .data */
template <class Iterator, class T>
inline void Fill(Iterator first, Iterator last, const T &value)
{
    for (; first != last; ++first) {
        *first = value;
    }
}

CArchive::CArchive(int dataNum)
{
    Fill((s8 *)&m_header, (s8 *)&m_file, 0);
    m_file = HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
    m_relocated = false;
    init(m_file, 0);
}

CArchive::~CArchive()
{
}

/* turns the block's offsets into pointers */
void CArchive::relocate()
{
    if (m_data && m_reloc && !m_relocated) {
        u32 first = *(u32 *)(m_data + m_reloc[0]);
        if (first < (u32)m_data) {
            for (u32 i = 0; i < m_header.relocNum; i++) {
                u32 *ptr = (u32 *)(m_data + m_reloc[i]);
                *ptr += (u32)m_data;
            }
            m_relocated = true;
        }
    }
}

int CArchive::GetPublicNum()
{
    return m_header.publicNum;
}

#line 95
void *CArchive::getPublicData(int idx)
{
    assert(idx >=0 && idx <= GetPublicNum());
    return m_data + m_public[idx].dataOfs;
}

int CArchive::init(void *raw, int unused)
{
    Fill((s8 *)&m_header, (s8 *)&m_file, 0);
    m_valid = 1;
    m_header = *(Header *)raw;
    u32 ofs = 0;
    ofs += sizeof(Header);
    if (m_header.dataSize) {
        m_data = (u8 *)raw + ofs;
        ofs += m_header.dataSize;
    }
    if (m_header.relocNum) {
        m_reloc = (u32 *)((u8 *)raw + ofs);
        ofs += m_header.relocNum * 4;
    }
    if (m_header.publicNum) {
        m_public = (Public *)((u8 *)raw + ofs);
        ofs += m_header.publicNum * 8;
    }
    if (m_header.externNum) {
        m_extern = (u8 *)raw + ofs;
        ofs += m_header.externNum * 8;
    }
    if (ofs < m_header.totalSize) {
        m_strings = (char *)raw + ofs;
    }
    m_raw = raw;
    relocate();
    return 0;
}

const char *CArchive::getPublicName(int idx)
{
    if (idx < 0 || m_header.publicNum <= (u32)idx) {
        return 0;
    }
    return m_strings + m_public[idx].nameOfs;
}

void *CArchive::findPublic(const char *name)
{
    Public *pub = m_public;
    char *strings = m_strings;
    int num = m_header.publicNum;
    for (int i = 0; i < num; i++) {
        if (strcmp(strings + pub[i].nameOfs, name) == 0) {
            return getPublicData(i);
        }
    }
    return 0;
}

void *CArchive::getData(const char *name)
{
    return findPublic(name);
}
