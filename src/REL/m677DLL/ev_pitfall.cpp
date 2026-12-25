/* ev_pitfall.cpp -- event 7. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/ev_pitfall.h"
#include "REL/m677DLL/map.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"
#include "REL/m677DLL/util.h"

namespace m677 {

static const unsigned int s_motion[] = { 0x930019, 0x930022 };

/* the springs of the four places, whose lids open */
static char *s_springName[4] = { "spling_a", "spling_b", "spling_c", "spling_d" };

static const float s_bottom = MeterToCm(-10);

CEvPitfall::CEvPitfall() : m_proc(&CEvPitfall::procStart), m_timer(0)
{
}

CEvPitfall::~CEvPitfall()
{
}

void CEvPitfall::init()
{
    CModelMotion &model = CMap::getInstance()->getModel();
    model.addMotion(0x88001B);
    CPlayer &player = *CPlayer::getInstance();
    player.add(s_motion, 2);
}

bool CEvPitfall::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvPitfall::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    player.shift(0x930019, 8.0f, 0.0f, 0);
    player.rumble(1, 24);
    player.resetShadow();
    int no = player.getRope();
    CModelMotion &model = CMap::getInstance()->getModel();
    model.setMotion(0x88001B);
    for (int i = 0; i < 4; i++) {
        if (i != no) {
            model.setNoMot(s_springName[i], 0x20);
        }
    }
    m_timer.set(SecToFrame(0.5));
    setProc(&CEvPitfall::procOpen);
}

void CEvPitfall::procOpen()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isEnd() && m_timer.update()) {
        m_timer.set(SecToFrame(0.5));
        player.shift(0x930022, SecToFrame(0.2), 0.0f, HU3D_MOTATTR_LOOP);
        setProc(&CEvPitfall::procDrop);
    }
}

void CEvPitfall::procDrop()
{
    if (m_timer.update()) {
        CPlayer::s_floor = s_bottom;
        PlaySe(0x8C6);
        setProc(&CEvPitfall::procFall);
    }
}

void CEvPitfall::procFall()
{
    CPlayer &player = *CPlayer::getInstance();
    const Vec &pos = player.getPos();

    if (!(pos.y > s_bottom)) {
        setProc(0);
    }
}

} // namespace m677
