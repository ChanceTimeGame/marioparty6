/* statue.cpp */
#include "REL/m672DLL/statue.h"
#include "REL/m672DLL/event_func.h"
#include "REL/m672DLL/util.h"

namespace m672 {

CStatue::CStatue(unsigned int dataNum, Vec pos, ANIMDATA *anim2, int num2, int type2, ANIMDATA *anim3, int type3,
    ANIMDATA *anim, int num, int type, int no)
    : CModel(dataNum), CGameObj(2), m_hit(150.0f), m_rotY(0.0f), m_speed(0.5f), m_unk44(false), m_shakeAngle(0.0f),
      m_shakeX(0.0f), m_shakePower(10.0f), m_startF(false), m_wait(SecToFrame(1.6f)), m_shakeTime(SecToFrame(0.8f)),
      m_fire(new CFire(anim, num, type, pos)), m_event(0), m_fieldEvent(1)
{
    m_hit.setPos(pos);
    m_hit.setEnable(true);
    m_hit.setType(CHit::TYPE_STATUE);
    m_fire->setPos(getFirePos(no));
    setShadow();
    setLayer(3);
    setPos(&m_hit.m_pos);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CStatue::onStart), this), 3);
    AddEventFunc(m_fieldEvent, std::bind1st(std::mem_fun(&CStatue::onStop), this), 4);
}

CStatue::~CStatue()
{
}

void CStatue::on_update()
{
    if (!m_startF) {
        return;
    }
    if (m_wait) {
        Vec pos = m_hit.m_pos;
        if (m_wait < m_shakeTime) {
            m_shakeX = m_shakePower * sin(M_PI * m_shakeAngle / 180.0);
            pos.x += m_shakeX;
            m_shakeAngle += 60.0f;
            m_shakePower *= 0.9f;
        }
        m_wait--;
        if (m_wait == 0) {
            setPos(&m_hit.m_pos);
        } else {
            setPos(&pos);
        }
        return;
    }
    if (0.0f != m_hit.m_pos.x) {
        float rot = m_speed / (2.3f / 60.0);
        float dir = 1.0f;
        setRotY(m_rotY);
        m_fire->setRot(m_rotY);
        if ((m_hit.m_pos.x > 0.0f && m_hit.m_pos.z > -1500.0f) || (m_hit.m_pos.z < -1500.0f && m_hit.m_pos.x < 0.0f)) {
            dir *= -1.0f;
        }
        m_rotY += m_speed * dir;
        m_fire->setAngle(m_rotY + rot * dir);
        if (m_speed < 3.0f) {
            m_speed += 5.0 / 60.0;
            if (m_speed > 3.0f) {
                m_speed = 3.0f;
            }
        }
    }
}

void CStatue::onStart(const CEvent *event)
{
    m_startF = true;
}

void CStatue::onStop(const CEvent *event)
{
    m_fire->stop();
}

Vec CStatue::getHeadPos(const Vec *pos)
{
    Vec v = { 0.0f, 100.0f, 50.0f };
    PSVECAdd(pos, &v, &v);
    return v;
}

Vec CStatue::getFirePos(int no)
{
    Vec pos[] = { { 0.0f, 209.99998f, 80.0f }, { 0.0f, 200.0f, 100.0f }, { 0.0f, 180.0f, 100.0f }, { -40.0f, 200.0f, 80.0f },
        { 0.0f, 200.0f, 130.0f } };
    return pos[no];
}

} // namespace m672
