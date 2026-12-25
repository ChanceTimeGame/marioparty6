/* ev_koopa_bomb.cpp -- event 17. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/ev_koopa_bomb.h"
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/host.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

static const Vec s_explosionScale = { 3.0f, 3.0f, 3.0f };
/* the player's angle at each rope */
static const float s_angle[] = { 90.0f, 90.0f, 270.0f, 270.0f };
/* the frames of the bomb's motion that have a sound */
static const int s_seFrame[] = { 40, 120, 200, 280 };

static unsigned int s_motion[] = { 0x930018, 0x930017, 0x93001E, 0x93002E, 0x930040, 0x93004D };
static Vec s_bombPos = { 0.0f, MeterToCm(20.0f), MeterToCm(3.0f) };
static Vec s_goal = { 0.0f, 0.0f, MeterToCm(10.0f) };

CEvKoopaBomb::CEvKoopaBomb()
    : m_proc(&CEvKoopaBomb::procStart), m_bomb(0), m_explosion(0), m_timer(0), m_seFrame(s_seFrame, s_seFrame + 4)
{
}

CEvKoopaBomb::~CEvKoopaBomb()
{
}

bool CEvKoopaBomb::isEnd()
{
    if (!m_proc) {
        return true;
    }
    (this->*m_proc)();
    m_explosion->setPos(&m_pos);
    m_bomb->setPos(&m_pos);
    m_bomb->setScale(&m_scale);
    playBombSe();
    return false;
}

void CEvKoopaBomb::playBombSe()
{
    if (m_seFrame.empty() || m_bomb->getMotTime() < *m_seFrame.begin()) {
        return;
    }
    PlaySe(0x8D1);
    m_seFrame.erase(m_seFrame.begin());
}

void CEvKoopaBomb::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(s_motion, 6);
    CopyVec(m_pos, s_bombPos);
    m_scale.x = 0.4f;
    m_scale.y = 0.4f;
    m_scale.z = 0.4f;
    m_bomb.reset(new CModel(0x880030u));
    m_explosion.reset(new CModel(0x880021u));
    m_bomb->setAttr(HU3D_MOTATTR_PAUSE);
    m_bomb->setAttr(HU3D_ATTR_DISPOFF);
    m_bomb->shadowOnObj("cube47");
    m_bomb->setShadow();
    m_explosion->setAttr(HU3D_MOTATTR_PAUSE);
    m_explosion->setAttr(HU3D_ATTR_DISPOFF);
    m_bomb->setMotSpeed(1.5f);
    m_explosion->setMotSpeed(0.4f);
    m_bomb->setLayer(2);
    m_explosion->setLayer(5);
    m_explosion->setScale(&s_explosionScale);
    m_gravity = 2.0f;
    m_30 = 0;
    m_frame = 0;
    m_timer.set(0);
}

void CEvKoopaBomb::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    player.shift(0x930017, 16.0f, 0.0f, HU3D_MOTATTR_LOOP | 1);
    m_bomb->resetAttr(HU3D_ATTR_DISPOFF);
    setProc(&CEvKoopaBomb::procFall);
}

void CEvKoopaBomb::procFall()
{
    float ground = 30.0f;

    m_pos.y -= 1.0 / 60.0 * (m_frame * (4.903325f * m_gravity));
    m_frame++;
    m_bomb->setPos(&m_pos);
    if (m_pos.y > ground) {
        return;
    }
    m_pos.y = ground;
    PlaySe(0x8D4);
    CEffectMan &effect = *CEffectMan::getInstance();
    effect.createSmoke(&m_pos, 32, 0.5f, 2.0f, 1);

    CPlayer &player = *CPlayer::getInstance();
    player.shift(0x930018, 16.0f, 0.0f, 0);
    player.setAngle(s_angle[player.getRope()], false);
    player.rumble(CPlayerInfo::RUMBLE_LIGHT, 24);

    CHost &host = *CHost::getInstance();
    host.startSurprise();
    CCameraObj::getInstance()->quake(0.2f, 0.2f);
    m_timer.set(SecToFrame(1.5));
    setProc(&CEvKoopaBomb::procLand);
}

void CEvKoopaBomb::procLand()
{
    if (m_timer.update()) {
        m_bomb->resetAttr(HU3D_MOTATTR_PAUSE);
        setProc(&CEvKoopaBomb::procLook);
    }
}

void CEvKoopaBomb::procLook()
{
    CHost &host = *CHost::getInstance();
    CPlayer &player = *CPlayer::getInstance();

    host.shiftMotion(0x880009, 16.0f, 0.0f, 0);
    player.walk(&s_goal, 6.0f);
    m_timer.set(SecToFrame(0.5));
    setProc(&CEvKoopaBomb::procExplode);
}

void CEvKoopaBomb::procExplode()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isIdle()) {
        player.setVisible(false);
        player.CModel::setAttr(HU3D_MOTATTR_PAUSE);
    }
    if (m_bomb->isMotEnd() && m_timer.update()) {
        m_explosion->resetAttr(HU3D_ATTR_DISPOFF);
        m_explosion->resetAttr(HU3D_MOTATTR_PAUSE);
        player.rumble(CPlayerInfo::RUMBLE_HEAVY, SecToFrame(0.8));
        CCameraObj::getInstance()->quake(1.0f, 1.5f);
        PlaySe(0x8D2);
        m_timer.set(SecToFrame(0.2));
        setProc(&CEvKoopaBomb::procBurn);
    }
}

void CEvKoopaBomb::procBurn()
{
    if (m_timer.update()) {
        CHost &host = *CHost::getInstance();

        host.setColorRate(0.8f);
        m_bomb->setAttr(HU3D_ATTR_DISPOFF);
        setProc(&CEvKoopaBomb::procBlack);
    }
}

void CEvKoopaBomb::procBlack()
{
    if (m_explosion->isMotEnd()) {
        CHost &host = *CHost::getInstance();

        host.shiftMotion(0x880004, SecToFrame(1), 0.0f, HU3D_MOTATTR_PAUSE);
        CCameraObj::getInstance()->move(2, 3.0f);
        m_timer.set(SecToFrame(0.4));
        setProc(&CEvKoopaBomb::procEnd);
    }
}

void CEvKoopaBomb::procEnd()
{
    CHost &host = *CHost::getInstance();

    while (!host.isShiftEnd()) {
        return;
    }
    host.createDrop();
    if (m_timer.update()) {
        setProc(0);
    }
}

void CEvKoopaBomb::close()
{
}

} // namespace m677
