/* camera_obj.cpp -- the game camera. The file name is ours: retail has no Id string here. */
#include "REL/m673DLL/camera_obj.h"
#include "REL/m673DLL/event_func.h"
#include "REL/m673DLL/random.h"

namespace m673 {

/* a camera; not used */
static const Vec s_pos = { 0.0f, 1500.0f, 1500.0f };
static const Vec s_target = { 0.0f, 0.0f, 0.0f };
static const Vec s_up = { 0.0f, 1.0f, 0.0f };

CCameraObj::CCameraObj() : CGameObj(5), m_model(0x840004), m_event(1)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 1.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    m_model.setAttr(HU3D_ATTR_DISPOFF);
    Hu3DModelCameraInfoSet(m_model.id(), 1);
    HU3D_CAMERA *hu3dCamera = &Hu3DCamera[0];
    CGoalCamera &camera = m_camera;
    SetVec(&camera.m_camera.m_pos, SetVec(&camera.m_goalPos, hu3dCamera->pos));
    camera.m_camera.m_up.x = hu3dCamera->up.x;
    camera.m_camera.m_up.y = hu3dCamera->up.y;
    camera.m_camera.m_up.z = hu3dCamera->up.z;
    SetVec(&camera.m_camera.m_target, SetVec(&camera.m_goalTarget, hu3dCamera->target));
    camera.m_4C = false;
    m_startCamera = m_camera;
    m_shake = 0.0f;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CCameraObj::onLand), this), 0);
    setProc(&CCameraObj::procIdle);
}

void CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_camera.m_camera.setPos(1);
    m_debugCamera.update(NULL, 1);
}

void CCameraObj::procIdle()
{
}

void CCameraObj::procShake()
{
    CGoalCamera &camera = m_camera;
    const CCamera &start = m_startCamera.m_camera;
    Vec ofs;
    SetVec(&ofs, 100.0f * CRandom::frandom(-0.5f, 0.5f), 0.0, 100.0f * CRandom::frandom(-0.5f, 0.5f));
    Scale(ofs, m_shake);
    PSVECAdd(&ofs, &start.m_pos, &camera.m_goalPos);
    PSVECAdd(&ofs, &start.m_target, &camera.m_goalTarget);
    approach(0.5f);
    m_shake -= 1.0 / 30.0;
    if (m_shake > 0.1f) {
        return;
    }
    m_camera = m_startCamera;
    setProc(&CCameraObj::procIdle);
}

void CCameraObj::onLand(const CEvent *event)
{
    m_shake = 1.0f;
    setProc(&CCameraObj::procShake);
}

void CCameraObj::approach(float t)
{
    CGoalCamera &camera = m_camera;
    Vec &pos = camera.m_camera.m_pos;
    Vec &target = camera.m_camera.m_target;
    pos.x += t * (camera.m_goalPos.x - pos.x);
    pos.y += t * (camera.m_goalPos.y - pos.y);
    pos.z += t * (camera.m_goalPos.z - pos.z);
    target.x += t * (camera.m_goalTarget.x - target.x);
    target.y += t * (camera.m_goalTarget.y - target.y);
    target.z += t * (camera.m_goalTarget.z - target.z);
}

CCameraObj::~CCameraObj()
{
}

} // namespace m673
