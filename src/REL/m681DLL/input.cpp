/* input.cpp -- where a player's pose comes from: the controller or the computer */
#include "REL/m681DLL/input.h"
#include "REL/m681DLL/player.h"
#include "REL/m681DLL/pose.h"
#include "REL/m681DLL/random.h"
#include "REL/m681DLL/referee.h"
#include "REL/m681DLL/unit.h"

namespace m681 {

CInput::CInput()
{
    listen(0);
    m_round = 0;
    m_unk0C = 0.0f;
}

CInput::~CInput() {}

/* the direction of a pad word: def when none, or more than one, of the bits of mask is set */
static int GetDir(int button, int mask, int def)
{
    int bit = button & mask;

    switch (bit) {
        case PAD_BUTTON_UP:
            return DIR_UP;
        case PAD_BUTTON_LEFT:
            return DIR_LEFT;
        case PAD_BUTTON_RIGHT:
            return DIR_RIGHT;
        case PAD_BUTTON_DOWN:
            return DIR_DOWN;
        default:
            return def;
    }
}

void CInput::on_event(const CEvent *event)
{
    switch (event->type) {
        case EVENT_TIME_UP:
            m_random = CRandom::irandom() % 100;
            break;
        case EVENT_JUDGE:
            m_round++;
            break;
    }
}

CInputPad::CInputPad() : m_comF(false) {}

CInputPad::~CInputPad() {}

/* the left hand has no right, the right hand no left */
void CInputPad::get(CPlayer *player)
{
    static u32 s_prev;
    int button = player->m_info.getButton() & (PAD_BUTTON_LEFT | PAD_BUTTON_DOWN | PAD_BUTTON_UP);
    int stick = player->m_info.getStick();
    int subStick = player->m_info.getSubStick();

    s_prev = player->m_pose.left;
    int dir = GetDir(button, PAD_BUTTON_LEFT | PAD_BUTTON_DOWN | PAD_BUTTON_UP, player->m_pose.left);
    if (dir == s_prev) {
        dir = GetDir(stick, PAD_BUTTON_LEFT | PAD_BUTTON_DOWN | PAD_BUTTON_UP, player->m_pose.left);
    }
    player->m_pose.left = dir;
    player->m_pose.right = GetDir(subStick, PAD_BUTTON_RIGHT | PAD_BUTTON_DOWN | PAD_BUTTON_UP, player->m_pose.right);
}

CInputCom::CInputCom(int dif) : m_dif(dif)
{
    m_comF = true;
    switch (dif) {
        case 0:
            m_missRound = 3;
            break;
        case 1:
            m_missRound = 8;
            break;
        case 2:
            m_missRound = 13;
            break;
        case 3:
            m_missRound = 18;
            break;
    }
}

CInputCom::~CInputCom() {}

void CInputCom::get(CPlayer *player)
{
    if (m_round >= m_missRound && m_random <= 40) {
        player->m_pose = CReferee::getInstance()->m_wrongPose;
    } else if (player->m_poseFrame >= SecToFrame(player->m_poseTime)) {
        player->m_pose = CReferee::getInstance()->m_pose;
    }
}

} // namespace m681
