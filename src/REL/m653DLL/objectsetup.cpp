#include "REL/m653DLL/gamemaster.h"

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x100000;

extern "C" void ObjectSetup(void)
{
    m653::CGameMaster *gm = new m653::CGameMaster;
    gm->setup(1, 0x2000);
}
