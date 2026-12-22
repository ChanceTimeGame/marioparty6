/* com.cpp -- what turns the players' handles. The file name is ours: retail has no Id string here. */
#include "REL/m639DLL/com.h"
#include "REL/m639DLL/player.h"
#include "REL/m639DLL/random.h"
#include "REL/m639DLL/util.h"

namespace m639 {

CComNone::~CComNone() {}

void CComNone::on_update()
{
    float left = m_player->getTrigL();
    float right = m_player->getTrigR();
    m_player->setPower(right - left);
}

CComPlayer::CComPlayer(CPlayer *player) : CCom(player), m_level(player->getComDif()), m_angle(0.0f) {}

CComPlayer::~CComPlayer() {}

void CComPlayer::on_start()
{
    m_angle = 0.0f;
}

/* one full push for each half turn of the angle */
void CComPlayer::on_update()
{
    /* half turns per second, by computer level */
    static const float s_speed[4] = { 5.4f, 6.5f, 10.0f, 12.0f };
    const float &speed = s_speed[m_level];
    float rate = 1.0 + CRandom::frandom(-0.4f, 0.3f);
    float step = rate * (M_PI * speed / SecToFrame(1));
    float prev = m_angle;
    m_angle += step;
    if (m_angle > 2 * M_PI) {
        m_angle -= 2 * M_PI;
    }
    if (prev < (float)(M_PI / 2) && m_angle >= (float)(M_PI / 2)) {
        m_player->setPower(1.0f);
    } else if (prev < (float)(M_PI * 3 / 2) && m_angle >= (float)(M_PI * 3 / 2)) {
        m_player->setPower(-1.0f);
    } else {
        m_player->setPower(sin(m_angle));
    }
}

} // namespace m639
