#include "REL/m622DLL/gamemaster.h"

/* size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x64000;

extern "C" void ObjectSetup(void)
{
    m622::CGameMaster *gm = new m622::CGameMaster;
    gm->setup(1, 0x2000);
}
