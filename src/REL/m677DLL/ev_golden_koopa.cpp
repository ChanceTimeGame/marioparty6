/* ev_golden_koopa.cpp -- event 1. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/ev_golden_koopa.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

CEvGoldenKoopa::CEvGoldenKoopa() : m_proc(&CEvGoldenKoopa::procStart), m_model(0), m_timer(0)
{
}

CEvGoldenKoopa::~CEvGoldenKoopa()
{
}

bool CEvGoldenKoopa::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvGoldenKoopa::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(0x930019);
    player.add(0x93002E);
    m_model.reset(new CModel(0x880014u));
    m_model->setAttr(HU3D_MOTATTR_PAUSE);
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setShadow();
    m_model->setLayer(6);
}

void CEvGoldenKoopa::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    const Vec &pos = CPlayer::getInstance()->getPos();
    m_model->setPos(&pos);
    player.shift(0x930019, 16.0f, 0.0f, 0);
    m_timer.set(SecToFrame(0.2));
    setProc(&CEvGoldenKoopa::procShow);
}

void CEvGoldenKoopa::procShow()
{
    if (m_timer.update()) {
        m_model->resetAttr(HU3D_MOTATTR_PAUSE);
        m_model->resetAttr(HU3D_ATTR_DISPOFF);
        setProc(&CEvGoldenKoopa::procFall);
    }
}

/* down to three times the player's height */
void CEvGoldenKoopa::procFall()
{
    CPlayer &player = *CPlayer::getInstance();
    Vec pos;

    m_model->getObjPos("body", &pos);
    if (pos.y < 3.0f * player.getHeight()) {
        player.shift(0x93002E, 16.0f, 0.0f, 0);
        player.rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
        setProc(&CEvGoldenKoopa::procHit);
    }
}

void CEvGoldenKoopa::procHit()
{
    CPlayer &player = *CPlayer::getInstance();
    CEffectMan &effect = *CEffectMan::getInstance();
    const Vec &playerPos = CPlayer::getInstance()->getPos();
    Vec pos = playerPos;

    if (m_model->isMotEnd()) {
        player.setVisible(false);
        effect.createSmoke(&pos, 256, 0.5f, 4.0f, 1);
        CCameraObj::getInstance()->quake(0.5f, 0.5f);
        m_timer.set(SecToFrame(3.0));
        PlaySe(0x8C0);
        setProc(&CEvGoldenKoopa::procWait);
    }
}

void CEvGoldenKoopa::procWait()
{
    if (m_timer.update()) {
        setProc(0);
    }
}

} // namespace m677
