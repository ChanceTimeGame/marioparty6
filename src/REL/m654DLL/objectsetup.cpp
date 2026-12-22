#include "REL/m654DLL/gamemaster.h"

extern const int g_heapsize = 0x20000;

extern "C" void ObjectSetup(void)
{
    m654::CGameMaster *gm = new m654::CGameMaster;
    gm->actorSetup();
}
