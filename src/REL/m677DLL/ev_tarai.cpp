/* ev_tarai.cpp -- event 6. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/ev_tarai.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/random.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

static const unsigned int s_motion[] = { 0x930019, 0x930016 };

/* the height that the tub's motion falls from */
static const int s_fallHeight = MeterToCm(2.22);

float GetHeadHeight()
{
    CPlayer &player = *CPlayer::getInstance();
    return player.getHeight() - MeterToCm(0.2);
}

CEvTarai::CEvTarai() : m_proc(&CEvTarai::procStart), m_model(0), m_timer(0)
{
}

CEvTarai::~CEvTarai()
{
}

void CEvTarai::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(s_motion, 2);
    m_model.reset(new CTarai);
}

bool CEvTarai::isEnd()
{
    if (m_proc) {
        m_model->calcMot();
        (this->*m_proc)();
        m_model->update();
    }
    return bool(!m_proc);
}

void CEvTarai::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    player.shift(0x930019, 16.0f, 0.0f, 0);
    setProc(&CEvTarai::procDrop);
}

void CEvTarai::procDrop()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isEnd()) {
        const Vec &pos = player.getPos();
        m_model->setY(pos.y + GetHeadHeight() - s_fallHeight, 0);
        m_model->start(player.getPos());
        setProc(&CEvTarai::procFall);
    }
}

void CEvTarai::procFall()
{
    float height = GetHeadHeight();

    if (!(m_model->getBottom() > height)) {
        CPlayer &player = *CPlayer::getInstance();
        CEffectMan &effect = *CEffectMan::getInstance();
        Vec pos = player.getPos();

        pos.y += height + MeterToCm(0.5);
        effect.createSpark(&pos, 12, 0.2f, 3.0f);
        player.rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
        PlaySe(0x8C5);
        setProc(&CEvTarai::procPress);
    }
}

/* the tub presses the player flat */
void CEvTarai::procPress()
{
    CPlayer &player = *CPlayer::getInstance();
    Vec scale;

    SetVec(&scale, 1.0, m_model->getBottom() / GetHeadHeight(), 1.0);
    player.setScale(&scale);
    float time = m_model->getMotTime();
    if (!(time < 34.0f)) {
        player.setScale(1.0f);
        player.shift(0x930016, 8.0f, 0.0f, HU3D_MOTATTR_LOOP);
        setProc(&CEvTarai::procRise);
    }
}

void CEvTarai::procRise()
{
    float time = m_model->getMotTime();

    if (!(time < 42.0f)) {
        CPlayer &player = *CPlayer::getInstance();
        const Vec &pos = player.getPos();
        float y = pos.y;

        m_model->setY(y, 94.0f - time);
        m_timer.set(94.0f - time);
        setProc(&CEvTarai::procWait);
    }
}

void CEvTarai::procWait()
{
    if (m_timer.update()) {
        PlaySe(0x8D6);
    }
    if (m_model->isMotEnd()) {
        setProc(0);
    }
}

} // namespace m677
