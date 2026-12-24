/* player.h -- m611::CPlayer (player.cpp): only what the files before player.cpp use. */
#ifndef M611DLL_PLAYER_H
#define M611DLL_PLAYER_H

#include "REL/m611DLL/game.h"
#include "REL/m611DLL/tlink.h"

namespace m611 {

class CPlayer : public TLinkItem<CPlayer> {
public:
    static void Close();
    CPlayer(int no, int type, bool day);
    static void UpdateAll();
    static void SetWinner();
    static void FinishAll();
    static void GetAllPos(Vec *pos); /* of the four players */
    static bool IsBusy();
    static bool ResultAll();

    Vec m_pos;            /* 0x08 */
    u8 m_unk14[0x10C - 0x14];
};

} // namespace m611

#endif
