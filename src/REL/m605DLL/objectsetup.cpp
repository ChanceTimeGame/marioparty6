/* objectsetup.cpp -- the entry point. The file name is ours: retail has no Id string here. */
#define M605DLL_MATH_H
#include <math.h>
#include "REL/m605DLL/gamemaster.h"

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x40000;

extern "C" void ObjectSetup(void)
{
    m605::CGameMaster *gm = new m605::CGameMaster;
    gm->setup(1, 0x2000);
}
