#include "REL/m648DLL/stage.h"
#include "REL/m648DLL/scene_shadow.h"

namespace m648 {

CStage::CStage(bool day) : m_model(day ? 0x6B0000U : 0x6B0001U), m_subModel(day ? 0x6B0002U : 0x6B0003U)
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelLightInfoSet(id, TRUE);
    m_model.setLayer(1);
    m_model.setAttr(HU3D_MOTATTR_LOOP);
    m_subModel.setLayer(1);
    m_subModel.setAttr(HU3D_MOTATTR_LOOP);
    m_subModel.setAttr(0x40000040);
    Vec target = { 0.0f, 0.0f, 0.0f };
    if (day) {
        Vec dir = { 0.5f, -1.0f, -0.5f };
        SetShadowDir(1, &dir, &target, 1200.0f, 1000.0f, 5.0f);
        Hu3DShadowTPLvlSet(0.2f);
    } else {
        Vec dir = { 0.0f, -1.0f, -0.1f };
        SetShadowDir(1, &dir, &target, 1200.0f, 1000.0f, 5.0f);
        Hu3DShadowTPLvlSet(0.2f);
    }
}

void CStage::on_update() {}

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

} // namespace m648
