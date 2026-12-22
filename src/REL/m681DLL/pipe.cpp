/* pipe.cpp -- the path of a player that comes out of its pipe */
#include "REL/m681DLL/pipe.h"
#include "REL/m681DLL/angle.h"
#include "REL/m681DLL/unit.h"

namespace m681 {

CPipe::CPipe(int no) : CModel(0x8C0008U), m_name("pipepass")
{
    setAttr(HU3D_MOTATTR_PAUSE);
}

CPipe::~CPipe() {}

void CPipe::start()
{
    resetAttr(HU3D_MOTATTR_PAUSE);
}

/* not used */
void CPipe::getPosRot(Vec *pos, Vec *rot)
{
    getObjPos(m_name, pos);
    HSF_TRANSFORM &transform = getObjPtr(m_name)->mesh.base;
    SetVec(rot, transform.rot.x, transform.rot.y, transform.rot.z);
}

/* the object's matrix, turned so that a character stands in it */
MtxPtr CPipe::getMtx(Mtx mtx)
{
    Mtx rot;

    Hu3DModelObjMtxGet(id(), m_name, mtx);
    PSMTXRotRad(rot, 'z', M_PI / 2);
    PSMTXConcat(mtx, rot, mtx);
    PSMTXRotRad(rot, 'y', -M_PI / 2);
    PSMTXConcat(mtx, rot, mtx);
    return mtx;
}

} // namespace m681
