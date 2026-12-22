/* game_object.cpp -- CGameObj: registers itself with the manager */
#include "REL/m653DLL/game_object_man.h"

static const char rcsid[] = "$Id: game_object.cpp,v 1.21 2004/09/09 12:24:38 saf Exp $";

CGameObj::CGameObj(int id)
    : m_id(id)
{
    CGameObjMan::getInstance()->add(this);
}

CGameObj::~CGameObj()
{
}
