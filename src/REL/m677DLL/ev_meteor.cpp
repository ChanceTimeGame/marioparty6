/* ev_meteor.cpp -- event 9. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/ev_meteor.h"
#include "REL/m677DLL/host.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

static const unsigned int s_motion[] = { 0x930016, 0x930019, 0x930050 };

CEvMeteor::CEvMeteor() : m_proc(&CEvMeteor::procStart), m_model(0), m_timer(0)
{
}

CEvMeteor::~CEvMeteor()
{
}

bool CEvMeteor::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvMeteor::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(s_motion, 3);
    m_model.reset(new CModel(0x88001Du));
    m_model->setAttr(HU3D_MOTATTR_PAUSE);
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setLayer(4);
}

void CEvMeteor::procStart()
{
    m_model->resetAttr(HU3D_MOTATTR_PAUSE);
    m_model->resetAttr(HU3D_ATTR_DISPOFF);
    PlaySe(0x8C8);
    CPlayer &player = *CPlayer::getInstance();
    player.shift(0x930019, 16.0f, 0.0f, 0);
    m_timer.set(SecToFrame(0.6));
    setProc(&CEvMeteor::procHit);
}

void CEvMeteor::procHit()
{
    if (m_timer.update()) {
        CPlayer &player = *CPlayer::getInstance();

        player.shift(0x930050, 16.0f, 0.0f, 0);
        player.rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
        CHost &host = *CHost::getInstance();
        host.startSurprise();
        Vec pos;
        SetVec(&pos, 0.0, 0.0, MeterToCm(6.67));
        CEffectMan &effect = *CEffectMan::getInstance();
        effect.createSmoke(&pos, 256, 0.6f, 6.0f, 1);
        CCameraObj::getInstance()->quake(1.0f, 0.5f);
        setProc(&CEvMeteor::procDown);
    }
}

void CEvMeteor::procDown()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isMotEnd()) {
        player.shift(0x930016, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
        m_timer.set(SecToFrame(3));
        setProc(&CEvMeteor::procWait);
    }
}

void CEvMeteor::procWait()
{
    if (m_timer.update()) {
        setProc(0);
    }
}

} // namespace m677
