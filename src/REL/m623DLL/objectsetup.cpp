/* objectsetup.cpp -- the entry point. The file name is ours: retail has no Id string here. */
#define M623DLL_MATH_H
#include <math.h>
#include "REL/m623DLL/gamemaster.h"

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x40000;

extern "C" void ObjectSetup(void)
{
    m623::CGameMaster *gm = new m623::CGameMaster;
    gm->setup(1, 0x2000);
}
