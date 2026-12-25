/* camera_obj.cpp -- the game camera. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/util.h"
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/random.h"

namespace m677 {

/* the whole field, the game, the end */
static const CCameraView s_view[3] = {
    { { -0.569805026f, 445.757629f, 707.76947f }, { -0.121586494f, -0.00380538916f, -0.000466145808f, 0.9925735f } },
    { { 817.0f, 598.0f, 1075.0f }, { -0.194876254f, 0.371874452f, 0.0801609159f, 0.904050171f } },
    { { -0.569805026f, 445.757629f, 707.76947f }, { -0.121586494f, -0.00380538916f, -0.000466145808f, 0.9925735f } },
};

CCameraObj::CCameraObj() : CGameObj(2), m_from(s_view[0]), m_to(m_from), m_rate(0.0f, 0), m_quake(0.0f, 0)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 5000.0f, 1.2f);
    Hu3DBGColorSet(0, 0, 0);
    setView(&m_from);
    m_debugCamera.setView(&s_view[1]);
}

CCameraObj::~CCameraObj()
{
}

void CCameraObj::on_update()
{
    updateMove();
    updateQuake();
    m_debugCamera.update(0, 1);
}

void CCameraObj::move(const CCameraView &view, float sec)
{
    getView(&m_from);
    m_to = view;
    SetLerp(m_rate, 0.0f, 1.0f, SecToFrame(sec));
}

void CCameraObj::move(int no, float sec)
{
    getView(&m_from);
    m_to = s_view[no];
    SetLerp(m_rate, 0.0f, 1.0f, SecToFrame(sec));
}

bool CCameraObj::isMoveEnd() const
{
    return m_rate.m_count > m_rate.m_n;
}

void CCameraObj::updateMove()
{
    double rate = Square(1.0 - cos(M_PI * UpdateLerp(m_rate))) / 4; /* slow at both ends */
    lerpView(&m_from, &m_to, rate);
    setPos(1);
}

void CCameraObj::quake(float size, float sec)
{
    SetLerp(m_quake, MeterToCm(size), 0.0f, SecToFrame(sec));
}

void CCameraObj::updateQuake()
{
    if (m_quake.m_count <= m_quake.m_n) {
        float angle = CRandom::frandom(MTXDegToRad(360.0f));
        Vec offset = { 0.0f, 0.0f, 0.0f };
        offset.x = sin(angle);
        offset.y = cos(angle);
        Scale(offset, UpdateLerp(m_quake));
        CCamera camera(*this);
        camera.applyOffsetLocal(&offset);
        camera.setPos(1);
    }
}

} // namespace m677
