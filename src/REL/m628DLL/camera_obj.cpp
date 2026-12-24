/* camera_obj.cpp -- the game camera. The file name is ours: retail has no Id string here. */
#include "REL/m628DLL/camera_obj.h"
#include "REL/m628DLL/event_func.h"

namespace m628 {

/* not used */
static const s16 s_camBit[] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

CCameraObj::CCameraObj()
    : CGameObj(0x10), m_model(0x570004U), m_time(0.0f), m_step(0), m_proc(&CCameraObj::procFollow), m_event(1)
{
    m_model.setAttr(HU3D_ATTR_DISPOFF);
    Hu3DCameraCreate(1);
    Hu3DModelCameraInfoSet(m_model.id(), 1);
    CGoalCamera *camera;
    const HU3D_CAMERA *src;
    src = &Hu3DCamera[0];
    camera = &m_camera;
    CopyVec(camera->m_camera.m_pos, CopyVec(camera->m_goalPos, src->pos));
    CopyVec(camera->m_camera.m_up, src->up);
    CopyVec(camera->m_camera.m_target, CopyVec(camera->m_goalTarget, src->target));
    camera->m_4C = false;
    CopyVec(m_start.m_goalPos, src->pos);
    CopyVec(m_start.m_goalTarget, src->target);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CCameraObj::onIntro), this), 0);
}

void CCameraObj::procFollow()
{
    CGoalCamera &camera = m_camera;
    follow(0.05f);
    camera.m_camera.setPos(1);
}

void CCameraObj::procIntro()
{
    switch (m_step) {
        case 0:
            if (m_time < 1.5f) {
                break;
            } else {
                const HU3D_CAMERA *src = &Hu3DCamera[0]; /* not used */
                CGoalCamera &camera = m_camera;
                CopyVec(camera.m_goalPos, m_start.m_goalPos);
                CopyVec(camera.m_goalTarget, m_start.m_goalTarget);
                m_step++;
            }
        case 1:
            if (m_time < 2.0f) {
                break;
            }
            setProc(&CCameraObj::procFollow);
            m_step++;
            break;
    }
    CGoalCamera &camera = m_camera;
    follow(0.05f);
    camera.m_camera.setPos(1);
    m_time += 1.0 / 60.0;
}

void CCameraObj::procIdle() {}

void CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CCameraObj::onIntro(const CEvent *event)
{
    static Vec pos = { 1000.0f, 1500.0f, 1500.0f };
    static Vec target = { 0.0f, -250.0f, 0.0f };
    const HU3D_CAMERA *src = &Hu3DCamera[0]; /* not used */
    CGoalCamera *camera = &m_camera;
    CopyVec(camera->m_camera.m_pos, CopyVec(camera->m_goalPos, pos));
    CopyVec(camera->m_camera.m_target, CopyVec(camera->m_goalTarget, target));
    setProc(&CCameraObj::procIntro);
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

} // namespace m628
