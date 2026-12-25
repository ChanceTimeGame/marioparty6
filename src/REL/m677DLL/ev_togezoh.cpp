/* ev_togezoh.cpp -- event 8. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/ev_togezoh.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"
#include <math.h>

namespace m677 {

#define FRAME_TIME (1.0 / 60.0)

static const unsigned int s_motion[] = { 0x930048, 0x930016, 0x930019 };

CEvTogezoh::CEvTogezoh() : m_proc(&CEvTogezoh::procStart), m_model(0), m_frame(0)
{
}

CEvTogezoh::~CEvTogezoh()
{
}

bool CEvTogezoh::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvTogezoh::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(s_motion, 3);
    m_model.reset(new CModel(0x88001Cu));
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    for (int i = 0; i < NUMBER_OF_TOGEZOH; i++) {
        m_togezoh[i].reset(new CTogezoh(*m_model, i));
    }
}

void CEvTogezoh::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    player.shift(0x930019, 16.0f, 0.0f, 0);
    const Vec &pos = player.getPos();
    for (int i = 0; i < NUMBER_OF_TOGEZOH; i++) {
        m_togezoh[i]->start(pos);
    }
    setProc(&CEvTogezoh::procFall);
}

void CEvTogezoh::procFall()
{
    for (int i = 0; i < NUMBER_OF_TOGEZOH; i++) {
        m_togezoh[i]->update(m_frame);
    }
    if (SecToFrame(4.0) < m_frame) {
        setProc(0);
    }
    m_frame++;
}

CTogezoh::CTogezoh(const CModel &model, int no)
    : m_model(new CModel(model)), m_no(no), m_speedY(0.0f), m_time(0.0f), m_wait(0.2 * no), m_angle(60.0 * no),
      m_state(STATE_WAIT)
{
    SetVec(&m_pos, 0.0, 0.0, 0.0);
    SetVec(&m_vel, 0.0, -1.0, 0.0);
    SetVec(&m_rot, 180.0, m_angle, 0.0);
    SetVec(&m_scale, 0.8, 0.8, 0.8);
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setLayer(2);
    m_model->setRot(&m_rot);
    m_model->setScale(&m_scale);
    m_model->setShadow();
}

CTogezoh::~CTogezoh()
{
}

void CTogezoh::start(const Vec &pos)
{
    m_pos.x = pos.x;
    m_pos.y = pos.y;
    m_pos.z = pos.z;
    m_pos.y += 1000.0f;
    m_model->setPos(&m_pos);
    m_model->resetAttr(HU3D_ATTR_DISPOFF);
}

void CTogezoh::update(int frame)
{
    CPlayer &player = *CPlayer::getInstance();
    CEffectMan &effect = *CEffectMan::getInstance();

    switch (m_state) {
        case STATE_WAIT:
            if (SecToFrame(m_wait) < frame) {
                m_state = STATE_FALL;
            }
            break;
        case STATE_FALL:
            m_time += FRAME_TIME;
            m_speedY -= 0.5f * 9.80665f * Square(m_time);
            m_pos.y += m_speedY;
            if (m_pos.y < player.getHeight() + MeterToCm(0.5)) {
                effect.createSpark(&m_pos, 4, 0.3f, 3.0f);
                m_time = 0.0f;
                m_speedY = 1.0f;
                m_state = STATE_BOUND;
                float angle = M_PI * m_angle / 180.0;
                m_vel.x = 5.0 * sin(angle);
                m_vel.z = 5.0 * cos(angle);
                player.shift(0x930048, 4.0f, 0.0f, 0);
                player.rumble(CPlayerInfo::RUMBLE_HEAVY, SecToFrame(0.1));
                PlaySe(0x8C7);
            }
            break;
        case STATE_BOUND:
            m_time += FRAME_TIME;
            m_speedY -= 0.5f * 9.80665f * Square(m_time);
            m_pos.x += m_vel.x;
            m_pos.y += m_speedY;
            m_pos.z += m_vel.z;
            m_vel.x *= 0.98;
            m_vel.z *= 0.98;
            turn();
            if (m_pos.y < 0.0) {
                m_pos.y = 0.0f;
                m_state = STATE_END;
                effect.createSmoke(&m_pos, 32, 0.3f, 2.0f, 1);
                if (m_no == CEvTogezoh::NUMBER_OF_TOGEZOH - 1) {
                    player.shift(0x930016, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
                }
            }
            break;
        case STATE_END:
            break;
    }
    m_model->setPos(&m_pos);
    m_model->setRot(&m_rot);
}

/* back on its feet */
void CTogezoh::turn()
{
    m_rot.x += 6.0f;
    if (m_rot.x > 360.0f) {
        m_rot.x = 360.0f;
    }
}

} // namespace m677
