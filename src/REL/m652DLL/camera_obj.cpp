#include "REL/m652DLL/camera_obj.h"
#include "REL/m652DLL/camera_ut0.h"
#include "REL/m652DLL/m652.h"
#include "game/disp.h"

namespace m652 {

static const CCameraView s_view[3] = {
    { { 0.0f, 925.32f, -3348.63f }, { -0.13663656f, 0.0f, -0.0f, 0.99062127f } },
    { { 0.0f, 1613.5106f, 904.49774f }, { -0.42033017f, 0.0f, -0.0f, 0.9073713f } },
    { { 0.0f, 571.22656f, -4388.63f }, { 0.010465809f, 0.0f, 0.0f, 0.9999453f } },
};

CCameraMan::CCameraMan() : CGameObj(0), m_changeF(true), m_right(NUMBEROF_CAMERA, HU_FB_WIDTH), m_space(0)
{
    u16 camBit = 0;
    for (int i = 0; i < NUMBEROF_CAMERA; i++) {
        camBit |= 1 << i;
    }
    Hu3DBGColorSet(0, 0, 0);
    Hu3DCameraCreate(camBit);
    on_update();
}

CCameraMan::~CCameraMan() {}

void CCameraMan::setRight(unsigned int no, int right)
{
    if (no < m_right.size() - 1) {
        m_right[no] = right;
        m_changeF = true;
    }
}

void CCameraMan::setSpace(int space)
{
    m_space = space / 2;
    m_changeF = true;
}

/* 16 pixels at both sides of the screen are not used */
void CCameraMan::on_update()
{
    if (m_changeF) {
        int camBit = 1;
        int left = 0;
        for (int i = 0; i < NUMBEROF_CAMERA; i++, camBit <<= 1) {
            int right = m_right[i];
            int width = right - left;
            if (width <= 0) {
                Hu3DCameraKill(camBit);
                continue;
            }
            int marginL = Max(0, 16 - left);
            int marginR = Max(0, right - (HU_FB_WIDTH - 16));
            int margin = Max(marginL, marginR);
            int viewX = Clamp(left, 16, HU_FB_WIDTH - 16) - margin;
            int viewRight = margin + Clamp(right, 16, HU_FB_WIDTH - 16);
            int viewW = Max(0, viewRight - viewX);
            int x = m_space + Lerp(-m_space, m_space + HU_FB_WIDTH, left / (double)HU_FB_WIDTH);
            int x2 = Lerp(-m_space, m_space + HU_FB_WIDTH, right / (double)HU_FB_WIDTH) - m_space;
            int w = Max(1, x2 - x);
            Hu3DCameraViewportSet(camBit, viewX, 0.0f, viewW, HU_FB_HEIGHT, 0.0f, 1.0f);
            Hu3DCameraScissorSet(camBit, x, 0, w, HU_FB_HEIGHT);
            Hu3DCameraPerspectiveSet(camBit, 45.0f, 100.0f, 10000.0f,
                Max(HU_DISP_ASPECT / 2.0, HU_DISP_ASPECT / 640.0 * viewW));
            left = right;
        }
        m_changeF = false;
    }
}

CCameraObj::CCameraObj(int no) : m_proc(&CCameraObj::procIdle), m_no(no), m_camBit(1 << no), m_frame(0)
{
    setView(&s_view[0]);
    listen(m_no + 1);
    m_debug.setView(&s_view[1]);
}

CCameraObj::~CCameraObj() {}

void CCameraObj::on_new_mode(int mode)
{
    switch (mode) {
        case 0:
            m_frame = 0;
            setProc(&CCameraObj::procIntro);
            break;
        default:
            m_execFlags &= ~(1 << mode);
            break;
    }
}

void CCameraObj::on_event(const CEvent *event)
{
    if (event->type == 2) {
        m_frame = 0;
        getView(&m_from);
        setProc(&CCameraObj::procResult);
    }
}

void CCameraObj::on_update()
{
    (this->*m_proc)();
    m_frame++;
    m_debug.update(m_no, m_camBit);
}

/* the one view splits into two */
void CCameraObj::procIntro()
{
    int time = SecToFrame(5);
    double t = Square(1.0 - cos(M_PI * m_frame / time)) / 4.0;
    if (CCameraMan::getInstancePtr() != 0 && t > 0.2) {
        CCameraMan *man = CCameraMan::getInstance();
        int right = (m_no + 1) * HU_FB_WIDTH / 2;
        double split = (t - 0.2) / 0.8;
        man->setRight(m_no, Lerp(HU_FB_WIDTH, right, split));
        man->setSpace(4);
    }
    CCameraView *from = (CCameraView *)&s_view[0];
    CCameraView to;
    getPlayView(&to);
    lerpView(from, &to, t);
    setPos(m_camBit);
    if (m_frame >= time) {
        m_execFlags &= ~1;
        setProc(&CCameraObj::procPlay);
    }
}

void CCameraObj::procIdle()
{
    setPos(m_camBit);
}

void CCameraObj::procPlay()
{
    CCameraView from;
    CCameraView to;
    getView(&from);
    getPlayView(&to);
    lerpView(&from, &to, 0.1f);
    setPos(m_camBit);
}

void CCameraObj::getPlayView(CCameraView *view)
{
    std::vector<CCtrlPoint *> points;
    points.clear();
    CCtrlPoint::Collect(points, m_no);
    if (points.size() == 0) {
        getView(view);
        return;
    }
    CCameraFrame frame;
    frame.getCamera(m_camBit);
    frame.width /= 2;
    CCamera camera;
    camera.setView(&s_view[1]);
    FitCamera(&camera, frame, points);
    camera.m_pos.y = Max(camera.m_pos.y, 1300.0f);
    camera.getView(view);
}

/* this player's view grows over the other one */
void CCameraObj::procResult()
{
    int time = SecToFrame(3);
    double t = Square(1.0 - cos(M_PI * m_frame / time)) / 4.0;
    CCameraView *from = &m_from;
    CCameraView *to = (CCameraView *)&s_view[2];
    lerpView(from, to, t);
    setPos(m_camBit);
    if (CCameraMan::getInstancePtr() != 0) {
        CCameraMan *man = CCameraMan::getInstance();
        for (int i = 0; i < NUMBEROF_CAMERA - 1; i++) {
            int right = (i + 1) * HU_FB_WIDTH / 2;
            int resultRight = i >= m_no ? HU_FB_WIDTH : 0;
            man->setRight(i, Lerp(right, resultRight, t));
        }
    }
    if (m_frame >= time) {
        setProc(&CCameraObj::procIdle);
    }
}

} // namespace m652
