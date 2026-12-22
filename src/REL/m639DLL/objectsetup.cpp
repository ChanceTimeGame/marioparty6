#include "REL/m639DLL/game_master.h"

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x20000;

extern "C" void ObjectSetup(void)
{
    m639::CGameMaster *gm = new m639::CGameMaster;
    gm->setup(1, 0x2000);
}
