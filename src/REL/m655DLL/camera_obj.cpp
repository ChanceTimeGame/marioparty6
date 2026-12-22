#include "REL/m655DLL/camera_obj.h"
#include "REL/m655DLL/camera_ut0.h"
#include "REL/m655DLL/m655.h"
#include "REL/m655DLL/stage.h"

namespace m655 {

/* the start of the intro, the game; the last one is not used */
static const CCameraView s_view[3] = {
    { { -30.0f, 1563.6318f, 560.0f }, { -0.31585145f, 0.0f, -0.0f, 0.94880873f } },
    { { -30.0f, 1010.8200f, 580.0f }, { -0.21452136f, 0.0f, -0.0f, 0.9767193f } },
    { { 793.18365f, 997.13837f, 541.37195f }, { -0.100574255f, 0.0f, -0.0f, 0.9949296f } },
};

static int s_unused; /* never read; it keeps the .bss layout */

CCameraObj::CCameraObj() : m_proc(&CCameraObj::procIdle), m_cameraModel(-1), m_pointNum(0), m_frame(0)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 1.0f, 5000.0f, 1.2f);
    Hu3DBGColorSet(0, 0, 0);
    setView(&s_view[0]);
    m_debugCamera.setView(&s_view[1]);
    CCamera camera;
    camera.m_pos.x = -30.0f;
    camera.m_pos.y = 1250.45f;
    camera.m_pos.z = 140.0f;
    camera.m_target.x = -30.0f;
    camera.m_target.y = 1249.72f;
    camera.m_target.z = 139.32f;
    camera.m_up.x = 0.0f;
    camera.m_up.y = 1.0f;
    camera.m_up.z = 0.0f;
    camera.printView();
    listen(0);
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
        case 3:
        case 4:
            m_execFlags &= ~(1 << mode);
            break;
    }
}

void CCameraObj::on_update()
{
    (this->*m_proc)();
    m_frame++;
    m_debugCamera.update(NULL, 1);
}

void CCameraObj::on_event(const CEvent *event)
{
    switch (event->type) {
        case 3:
            m_frame = 0;
            setProc(&CCameraObj::procZoom);
            break;
        case 4:
            break;
        case 5:
            m_frame = 0;
            setProc(&CCameraObj::procResult);
            break;
    }
}

void CCameraObj::procIntro()
{
    int time = SecToFrame(3);
    double t = Square(1.0 - cos(M_PI * m_frame / time)) / 4.0;
    CCameraView *from = (CCameraView *)&s_view[0];
    CCameraView *to = (CCameraView *)&s_view[1];
    lerpView(from, to, t);
    setPos(1);
    if (m_frame >= time) {
        m_execFlags &= ~1;
        setProc(&CCameraObj::procIdle);
    }
}

void CCameraObj::procIdle()
{
    setPos(1);
}

/* down to the players */
void CCameraObj::procZoom()
{
    CCameraView from;
    CCameraView to;
    getView(&from);
    m_target.x = m_pos.x;
    setPitch(-60.0f);
    fitView();
    getView(&to);
    double t = Min(1.0, m_frame / SecToFrame(1.0));
    lerpView(&from, &to, 0.1 * t);
    setPos(1);
    if (t >= 1.0) {
        setProc(&CCameraObj::procFollow);
    }
}

void CCameraObj::procFollow()
{
    Vec pos = m_pos;
    if (follow()) {
        setProc(&CCameraObj::procIdle);
    }
}

void CCameraObj::procResult()
{
    follow();
}

bool CCameraObj::follow()
{
    CCameraView from;
    CCameraView to;
    getView(&from);
    m_target.x = m_pos.x;
    rotateCamera(SpeedToFrame(200.0), 0.0f);
    const bool changeF = fitView();
    m_pos.y = Max(m_pos.y, CStage::getInstance()->getPoint().y + MeterToCm(1.0f));
    getView(&to);
    if (changeF) {
        m_frame = 0;
    }
    double t = Min(1.0, m_frame / SecToFrame(2.5));
    lerpView(&from, &to, 0.1 * t);
    setPos(1);
    return changeF;
}

bool CCameraObj::fitView()
{
    CCameraFrame frame;
    frame.getCamera(1);
    std::vector<CCtrlPoint *> points;
    CCtrlPoint::Collect(points, 1);
    int num = points.size();
    if (num > 0) {
        FitCamera(&static_cast<CCamera &>(*this), frame, points);
    }
    const bool changeF = num != m_pointNum;
    m_pointNum = num;
    return changeF;
}

void CCameraObj::startMotion()
{
    m_frame = 0;
}

void CCameraObj::killMotion() {}

} // namespace m655
