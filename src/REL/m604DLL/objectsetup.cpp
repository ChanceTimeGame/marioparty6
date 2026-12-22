#include "REL/m604DLL/gamemaster.h"

/* size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x40000;

extern "C" void ObjectSetup(void)
{
    m604::CGameMaster *gm = new m604::CGameMaster;
    gm->setup(1, 0x2000);
}
