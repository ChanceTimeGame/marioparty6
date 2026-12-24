/* gxdl.h -- CDisplayListMan (gxdl.cpp): display lists recorded on their first use into one buffer. Size 0x18. */
#ifndef M610DLL_GXDL_H
#define M610DLL_GXDL_H

#include "REL/m610DLL/game.h"
#include <memory>
#include <utility>
#include <vector>

/* a recorded list; its size is 0 until the recording ends */
class CDisplayList {
public:
    CDisplayList(u8 *const &data, const u32 &size) : m_data(data), m_size(size) {}
    void call() const;

    u8 *m_data;  /* 0x0 */
    u32 m_size;   /* 0x4 */
};

class CDisplayListMan {
public:
    CDisplayListMan(u32 size);
    ~CDisplayListMan();
    bool begin(u32 id); /* draws the list, or starts its recording and returns true */
    void end();         /* ends the recording and draws the list */

private:
    typedef std::pair<u32, CDisplayList> Entry;

    std::auto_ptr<u8> m_buf;    /* 0x0 */
    std::vector<Entry> m_list;  /* 0x4 */
    u8 *m_cur;                  /* 0x10 */
    u32 m_remain;               /* 0x14 */
};

#endif
