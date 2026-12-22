#include "REL/m622DLL/gamemaster.h"

extern "C" void ObjectSetup(void)
{
    m622::CGameMaster *gm = new m622::CGameMaster;
    gm->setup(1, 0x2000);
}
