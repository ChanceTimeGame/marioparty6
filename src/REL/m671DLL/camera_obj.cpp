#include "REL/m671DLL/camera_obj.h"
#include "REL/m671DLL/event_func.h"
#include "REL/m671DLL/random.h"

namespace m671 {

/* not used */
static const Vec s_view[] = { { 0.0f, 1500.0f, 1500.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } };

CCameraObj::CCameraObj() : CGameObj(3), m_model(0x820003U), m_event(1)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 1.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    m_model.setAttr(HU3D_ATTR_DISPOFF);
    Hu3DModelCameraInfoSet(m_model.id(), 1);
    CGoalCamera *camera;
    const HU3D_CAMERA *src;
    src = &Hu3DCamera[0];
    camera = &m_camera;
    CopyVec(camera->m_camera.m_pos, CopyVec(camera->m_goalPos, src->pos));
    CopyVec(camera->m_camera.m_up, src->up);
    CopyVec(camera->m_camera.m_target, CopyVec(camera->m_goalTarget, src->target));
    camera->m_4C = false;
    m_start = m_camera;
    m_shake = 0.0f;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CCameraObj::onShake), this), 0);
    setProc(&CCameraObj::procIdle);
}

void CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_camera.m_camera.setPos(1);
}

void CCameraObj::procIdle() {}

void CCameraObj::procShake()
{
    CGoalCamera &camera = m_camera;
    CGoalCamera &start = m_start;
    Vec ofs;
    SetVec(&ofs, 100.0f * CRandom::frandom(-0.5f, 0.5f), 0.0f, 100.0f * CRandom::frandom(-0.5f, 0.5f));
    Scale(ofs, m_shake);
    PSVECAdd(&ofs, &start.m_camera.m_pos, &camera.m_goalPos);
    PSVECAdd(&ofs, &start.m_camera.m_target, &camera.m_goalTarget);
    follow(0.5f);
    m_shake -= 1.0 / 30.0;
    if (m_shake > 0.1f) {
        return;
    }
    m_camera = m_start;
    setProc(&CCameraObj::procIdle);
}

void CCameraObj::onShake(const CEvent *event)
{
    m_shake = 1.0f;
    setProc(&CCameraObj::procShake);
}

void CCameraObj::follow(float rate)
{
    CGoalCamera &camera = m_camera;
    Vec &pos = camera.m_camera.m_pos;
    Vec &target = camera.m_camera.m_target;

    pos.x += rate * (camera.m_goalPos.x - pos.x);
    pos.y += rate * (camera.m_goalPos.y - pos.y);
    pos.z += rate * (camera.m_goalPos.z - pos.z);
    target.x += rate * (camera.m_goalTarget.x - target.x);
    target.y += rate * (camera.m_goalTarget.y - target.y);
    target.z += rate * (camera.m_goalTarget.z - target.z);
}

} // namespace m671
