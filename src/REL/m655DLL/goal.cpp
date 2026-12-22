/* goal.cpp */
#include "REL/m655DLL/goal.h"
#include "REL/m655DLL/assert.h"
#include "REL/m655DLL/m655.h"
#include "REL/m655DLL/random.h"
#include <algorithm>

namespace m655 {

CGoal::CGoal()
    : std::vector<int>(NUMBER_OF_STATE, 0), m_model(0x720001), m_point(1)
{
    m_model.setLayer(1);
    m_model.setAttr(0x40000001);
    m_model.setShadowMap();
    m_model.shadowMapOffObj("shaft");
    m_point.disable();
    SetPointRadius(m_point, MeterToCm(0.7));
    listen(0);
}

CGoal::~CGoal()
{
}

static int GetRandom(int max)
{
    return CRandom::irandom() % max;
}

void CGoal::init()
{
    float y = -MeterToCm(1.0);
    static Vec pos[] = { { -MeterToCm(2.5), y, MeterToCm(16.0) }, { MeterToCm(0.0), y, MeterToCm(16.0) },
        { MeterToCm(2.5), y, MeterToCm(16.0) } };

    clear();
    for (int i = 0; i < NUMBER_OF_STATE; i++) {
        push_back(i);
    }
    std::random_shuffle(begin(), end(), GetRandom);
#line 64
    assert(size() == NUMBER_OF_STATE);
    const Vec &p = pos[*begin()];
    m_model.setPos(&p);
    m_point.setPos(p);
}

void CGoal::setPosX(float x)
{
    m_point.x = x;
    m_model.setPos((Vec *)&m_point);
}

const CCtrlPoint &CGoal::getPoint()
{
    return m_point;
}

void CGoal::on_event(const CEvent *event)
{
    if (event->type == 5) {
        m_point.enable();
    }
}

} // namespace m655
