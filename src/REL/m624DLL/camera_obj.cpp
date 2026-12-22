/* camera_obj.cpp -- the file name is ours: retail has no Id string here. */
#include "REL/m624DLL/frame.h"
#include "REL/m624DLL/param.h"
#include "REL/m624DLL/camera_obj.h"
#include "REL/m624DLL/random.h"
#include "REL/m624DLL/util.h"

namespace m624 {

/* the start of the intro, the play and the end */
static const CCameraView s_view[3] = {
    { { -547.0323f, 1100.9785f, 159.6759f }, { -0.21730009f, 0.10483333f, 0.023480602f, 0.97017497f } },
    { { 34.092903f, 1321.6859f, 1881.372f }, { -0.24643132f, 3.303631e-08f, 1.2992459e-07f, 0.9691603f } },
    { { 793.18365f, 997.13837f, 541.37195f }, { -0.100574255f, 0.0f, -0.0f, 0.9949296f } },
};

static int s_quakeTime = SecToFrame(2);

CCameraObj::CCameraObj() : m_proc(&CCameraObj::procIdle), m_cameraModel(-1), m_frame(0), m_quakeTimer(0)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 100.0f, 5000.0f, 1.2f);
    Hu3DBGColorSet(0, 0, 0);
    m_camera.setView(&s_view[0]);
    m_debugCamera.setView(&s_view[1]);
}

CCameraObj::~CCameraObj() {}

void CCameraObj::on_new_mode(int mode)
{
    switch (mode) {
        case 0:
            startMotion();
            setProc(&CCameraObj::procIntro);
            break;
        case 1:
            killMotion();
            m_execFlags &= ~(1 << mode);
            break;
        case 2:
            m_execFlags &= ~(1 << mode);
            break;
        case 3:
            m_execFlags &= ~(1 << mode);
            break;
        case 4:
            m_execFlags &= ~(1 << mode);
            break;
    }
}

void CCameraObj::on_update()
{
    (this->*m_proc)();
    updateQuake();
    m_frame++;
    m_debugCamera.update(NULL, 1);
}

/* the longer one of the time that is left and the time of a new quake */
inline int MaxQuakeTime(int timer, float level)
{
    return timer > (int)(level * s_quakeTime) ? timer : (int)(level * s_quakeTime);
}

void CCameraObj::startQuake(float level)
{
    float t;
    if (level < 0.0f) {
        t = 0.0f;
    } else if (level > 1.0f) {
        t = 1.0f;
    } else {
        t = level;
    }
    level = t;
    setQuakeTimer(MaxQuakeTime(getQuakeTimer(), level));
}

void CCameraObj::procIntro()
{
    int time = SecToFrame(3);
    double t = Square(1.0 - cos(M_PI * m_frame / time)) / 4.0;
    CCameraView *from = (CCameraView *)&s_view[0];
    CCameraView *to = (CCameraView *)&s_view[1];
    m_camera.lerpView(from, to, t);
    m_camera.setPos(1);
    if (m_frame >= time) {
        m_execFlags &= ~1;
        setProc(&CCameraObj::procIdle);
    }
}

void CCameraObj::procIdle()
{
    m_camera.setPos(1);
}

/* moves the camera by up to 30 units, less and less */
void CCameraObj::updateQuake()
{
    CountDown(m_quakeTimer);
    if (m_quakeTimer > 0) {
        Vec ofs = { 0.0f, 0.0f, 0.0f };
        ofs.x = CRandom::frandom(-1.0f, 1.0f);
        ofs.y = CRandom::frandom(-1.0f, 1.0f);
        float t = (float)getQuakeTimer() / s_quakeTime;
        VecScale(&VecNormalize(&ofs), MeterToUnit(0.3 * t));
        CCamera camera = m_camera;
        camera.applyOffsetLocal(&ofs);
        camera.setPos(1);
    }
}

void CCameraObj::startWinnerZoom()
{
    m_frame = 0;
    setProc(&CCameraObj::procWinnerZoom);
}

void CCameraObj::procWinnerZoom()
{
    double time = SecToFrame(3);
    double t = Square(1.0 - cos(M_PI * (m_frame / time))) / 4.0;
    CCameraView *from = (CCameraView *)&s_view[1];
    CCameraView *to = (CCameraView *)&s_view[2];
    m_camera.lerpView(from, to, t);
    m_camera.setPos(1);
    if (m_frame >= time) {
        setProc(&CCameraObj::procIdle);
    }
}

void CCameraObj::startMotion()
{
    m_frame = 0;
}

void CCameraObj::killMotion() {}

} // namespace m624
