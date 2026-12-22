/* man_map.cpp -- m639::CMap: the scenery. */
#include "REL/m639DLL/man_map.h"
#include "REL/m639DLL/charger.h"
#include "REL/m639DLL/fan.h"
#include "REL/m639DLL/lighthouse.h"
#include "REL/m639DLL/param.h"
#include "REL/m639DLL/sea.h"
#include "REL/m639DLL/sound3d.h"

namespace m639 {

CMap::CMap()
    : m_model(0x620000U), m_seaModel(0x620001U), m_loopModel(0x620002U), m_finishModel(0x620007U),
      m_machineModel(0x620005U)
{
    m_model.setLayer(0);
    m_seaModel.setLayer(1);
    m_seaModel.setAttr(HU3D_MOTATTR_LOOP);
    m_loopModel.setLayer(2);
    m_loopModel.setAttr(HU3D_MOTATTR_LOOP);
    new CSea(m_seaModel);
    m_finishModel.setLayer(2);
    m_finishModel.setAttr(HU3D_MOTATTR_PAUSE);
    m_machineModel.setLayer(3);
    new CLighthouse(0x620003, 0);
    new CLighthouse(0x620004, 1);
    CFan::CreateAll(m_machineModel);
    new CCharger;




























    int lights = Hu3DModelLightInfoSet(m_machineModel, TRUE);
    assert(lights > 0);
    Hu3DZClearLayerSet(1);
}

CMap::~CMap() {}






Vec *CMap::getLightDir(Vec *dir)
{
    s16 light_id = Hu3DModelLightIdGet(m_machineModel, "inf_light1");
    assert(light_id >= 0);
    Vec pos;
    GXColor color;
    Hu3DGLightParamGet((int)light_id, &pos, dir, &color);
    return dir;
}

void CMap::on_new_mode(int mode)
{
    switch (mode) {
        case 0:
            CLighthouse::StartAll();
            break;
        case 3:
            m_finishModel.resetAttr(HU3D_MOTATTR_PAUSE);
            PlaySe(0x76D);
            m_execFlags &= ~(1 << mode);
            break;
        default:
            m_execFlags &= ~(1 << mode);
            break;
    }
}

void CMap::on_update()
{
    if (CLighthouse::IsReadyAll()) {
        m_execFlags &= ~1;
    }
}

} // namespace m639
