/* ev_taru.cpp -- event 3. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/ev_taru.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

/* the frames of the barrel's motion that have a sound */
static const int s_seFrame[] = { 98, 204 };

CEvTaru::CEvTaru() : m_proc(&CEvTaru::procStart), m_model(0), m_scale(1.0f, 0), m_timer(0), m_seFrame(s_seFrame, s_seFrame + 2)
{
}

CEvTaru::~CEvTaru()
{
}

bool CEvTaru::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvTaru::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(0x930019);
    player.add(0x93004D);
    m_model.reset(new CModel(0x880016u));
    m_model->setAttr(HU3D_MOTATTR_PAUSE);
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setShadow();
    m_model->setLayer(2);
}

void CEvTaru::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    player.shift(0x930019, 16.0f, 0.0f, 0);
    m_timer.set(SecToFrame(1.0));
    setProc(&CEvTaru::procFall);
}

void CEvTaru::procFall()
{
    if (m_timer.update()) {
        CPlayer &player = *CPlayer::getInstance();
        const Vec &pos = player.getPos();

        m_model->setPos(&pos);
        m_model->resetAttr(HU3D_MOTATTR_PAUSE);
        m_model->resetAttr(HU3D_ATTR_DISPOFF);
        player.shift(0x93004D, 16.0f, 0.0f, 0);
        m_timer.set(SecToFrame(0.4));
        setProc(&CEvTaru::procHit);
    }
}

void CEvTaru::procHit()
{
    if (m_timer.update()) {
        CPlayer &player = *CPlayer::getInstance();

        player.rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
        SetLerp(m_scale, 0.1f, SecToFrame(0.25));
        m_timer.set(26.0f - m_model->getMotTime());
        setProc(&CEvTaru::procShrink);
    }
}

/* the player is out of sight from frame 26 on */
void CEvTaru::procShrink()
{
    CPlayer &player = *CPlayer::getInstance();

    player.setScale(UpdateLerp(m_scale));
    if (m_timer.update()) {
        player.setVisible(false);
        PlaySe(0x8C2);
        m_timer.set(SecToFrame(2));
        setProc(&CEvTaru::procRoll);
    }
}

void CEvTaru::procRoll()
{
    if (!m_seFrame.empty() && m_model->getMotTime() >= *m_seFrame.begin()) {
        PlaySe(0x8C3);
        m_seFrame.erase(m_seFrame.begin());
    }
    if (m_model->isMotEnd() && m_timer.update()) {
        setProc(0);
    }
}

} // namespace m677
