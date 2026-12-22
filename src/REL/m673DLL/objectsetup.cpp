/* objectsetup.cpp -- the entry point. The file name is ours: retail has no Id string here. */
#include "REL/m673DLL/gamemaster.h"

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x100000;

extern "C" void ObjectSetup(void)
{
    m673::CGameMaster *gm = new m673::CGameMaster;
    gm->actorSetup(1, 0x2000);
}
