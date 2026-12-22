/* camera_obj.cpp -- CCameraObj: the four split-screen cameras. */
#include "REL/m604DLL/camera_obj.h"
#include "REL/m604DLL/intro.h"
#include "REL/m604DLL/vec.h"

namespace m604 {

static const s16 s_camBit[4] = { 1, 2, 4, 8 };
static const Vec s_startPos[2] = { { 0.0f, 100.0f, 1300.0f }, { 0.0f, 20000.0f, 2500.0f } };
static const Vec s_startTarget[2] = { { 0.0f, 100.0f, 0.0f }, { 0.0f, 20000.0f, 0.0f } };
static const Vec s_up = { 0.0f, 1.0f, 0.0f };

CCameraObj::CCameraObj() : m_time(0.0f), m_lock(true), m_proc(&CCameraObj::procPlay)
{
    m_night = GWMgTimeGet();
    for (int i = 0; i < 4; i++) {
        float aspect = 158.0f / 480.0f * 0.9f;
        View *view = &m_view[i];
        SetVec(&view->camera.m_pos, SetVec(&view->pos, s_startPos[m_night]));
        SetVec(&view->camera.m_up, s_up);
        SetVec(&view->camera.m_target, SetVec(&view->target, s_startTarget[m_night]));
        view->unk4C = false;
        Hu3DCameraCreate(s_camBit[i]);
        Hu3DCameraPerspectiveSet(s_camBit[i], 30.0f, 1.0f, 10000.0f, aspect);
        Hu3DCameraViewportSet(s_camBit[i], 640.0f, 0.0f, 0.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(s_camBit[i], 640, 0, 0, 480);
    }
    if (m_night == 0) {
        float aspect = 638.0f * 0.9f / 480.0f;
        Hu3DCameraPerspectiveSet(s_camBit[0], 30.0f, 1.0f, 10000.0f, aspect);
        Hu3DCameraViewportSet(s_camBit[0], 1.0f, 0.0f, 638.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(s_camBit[0], 1, 0, 638, 480);
    }
}

void CCameraObj::procPlay()
{
    for (int i = 0; i < 4; i++) {
        View *view = &m_view[i];
        moveView(i, 12.0f);
        view->camera.setPos(s_camBit[i]);
    }
}

/* player 1's screen narrows and the other three open beside it; then the cameras draw back */
void CCameraObj::procIntroDay()
{
    float width;
    float aspect = 1.2f;
    float x = 0.0f;
    float nextX = 0.0f;
    float prevWidth;

    for (int i = 0; i < 4; i++) {
        View *view = &m_view[i];
        moveView(i, 12.0f);
        view->camera.setPos(s_camBit[i]);
        if (m_time >= 2.0f) {
            if (i == 0) {
                width = 0.5f + (640.0f - 482.0f * (m_time - 2.0f));
                aspect = width / 480.0f;
                aspect *= 0.9f;
                x = 1.0f;
            } else {
                width = 0.5f + 158.0f * (m_time - 2.0f);
                aspect = 158.0f / 480.0f * 0.9f;
                x = nextX + prevWidth;
            }
            Hu3DCameraPerspectiveSet(s_camBit[i], 30.0f, 1.0f, 10000.0f, aspect);
            Hu3DCameraViewportSet(s_camBit[i], x, 0.0f, width, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(s_camBit[i], x, 0, width, 480);
            if (m_time > 2.5f) {
                view->pos.y = view->target.y = 100.0f + 2.0f * (200.0f * (m_time - 2.5f));
                view->pos.z = 1300.0f + 2.0f * (1200.0f * (m_time - 2.5f));
            }
            prevWidth = (int)width;
            nextX = 2.0f + (int)x;
        }
    }
    m_time += 1.0 / 60.0;
    if (m_time <= 3.0f) {
        return;
    }
    m_execFlags &= ~1;
    setProc(&CCameraObj::procPlay);
}

void CCameraObj::procIntroNight()
{
    if (0.0f == m_time) {
        float x;
        float width;
        float nextX;
        float prevWidth;
        float aspect;
        width = 158.0f;
        aspect = 158.0f / 480.0f * 0.9f;
        x = 0.0f;
        nextX = 0.0f;
        for (int i = 0; i < 4; i++) {
            View *view = &m_view[i];
            moveView(i, 12.0f);
            view->camera.setPos(s_camBit[i]);
            if (i == 0) {
                x = 1.0f;
            } else {
                x = nextX + prevWidth;
            }
            Hu3DCameraPerspectiveSet(s_camBit[i], 30.0f, 1.0f, 10000.0f, aspect);
            Hu3DCameraViewportSet(s_camBit[i], x, 0.0f, width, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(s_camBit[i], x, 0, width, 480);
            prevWidth = (int)width;
            nextX = 2.0f + (int)x;
        }
    }
    m_time += 1.0 / 60.0;
    if (m_time <= 3.0f) {
        return;
    }
    m_execFlags &= ~1;
    setProc(&CCameraObj::procPlay);
}

void CCameraObj::procFinish()
{
    for (int i = 0; i < 4; i++) {
        View *view = &m_view[i];
        moveView(i, 60.0f);
        view->camera.setPos(s_camBit[i]);
    }
}

void CCameraObj::on_new_mode(int mode)
{
    switch (mode) {
        case 0:
            if (m_night == 0) {
                new CIntro;
                setProc(&CCameraObj::procIntroDay);
            } else {
                setProc(&CCameraObj::procIntroNight);
            }
            break;
        case 1:
            m_lock = false;
            m_execFlags &= ~(1 << mode);
            break;
        case 2:
            m_execFlags &= ~(1 << mode);
            break;
        case 3:
            setProc(&CCameraObj::procFinish);
            m_execFlags &= ~(1 << mode);
            break;
        case 4:
            m_execFlags &= ~(1 << mode);
            break;
    }
}

void CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CCameraObj::setView(int no, const Vec *target, const Vec *pos)
{
    if (m_lock == true) {
        return;
    }
    View *view = &m_view[no];
    SetVec(&view->target, *target);
    SetVec(&view->pos, *pos);
}

Vec CCameraObj::getPos(int no) const
{
    return m_view[no].camera.m_pos;
}


/* moves camera no 1/div of the way to its goal */
void CCameraObj::moveView(int no, float div)
{
    View *view = &m_view[no];
    Vec *pos = &view->camera.m_pos;
    Vec *target = &view->camera.m_target;
    pos->x += (view->pos.x - pos->x) / div;
    pos->y += (view->pos.y - pos->y) / div;
    pos->z += (view->pos.z - pos->z) / div;
    target->x += (view->target.x - target->x) / div;
    target->y += (view->target.y - target->y) / div;
    target->z += (view->target.z - target->z) / div;
}

/* the direction a player turns to face camera no, in degrees */
float CCameraObj::getYaw(int no) const
{
    const View *view = &m_view[no];
    Vec dir;
    PSVECSubtract(&view->camera.m_pos, &view->camera.m_target, &dir);
    return 180.0 * (atan2(dir.x, dir.z) / M_PI);
}

CCameraObj::~CCameraObj() {}

} // namespace m604
