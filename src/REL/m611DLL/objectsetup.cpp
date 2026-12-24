#include "REL/m611DLL/gamemaster.h"

extern "C" void ObjectSetup(void)
{
    m611::CGameMaster *gm = new m611::CGameMaster;
    gm->setup(1, 0x2000);
}
