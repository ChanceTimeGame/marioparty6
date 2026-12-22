#include "REL/m652DLL/gamemaster.h"

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x20000;

extern "C" void ObjectSetup(void)
{
    m652::CGameMaster *gm = new m652::CGameMaster;
    gm->actorSetup();
}
