#include "REL/m681DLL/stage.h"
#include "REL/m681DLL/kuribo.h"
#include "REL/m681DLL/unit.h"

namespace m681 {

static char *s_kuriboPos[CStage::NUMBEROF_KURIBO] = { "kurinullr", "kurinulll" };

CStage::CStage() : m_model(0x8C0000U), m_subModel(0x8C0001U)
{
    m_model.setLayer(0);
    m_model.setLightInfo(false);
    m_model.setAttr(HU3D_MOTATTR_LOOP);
    m_subModel.setLayer(2);
    m_model.calcMot();
    for (int i = 0; i < NUMBEROF_KURIBO; i++) {
        Vec pos;
        new CKuribo(m_model.getObjPos(s_kuriboPos[i], &pos), i);
    }
}

CStage::~CStage() {}

Vec *CStage::getLightDir(Vec *dir)
{
    Vec pos;
    GXColor color;
    m_model.getLight("inf_light1", &pos, dir, &color);
    return dir;
}

} // namespace m681
