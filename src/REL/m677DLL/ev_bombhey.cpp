/* ev_bombhey.cpp -- event 11. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/ev_bombhey.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

#define FRAME_TIME (1.0 / 60.0)
#define DEG_TO_RAD(deg) (M_PI * (deg) / 180.0)

static const unsigned int s_motion[] = { 0x930019, 0x930050, 0x930014 };

/* how far from the player */
static const float s_radius = MeterToCm(1.5);

CEvBombhey::CEvBombhey() : m_proc(&CEvBombhey::procStart), m_timer(0), m_bombheyTimer(0)
{
}

CEvBombhey::~CEvBombhey()
{
}

bool CEvBombhey::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
        updateBombhey();
    }
    return bool(!m_proc);
}

void CEvBombhey::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(s_motion, 3);
    for (int i = 0; i < NUMBER_OF_BOMBHEY; i++) {
        BOMBHEY &bombhey = m_bombhey[i];

        bombhey.model.reset(new CModelMotion(0x88001Fu));
        bombhey.model->setAttr(HU3D_ATTR_DISPOFF);
        bombhey.model->addMotion(0x880024);
        bombhey.model->setAttr(HU3D_MOTATTR_PAUSE);
        bombhey.model->setShadow();
        bombhey.model->setLayer(2);
        bombhey.blast.reset(new CModel(0x880021u));
        bombhey.blast->setAttr(HU3D_ATTR_DISPOFF);
        bombhey.blast->setAttr(HU3D_MOTATTR_PAUSE);
        bombhey.blast->setLayer(5);
        SetVec(&bombhey.pos, 0.0, 0.0, 0.0);
        SetVec(&bombhey.rot, 0.0, 360 * i / NUMBER_OF_BOMBHEY - 90, 0.0);
        bombhey.weight = 2.5f;
        bombhey.wait = 0.2f * i;
        bombhey.time = 0.0f;
        bombhey.state = STATE_NONE;
    }
    m_timer.set(0);
}

void CEvBombhey::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    for (int i = 0; i < NUMBER_OF_BOMBHEY; i++) {
        BOMBHEY &bombhey = m_bombhey[i];
        const Vec &pos = player.getPos();

        bombhey.pos.x = pos.x;
        bombhey.pos.y = pos.y;
        bombhey.pos.z = pos.z;
        bombhey.pos.x += s_radius * cos(DEG_TO_RAD(bombhey.rot.y));
        bombhey.pos.y += 800.0f;
        bombhey.pos.z += s_radius * sin(DEG_TO_RAD(bombhey.rot.y));
        bombhey.model->setPos(&bombhey.pos);
        bombhey.model->resetAttr(HU3D_ATTR_DISPOFF);
        bombhey.state = STATE_START;
    }
    player.shift(0x930019, 16.0f, 0.0f, 0);
    setProc(&CEvBombhey::procFall);
}

void CEvBombhey::procFall()
{
    if (m_bombhey[0].state == STATE_LAND) {
        m_timer.set(SecToFrame(1.0));
        setProc(&CEvBombhey::procBlast);
    }
}

/* the player flies off */
void CEvBombhey::procBlast()
{
    if (m_timer.update()) {
        CPlayer &player = *CPlayer::getInstance();
        Vec vel = { 0.0f, 0.0f, 0.0f };

        vel.y = SpeedToFrame(1500);
        vel.z = SpeedToFrame(800);
        player.setVel(vel);
        player.shift(0x930014, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
        player.rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
        CharFXPlay(player.getCharNo(), 0x240);
        m_bombhey[0].model->setAttr(HU3D_ATTR_DISPOFF);
        m_bombhey[0].blast->resetAttr(HU3D_MOTATTR_PAUSE);
        m_bombhey[0].blast->resetAttr(HU3D_ATTR_DISPOFF);
        m_bombhey[0].state = STATE_BLAST;
        CCameraObj::getInstance()->quake(0.5f, 0.5f);
        PlaySe(0x8CB);
        m_timer.set(SecToFrame(2.0));
        setProc(&CEvBombhey::procWait);
    }
}

void CEvBombhey::procWait()
{
    if (m_timer.update()) {
        CPlayer &player = *CPlayer::getInstance();

        player.setVisible(false);
        setProc(0);
    }
}

void CEvBombhey::updateBombhey()
{
    CPlayer &player = *CPlayer::getInstance();
    CEffectMan &effect = *CEffectMan::getInstance();

    for (int i = 0; i < NUMBER_OF_BOMBHEY; i++) {
        BOMBHEY &bombhey = m_bombhey[i];

        switch (bombhey.state) {
            case STATE_START:
                bombhey.state = STATE_FALL;
                PlaySe(0x3A1);
                break;
            case STATE_FALL:
                bombhey.pos.y -= 0.5f * 9.80665f * bombhey.weight * Square(bombhey.time);
                if (bombhey.pos.y <= 0.0f) {
                    bombhey.pos.y = 0.0f;
                    effect.createSmoke(&bombhey.pos, 16, 0.3f, 2.0f, 1);
                    bombhey.model->resetAttr(HU3D_MOTATTR_PAUSE);
                    bombhey.model->shiftMotion(0x880024, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
                    m_bombheyTimer.set(SecToFrame(0.2));
                    bombhey.state = STATE_LAND;
                }
                bombhey.time += FRAME_TIME;
                break;
            case STATE_LAND:
                if (!m_bombheyTimer.update()) {
                    return;
                }
                if (m_bombhey[0].state == STATE_LAND) {
                    player.shift(0x930023, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
                    m_bombheyTimer.set(SecToFrame(0.3));
                    bombhey.state = STATE_BLAST;
                }
                break;
            case STATE_BLAST:
                if (!m_bombheyTimer.update()) {
                    return;
                }
                player.setAngle(0.0f, false);
                bombhey.state = STATE_END;
                break;
            case STATE_END:
                break;
        }
        bombhey.model->setPos(&bombhey.pos);
        bombhey.blast->setPos(&bombhey.pos);
    }
}

} // namespace m677
