/* objectsetup.cpp -- the entry point. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/gamemaster.h"

extern const int g_heapsize = 0x100000;

extern "C" void ObjectSetup(void)
{
    m634::CGameMaster *gm = new m634::CGameMaster;
    gm->actorSetup();
}
