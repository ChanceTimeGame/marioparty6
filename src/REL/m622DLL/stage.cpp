#include "REL/m622DLL/stage.h"

namespace m622 {

CStage::CStage() : m_model(0x510000U), m_beltModel(0x510002U)
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelLightInfoSet(id, TRUE);
    m_model.setLayer(2);
    m_model.setAttr(HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    id = m_beltModel.id();
    m_beltModel.setLayer(2);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
}

void CStage::on_update() {}

void CStage::startMotion()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    HU3D_MODELID beltId = m_beltModel.id();
    Hu3DMotionTimeSet(beltId, 0.0f);
}

void CStage::stopMotion()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
}

void CStage::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

CStage::~CStage() {}

} // namespace m622
