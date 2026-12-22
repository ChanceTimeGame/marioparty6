#include "REL/m648DLL/gamemaster.h"

extern "C" void ObjectSetup(void)
{
    m648::CGameMaster *gm = new m648::CGameMaster;
    gm->setup(1, 0x2000);
}
