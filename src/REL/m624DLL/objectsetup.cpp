#include "REL/m624DLL/gamemaster.h"

/* the size of the C++ heap (heap.cpp) */
extern const int g_heapsize = 0x20000;

extern "C" void actorSetup__13CMinigameCoreFii(CMinigameCore *self);

extern "C" void ObjectSetup(void)
{
    m624::CGameMaster *gm = new m624::CGameMaster;
    /* retail passes neither of the two arguments: the registers hold what the constructor left there */
    actorSetup__13CMinigameCoreFii(gm);
}
