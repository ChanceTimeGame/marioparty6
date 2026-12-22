/* com.cpp -- what drives a player: the pad, or the computer. The file name is ours: retail has no Id string here. */
#include "REL/m655DLL/com.h"
#include "REL/m655DLL/player.h"
#include "REL/m655DLL/random.h"
#include "REL/m655DLL/util.h"

namespace m655 {

CComHuman::~CComHuman()
{
}

void CComHuman::on_update()
{
    u32 btn = m_player->getBtnRep() | m_player->getDStkRep();
    int dir = ((btn & PAD_BUTTON_LEFT) ? -1 : 0) + ((btn & PAD_BUTTON_RIGHT) ? 1 : 0);
    if (dir != 0) {
        m_player->movePlace(dir);
    }
    if (btn & PAD_BUTTON_A) {
        m_player->decide();
    }
}

CComPlayer::CComPlayer(CPlayer *player)
    : CCom(player)
{
    m_level = player->getComDif();
}

CComPlayer::~CComPlayer()
{
}

void CComPlayer::on_start()
{
}

void CComPlayer::on_update()
{
    if (CRandom::randomMantissa() < 1.0 / SecToFrame(1)) {
        m_player->movePlace((CRandom::irandom() & 1) ? -1 : 1);
    } else if (CRandom::randomMantissa() < 1.0 / SecToFrame(6 - m_level)) {
        m_player->decide();
    }
}

} // namespace m655
