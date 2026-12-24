/* camera_obj.cpp -- the game camera. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/camera_obj.h"
#include "REL/m610DLL/m610.h"

namespace m610 {

/* above the start */
static const CCameraView s_introView = { { 0.0f, 3591.2285f, -229.67554f }, { -0.40276793f, 0.0f, -0.0f, 0.91530216f } };
/* at the goal */
static const CCameraView s_goalView = { { -39.54978f, 417.2931f, -3156.7214f }, { -0.20790672f, 0.0f, -0.0f, 0.9781487f } };

float Smooth(float t)
{
    return (3.0f - 2.0f * t) * (t * t);
}

CCameraObj::CCameraObj() : CGameObj(0x8000)
{
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 30.0f, 1.0f, 32000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    m_frame.fov = MTXDegToRad(30.0f);
    m_camera.resetLookAt();
    m_camera.setPitch(-50.0f);
    m_shadowFrame.fov = MTXDegToRad(2.0f);
    Hu3DShadowCreate(2.0f, 1.0f, 1000000000.0f);
    Hu3DShadowSizeSet(480);
    Hu3DShadowColSet(0, 0, 64);
    Hu3DShadowTPLvlSet(0.3f);
    listen(2);
    m_proc = &CCameraObj::procIntro;
    m_time = 0;
    g_view = 0;
}

void CCameraObj::procIntro()
{
    CCamera *camera = &m_camera;
    CCameraView view;

    procGame();
    camera->getView(&view);
    float t = m_time++ / 120.0f;
    if (t > 1.0f) {
        t = 1.0f;
        m_proc = &CCameraObj::procGame;
    }
    t = Smooth(t);
    camera->lerpView((CCameraView *)&s_introView, &view, t);
}

/* the shadows' camera looks from the light */
static inline void SetShadow(const CCameraFrame &frame, const std::vector<CCtrlPoint *> &points)
{
    CCamera light;
    GXColor color;

    Hu3DGLightParamGet(0, &light.m_pos, &light.m_target, &color);
    light.m_pos.x = 0.0f;
    light.m_pos.y = 0.0f;
    light.m_pos.z = 0.0f;
    light.m_up.x = 0.0f;
    light.m_up.y = 1.0f;
    light.m_up.z = 0.0f;
    FitCamera(&light, frame, points);
    light.setShadowPos();
}

void CCameraObj::procGame()
{
    CCamera *camera = &m_camera;
    std::vector<CCtrlPoint *> points;

    CCtrlPoint::Collect(points, 0);
    FitCamera(camera, m_frame, points);
    SetShadow(m_shadowFrame, points);
    if (g_view == 1) {
        camera->setView(&s_goalView);
    }
}

void CCameraObj::procResult()
{
    CCamera *camera = &m_camera;
    float t = m_time++ / 120.0f;

    if (t > 1.0f) {
        t = 1.0f;
    }
    t = Smooth(t);
    camera->lerpView(&m_view, (CCameraView *)&s_goalView, t);
}

void CCameraObj::on_update()
{
    CCamera *camera = &m_camera;

    (this->*m_proc)();
    if (!m_debugCamera.m_flag80) {
        camera->setPos(HU3D_CAM0);
        m_debugCamera.setCamera(camera);
    } else {
        *camera = m_debugCamera;
    }
    m_debugCamera.update(NULL, 1);
    std::vector<CCtrlPoint *> points;
    CCtrlPoint::Collect(points, 0);
    SetShadow(m_shadowFrame, points);
}

void CCameraObj::on_event(const CEvent *event) {}

CCameraObj::~CCameraObj() {}

} // namespace m610
