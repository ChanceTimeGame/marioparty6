#include "REL/m624DLL/gamemaster.h"

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x20000;

extern "C" void ObjectSetup(void)
{
    m624::CGameMaster *gm = new m624::CGameMaster;
    gm->actorSetup();
}
