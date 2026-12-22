/* camera_obj.cpp */
#include "REL/m672DLL/camera_obj.h"
#include "REL/m672DLL/event_func.h"
#include "REL/m672DLL/random.h"
#include "REL/m672DLL/util.h"

namespace m672 {

/* not used */
static const Vec s_pos = { 0.0f, 1500.0f, 1500.0f };
static const Vec s_target = { 0.0f, 0.0f, 0.0f };
static const Vec s_up = { 0.0f, 1.0f, 0.0f };

CCameraObj::CCameraObj() : CGameObj(4), m_model(0x830003), m_event(1)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 1.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    m_model.setAttr(1);
    Hu3DModelCameraInfoSet(m_model.id(), 1);
    const HU3D_CAMERA *src = &Hu3DCamera[0];
    CGoalCamera &camera = m_camera;
    CopyVec(camera.m_look.m_pos, CopyVec(camera.m_goalPos, src->pos));
    CopyVec(camera.m_look.m_up, src->up);
    CopyVec(camera.m_look.m_target, CopyVec(camera.m_goalTarget, src->target));
    camera.m_flag = false;
    m_home = m_camera;
    m_power = 0.0f;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CCameraObj::onShake), this), 0);
    setProc(&CCameraObj::procIdle);
}

void CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_camera.m_look.setPos(1);
}

void CCameraObj::procIdle() {}

void CCameraObj::procShake()
{
    CGoalCamera &camera = m_camera;
    const CGoalCamera &home = m_home;
    Vec v;
    SetVec(&v, 100.0f * CRandom::frandom(-0.5f, 0.5f), 0.0f, 100.0f * CRandom::frandom(-0.5f, 0.5f));
    Scale(v, m_power);
    PSVECAdd(&v, &home.m_look.m_pos, &camera.m_goalPos);
    PSVECAdd(&v, &home.m_look.m_target, &camera.m_goalTarget);
    approach(0.5f);
    m_power -= 1.0 / 30.0;
    if (!(m_power > 0.1f)) {
        m_camera = m_home;
        setProc(&CCameraObj::procIdle);
    }
}

void CCameraObj::onShake(const CEvent *event)
{
    m_power = 1.0f;
    setProc(&CCameraObj::procShake);
}

void CCameraObj::approach(float rate)
{
    CGoalCamera &camera = m_camera;
    Vec &pos = camera.m_look.m_pos;
    Vec &target = camera.m_look.m_target;
    pos.x += rate * (camera.m_goalPos.x - pos.x);
    pos.y += rate * (camera.m_goalPos.y - pos.y);
    pos.z += rate * (camera.m_goalPos.z - pos.z);
    target.x += rate * (camera.m_goalTarget.x - target.x);
    target.y += rate * (camera.m_goalTarget.y - target.y);
    target.z += rate * (camera.m_goalTarget.z - target.z);
}

} // namespace m672
