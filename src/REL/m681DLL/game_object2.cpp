/* game_object2.cpp -- CHookObj: registers itself as the hook data of its own model */
#include "REL/m681DLL/game_object2.h"

static const char rcsid[] = "$Id: game_object2.cpp,v 1.21 2004/09/09 12:24:38 saf Exp $";

CHookObj::CHookObj(int id) : CGameObj(id), CModel(Hook)
{
    setHookData(this);
}

CHookObj::~CHookObj()
{
}

void CHookObj::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    static_cast<CHookObj *>(modelP->hookData)->draw(mtx);
}
