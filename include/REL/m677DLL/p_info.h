/* p_info.h -- CPlayerInfo (p_info.cpp): one player's setup (character, pad, team, computer level) and the input of its pad,
 * which reads as nothing for a computer player. Size 4. The names are guesses. */
#ifndef M677DLL_P_INFO_H
#define M677DLL_P_INFO_H

#include "REL/m677DLL/game.h"

class CPlayerInfo {
public:
    enum { RUMBLE_LIGHT, RUMBLE_MIDDLE, RUMBLE_HEAVY };

    CPlayerInfo(int playerNo);
    int getPadNo(); /* -1 for a computer player */
    int getCharNo();
    int getGrpNo();
    bool isCom();
    int getComDif();
    void rumble(int type, int duration);
    static bool CheckNoRumble(); /* true when rumble is on but none of the human players' pads can do it */
    int getBtn();
    int getBtnDown();
    int getBtnRep();
    float getStkX();
    float getStkY();
    float getSubStkX();
    float getSubStkY();
    float getTrigL();
    float getTrigR();
    int getDStk();
    int getDStkDown();
    int getDStkRep();
    int getStkDir();
    int getSubStkDir();
    float getHeight();
    static void SetRumble(bool rumbleF);

    int getNo() const { return m_playerNo; }

    int m_playerNo; /* 0x0 */
};

#endif
