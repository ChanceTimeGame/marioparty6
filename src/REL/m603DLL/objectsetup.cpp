#include "REL/m603DLL/gamemaster.h"

extern "C" void ObjectSetup(void)
{
    m603::CGameMaster *gm = new m603::CGameMaster;
    gm->setup(1, 0x2000);
}
