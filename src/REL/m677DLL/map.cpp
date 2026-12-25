/* map.cpp */
#include "REL/m677DLL/map.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/scene_shadow.h"
#include "REL/m677DLL/part1.h"

namespace m677 {

CMap::CMap()
    : CGameObj(8), m_model(0x880000U), m_backModel(0x880001U), m_motion(0x880002U), m_28(new CPart3D4C)
{
    m_model.setLayer(3);
    m_backModel.setLayer(0);
    setLight();
    Vec dir = { 0.0f, -1.0f, -0.001f };
    Vec target = { 0.0f, 150.0f, 0.0f };
    SetShadowDir(1, &dir, &target, 2000.0f, 820.0f, 120.0f);
    Hu3DShadowTPLvlSet(0.3f);
}

CMap::~CMap()
{
}

void CMap::on_update()
{
    m_28->update();
}

void CMap::setLight()
{
    static char *s_light[] = { "light1", "light2" };
    static const Vec s_dir = { 0.0f, 0.0f, 1.0f };
    int lights = m_model.setLightInfo(false);
#line 64
    assert(lights > 0);
    for (int i = 0; i < 2; i++) {
        HU3D_LIGHTID light = Hu3DModelLightIdGet(m_model.id(), s_light[i]);
        Vec pos;
        Vec dir;
        GXColor color;
        Hu3DGLightParamGet(light, &pos, &dir, &color);
        Hu3DGLightPosSetV(light, &pos, (Vec *)&s_dir);
    }
}

} // namespace m677
