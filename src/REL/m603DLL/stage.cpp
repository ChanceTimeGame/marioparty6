/* stage.cpp -- CStage. The file name is ours: retail has no Id string here. */
#include "REL/m603DLL/stage.h"
#include "REL/m603DLL/scene_shadow.h"

namespace m603 {

static const int s_camBit[4] = { 1, 2, 4, 8 };

CStage::CStage(bool day)
    : m_model(day ? 0x3E0000U : 0x3E0002U), m_shadowModel(day ? 0x3E0001U : 0x3E0003U),
      m_motModel(day ? 0x3E0004U : 0x3E0005U)
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelLayerSet(id, 1);
    Hu3DModelLightInfoSet(id, TRUE);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(id, 0xF);

    id = m_shadowModel.id();
    Hu3DModelLayerSet(id, 1);
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(id, 0xF);
    Hu3DModelShadowMapSet(id);
    Vec dir = { 0.0f, -1.0f, 0.01f };
    Vec target = { 0.0f, 0.0f, -400.0f };
    SetShadowDir(1, &dir, &target, 650.0f, 650.0f, 5.0f);

    id = m_motModel.id();
    m_motion = Hu3DJointMotion(m_motModel.id(), HuDataSelHeapReadNum(0x3E0006, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(id, m_motion);
    m_viewModel[0] = id;
    m_viewModel[1] = Hu3DModelLink(m_motModel.id());
    m_viewModel[2] = Hu3DModelLink(m_motModel.id());
    m_viewModel[3] = Hu3DModelLink(m_motModel.id());
    for (int i = 0; i < 4; i++) {
        id = m_viewModel[i];
        Hu3DModelLayerSet(id, 1);
        Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(id, s_camBit[i]);
    }
}

CStage::~CStage()
{
    Hu3DModelKill(m_viewModel[1]);
    Hu3DModelKill(m_viewModel[2]);
    Hu3DModelKill(m_viewModel[3]);
}

void CStage::on_update() {}

/* the photo is taken: the player's view of the stage stands still */
void CStage::pause(int no)
{
    HU3D_MODELID id = m_viewModel[no];
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
}

void CStage::resume(int no) {}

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

} // namespace m603
