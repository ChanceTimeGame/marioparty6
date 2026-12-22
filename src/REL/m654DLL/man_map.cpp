#include "REL/m654DLL/man_map.h"
#include "REL/m654DLL/event.h"
#include "REL/m654DLL/param.h"
#include "REL/m654DLL/scene_shadow.h"
#include "REL/m654DLL/sec.h"
#include "REL/m654DLL/sound3d.h"
#include "REL/m654DLL/switch_panel.h"

namespace m654 {

/* the corners of the picture's ground; after the intro only the first four are used */
static Vec s_points[6] = {
    { Meter(-5.0), Meter(1.0), Meter(-3.5) },
    { Meter(5.0), Meter(1.0), Meter(-3.5) },
    { Meter(-5.0), Meter(1.0), Meter(7.5) },
    { Meter(5.0), Meter(1.0), Meter(7.5) },
    { Meter(-8.5), Meter(8.0), Meter(-9.5) },
    { Meter(8.5), Meter(8.0), Meter(-9.5) },
};

CMapMan::CMapMan()
    : m_proc(&CMapMan::procNone),
      m_model(0x710000U),
      m_colModel(0x710001U),
      m_floorModel(0x710002U),
      m_floorColModel(0x710003U),
      m_rotY(0.0f),
      m_missModel(0x71000AU),
      m_points(s_points, s_points + 6),
      m_frame(0)
{
    Vec floorPos = { 0.0f, 0.0f, 0.0f };
    floorPos.z = 200.0f;
    m_model.setLayer(1);
    m_model.setAttr(HU3D_MOTATTR_PAUSE);
    m_floorModel.setLayer(1);
    m_floorModel.setPos(&floorPos);
    m_floorColModel.setPos(&floorPos);
    m_missModel.setLayer(4);
    m_missModel.setAttr(HU3D_MOTATTR_PAUSE);
    m_missModel.setAttr(HU3D_ATTR_DISPOFF);
    /* the assert stays on its retail line, 71 */



























    int lights = m_model.setLightInfo(false);
    assert(lights > 0);
    Vec dir, pos;
    GXColor color;
    m_model.getLight("inf_light1", &pos, &dir, &color);
    new CSceneShadow(1, &dir, 5.0f, 100);
    initCol();
    CSwitchPanel::CreateAll(&m_floorModel);
}

void CMapMan::procNone() {}

CMapMan::~CMapMan() {}

void CMapMan::startMotion()
{
    m_model.resetAttr(HU3D_MOTATTR_PAUSE);
    m_model.setMotTime(0.0f);
    PlaySe(0x81D);
}

void CMapMan::startMiss()
{
    m_missModel.resetAttr(HU3D_MOTATTR_PAUSE);
    m_missModel.resetAttr(HU3D_ATTR_DISPOFF);
    m_missModel.setMotTime(0.0f);
}

void CMapMan::initCol()
{
    HU3D_MODELID id[2] = { m_colModel, m_floorColModel };
    MgActorColMapInit(id, 2, 8);
    for (int i = 0; i < 2; i++) {
        MgActorColMapMaskSet(i, 1 << i);
        Hu3DModelAttrSet((int)id[i], HU3D_ATTR_DISPOFF);
    }
}

void CMapMan::on_new_mode(int mode)
{
    switch (mode) {
        case 1:
            startTurn();
            break;
        case 2:
            m_points.resize(4);
            m_execFlags &= ~(1 << mode);
            break;
        default:
            m_execFlags &= ~(1 << mode);
            break;
    }
}

void CMapMan::on_update()
{
    (this->*m_proc)();
    m_floorModel.setRotY(m_rotY);
    m_floorColModel.setRotY(m_rotY);
    m_frame++;
}

/* the floor turns once; the rows of panels close one after the other */
void CMapMan::startTurn()
{
    for (int i = 0; i < 5; i++) {
        SendEvent(i + 5, 0, 1.0 + i / 5.0);
    }
    m_frame = 0;
    PlaySe(0x81C);
    setProc(&CMapMan::procTurn);
}

void CMapMan::procTurn()
{
    int time = SecToFrame(2);
    double t = Square(1.0 - cos(M_PI * m_frame / time)) / 4;
    m_rotY = 360.0 * t;
    if (m_frame >= time) {
        m_rotY = 0.0f;
        m_execFlags &= ~(1 << 1);
        setProc(&CMapMan::procNone);
    }
}

} // namespace m654
