/* objectsetup.cpp -- the entry point. The file name is ours: retail has no Id string here. */
#include "REL/m655DLL/gamemaster.h"

extern const int g_heapsize = 0xF0000;

extern "C" void ObjectSetup(void)
{
    m655::CGameMaster *gm = new m655::CGameMaster;
    gm->setup(1, 0x2000);
}
