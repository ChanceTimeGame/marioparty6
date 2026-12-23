/* door.cpp -- the opening's model and its sounds. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/door.h"
#include "REL/m634DLL/sound3d.h"

namespace m634 {

CDoor::CDoor(unsigned int dataNum) : CGameObj(0x20), CModel(dataNum)
{
    setCamera(HU3D_CAM1);
    setLayer(0);
    m_frame = 0;
    setProc(&CDoor::procOpen);
}

CDoor::~CDoor() {}

void CDoor::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CDoor::procIdle() {}

void CDoor::procOpen()
{
    const Vec pos[] = { { -610.0f, 0.0f, 375.0f }, { -447.0f, 0.0f, 147.0f } };

    if (m_frame == 144) {
        PlaySound3D(HU3D_CAM1, 0x73E, &pos[0]);
    }
    if (m_frame == 182) {
        PlaySound3D(HU3D_CAM1, 0x73D, &pos[0]);
    }
    if (m_frame == 183) {
        PlaySound3D(HU3D_CAM1, 0x73D, &pos[1]);
    }
    if (m_frame > 185) {
        setAttr(HU3D_MOTATTR_PAUSE);
        setProc(&CDoor::procIdle);
    }
    m_frame++;
}

} // namespace m634
