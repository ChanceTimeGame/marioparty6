/* light.cpp -- the light that the single player moves. The file name is ours: retail has no Id string here. */
#include "REL/m628DLL/light.h"
#include "REL/m628DLL/event_func.h"
#include "REL/m628DLL/util.h"

namespace m628 {

CLight::CLight(CModel *model) : CGameObj(0x10), m_event(1), m_moveEvent(0)
{
    const GXColor color = { 0, 0, 0, 255 };
    m_lightId = Hu3DModelLightIdGet(*model, "achichi03-light1");
    Hu3DGLightColorSet(m_lightId, color.r, color.g, color.b, color.a);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLight::onIntro), this), 0);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLight::onFinish), this), 3);
    AddEventFunc(m_moveEvent, std::bind1st(std::mem_fun(&CLight::onMove), this), 0);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_time = 0.0f;
    m_24 = 0;
    m_frame = 0;
    setProc(&CLight::procIdle);
}

CLight::~CLight() {}

void CLight::on_update()
{
    static Vec up = { 0.0f, 1.0f, 0.0f };
    Vec lightPos;
    Vec target;
    Vec dir;
    Vec pos;
    SetVec(&lightPos, m_pos.x, 100.0f, 10.0f + m_pos.z);
    SetVec(&target, m_pos.x, 0.0f, m_pos.z);
    PSVECSubtract(&target, &lightPos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &pos, -1200.0f);
    PSVECAdd(&pos, &target, &pos);
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    if (m_proc) {
        (this->*m_proc)();
    }
    Hu3DGLightPosSet(m_lightId, m_pos.x, m_pos.y, m_pos.z, 0.0f, 1.0f, 0.0f);
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    m_frame++;
}

void CLight::onIntro(const CEvent *event)
{
    setProc(&CLight::procOpen);
}

void CLight::onFinish(const CEvent *event)
{
    m_level = 0.3f;
    setProc(&CLight::procFinish);
}

void CLight::onMove(const CEvent *event)
{
    Vec *move = (Vec *)event->data;
    m_pos.x += move->x;
    m_pos.z += move->z;
}

void CLight::procIdle() {}

void CLight::procOpen()
{
    static const GXColor s_color[] = { { 255, 255, 255, 255 }, { 0, 0, 0, 255 } };
    if (m_time > 1.1f) {
        int no = (m_frame & 7) == 0 ? 0 : 1;
        Hu3DGLightColorSet(m_lightId, s_color[no].r, s_color[no].g, s_color[no].b, s_color[no].a);
        if (m_time > 2.5f) {
            Hu3DGLightColorSet(m_lightId, s_color[0].r, s_color[0].g, s_color[0].b, s_color[0].a);
            setProc(&CLight::procIdle);
        }
    }
    m_time += 1.0 / 60.0;
}

void CLight::procFinish() {}

} // namespace m628
