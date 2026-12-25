/* shaft.cpp -- two planes that face the camera and turn. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/shaft.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/sound3d.h"

extern "C" {
#include "game/hsfex.h"
}

namespace m677 {

static char *s_planeName[2] = { "seft_a", "seft1_b" };

CShaft::CShaft() : CModel(0x88000Du), m_flash(0x88000Eu)
{
    m_plane[0] = &getObjPtr(s_planeName[0])->mesh.base;
    m_plane[1] = &getObjPtr(s_planeName[1])->mesh.base;
    m_angle = 0.0f;
    setLayer(4);
    m_flash.setLayer(5);
    m_flash.setAttr(HU3D_ATTR_ZCMP_OFF);
    m_flash.setAttr(HU3D_MOTATTR_PAUSE);
    listen(0);
}

CShaft::~CShaft()
{
}

/* turns a part by deg in the space of m */
static void SetRot(HSF_TRANSFORM *transform, Mtx m, float deg)
{
    Mtx rotMtx;
    Vec rot;

    PSMTXRotRad(rotMtx, 'z', MTXDegToRad(deg));
    PSMTXConcat(m, rotMtx, rotMtx);
    Hu3DMtxRotGet(rotMtx, &rot);
    transform->rot.x = rot.x;
    transform->rot.y = rot.y;
    transform->rot.z = rot.z;
}

void CShaft::update()
{
    m_angle -= SpeedToFrame(60.0);
    Vec camPos, target, camUp;
    Hu3DCameraPosGet(1, &camPos, &camUp, &target);
    getObjPos(s_planeName[0], &target);
    Mtx m;
    MTXLookAt(m, &camPos, &camUp, &target);
    PSMTXTranspose(m, m);
    SetRot(m_plane[0], m, 2.0f * m_angle);
    SetRot(m_plane[1], m, m_angle);
    if (m_flash.isMotEnd()) {
        m_flash.setAttr(HU3D_ATTR_DISPOFF);
    }
}

void CShaft::on_event(const CEvent *event)
{
    if (event->type == 6) {
        m_flash.resetAttr(HU3D_MOTATTR_PAUSE);
        PlaySe(0x8D3);
    }
}

} // namespace m677
