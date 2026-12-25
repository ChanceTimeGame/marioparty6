/* objectsetup.cpp -- the entry point. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/gamemaster.h"

extern const int g_heapsize = 0xC0000;

extern "C" void ObjectSetup(void)
{
    m677::CGameMaster *gm = new m677::CGameMaster;
    gm->setup(1, 0x2000);
}
