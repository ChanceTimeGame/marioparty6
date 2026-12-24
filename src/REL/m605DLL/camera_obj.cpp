/* camera_obj.cpp -- the game camera. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/util.h"
#include "REL/m605DLL/camera_obj.h"
#include "REL/m605DLL/m605.h"
#include "REL/m605DLL/random.h"
#include "REL/m605DLL/sound3d.h"

namespace m605 {

/* the roof of the course comes down between these */
#define ROOF_START 36275.0f
#define ROOF_END 37154.0f
#define ROOF_HIGH 695.0f
#define ROOF_LOW 110.0f

CCameraObj::CCameraObj() : m_pitch(0.0f, 0), m_shake(0.0f, 0), m_change(0.0f, 0)
{
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 100.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    m_frame.fov = MTXDegToRad(45.0f);
    Hu3DShadowCreate(10.0f, 100.0f, 20000.0f);
    Hu3DShadowSizeSet(480);
    Hu3DShadowColSet(0, 0, 32);
    Hu3DShadowTPLvlSet(0.6f);
    m_frame2.fov = MTXDegToRad(10.0f);
    m_camera.resetLookAt();
    m_camera.setPitch(-6.0f);
    m_resultF = false;
    m_pitchF = false;
    m_resultTime = 0;
    m_change.set(0.0f, -1);
    listen(1);
}

void CCameraObj::shake(float level, float sec)
{
    m_shake.set(level, SecToFrame(sec));
}

void CCameraObj::on_new_mode(int mode)
{
    if (mode == 0) {
        m_resultF = false;
        m_resultTime = 0;
    }
    m_execFlags &= ~(1 << mode);
}

/* keeps the camera under the roof */
static void LimitY(CCamera *camera)
{
    float z = camera->m_pos.z;
    float roof;
    if (z < ROOF_START) {
        roof = ROOF_HIGH;
    } else if (z < ROOF_END) {
        float t = (z - ROOF_START) / (ROOF_END - ROOF_START);
        roof = ROOF_HIGH * (1.0f - t) + ROOF_LOW * t;
    } else {
        roof = ROOF_LOW;
    }
    camera->m_pos.y = Min(camera->m_pos.y, roof);
}

/* the end of the course */
static const CCameraView s_resultView = { { 15.6619864f, -234.67691f, 50343.7227f }, { -0.146536157f, 0.0f, -0.0f, 0.98920536f } };

void CCameraObj::on_update()
{
    CCamera *camera = &m_camera;
    if (!m_pitchF) {
        m_pitchF = camera->m_pos.z > 36500.0f;
        if (m_pitchF) {
            m_pitch.set(0.0f, 0);
            m_pitch.set((float)M_PI, SecToFrame(3.8f));
        }
    }
    if (m_pitch.m_count <= m_pitch.m_n) {
        camera->setPitch(-6.0 + 3.0 * sin(m_pitch.update()));
    }
    std::vector<CCtrlPoint *> points;
    CCtrlPoint::Collect(points, 0);
    FitCamera(camera, m_frame, points);
    LimitY(camera);
    g_cameraZ = m_camera.m_pos.z;
    if (!m_resultF) {
        m_resultF = g_cameraZ >= 48900.0f;
        if (m_resultF) {
            camera->getView(&m_resultView);
        }
    } else {
        m_resultTime++;
        float t = m_resultTime / SecToFrame(1.5f);
        camera->lerpView(&m_resultView, (CCameraView *)&s_resultView, Min(t, 1.0f));
    }
    if (m_change.m_count <= m_change.m_n) {
        camera->lerpCamera(&m_from, camera, m_change.update());
    }
    float level = m_shake.update();
    if (level > 0.0f) {
        Vec ofs;
        SetVec(&ofs, CRandom::frandom(-level, level), CRandom::frandom(-level, level), CRandom::frandom(-level, level));
        camera->applyOffsetLocal(&ofs);
    }
    camera->setPos(HU3D_CAM0);
    if (!m_debugCamera.m_flag80) {
        m_debugCamera.setCamera(camera);
    }
    m_debugCamera.update((CCamera *)1, 1);
}

void CCameraObj::on_event(const CEvent *event)
{
    switch (event->type) {
        case 0:
        case 3:
            m_shake.set(30.0f, SecToFrame(0.0f));
            m_shake.set(0.0f, SecToFrame(1.5f));
            PlaySe(0x63E);
            break;
    }
}

void CCameraObj::StartChange()
{
    CCameraObj *obj = getInstance();
    obj->m_change.set(0.0f, 1.0f, SecToFrame(0.8f));
    obj->m_from = obj->m_camera;
}

} // namespace m605
