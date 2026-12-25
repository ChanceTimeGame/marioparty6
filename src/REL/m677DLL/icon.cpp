/* icon.cpp */
#include "REL/m677DLL/icon.h"
#include "REL/m677DLL/assert.h"
#include "REL/m677DLL/m677.h"

extern "C" {
#include "game/hsfex.h"
}

#define numberof(array) ((int)(sizeof(array) / sizeof((array)[0])))

namespace m677 {

/* at the ropes */
static Vec icon_pos[] = { { -MeterToCm(4.0), MeterToCm(2.0), MeterToCm(3.5) },
    { -MeterToCm(1.35), MeterToCm(2.0), MeterToCm(3.5) }, { MeterToCm(1.35), MeterToCm(2.0), MeterToCm(3.5) },
    { MeterToCm(4.0), MeterToCm(2.0), MeterToCm(3.5) } };

CIcon::CIcon()
    : CGameObj(9), m_model(0x880013U), m_pos(icon_pos[2]), m_scale(0.0f, 0)
{
    m_model.setLayer(6);
    m_model.setAttr(0x40000001);
}

CIcon::~CIcon()
{
}

void CIcon::setPos(int pos)
{
#line 50
    assert((pos >= 0) && (pos < numberof(icon_pos)));
    m_pos.x = icon_pos[pos].x;
    m_pos.y = icon_pos[pos].y;
    m_pos.z = icon_pos[pos].z;
}

void CIcon::show()
{
    m_scale.set(0.5f, SecToFrame(0.2));
}

void CIcon::hide()
{
    m_scale.set(0.0f, SecToFrame(0.1));
}

void CIcon::on_update()
{
    Vec pos;
    Vec target;
    Vec up;
    Hu3DCameraPosGet(1, &pos, &up, &target);
    Mtx camera;
    C_MTXLookAt(camera, &pos, &up, &target);
    PSMTXTranspose(camera, camera);
    updatePos(camera);
    updateRot(camera);
    m_model.setScale(m_scale.update());
}

/* to the left of the rope, further away while it is large */
void CIcon::updatePos(Mtx camera)
{
    float x = Lerp(-50.0, -100.0, m_scale.get() / 0.5);
    Vec pos = { x, 0.0f, 0.0f };
    PSMTXMultVecSR(camera, &pos, &pos);
    PSVECAdd(&m_pos, &pos, &pos);
    m_model.setPos(&pos);
}

/* turns to the camera */
void CIcon::updateRot(Mtx camera)
{
    Mtx m;
    PSMTXRotRad(m, 'z', MTXDegToRad(45.0f));
    PSMTXConcat(camera, m, m);
    Vec rot;
    Hu3DMtxRotGet(m, &rot);
    m_model.setRot(&rot);
}

} // namespace m677
