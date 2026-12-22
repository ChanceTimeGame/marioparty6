/* objectsetup.cpp -- the entry point. The file name is ours: retail has no Id string here. */
#include "REL/m672DLL/gamemaster.h"

extern const int g_heapsize = 0x100000;

extern "C" void ObjectSetup(void)
{
    m672::CGameMaster *gm = new m672::CGameMaster;
    gm->actorSetup(1, 0x2000);
}
