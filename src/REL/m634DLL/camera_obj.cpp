/* camera_obj.cpp -- the game camera. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/camera_obj.h"
#include "REL/m634DLL/event_func.h"

namespace m634 {

/* not used */
static const s16 s_camBit[] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

CCameraObj::CCameraObj() : CGameObj(0x10), m_event(1)
{
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(2, 45.0f, 1.0f, 1000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 2, 640, 480);
    Hu3DCameraPerspectiveSet(1, 45.0f, 300.0f, 1000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 2, 640, 480);
    const Vec view[] = { { -229.0f, 50.0f, -900.0f }, { 0.0f, 1.0f, 0.0f }, { -229.0f, 50.0f, 0.0f } };
    CGoalCamera *camera = &m_start;
    CopyVec(camera->m_camera.m_pos, CopyVec(camera->m_goalPos, view[0]));
    CopyVec(camera->m_camera.m_up, view[1]);
    CopyVec(camera->m_camera.m_target, CopyVec(camera->m_goalTarget, view[2]));
    camera->m_4C = false;
    camera->m_camera.setPos(HU3D_CAM0);
    const HU3D_MOTIONID motion = Hu3DMotionCreate(HuDataSelHeapReadNum(0x5D0001, HU_MEMNUM_OVL, HEAP_MODEL));
    m_motion = Hu3DModelCameraCreate(motion, HU3D_CAM1);
    Hu3DCameraMotionStart(m_motion, HU3D_CAM1);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CCameraObj::onWinner), this), 4);
    setProc(&CCameraObj::procOpening);
}

void CCameraObj::procFollow()
{
    CGoalCamera &camera = m_camera;
    follow(0.2f);
    camera.m_camera.setPos(HU3D_CAM1);
}

void CCameraObj::procOpening()
{
    m_camera.m_camera.getPos(HU3D_CAM1);
    if (Hu3DMotionEndCheck(m_motion)) {
        Hu3DModelKill(m_motion);
        const HU3D_CAMERA *src = &Hu3DCamera[1];
        CGoalCamera *camera = &m_camera;
        CopyVec(camera->m_camera.m_pos, CopyVec(camera->m_goalPos, src->pos));
        CopyVec(camera->m_camera.m_up, src->up);
        CopyVec(camera->m_camera.m_target, CopyVec(camera->m_goalTarget, src->target));
        camera->m_4C = false;
        setProc(&CCameraObj::procFollow);
    }
}

void CCameraObj::procIdle() {}

void CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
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

/* the event's data is the team that won: 0 for the single player, 1 for the three, -1 for a draw */
void CCameraObj::onWinner(const CEvent *event)
{
    int winner = *(int *)event->data;
    if (winner != -1) {
        static const Vec s_target[] = { { -360.0f, 0.0f, -300.0f }, { 164.0f, 0.0f, 85.0f } };
        static const Vec s_up = { 0.0f, 1.0f, 0.0f };
        static const Vec s_offset[] = { { 600.0f, 1000.0f, 800.0f }, { 350.0f, 1400.0f, 1400.0f } };
        Vec pos = s_target[winner];
        PSVECAdd(&pos, &s_offset[winner], &pos);
        CGoalCamera *camera = &m_camera;
        CopyVec(camera->m_camera.m_pos, CopyVec(camera->m_goalPos, pos));
        CopyVec(camera->m_camera.m_up, s_up);
        CopyVec(camera->m_camera.m_target, CopyVec(camera->m_goalTarget, s_target[winner]));
        camera->m_4C = false;
        camera->m_camera.getPos(HU3D_CAM1);
    }
}

float CCameraObj::getRotY()
{
    Vec dir;
    PSVECSubtract(&m_camera.m_camera.m_pos, &m_camera.m_camera.m_target, &dir);
    return 180.0 * (atan2(dir.x, dir.z) / M_PI);
}

} // namespace m634
