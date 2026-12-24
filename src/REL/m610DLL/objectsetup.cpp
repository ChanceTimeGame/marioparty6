/* objectsetup.cpp -- the entry point. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/gamemaster.h"

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x100000;

extern "C" void ObjectSetup(void)
{
    m610::CGameMaster *gm = new m610::CGameMaster;
    gm->setup(1, 0x2000);
}
