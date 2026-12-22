/* chara.cpp -- CChara: a character's model with its motions. */
#include "REL/m653DLL/chara.h"

static const char rcsid[] = "$Id: chara.cpp,v 1.21 2004/09/09 12:24:38 saf Exp $";

/* starts with the first motion */
CChara::CChara(int charNo, int type) : CCharaMotion(charNo), CModel(charNo, type)
{
    CModel::setAttr(HU3D_MOTATTR_LOOP);
    CModel::setAttr(HU3D_MOTATTR_SHAPE_LOOP);
    CModel::setShadow();
    CCharaMotion::add(0);
    CCharaMotion::set(0);
}

CChara::~CChara() {}

void CChara::setMotTime(float time)
{
    setTime(time);
}

float CChara::getMotTime()
{
    return getTime();
}

float CChara::getMotMaxTime()
{
    return getMaxTime();
}
