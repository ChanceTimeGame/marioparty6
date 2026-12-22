/* camera_obj.cpp -- the file name is ours: retail has no Id string here. */
#include "REL/m639DLL/camera_obj.h"
#include "REL/m639DLL/judge.h"
#include "REL/m639DLL/param.h"

namespace m639 {

static const CCameraView s_view[CCameraObj::NUMBEROF_VIEW] = {
    { { 615.0237f, 95.50425f, 1328.094f }, { 0.0022042936f, 0.994485f, 0.102768295f, -0.020818291f } },
    { { -0.000539f, 418.76147f, -4409.2456f }, { 6.3853003e-09f, 0.9964208f, 0.08453197f, -7.526674e-08f } },
    { { 540.27167f, -41.449585f, -1153.2007f }, { 0.0f, 0.99503917f, 0.09948477f, 0.0f } },
    { { -96.12441f, -41.449585f, -1789.5972f }, { 0.0f, 0.99503917f, 0.09948477f, 0.0f } },
};

CCameraObj::CCameraObj() : m_proc(&CCameraObj::procIdle), m_cameraModel(-1), m_frame(0), m_view(VIEW_PLAY)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 15.0f, 1000.0f, 16000.0f, 1.2f);
    Hu3DBGColorSet(0, 0, 0);
    m_camera.setView(&s_view[VIEW_INTRO]);
    m_debugCamera.setView(&s_view[VIEW_PLAY]);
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
    m_frame++;
    m_debugCamera.update(NULL, 1);
}

void CCameraObj::procIntro()
{
    int time = SecToFrame(4);
    double t = Square(1.0 - cos(M_PI * m_frame / time)) / 4.0;
    CCameraView *from = (CCameraView *)&s_view[VIEW_INTRO];
    CCameraView *to = (CCameraView *)&s_view[VIEW_PLAY];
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

/* not called */
void CCameraObj::startWinnerZoom()
{
    int winner = CJudge::getInstance()->getWinner();
    switch (winner) {
        case 0:
            m_view = VIEW_WINNER0;
            break;
        case 1:
            m_view = VIEW_WINNER1;
            break;
        default:
            m_execFlags &= ~(1 << 3);
            return;
    }
    m_frame = 0;
    setProc(&CCameraObj::procWinnerZoom);
}

void CCameraObj::procWinnerZoom()
{
    double time = SecToFrame(4);
    double t = Square(1.0 - cos(M_PI * (m_frame / time))) / 4.0;
    CCameraView *from = (CCameraView *)&s_view[VIEW_PLAY];
    CCameraView *to = (CCameraView *)&s_view[m_view];
    m_camera.lerpView(from, to, t);
    m_camera.setPos(1);
    if (m_frame >= time) {
        m_execFlags &= ~(1 << 3);
        setProc(&CCameraObj::procIdle);
    }
}

void CCameraObj::startMotion()
{
    m_frame = 0;
}

void CCameraObj::killMotion() {}

} // namespace m639
