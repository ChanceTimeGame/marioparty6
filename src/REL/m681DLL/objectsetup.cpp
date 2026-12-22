#include "REL/m681DLL/gamemaster.h"
#include "REL/m681DLL/pan.h"

namespace m681 {

template <class T>
static inline T Clamp(T x, T min, T max)
{
    if (x < min) {
        return min;
    }
    if (x > max) {
        return max;
    }
    return x;
}

/* 4 is let through and reads past the table (retail); no player has that number */
s16 GetPan(int no)
{
    static const s16 s_pan[4] = { 32, 48, 80, 96 };

    return s_pan[Clamp(no, 0, 4)];
}

} // namespace m681

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x40000;

extern "C" void ObjectSetup(void)
{
    m681::CGameMaster *gm = new m681::CGameMaster;
    gm->setup(1, 0x2000);
}
