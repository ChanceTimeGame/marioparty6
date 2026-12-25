/* ev_kinoko.cpp -- event 15. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/ev_kinoko.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

CEvKinoko::CEvKinoko() : m_proc(&CEvKinoko::procStart), m_model(0), m_speed(SpeedToFrame(MeterToCm(2.0))), m_frame(0), m_timer(0)
{
    SetVec(&m_pos, 0.0, MeterToCm(7.0), MeterToCm(6.67));
    SetVec(&m_rot, 0.0, 0.0, 0.0);
}

CEvKinoko::~CEvKinoko()
{
}

bool CEvKinoko::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvKinoko::init()
{
    m_model.reset(new CModel(0x88002Du));
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setLayer(2);
    m_model->setShadow();

    CPlayer &player = *CPlayer::getInstance();

    player.add(0x930006);
    player.add(0x930019);
}

void CEvKinoko::procStart()
{
    CPlayer &player = *CPlayer::getInstance();
    const Vec &pos = CPlayer::getInstance()->getPos();

    SetVec(&m_pos, pos.x, m_pos.y, pos.z);
    m_model->resetAttr(HU3D_ATTR_DISPOFF);
    m_model->setPos(&m_pos);
    player.shift(0x930019, 16.0f, 0.0f, 0);
    m_timer.set(SecToFrame(1.0));
    setProc(&CEvKinoko::procLook);
}

void CEvKinoko::procLook()
{
    if (m_timer.update()) {
        CPlayer &player = *CPlayer::getInstance();

        player.shift(0x930000, 16.0f, 0.0f, HU3D_MOTATTR_LOOP | 1);
        PlaySe(0x8CD);
        setProc(&CEvKinoko::procFall);
    }
}

void CEvKinoko::procFall()
{
    CPlayer &player = *CPlayer::getInstance();

    m_pos.y -= m_speed;
    if (m_pos.y <= player.getHeight()) {
        CharEffectCoinGlowCreate(1, &m_pos);
        m_model->setAttr(HU3D_ATTR_DISPOFF);
        m_model->setPos(&m_pos);
        PlaySe(0x8CE);
        player.setVoice(false);
        player.shift(0x930006, 16.0f, 0.0f, 0);
        player.rumble(CPlayerInfo::RUMBLE_MIDDLE, 24);
        CharFXPlay((s16)player.getCharNo(), 0x243);
        setProc(&CEvKinoko::procEnd);
    }
    m_rot.y += SpeedToFrame(180.0);
    if (m_frame > SecToFrame(0.1)) {
        CEffectMan &effect = *CEffectMan::getInstance();

        effect.createTwinkle(&m_pos, 16, 0.15f);
        m_frame = 0;
    }
    m_frame++;
    m_model->setPos(&m_pos);
    m_model->setRot(&m_rot);
}

void CEvKinoko::procEnd()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isMotEnd()) {
        setProc(0);
    }
}

} // namespace m677
