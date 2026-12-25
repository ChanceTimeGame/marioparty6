/* ev_dossun.cpp -- event 4. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/ev_dossun.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

#define FRAME_TIME (1.0 / 60.0)

CEvDossun::CEvDossun() : m_proc(&CEvDossun::procStart), m_model(0), m_time(2.0f), m_timer(0)
{
    SetVec(&m_pos, 0.0, 0.0, 0.0);
}

CEvDossun::~CEvDossun()
{
}

bool CEvDossun::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvDossun::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(0x930019);
    player.add(0x93002E);
    m_model.reset(new CModel(0x880017u));
    m_model->setAttr(HU3D_MOTATTR_PAUSE);
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setShadow();
    m_model->setLayer(2);
}

void CEvDossun::procStart()
{
    CPlayer &player = *CPlayer::getInstance();
    const Vec &pos = player.getPos();

    m_pos.x = pos.x;
    m_pos.y = pos.y;
    m_pos.z = pos.z;
    m_pos.y += 1000.0f;
    m_model->resetAttr(HU3D_MOTATTR_PAUSE);
    m_model->resetAttr(HU3D_ATTR_DISPOFF);
    m_model->setPos(&m_pos);
    player.shift(0x930019, 16.0f, 0.0f, 0);
    setProc(&CEvDossun::procFall);
}

void CEvDossun::procFall()
{
    CPlayer &player = *CPlayer::getInstance();
    float oldY = m_pos.y;
    float height = player.getHeight() + MeterToCm(1.5);

    m_pos.y -= 0.5f * 9.80665f * Square(m_time);
    m_time += FRAME_TIME;
    m_model->setPos(&m_pos);
    if (oldY > height && m_pos.y <= height) {
        player.shift(0x93002E, 16.0f, 0.0f, 0);
        player.rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
    }
    if (!(m_pos.y > 0.0)) {
        m_pos.y = 0.0f;
        m_model->setPos(&m_pos);
        CEffectMan &effect = *CEffectMan::getInstance();
        effect.createSmoke(&m_pos, 256, 0.5f, 4.0f, 1);
        CCameraObj::getInstance()->quake(0.5f, 0.5f);
        player.setVisible(false);
        PlaySe(0x8D4);
        PlaySe(0x3AB);
        m_timer.set(SecToFrame(3.0));
        setProc(&CEvDossun::procWait);
    }
}

void CEvDossun::procWait()
{
    if (m_timer.update()) {
        setProc(0);
    }
}

} // namespace m677
