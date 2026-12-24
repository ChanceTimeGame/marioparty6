/* lever.cpp -- the two models that follow the light. The file name is ours: retail has no Id string here. */
#include "REL/m628DLL/lever.h"
#include "REL/m628DLL/event_func.h"
#include "REL/m628DLL/util.h"

namespace m628 {

CLever::CLever(CModel *model, bool xF) : CGameObj(0x20), m_xF(xF), m_time(0.0f), m_event(0)
{
    m_model.reset(model);
    m_model->setAttr(HU3D_MOTATTR_LOOP);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_model->setLayer(2);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLever::onMove), this), 0);
}

void CLever::onMove(const CEvent *event)
{
    Vec *move = (Vec *)event->data;
    if (m_xF == true) {
        m_pos.x += move->x;
    } else {
        m_pos.z += move->z;
    }
    if (m_xF == true) {
        if (ABS(move->x) < 0.2f) {
            return;
        }
        if (move->x < 0.0f) {
            m_time -= 1.0f;
        } else {
            m_time += 1.0f;
        }
    } else {
        if (ABS(move->z) < 0.2f) {
            return;
        }
        if (move->z < 0.0f) {
            m_time -= 1.0f;
        } else {
            m_time += 1.0f;
        }
    }
    if (m_time < 0.0f) {
        m_time = 60.0f;
    }
    if (m_time > 60.0f) {
        m_time = 0.0f;
    }
}

void CLever::on_update()
{
    m_model->setPos(&m_pos);
    updateMotion();
}

void CLever::updateMotion()
{
    Hu3DMotionTimeSet(GetModelId(m_model.get()), m_time);
}

} // namespace m628
