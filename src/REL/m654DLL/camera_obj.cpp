#include "REL/m654DLL/camera_obj.h"
#include "REL/m654DLL/angle.h"
#include "REL/m654DLL/param.h"
#include "REL/m654DLL/sec.h"

namespace m654 {

static const CCameraView s_view[4] = {
    { { 0.0f, 923.52576f, 1120.26f }, { -0.17122246f, 0.0f, -0.0f, 0.9852325f } },
    { { 0.0f, 929.43555f, 980.26f }, { -0.43945006f, 0.0f, -0.0f, 0.8982671f } },
    { { 0.0f, 1029.89f, 1700.26f }, { -0.24941446f, 0.0f, -0.0f, 0.96839684f } },
    { { 793.18365f, 997.13837f, 541.37195f }, { -0.100574255f, 0.0f, -0.0f, 0.9949296f } }, /* not used */
};

CCameraObj::CCameraObj() : m_proc(&CCameraObj::procIdle), m_from(s_view[0]), m_to(s_view[1]), m_frame(0)
{
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    setView(&m_from);
    listen(0);
    m_debug.setView(&s_view[2]);
}

CCameraObj::~CCameraObj() {}

void CCameraObj::on_new_mode(int mode)
{
    m_mode = mode;
    switch (mode) {
        case 0:
            startMove(s_view[0], s_view[1], SecToFrame(1));
            break;
        case 1:
            startMove(s_view[1], s_view[2], SecToFrame(2));
            break;
        default:
            m_execFlags &= ~(1 << mode);
            break;
    }
}

void CCameraObj::on_update()
{
    (this->*m_proc)();
    m_frame++;
    m_debug.update(0, 1);
}

void CCameraObj::on_event(const CEvent *event)
{
    if (event->type == 4 && event->data) {
        const Vec *pos = (const Vec *)event->data;
        CCamera camera;
        SetVec(&camera.m_pos, pos->x, pos->y + Meter(2), pos->z + Meter(6));
        SetVec(&camera.m_target, pos->x, pos->y + Meter(1), pos->z);
        camera.m_up.x = 0.0f;
        camera.m_up.y = 1.0f;
        camera.m_up.z = 0.0f;
        camera.getView(&m_to);
        startMove(s_view[2], m_to, SecToFrame(3));
    }
}

void CCameraObj::procIdle()
{
    setPos(1);
}

void CCameraObj::startMove(const CCameraView &from, const CCameraView &to, int time)
{
    m_from = from;
    m_to = to;
    m_time = time;
    m_frame = 0;
    setProc(&CCameraObj::procMove);
}

void CCameraObj::procMove()
{
    int time = SecToFrame(3); /* not used */
    double t = Square(1.0 - cos(M_PI * m_frame / m_time)) / 4;
    lerpView(&m_from, &m_to, t);
    setPos(1);
    if (m_frame >= m_time) {
        m_from = m_to;
        endMode(m_mode);
        setProc(&CCameraObj::procIdle);
    }
}

} // namespace m654
