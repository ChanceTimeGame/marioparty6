/* gxdl.cpp -- CDisplayListMan: display lists recorded on their first use. The assert sits on line 84. */
#include "REL/m610DLL/gxdl.h"
#include "REL/m610DLL/assert.h"
#include <stdio.h>

extern "C" void GXResetWriteGatherPipe(void);

static const char rcsid[] = "$Id: gxdl.cpp,v 1.6 2004/02/17 08:51:37 hanamasu Exp $";

/* the value is a reference to a temporary, which goes into .data */
template <class Iterator, class T>
inline void Fill(Iterator first, Iterator last, const T &value)
{
    for (; first != last; ++first) {
        *first = value;
    }
}

CDisplayListMan::CDisplayListMan(u32 size)
    : m_buf(new u8[size])
{
    m_cur = m_buf.get();
    m_remain = size;
    Fill(m_cur, m_cur + size, 0);
}

CDisplayListMan::~CDisplayListMan()
{
    printf("remain = 0x%x\n", m_remain);
}

bool CDisplayListMan::begin(u32 id)
{
    std::vector<Entry>::iterator it = m_list.begin();
    std::vector<Entry>::iterator last = m_list.end();
    for (; it != last; ++it) {
        if (it->first == id) {
            it->second.call();
            return false;
        }
    }
    m_list.push_back(Entry(id, CDisplayList(m_cur, 0)));
    DCInvalidateRange(m_cur, m_remain);
    GXBeginDisplayList(m_cur, m_remain);
    GXResetWriteGatherPipe();
    return true;
}

void CDisplayList::call() const
{
    GXCallDisplayList(m_data, m_size);
}




























void CDisplayListMan::end()
{
    u32 size_of_used = GXEndDisplayList();
    assert(size_of_used != 0);
    CDisplayList &list = m_list.back().second;
    list.m_size = size_of_used;
    m_cur += size_of_used;
    m_remain -= size_of_used;
    list.call();
}
